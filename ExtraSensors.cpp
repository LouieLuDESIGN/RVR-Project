#include "ExtraSensors.h"
#include "Recorder.h"
#include <Wire.h>
#include <DHT.h>
#include <math.h>

uint8_t cameraBusMode();
namespace {
constexpr uint8_t DHT_PIN=2, TRIGGER_PIN=4, ECHO_PIN=5;
DHT dht(DHT_PIN,DHT11);
float distanceCm=NAN, airC=NAN, humidity=NAN;
float heading=NAN, roll=NAN, pitch=NAN, magX=NAN, magY=NAN, magZ=NAN;
uint8_t bnoAddress=0x28, calibration=0, systemStatus=0;
bool bnoReady=false;
uint32_t lastBnoAttempt=0, lastBnoPoll=0, lastRangePoll=0, lastDhtPoll=0;
uint32_t lastBnoGood=0, lastRangeGood=0, lastDhtGood=0;

// Checked, bounded Wire transfers: a missing device must never look like 0 degrees.
// BNO055 page-0 register addresses/scales follow Bosch and Adafruit's driver.
bool bnoRead(uint8_t reg,uint8_t* bytes,uint8_t count) {
  Wire.beginTransmission(bnoAddress); Wire.write(reg);
  if(Wire.endTransmission(false)!=0)return false;
  if(Wire.requestFrom(bnoAddress,count)!=count)return false;
  for(uint8_t i=0;i<count;i++)bytes[i]=(uint8_t)Wire.read();
  return true;
}
bool bnoWrite(uint8_t reg,uint8_t value) {
  Wire.beginTransmission(bnoAddress); Wire.write(reg); Wire.write(value);
  return Wire.endTransmission()==0;
}
void clearOrientation() {heading=roll=pitch=magX=magY=magZ=NAN;}
bool initBno() {
  lastBnoAttempt=millis(); clearOrientation(); bnoReady=false;
  if(cameraBusMode()!=0)return false;
  uint8_t id=0;
  for(uint8_t addr=0x28;addr<=0x29;addr++) {
    bnoAddress=addr;
    if(!bnoRead(0x00,&id,1)||id!=0xA0)continue;
    if(!bnoWrite(0x3D,0x00))continue; // CONFIG mode
    delay(30);
    if(!bnoWrite(0x07,0x00)||!bnoWrite(0x3E,0x00))continue; // Page 0, normal power
    delay(10);
    // Degrees, Celsius, m/s^2; default axes; internal clock; NDOF fusion.
    if(!bnoWrite(0x3B,0x00)||!bnoWrite(0x41,0x24)||!bnoWrite(0x42,0x00)||
       !bnoWrite(0x3F,0x00)||!bnoWrite(0x3D,0x0C))continue;
    delay(30);
    uint8_t mode=0;
    if(!bnoRead(0x3D,&mode,1)||(mode&0x0F)!=0x0C)continue;
    bnoReady=true;
    Serial.print("BNO055 detected at 0x"); Serial.println(addr,HEX);
    return true;
  }
  Serial.println("BNO055 unavailable; retrying in 5 seconds");
  return false;
}
float signedWord(const uint8_t* p) {
  return (int16_t)((uint16_t)p[0]|((uint16_t)p[1]<<8))/16.0f;
}
void sampleBno() {
  if(cameraBusMode()!=0){clearOrientation();bnoReady=false;return;}
  if(!bnoReady){if(millis()-lastBnoAttempt>=5000)initBno();return;}
  if(millis()-lastBnoPoll<100)return;
  lastBnoPoll=millis();
  uint8_t data[18],status[6],mode=0;
  if(!bnoRead(0x0E,data,sizeof(data))||!bnoRead(0x35,status,sizeof(status))||
     !bnoRead(0x3D,&mode,1)||(mode&0x0F)!=0x0C) {
    clearOrientation();bnoReady=false;lastBnoAttempt=millis();return;
  }
  calibration=status[0]; systemStatus=status[4];
  if(systemStatus!=5||status[5]!=0) {
    clearOrientation();
    if(systemStatus==1||status[5]!=0){bnoReady=false;lastBnoAttempt=millis();}
    return;
  }
  magX=signedWord(data);magY=signedWord(data+2);magZ=signedWord(data+4);
  heading=signedWord(data+12);roll=signedWord(data+14);pitch=signedWord(data+16);
  lastBnoGood=millis();
}
// A null JSON value explicitly means missing, failed or stale, never zero.
bool appendNumber(char*& cursor,size_t& remaining,const char* name,float value) {
  int n=isfinite(value)?snprintf(cursor,remaining,"\"%s\":%.2f,",name,(double)value):
                         snprintf(cursor,remaining,"\"%s\":null,",name);
  if(n<0||(size_t)n>=remaining)return false;
  cursor+=n;remaining-=n;return true;
}
}

