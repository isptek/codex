#include <Arduino.h>
#include "GirisOku.h"

bool okuAnalogGiris(int pin) {
  int deger = analogRead(pin);
  return deger > 500; // Eşik değer (istersen ayarlanabilir)
}

GirisDurumlari okuGirisler() {
  GirisDurumlari durum;

  for (int i = 0; i < 4; i++) {
    durum.analogDurumlar[i] = okuAnalogGiris(A12 + i);
  }

  for (int i = 0; i < 12; i++) {
    durum.dijitalDurumlar[i] = digitalRead(32 + i);
  }

  return durum;
}
