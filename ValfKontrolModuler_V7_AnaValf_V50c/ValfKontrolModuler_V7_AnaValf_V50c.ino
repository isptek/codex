#include <Keypad.h>
#include "fonksiyonlar.h"
#include "ekran.h"
#include "egim.h"
#include "matrix.h"
#include "GirisOku.h"


//const int ekstraCikisPin = A9;
Ayak seciliAyak = NONE;
unsigned long baslamaZamani = 0;
char aktifTusaBasildi = 0;

int pulsePin = -1;
unsigned long pulseBaslama = 0;



HardwareSerial& nex = Serial1;

void setup() {
  Serial.begin(115200);
  nex.begin(9600);
   egimBaslat();        // ← bu satır eksikse ADS çalışmaz
ekstraCikisHazirla(); 


for (int i = 32; i <= 43; i++) {
    pinMode(i, INPUT);
  }


  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) {
      pinMode(cikisPinleri[i][j], OUTPUT);
      digitalWrite(cikisPinleri[i][j], LOW);
    }

  ekranDurumu("Hazır", "Ayak Seçilmedi");
  
}

void loop() {
  static unsigned long sonDump = 0;
  const unsigned long dumpAralik = 500; // yarım saniyede bir seri debug

  unsigned long simdi = millis();
  GirisDurumlari gelen = okuGirisler();

  // Tuş kontrolü
  matrixKontrol();

  // Eğim okuma (tek fonksiyon seçildi)
  egimParcaliOku();

  // Tuş kontrolü tekrar (daha akıcı tepki)
  matrixKontrol();

  // Ekrana eğim değerlerini yaz
  ekranSensorVerisi(getXAci(), getYAci());

  // Seri monitör debug (eski delay yerine)
  if (simdi - sonDump >= dumpAralik) {
    Serial.println("---- Giriş Durumları ----");
    for (int i = 0; i < 4; i++) {
      Serial.print("A"); Serial.print(12 + i); Serial.print(" = ");
      Serial.println(gelen.analogDurumlar[i] ? "HIGH" : "LOW");
    }
    for (int i = 0; i < 12; i++) {
      Serial.print("D"); Serial.print(32 + i); Serial.print(" = ");
      Serial.println(gelen.dijitalDurumlar[i] ? "HIGH" : "LOW");
    }
    debugEkrani(simdi, gelen);
    sonDump = simdi;
  }

  // Pulse kapanışı (300 ms sonra çıkış LOW)
  if (pulsePin != -1 && simdi - pulseBaslama >= 300) {
    digitalWrite(pulsePin, LOW);
    digitalWrite(ekstraCikisPin, LOW);
    pulsePin = -1;
  }

  // Kilitli çıkışları sürekli güncelle
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++)
      digitalWrite(cikisPinleri[i][j], kilitli[i][j] ? HIGH : LOW);
}

