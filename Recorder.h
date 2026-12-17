#pragma once
#include <Arduino.h>

// The status endpoint and CSV writer take one snapshot of the same fresh readings.
struct Readings {
  uint32_t uptime;
  unsigned long sequence;
  const char* mode;
  float low, center, high, object, ambient;
  float distance, air, humidity, heading, roll, pitch, mx, my, mz;
  uint8_t cal;
};
Readings getReadings();
void fillExtraReadings(Readings& r);
bool hasReadings(const Readings& r);
const char* sdState();
size_t recordingJson(char* out, size_t capacity);
void checkCard();
void startRecording(char* scratch, size_t capacity);
void stopRecording();
void serviceRecording(char* scratch, size_t capacity);
void takePhoto(const float* image, bool fresh, char* scratch, size_t capacity);
