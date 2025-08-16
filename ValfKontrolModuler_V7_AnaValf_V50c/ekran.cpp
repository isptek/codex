#include "ekran.h"

void ekranDurumu(const char* satir1, const char* satir2) {
  nex.print("t0.txt=\""); nex.print(satir1); nex.print("\"\xFF\xFF\xFF");
  nex.print("t1.txt=\""); nex.print(satir2); nex.print("\"\xFF\xFF\xFF");

  Serial.print("[Ekran] "); Serial.print(satir1); Serial.print(" - "); Serial.println(satir2);
}

void ekranSensorVerisi(float xAci, float yAci) {
  int sliderX = (int)(xAci + 45); // -45 → 0, +45 → 90
  int sliderY = (int)(yAci + 45);

  // Slider değerlerini gönder
  nex.print("h0.val="); nex.print(sliderX); nex.print("\xFF\xFF\xFF"); // X slider
  nex.print("h1.val="); nex.print(sliderY); nex.print("\xFF\xFF\xFF"); // Y slider

  // İsteğe bağlı olarak metinle de gösterim eklenebilir
  nex.print("t2.txt=\"X: "); nex.print(xAci, 1); nex.print("°\"\xFF\xFF\xFF");
  nex.print("t3.txt=\"Y: "); nex.print(yAci, 1); nex.print("°\"\xFF\xFF\xFF");
}

void ekranAlarm(const char* mesaj) {
  nex.print("tAlarm.txt=\""); nex.print(mesaj); nex.print("\"\xFF\xFF\xFF");
}
