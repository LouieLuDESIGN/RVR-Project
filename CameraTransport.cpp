#include <Arduino.h>
#include <Wire.h>
#include "MLX90640_I2C_Driver.h"
static uint8_t busMode=0;
uint8_t cameraBusMode(){return busMode;}
static int dataPin=A4,clockPin=A5;
static void releaseLine(int p){pinMode(p,INPUT_PULLUP);}
static void lowLine(int p){digitalWrite(p,LOW);pinMode(p,OUTPUT);}
static void tick(){delayMicroseconds(4);}
static bool highClock(){releaseLine(clockPin);unsigned long start=micros();while(!digitalRead(clockPin)){if(micros()-start>2000)return false;}tick();return true;}
static bool startBus(){releaseLine(dataPin);tick();if(!highClock()||!digitalRead(dataPin))return false;lowLine(dataPin);tick();lowLine(clockPin);tick();return true;}
static void stopBus(){lowLine(dataPin);tick();highClock();releaseLine(dataPin);tick();}
static bool writeByte(uint8_t v){for(int b=7;b>=0;b--){if(v&(1<<b))releaseLine(dataPin);else lowLine(dataPin);tick();if(!highClock())return false;lowLine(clockPin);tick();}releaseLine(dataPin);tick();if(!highClock())return false;bool ack=!digitalRead(dataPin);lowLine(clockPin);tick();return ack;}
static bool readByte(uint8_t& value,bool ack){value=0;releaseLine(dataPin);for(int b=0;b<8;b++){tick();if(!highClock())return false;value=(value<<1)|digitalRead(dataPin);lowLine(clockPin);tick();}if(ack)lowLine(dataPin);else releaseLine(dataPin);tick();if(!highClock())return false;lowLine(clockPin);tick();releaseLine(dataPin);return true;}
void selectCameraBus(uint8_t mode){
 Wire.end();busMode=mode;dataPin=mode==2?A5:A4;clockPin=mode==2?A4:A5;
 releaseLine(dataPin);releaseLine(clockPin);tick();
 if(!digitalRead(dataPin)){for(int i=0;i<9;i++){lowLine(clockPin);tick();highClock();}stopBus();}
 if(mode==0){Wire.begin();Wire.setClock(400000);Wire.setWireTimeout(20000);}
}
void MLX90640_I2CInit(){selectCameraBus(0);}
void MLX90640_I2CFreqSet(int freq){if(!busMode)Wire.setClock(freq*1000L);}
int MLX90640_I2CGeneralReset(){return -1;} // Not used by the viewer.
int MLX90640_I2CRead(uint8_t address,uint16_t reg,uint16_t count,uint16_t* data){
 while(count){uint16_t n=min(count,(uint16_t)16);
  if(!busMode){Wire.beginTransmission(address);Wire.write(reg>>8);Wire.write(reg&255);if(Wire.endTransmission(false))return -1;
   if(Wire.requestFrom(address,(uint8_t)(n*2))!=n*2)return -2;
   for(uint16_t i=0;i<n;i++){uint16_t hi=Wire.read();*data++=(hi<<8)|Wire.read();}
  }else{
   int rc=0;
   if(!startBus())rc=-10;
   else if(!writeByte(address<<1))rc=-11;
   else if(!writeByte(reg>>8))rc=-12;
   else if(!writeByte(reg&255))rc=-13;
   else if(!startBus())rc=-14;
   else if(!writeByte((address<<1)|1))rc=-15;
   if(rc){stopBus();return rc;}
   for(uint16_t i=0;i<n;i++){uint8_t hi,lo;if(!readByte(hi,true)||!readByte(lo,i+1<n)){stopBus();return -16;}*data++=((uint16_t)hi<<8)|lo;}
   stopBus();
  }reg+=n;count-=n;
 }return 0;
}
int MLX90640_I2CWrite(uint8_t address,uint16_t reg,uint16_t value){
 if(!busMode){Wire.beginTransmission(address);Wire.write(reg>>8);Wire.write(reg&255);Wire.write(value>>8);Wire.write(value&255);return Wire.endTransmission()==0?0:-1;}
 bool ok=startBus()&&writeByte(address<<1)&&writeByte(reg>>8)&&writeByte(reg&255)&&writeByte(value>>8)&&writeByte(value&255);stopBus();return ok?0:-1;
}
// Read-only identification test for a device acknowledging the MLX90614 address.
int probeSMBusWord(uint8_t command,uint16_t* result){
 bool ok=startBus()&&writeByte(0xB4)&&writeByte(command)&&startBus()&&writeByte(0xB5);
 if(!ok){stopBus();return -1;}uint8_t lo,hi,pec;
 ok=readByte(lo,true)&&readByte(hi,true)&&readByte(pec,false);stopBus();if(!ok)return -2;
 uint8_t bytes[]={0xB4,command,0xB5,lo,hi},crc=0;
 for(uint8_t b:bytes){crc^=b;for(int i=0;i<8;i++)crc=crc&0x80?(crc<<1)^7:crc<<1;}
 if(crc!=pec)return -3;if(hi&0x80)return -4;*result=((uint16_t)hi<<8)|lo;return 0;
}
