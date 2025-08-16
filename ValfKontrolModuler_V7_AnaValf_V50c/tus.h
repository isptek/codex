#ifndef TUS_H
#define TUS_H

#include <Arduino.h>
#include <Keypad.h>
#include "fonksiyonlar.h"

void tusTakimiKontrol();

extern Ayak seciliAyak;
extern unsigned long baslamaZamani;
extern char aktifTusaBasildi;
extern Keypad keypad;
extern int pulsePin;
extern unsigned long pulseBaslama;

#endif
