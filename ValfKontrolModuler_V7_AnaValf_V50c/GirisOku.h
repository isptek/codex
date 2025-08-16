#ifndef GIRIS_OKU_H
#define GIRIS_OKU_H

struct GirisDurumlari {
  bool analogDurumlar[4];   // A12–A15
  bool dijitalDurumlar[12]; // D32–D43
};

bool okuAnalogGiris(int pin);
GirisDurumlari okuGirisler();

#endif
