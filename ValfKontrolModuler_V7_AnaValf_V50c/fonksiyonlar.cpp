#include "fonksiyonlar.h"
 const int ekstraCikisPin = 17; // Analog 9, dijital çıkış olarak tanımlandı




const int cikisPinleri[4][4] = {
  
  {2, 3, 4, 5}, {6, 7, 8, 9}, {10, 11, 12, 13}, {22, 23, 24, 25}
};

bool kilitli[4][4] = { false };

int tusToIslem(char tus) {
  switch (tus) {
    case '4': return 0;
    case '5': return 1;
    case '3': return 2;
    case '9': return 3;
    default: return 0;
  }
}

int karsitIslem(int islem) {
  if (islem == 0) return 1;
  if (islem == 1) return 0;
  if (islem == 2) return 3;
  if (islem == 3) return 2;
  return -1;
}

const char* fonksiyonAd(int islem) {
  switch (islem) {
    case 0: return "Yatay Ac";
    case 1: return "Yatay Kapa";
    case 2: return "Dikey Ac";
    case 3: return "Dikey Kapa";
    default: return "Bilinmeyen";
  }
}
void ekstraCikisHazirla() {
  pinMode(ekstraCikisPin, OUTPUT);
  digitalWrite(ekstraCikisPin, LOW);
}

void tumCikislariSifirla() {
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      kilitli[i][j] = false;
      digitalWrite(cikisPinleri[i][j], LOW);
    }
  }
  digitalWrite(ekstraCikisPin, LOW);
}

void setEkstraCikisByAnyLock() {
  bool herhangiAktifCikis = false;
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++)
      if (kilitli[i][j]) { herhangiAktifCikis = true; break; }
  digitalWrite(ekstraCikisPin, herhangiAktifCikis ? HIGH : LOW);
}
void islemYurut(Ayak ayak, int islem, bool uzunBasma, unsigned long simdi, int &pulsePin, unsigned long &pulseBaslama) {
  int pin       = cikisPinleri[ayak][islem];
  int karsit    = karsitIslem(islem);
  int karsitPin = cikisPinleri[ayak][karsit];

  // 1) Karşıt çıkışı kapat
  kilitli[ayak][karsit] = false;
  digitalWrite(karsitPin, LOW);

  // 2) Dikey işlem ise yatay kilitleri de iptal et (0:Yatay Aç, 1:Yatay Kapa)
  if (islem >= 2) {
    kilitli[ayak][0] = false;
    kilitli[ayak][1] = false;
    digitalWrite(cikisPinleri[ayak][0], LOW);
    digitalWrite(cikisPinleri[ayak][1], LOW);
  }

  // 3) Uzun basış = toggle kilit
  if (uzunBasma) {
    kilitli[ayak][islem] = !kilitli[ayak][islem];
    digitalWrite(pin, kilitli[ayak][islem] ? HIGH : LOW);
    ekranDurumu(kilitli[ayak][islem] ? "Kilit Acildi" : "Kilit Kapandi", fonksiyonAd(islem));
  } else {
    // Kısa basış: kilitliyse kilidi kapat; kilitli değilse 300 ms tetik
    if (kilitli[ayak][islem]) {
      kilitli[ayak][islem] = false;
      digitalWrite(pin, LOW);
      ekranDurumu("Kilit Kapandi", fonksiyonAd(islem));
    } else {
      digitalWrite(pin, HIGH);       // anlık tetik
      pulsePin = pin;
      pulseBaslama = simdi;          // loop() pulse süresi 300 ms
      ekranDurumu("Tetikleme", fonksiyonAd(islem));
    }
  }

  // 4) Ekstra çıkışı global kilit durumuna göre yönet
  setEkstraCikisByAnyLock();
}
