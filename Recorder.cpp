#include "Recorder.h"
#include <SPI.h>
#include <SD.h>
#include <math.h>

// Arduino SD 1.3.0 exposes SdFile, which reports sync() and close() failures.
// Use its single sector cache and exclusive creation to protect old recordings.
namespace {
constexpr uint8_t CS_PIN=10;
constexpr uint32_t SAMPLE_MS=1000;
Sd2Card card;
SdVolume volume;
SdFile root, logFile;
cid_t identity;
bool mounted=false,active=false,fault=false;
uint32_t started=0,lastSample=0,elapsed=0,rows=0,skipped=0;
unsigned int nextLog=1,nextPhoto=1;
char logName[13]="",photoName[13]="";
const char* message="SD interface off";
const char header[]="elapsed_ms,uptime_ms,frame,mode,low_C,center_C,high_C,object_C,ambient_C,distance_cm,air_C,humidity_pct,heading_deg,roll_deg,pitch_deg,mag_x_uT,mag_y_uT,mag_z_uT,cal_system,cal_gyro,cal_accel,cal_mag\r\n";

void fail(const char* reason) {
  if(active)elapsed=millis()-started;
  active=false;mounted=false;fault=true;message=reason;
  // Never retry a dirty cache against a different card. A reset clears it.
  Serial.println(reason);
}
bool sameCard() {
  cid_t now;
  return card.readCID(&now)&&!memcmp(&identity,&now,sizeof(now));
}
bool newFile(SdFile& file,char* name,unsigned int& next,bool photo) {
  while(next<=99999) {
    snprintf(name,13,photo?"IMG%05u.BMP":"LOG%05u.CSV",next++);
    SdFile existing;
    if(existing.open(&root,name,O_READ)){
      if(!existing.close())return false;
      continue;
    }
    return file.open(&root,name,O_WRITE|O_CREAT|O_EXCL);
  }
  return false;
}
bool put(SdFile& file,const void* data,size_t count) {
  return count<=65535 && file.write(data,(uint16_t)count)==count && !file.getWriteError();
}
bool appendRow(const Readings& r,char* scratch,size_t capacity) {
  int used=snprintf(scratch,capacity,"%lu,%lu,%lu,%s",
      (unsigned long)(r.uptime-started),(unsigned long)r.uptime,r.sequence,r.mode);
  if(used<0||(size_t)used>=capacity)return false;
  const float values[]={r.low,r.center,r.high,r.object,r.ambient,r.distance,r.air,r.humidity,
                        r.heading,r.roll,r.pitch,r.mx,r.my,r.mz};
  for(float value:values) {
    int n=isfinite(value)?snprintf(scratch+used,capacity-used,",%.2f",(double)value):
                          snprintf(scratch+used,capacity-used,",");
    if(n<0||(size_t)n>=capacity-used)return false;
    used+=n;
  }
  int n=isfinite(r.heading)?snprintf(scratch+used,capacity-used,",%u,%u,%u,%u\r\n",
      r.cal>>6,(r.cal>>4)&3,(r.cal>>2)&3,r.cal&3):snprintf(scratch+used,capacity-used,",,,,\r\n");
  if(n<0||(size_t)n>=capacity-used)return false;
  if(!put(logFile,scratch,used+n)||!logFile.sync())return false;
  ++rows;return true;
}
void le32(uint8_t* to,uint32_t x) {
  for(int i=0;i<4;i++){to[i]=(uint8_t)x;x>>=8;}
}
// Uncompressed 24-bit BMP. Each MLX pixel becomes a 4x4 square. No extra
// image-sized buffer is allocated and no browser upload is required.
bool saveBitmap(SdFile& file,const float* image,uint8_t* row,size_t capacity) {
  constexpr int width=128,height=96;
  if(capacity<width*3)return false;
  uint8_t head[54]={0x42,0x4d};
  le32(head+2,54+width*height*3);head[10]=54;head[14]=40;
  le32(head+18,width);le32(head+22,height);head[26]=1;head[28]=24;
  le32(head+34,width*height*3);
  if(!put(file,head,sizeof(head)))return false;
  float lo=image[0],hi=image[0];
  for(int i=0;i<768;i++){
    if(!isfinite(image[i]))return false;
    if(image[i]<lo)lo=image[i];
    if(image[i]>hi)hi=image[i];
  }
  const float span=fmaxf(1.0f,hi-lo);
  static const uint8_t palette[6][3]={{8,12,48},{53,32,111},{163,40,120},{238,100,44},{252,184,71},{255,250,175}};
  // Reuse camera transfer space for a single scanline.
  for(int y=23;y>=0;y--){
    for(int x=0;x<32;x++){
      float v=(image[y*32+x]-lo)*5.0f/span;
      int k=v>=5?4:(int)v;
      for(int c=0;c<3;c++){
        float a=palette[k][2-c],b=palette[k+1][2-c];
        uint8_t color=(uint8_t)(a+(b-a)*(v-k)+0.5f);
        for(int n=0;n<4;n++)row[(4*x+n)*3+c]=color;
      }
    }
    for(int n=0;n<4;n++)if(!put(file,row,width*3))return false;
  }
  return file.sync();
}
}
const char* sdState() {
  return fault?"error":active?"recording":mounted?"ready":"off";
}
size_t recordingJson(char* out,size_t capacity) {
  int n=snprintf(out,capacity,
    "{\"state\":\"%s\",\"message\":\"%s\",\"file\":\"%s\",\"photo\":\"%s\",\"rows\":%lu,\"skipped\":%lu,\"elapsed\":%lu}",
    sdState(),message,logName,photoName,(unsigned long)rows,(unsigned long)skipped,
    (unsigned long)(active?millis()-started:elapsed));
  return n>0&&(size_t)n<capacity?(size_t)n:0;
}
void checkCard() {
  if(active||fault)return;
  if(mounted){
    if(!sameCard())fail("Card changed or missing. Power off before checking it.");
    else message="Card ready";
    return;
  }
  // This is the ONLY path that initializes SPI. The phone requires explicit
  // hardware selection before it sends POST /sd/check on a fresh boot.
  if(!card.init(SPI_QUARTER_SPEED,CS_PIN)||!card.readCID(&identity)){
    message="Card not detected. Check the card and wiring.";SPI.end();return;
  }
  SdVolume::cacheClear();
  if(!volume.init(&card)||(volume.fatType()!=16&&volume.fatType()!=32)){
    message="Use a FAT16 or FAT32 card.";SPI.end();return;
  }
  if(!root.openRoot(&volume)){fail("Cannot open the card. Power off and check it.");return;}
  mounted=true;message="Card ready";
}
void startRecording(char* scratch,size_t capacity) {
  if(active||fault||!mounted)return;
  Readings r=getReadings();
  if(!hasReadings(r)){message="Waiting for sensor readings. Try again.";return;}
  if(!sameCard()){fail("Card changed or missing. Power off and check it.");return;}
  char name[13];
  if(!newFile(logFile,name,nextLog,false)){fail("Cannot create CSV. Check free space and restart.");return;}
  strcpy(logName,name);rows=skipped=elapsed=0;started=lastSample=r.uptime;
  if(!put(logFile,header,sizeof(header)-1)||!appendRow(r,scratch,capacity)){
    fail("Could not save the first row. Check the card and restart.");return;
  }
  active=true;message="Recording to SD";
}
void serviceRecording(char* scratch,size_t capacity) {
  if(!active||millis()-lastSample<SAMPLE_MS)return;
  Readings r=getReadings();
  lastSample=r.uptime;
  if(!sameCard()){fail("Card removed. Recording interrupted. Restart before reuse.");return;}
  if(!hasReadings(r)){++skipped;message="No readings. Waiting for sensors.";return;}
  if(!appendRow(r,scratch,capacity)){
    fail("CSV write failed. Check free space and restart.");return;
  }
  message="Recording to SD";
}
void stopRecording() {
  if(!active)return;
  if(!sameCard()||!logFile.close()){
    fail("Could not confirm CSV close. Check the card and restart.");return;
  }
  elapsed=millis()-started;active=false;message="CSV saved";
}
void takePhoto(const float* image,bool fresh,char* scratch,size_t capacity) {
  if(fault||!mounted)return;
  if(!fresh){message="No fresh thermal frame. Try again.";return;}
  if(!sameCard()){fail("Card changed or missing. Power off and check it.");return;}
  SdFile photo;
  char name[13];
  if(!newFile(photo,name,nextPhoto,true)||!saveBitmap(photo,image,(uint8_t*)scratch,capacity)||!photo.close()){
    fail("Photo write failed. Check the card and restart.");return;
  }
  strcpy(photoName,name);message="Thermal photo saved";
}
