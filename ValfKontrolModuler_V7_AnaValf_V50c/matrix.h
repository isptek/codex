#ifndef MATRIX_H
#define MATRIX_H

#include <Keypad.h>
#include "fonksiyonlar.h"

void matrixKontrol();

extern Ayak seciliAyak;
extern unsigned long baslamaZamani;
extern char aktifTusaBasildi;

extern int pulsePin;
extern unsigned long pulseBaslama;

#endif
