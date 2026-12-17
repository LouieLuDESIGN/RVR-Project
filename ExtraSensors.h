#pragma once
#include <Arduino.h>

void beginExtraSensors();
void sampleExtraSensors();
size_t extraSensorsJson(char* output, size_t capacity);
