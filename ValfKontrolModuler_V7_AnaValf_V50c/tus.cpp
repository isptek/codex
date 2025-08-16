#line 1 "tus.cpp"
#include "tus.h"
#include "ekran.h"

void tusTakimiKontrol() {
  char key = keypad.getKey();
  unsigned long simdi = millis();
  for (int i = 0; i < 4; i++)
  for (int j = 0; j < 4; j++) {
    kilitli[i][j] = false;
    digitalWrite(cikisPinleri[i][j], LOW);
  }
//digitalWrite(ekstraCikisPin, LOW); // Bonus: ekstra çıkışı da sıfırla

  if (key) {
    switch (key) {
      case '7': seciliAyak = ON_SAG;     ekranDurumu("Secim", "On Sag"); return;
      case '1': seciliAyak = ARKA_SAG;   ekranDurumu("Secim", "Arka Sag"); return;
      case '8': seciliAyak = ON_SOL;     ekranDurumu("Secim", "On Sol"); return;
      case '2': seciliAyak = ARKA_SOL;   ekranDurumu("Secim", "Arka Sol"); return;
      case '6': ekranDurumu("Mod", "Otomatik (Pasif)"); return;
    }

    if (seciliAyak != NONE && (key == '3' || key == '4' || key == '5' || key == '9')) {
      aktifTusaBasildi = key;
      baslamaZamani = simdi;
    }
  }

  if (aktifTusaBasildi) {
    int islem = tusToIslem(aktifTusaBasildi);
    bool uzunBasma = keypad.getState() == HOLD && (simdi - baslamaZamani > 1000);
    bool tamamlandi = keypad.getState() == RELEASED || uzunBasma;

    if (tamamlandi) {
      islemYurut(seciliAyak, islem, uzunBasma, simdi, pulsePin, pulseBaslama);
      aktifTusaBasildi = 0;
    }
  }
}
