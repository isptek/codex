// matrix.cpp
#include <Arduino.h>
#include <Keypad.h>
#include "matrix.h"
#include "fonksiyonlar.h"
#include "ekran.h"

// (Aynen sende olduğu gibi – bu dosyada TANIM olmalı)
const byte ROWS = 3, COLS = 3;
char keys[ROWS][COLS] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'}
};

byte rowPins[ROWS] = {A5, A4, A3};
byte colPins[COLS] = {A0, A2, A1};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);



void matrixKontrol() {
  char key = keypad.getKey();
  unsigned long simdi = millis();

  if (key) {
    switch (key) {
      case '7':
        tumCikislariSifirla();
        seciliAyak = ON_SAG;
        ekranDurumu("Secim", "On Sag");
        break;

      case '1':
        tumCikislariSifirla();
        seciliAyak = ARKA_SAG;
        ekranDurumu("Secim", "Arka Sag");
        break;

      case '8':
        tumCikislariSifirla();
        seciliAyak = ON_SOL;
        ekranDurumu("Secim", "On Sol");
        break;

      case '2':
        tumCikislariSifirla();
        seciliAyak = ARKA_SOL;
        ekranDurumu("Secim", "Arka Sol");
        break;

      case '6':
        // otomatik mod yeri (şimdilik pasif)
        tumCikislariSifirla();
        ekranDurumu("Mod", "Otomatik (Pasif)");
        break;

      default:
        if (seciliAyak != NONE && (key == '3' || key == '4' || key == '5' || key == '9')) {
          aktifTusaBasildi = key;
          baslamaZamani = simdi;
        }
        break;
    }
    setEkstraCikisByAnyLock();
  }

  if (aktifTusaBasildi) {
    int islem = tusToIslem(aktifTusaBasildi);
    bool uzunBasma  = keypad.getState() == HOLD     && (simdi - baslamaZamani > 1000);
    bool tamamlandi = keypad.getState() == RELEASED ||  uzunBasma;

    if (tamamlandi) {
      islemYurut(seciliAyak, islem, uzunBasma, simdi, pulsePin, pulseBaslama);
      aktifTusaBasildi = 0;
    }
  }
}
