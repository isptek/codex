#include "egim.h"
#include <Wire.h>
#include <Adafruit_ADS1X15.h>

Adafruit_ADS1115 ads;

const int N = 10; // örnek sayısı azaltıldı → hızlı tepki
const float RESISTOR_OHM = 220.0;
const unsigned long okumaAraligi = 5;
unsigned long sonOkumaZamani = 0;

float xAngle = 0.0, yAngle = 0.0;

float mapFloat(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void egimBaslat() {
  Wire.begin(); // Mega: SDA=D20, SCL=D21
  if (!ads.begin()) {
    Serial.println("ADS1115 bağlantı hatası!");
    while (1); // durdur
  }
  ads.setGain(GAIN_TWOTHIRDS);
}

void egimKontrolluOku() {
  unsigned long simdi = millis();
  if (simdi - sonOkumaZamani < okumaAraligi) return;
  sonOkumaZamani = simdi;

  float toplamX = 0.0, toplamY = 0.0;
  for (int i = 0; i < N; i++) {
    toplamX += ads.computeVolts(ads.readADC_SingleEnded(0));
    toplamY += ads.computeVolts(ads.readADC_SingleEnded(1));
  }

  float xVolt = toplamX / N;
  float yVolt = toplamY / N;

  float xCurrent = (xVolt / RESISTOR_OHM) * 1000.0;
  float yCurrent = (yVolt / RESISTOR_OHM) * 1000.0;

  xAngle = mapFloat(xCurrent, 4.0, 20.0, -45.0, 45.0);
  yAngle = mapFloat(yCurrent, 4.0, 20.0, -45.0, 45.0);
 
}
 float getXAci() { return xAngle; }
float getYAci() { return yAngle; }

void egimParcaliOku() {
  static int ornekSayisi = 0;
  static float toplamX = 0.0, toplamY = 0.0;
  static unsigned long sonOrnekZamani = 0;
  static unsigned long dinamikAralik = 5; // Başlangıçta 5 ms
  static float oncekiXAci = 0.0, oncekiYAci = 0.0;

  unsigned long simdi = millis();

  // 🧠 Eğim değişimi büyükse örnekleme hızlansın
  float deltaX = abs(xAngle - oncekiXAci);
  float deltaY = abs(yAngle - oncekiYAci);
  if (deltaX > 2.0 || deltaY > 2.0) dinamikAralik = 2;     // hassas takip
  else if (deltaX > 0.5 || deltaY > 0.5) dinamikAralik = 5; // orta hız
  else dinamikAralik = 20;                                 // durağanken az sıklık

  if (simdi - sonOrnekZamani >= dinamikAralik && ornekSayisi < 10) {
    toplamX += ads.computeVolts(ads.readADC_SingleEnded(0));
    toplamY += ads.computeVolts(ads.readADC_SingleEnded(1));
    ornekSayisi++;
    sonOrnekZamani = simdi;
  }

  if (ornekSayisi >= 10) {
    float xVolt = toplamX / ornekSayisi;
    float yVolt = toplamY / ornekSayisi;

    float xCurrent = (xVolt / RESISTOR_OHM) * 1000.0;
    float yCurrent = (yVolt / RESISTOR_OHM) * 1000.0;

    xAngle = mapFloat(xCurrent, 4.0, 20.0, -45.0, 45.0);
    yAngle = mapFloat(yCurrent, 4.0, 20.0, -45.0, 45.0);

    toplamX = toplamY = 0.0;
    ornekSayisi = 0;

    oncekiXAci = xAngle;
    oncekiYAci = yAngle;
  }
}