void beginExtraSensors() {
  // No SPI activity until the operator explicitly checks a level-shifted card.
  for(uint8_t pin=10;pin<=13;pin++){digitalWrite(pin,LOW);pinMode(pin,INPUT);}
  pinMode(TRIGGER_PIN,OUTPUT);digitalWrite(TRIGGER_PIN,LOW);pinMode(ECHO_PIN,INPUT);
  dht.begin();lastDhtPoll=millis();
  initBno();
  Serial.println("Sensors: DHT11 D2; HC-SR04 TRIG D4/ECHO D5; BNO055 A4/A5; SD idle");
}
void sampleExtraSensors() {
  sampleBno();
  if(millis()-lastRangePoll>=250) {
    lastRangePoll=millis();
    digitalWrite(TRIGGER_PIN,LOW);delayMicroseconds(2);
    digitalWrite(TRIGGER_PIN,HIGH);delayMicroseconds(10);digitalWrite(TRIGGER_PIN,LOW);
    unsigned long duration=pulseIn(ECHO_PIN,HIGH,25000UL);
    float cm=duration/58.0f;
    distanceCm=duration&&cm>=2.0f&&cm<=400.0f?cm:NAN;
    if(isfinite(distanceCm))lastRangeGood=millis();
  }
  if(millis()-lastDhtPoll>=2200) {
    lastDhtPoll=millis();
    float h=dht.readHumidity(),t=dht.readTemperature();
    if(isfinite(h)&&isfinite(t)&&h>=0&&h<=100) {
      airC=t;humidity=h;lastDhtGood=millis();
    }else {airC=humidity=NAN;}
  }
}
void fillExtraReadings(Readings& r) {
  const bool b=bnoReady&&isfinite(heading)&&r.uptime-lastBnoGood<=1500;
  const bool d=isfinite(airC)&&r.uptime-lastDhtGood<=5000;
  r.distance=r.uptime-lastRangeGood<=1500?distanceCm:NAN;
  r.air=d?airC:NAN;r.humidity=d?humidity:NAN;
  r.heading=b?heading:NAN;r.roll=b?roll:NAN;r.pitch=b?pitch:NAN;
  r.mx=b?magX:NAN;r.my=b?magY:NAN;r.mz=b?magZ:NAN;r.cal=b?calibration:0;
}
size_t extraSensorsJson(char* output,size_t capacity) {
  if(capacity<4)return 0;
  const Readings r=getReadings();
  char* cursor=output;size_t remaining=capacity;
  *cursor++='{';remaining--;
  const float values[]={r.distance,r.air,r.humidity,r.heading,r.roll,r.pitch,r.mx,r.my,r.mz,
                        r.low,r.center,r.high,r.object,r.ambient};
  static const char* const names[]={"distance","air","humidity","heading","roll","pitch","mx","my","mz",
                                    "low","center","high","object","ambient"};
  for(size_t i=0;i<sizeof(values)/sizeof(values[0]);i++)
    if(!appendNumber(cursor,remaining,names[i],values[i]))return 0;
  int n=snprintf(cursor,remaining,"\"cal\":[%u,%u,%u,%u],\"bno\":%s,\"dht\":%s,\"range\":%s,\"uptime\":%lu,\"seq\":%lu,\"mode\":\"%s\",\"sd\":",
    (r.cal>>6)&3,(r.cal>>4)&3,(r.cal>>2)&3,r.cal&3,
    isfinite(r.heading)?"true":"false",isfinite(r.air)?"true":"false",isfinite(r.distance)?"true":"false",
    (unsigned long)r.uptime,r.sequence,r.mode);
  if(n<0||(size_t)n>=remaining)return 0;
  cursor+=n;remaining-=n;
  size_t used=recordingJson(cursor,remaining);
  if(!used||used+2>remaining)return 0;
  cursor[used]='}';cursor[used+1]=0;
  return (cursor-output)+used+1;
}
