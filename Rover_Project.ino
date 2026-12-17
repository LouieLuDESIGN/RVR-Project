// Rover Project | UNO R4 WiFi + MLX90640 (32 x 24). Join ThermalCam-R4, then http://192.168.4.1
#include <Wire.h>
#include <WiFiS3.h>
#include <math.h>
#include "MLX90640_API.h"
#include "MLX90640_I2C_Driver.h"
#include "camera_settings.h"
#include "web_page.h"
#include "ExtraSensors.h"
#include "Recorder.h"
uint8_t CAMERA_ADDRESS = 0x33;
void selectCameraBus(uint8_t mode);
int probeSMBusWord(uint8_t command,uint16_t* result);
uint8_t pageMask=0;
constexpr float EMISSIVITY = 0.95f, REFLECTED_OFFSET = 8.0f;
WiFiServer server(80);
paramsMLX90640 calibration;
// A chess subpage has only 384 temperatures. Retain a half-page until
// its complement arrives, then publish the pair in one synchronous step.
// Calibration and capture never overlap. HTTP/CSV formatting happens
// between captures, so the raw sensor transfer buffer is then free.
union CameraMemory {
  uint16_t eeprom[832];
  float pending[384];
} cameraMemory;
union TransferMemory {
  uint16_t words[834];
  char text[1668];
} transferMemory;
uint16_t (&eepromData)[832]=cameraMemory.eeprom;
uint16_t (&rawFrame)[834]=transferMemory.words;
char (&json)[1668]=transferMemory.text;
float publishedPixels[768];
bool cameraReady = false, valid = false, spotMode=false, spotSession=false;
float spotAmbient=0;
unsigned long lastFrame=0, sequence=0, lastAttempt=0, lastPoll=0, lastReport=0;
unsigned long reportSequence=0;
float lowC=0, highC=0, centerC=0;
const char* sensorState = "Starting camera";

