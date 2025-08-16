#ifndef EKRAN_H
#define EKRAN_H

#include <Arduino.h>

extern HardwareSerial& nex;

void ekranDurumu(const char* satir1, const char* satir2);
void ekranSensorVerisi(float xAci, float yAci);
void ekranAlarm(const char* mesaj);

#endif