void cameraError(const char* message, int code) {
  valid=false; cameraReady=false; sensorState=message; lastAttempt=millis();
  Serial.print(message); Serial.print(" (code "); Serial.print(code); Serial.println(")");
}
bool initCamera() {
  lastAttempt=millis();
  for(uint8_t mode=0;mode<3;mode++){
    selectCameraBus(mode);
    for(uint8_t candidate=0;candidate<2;candidate++){
      CAMERA_ADDRESS=candidate?0x5A:0x33;uint16_t status=0;
      int rc=MLX90640_I2CRead(CAMERA_ADDRESS,0x8000,1,&status);
      Serial.print("Probe bus ");Serial.print(mode);Serial.print(" addr 0x");Serial.print(CAMERA_ADDRESS,HEX);Serial.print(" result ");Serial.println(rc);
      if(rc)continue;
      Serial.print("Status 0x");Serial.println(status,HEX);
      rc=MLX90640_DumpEE(CAMERA_ADDRESS,eepromData);if(rc)continue;
      rc=MLX90640_ExtractParameters(eepromData,&calibration);
      if(rc){Serial.print("Calibration error ");Serial.println(rc);continue;}
      // Hardware I2C: 8 subpages/s targets 4 complete images/s.
      // Keep the software-I2C fallback at its conservative capture rate.
      const uint8_t refreshSetting=mode==0?4:2;
      rc=MLX90640_SetRefreshRate(CAMERA_ADDRESS,refreshSetting);if(rc)continue;
      rc=MLX90640_SetChessMode(CAMERA_ADDRESS);if(rc)continue;
      if(MLX90640_GetRefreshRate(CAMERA_ADDRESS)!=refreshSetting)continue;
      cameraReady=true;spotMode=false;valid=false;pageMask=0;lastFrame=millis();sensorState="Waiting for both camera subpages";
      for(float& pixel:publishedPixels)pixel=NAN;
      Serial.print("MLX90640 ready; target full images/s: ");Serial.println(mode==0?4:1);return true;
    }
  }
  // The connected module may be a single-point MLX90614-compatible sensor.
  // Accept it only after both SMBus words pass their packet error checks.
  for(uint8_t mode=1;mode<=2;mode++){
    selectCameraBus(mode);uint16_t ambient,object;
    if(probeSMBusWord(6,&ambient)==0 && probeSMBusWord(7,&object)==0){
      spotAmbient=ambient*.02f-273.15f;centerC=object*.02f-273.15f;
      if(!spotSession){lowC=highC=centerC;spotSession=true;}
      cameraReady=true;spotMode=true;valid=true;lastFrame=millis();sequence++;
      Serial.print("MLX90614-compatible SINGLE-POINT sensor, PEC valid, bus ");Serial.println(mode);return true;
    }
  }
  selectCameraBus(0); // Keep the shared hardware bus available for the BNO055.
  cameraError("No valid temperature sensor response. Retrying...",-1);return false;
}
void sampleCamera() {
  if(!cameraReady) {if(millis()-lastAttempt>=5000)initCamera();return;}
  if(spotMode){
    if(millis()-lastFrame<1000)return;
    uint16_t ambient,object;int rc=probeSMBusWord(6,&ambient);if(!rc)rc=probeSMBusWord(7,&object);
    if(rc){cameraError("Temperature read failed. Retrying...",rc);return;}
    spotAmbient=ambient*.02f-273.15f;centerC=object*.02f-273.15f;
    lowC=min(lowC,centerC);highC=max(highC,centerC);lastFrame=millis();sequence++;valid=true;
    if(millis()-lastReport>=5000){lastReport=millis();Serial.print("SINGLE POINT | object ");Serial.print(centerC,2);Serial.print(" C | ambient ");Serial.print(spotAmbient,2);Serial.println(" C | CRC verified");}
    return;
  }
  if(millis()-lastPoll<10)return;
  lastPoll=millis(); uint16_t status;
  int rc=MLX90640_I2CRead(CAMERA_ADDRESS,0x8000,1,&status);
  if(rc) {cameraError("Camera connection lost. Retrying...",rc);return;}
  if(!(status&8)) {if(millis()-lastFrame>6000)cameraError("Camera stopped sending frames. Retrying...",-1);return;}
  rc=MLX90640_GetFrameData(CAMERA_ADDRESS,rawFrame);
  if(rc<0) {cameraError("Camera frame read failed. Retrying...",rc);return;}
  float ambient=MLX90640_GetTa(rawFrame,&calibration);
  if(!isfinite(ambient)) {cameraError("Invalid camera ambient reading",-1);return;}
  if(!(rawFrame[832]&MLX90640_CTRL_MEAS_MODE_MASK)) {
    cameraError("Camera left chess mode. Retrying...",-1);return;
  }
  // For chess mode the active pixel in each horizontal pair is selected
  // by (row parity XOR subpage). An incomplete pair never reaches HTTP or SD.
  const uint8_t bit=1u<<rc;
  const bool completes=(pageMask|bit)==3;
  for(int k=0;k<384;k++){
    int active=2*k+(((k/16)&1)^rc);
    if(completes)publishedPixels[active^1]=cameraMemory.pending[k];
    else cameraMemory.pending[k]=publishedPixels[active];
  }
  MLX90640_CalculateTo(rawFrame,&calibration,EMISSIVITY,ambient-REFLECTED_OFFSET,publishedPixels);
  if(!completes){
    for(int k=0;k<384;k++){
      int active=2*k+(((k/16)&1)^rc);
      float fresh=publishedPixels[active];
      publishedPixels[active]=cameraMemory.pending[k];
      cameraMemory.pending[k]=fresh;
    }
    pageMask=bit;return;
  }
  pageMask=0;
  MLX90640_BadPixelsCorrection(calibration.brokenPixels,publishedPixels,1,&calibration);
  MLX90640_BadPixelsCorrection(calibration.outlierPixels,publishedPixels,1,&calibration);
  lowC=highC=publishedPixels[0];
  for(float t:publishedPixels) {
    if(!isfinite(t)){cameraError("Invalid temperature data. Retrying...",-1);return;}
    lowC=min(lowC,t);highC=max(highC,t);
  }
  centerC=(publishedPixels[367]+publishedPixels[368]+publishedPixels[399]+publishedPixels[400])*0.25f;
  lastFrame=millis(); sequence++; valid=true;
  if(millis()-lastReport>=5000) {
    const float fps=(sequence-reportSequence)*1000.0f/(millis()-lastReport);
    reportSequence=sequence;
    lastReport=millis();Serial.print("Frame ");Serial.print(sequence);
    Serial.print(" | FPS ");Serial.print(fps,2);
    Serial.print(" | low ");Serial.print(lowC,1);Serial.print(" C | center ");Serial.print(centerC,1);
    Serial.print(" C | high ");Serial.print(highC,1);Serial.println(" C");
  }
}
Readings getReadings() {
  Readings r={};r.uptime=millis();
  const bool fresh=valid && r.uptime-lastFrame<=6000;
  r.sequence=fresh?sequence:0;
  r.mode=!fresh?"missing":spotMode?"spot":"thermal";
  r.low=fresh&&!spotMode?lowC:NAN;
  r.center=fresh&&!spotMode?centerC:NAN;
  r.high=fresh&&!spotMode?highC:NAN;
  r.object=fresh&&spotMode?centerC:NAN;
  r.ambient=fresh&&spotMode?spotAmbient:NAN;
  fillExtraReadings(r);
  return r;
}
bool hasReadings(const Readings& r) {
  return isfinite(r.center)||isfinite(r.object)||isfinite(r.distance)||isfinite(r.air)||isfinite(r.heading);
}
void reply(WiFiClient& client,const char* status,const char* type,const char* body,size_t length) {
  char header[240];
  int n=snprintf(header,sizeof(header),"HTTP/1.1 %s\r\nContent-Type: %s\r\nContent-Length: %u\r\nCache-Control: no-store\r\nConnection: close\r\nX-Content-Type-Options: nosniff\r\n\r\n",status,type,(unsigned)length);
  client.write((const uint8_t*)header,n);
  for(size_t offset=0;offset<length;) {
    size_t chunk=min((size_t)1024,length-offset);
    size_t sent=client.write((const uint8_t*)body+offset,chunk);
    if(!sent)break;offset+=sent;
  }
  client.stop();
}
void servePage() {
  WiFiClient client=server.available();if(!client)return;
  char request[160]={0};size_t used=0,received=0;
  // Only the local dashboard sends this custom header. Cross-origin forms
  // cannot trigger SPI or start/stop recording. No CORS preflight is granted.
  bool controlHeader=false;
  const char key[]="x-rover-control: 1";
  size_t headerPos=0;
  bool firstLine=true,complete=false;uint32_t tail=0;unsigned long started=millis();
  // Consume the entire request header before replying and closing.
  while(millis()-started<1500 && received<4096) {
    int available=client.available();
    if(!available) {sampleCamera();serviceRecording(json,sizeof(json));delay(1);continue;}
    while(available-->0) {
      int c=client.read();if(c<0)break;
      received++;tail=(tail<<8)|(uint8_t)c;
      if(firstLine) {if(c=='\n')firstLine=false;else if(c!='\r' && used<sizeof(request)-1)request[used++]=(char)c;}
      else if(c=='\n') {
        if(headerPos==sizeof(key)-1)controlHeader=true;
        headerPos=0;
      }else if(c!='\r'){
        if(headerPos<sizeof(key)-1 && tolower(c)==key[headerPos])headerPos++;
        else headerPos=sizeof(key);
      }
      if(tail==0x0d0a0d0a) {complete=true;break;}
    }
    if(complete)break;
  }
  if(!complete) {client.stop();return;}
  if(!strcmp(request,"GET / HTTP/1.1") || !strcmp(request,"GET / HTTP/1.0")) {
    reply(client,"200 OK","text/html; charset=utf-8",PAGE,sizeof(PAGE)-1);
  }else if(!strncmp(request,"POST /sd/",9)) {
    if(!controlHeader){reply(client,"403 Forbidden","text/plain","Forbidden",9);return;}
    if(!strcmp(request,"POST /sd/check HTTP/1.1"))checkCard();
    else if(!strcmp(request,"POST /sd/start HTTP/1.1"))startRecording(json,sizeof(json));
    else if(!strcmp(request,"POST /sd/stop HTTP/1.1"))stopRecording();
    else if(!strcmp(request,"POST /sd/photo HTTP/1.1"))
      takePhoto(publishedPixels,valid&&!spotMode&&millis()-lastFrame<=6000,json,sizeof(json));
    else {reply(client,"404 Not Found","text/plain","Not found",9);return;}
    const size_t n=recordingJson(json,sizeof(json));
    reply(client,"200 OK","application/json",json,n);
  }else if(!strcmp(request,"GET /sensors HTTP/1.1") || !strcmp(request,"GET /sensors HTTP/1.0")) {
    size_t n=extraSensorsJson(json,sizeof(json));
    if(n)reply(client,"200 OK","application/json",json,n);
    else reply(client,"500 Internal Server Error","application/json","{}",2);
  }else if(!strcmp(request,"GET /frame HTTP/1.1") || !strcmp(request,"GET /frame HTTP/1.0")) {
    if(!valid || millis()-lastFrame>6000) {
      int n=snprintf(json,sizeof(json),"{\"error\":\"%s\"}",valid?"Camera frame is stale":sensorState);
      reply(client,"503 Service Unavailable","application/json",json,n);
    }else if(spotMode){
      int n=snprintf(json,sizeof(json),"{\"type\":\"spot\",\"seq\":%lu,\"age\":%lu,\"object\":%.2f,\"ambient\":%.2f,\"low\":%.2f,\"high\":%.2f}",sequence,millis()-lastFrame,(double)centerC,(double)spotAmbient,(double)lowC,(double)highC);
      reply(client,"200 OK","application/json",json,n);
    }else {
      client.print("HTTP/1.1 200 OK\r\nContent-Type: application/octet-stream\r\nContent-Length: 3080\r\nCache-Control: no-store\r\nConnection: close\r\n\r\n");
      uint32_t meta[2]={(uint32_t)sequence,(uint32_t)(millis()-lastFrame)};
      client.write((const uint8_t*)meta,8);
      const uint8_t* bytes=(const uint8_t*)publishedPixels;
      for(size_t offset=0;offset<sizeof(publishedPixels);){size_t n=client.write(bytes+offset,min((size_t)512,sizeof(publishedPixels)-offset));if(!n)break;offset+=n;}
      client.stop();
    }
  }else if(!strncmp(request,"GET /favicon.ico ",17))reply(client,"204 No Content","text/plain","",0);
  else reply(client,"404 Not Found","text/plain","Not found",9);
}
void setup() {
  Serial.begin(115200);delay(1500);
  Serial.println("\nRover Project - MLX90640 32x24");
  initCamera();
  beginExtraSensors();
  if(WiFi.status()==WL_NO_MODULE) {Serial.println("WiFi module unavailable. Reset the board.");while(true)delay(1000);}
  WiFi.config(IPAddress(192,168,4,1));
  while(WiFi.beginAP(AP_NAME,AP_PASSWORD)!=WL_AP_LISTENING) {
    Serial.println("WiFi access point failed. Retrying in 5 seconds...");delay(5000);
  }
  server.begin();Serial.print("WiFi network: ");Serial.println(AP_NAME);
  Serial.print("Open http://");Serial.println(WiFi.localIP());
}
// Serial diagnostics: i = Wi-Fi info; s = scan header I2C bus.
void serialCommands() {
  if(!Serial.available())return;
  char command=Serial.read();
  if(command=='t') {
    selectCameraBus(2);
    for(uint8_t reg=6;reg<=7;reg++){uint16_t raw=0;int rc=probeSMBusWord(reg,&raw);Serial.print("SMBus register ");Serial.print(reg);Serial.print(" result ");Serial.print(rc);if(!rc){Serial.print(" PEC VALID, temperature C ");Serial.print(raw*.02-273.15,2);}Serial.println();}
    cameraReady=false;valid=false;lastAttempt=millis();
  }else if(command=='i') {
    Serial.print("WiFi status: ");Serial.println(WiFi.status());
    Serial.print("Network: ");Serial.println(AP_NAME);
    Serial.print("Address: http://");Serial.println(WiFi.localIP());
  }else if(command=='e') {
    extraSensorsJson(json,sizeof(json));Serial.println(json);
  }else if(command=='s') {
    Serial.println("Scanning header SDA/SCL...");
    uint8_t found=0;
    for(uint8_t a=8;a<120;a++) {
      Wire.beginTransmission(a);
      if(Wire.endTransmission()==0) {Serial.print("Found 0x");Serial.println(a,HEX);found++;}
    }
    Serial.print("Devices found: ");Serial.println(found);
  }
}
void loop() {
  sampleCamera();sampleExtraSensors();serviceRecording(json,sizeof(json));servePage();serialCommands();
  static uint32_t lastSensorReport=0;
  if(millis()-lastSensorReport>=5000){lastSensorReport=millis();extraSensorsJson(json,sizeof(json));Serial.print("SENSORS ");Serial.println(json);}
  delay(1);
}

