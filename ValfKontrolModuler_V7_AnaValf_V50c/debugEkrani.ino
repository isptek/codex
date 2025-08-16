void debugEkrani(unsigned long simdi, const GirisDurumlari& giris) {
  String durum = "Bekliyor";
  if (aktifTusaBasildi) {
    if ((simdi - baslamaZamani > 150)) durum = "İşlem Aktif";
  }

  String ayakStr = "";
  switch (seciliAyak) {
    case ON_SAG:   ayakStr = "Ön Sağ"; break;
    case ON_SOL:   ayakStr = "Ön Sol"; break;
    case ARKA_SAG: ayakStr = "Arka Sağ"; break;
    case ARKA_SOL: ayakStr = "Arka Sol"; break;
    default:       ayakStr = "Yok";
  }

  Serial.println("========== DEBUG ==========");
  Serial.print("Ayak     : "); Serial.println(ayakStr);
  Serial.print("Tuş      : "); Serial.println(aktifTusaBasildi);
  Serial.print("Süre     : "); Serial.print(simdi - baslamaZamani); Serial.println(" ms");
  Serial.print("Durum    : "); Serial.println(durum);
  Serial.print("Eğim     : X = "); Serial.print(getXAci(), 1); Serial.print("° | Y = ");
  Serial.print(getYAci(), 1); Serial.println("°");
// Girişleri yazdır
  Serial.println("--- Girişler ---");
  for (int i = 0; i < 4; i++) {
    Serial.print("A"); Serial.print(12 + i); Serial.print(" = ");
    Serial.println(giris.analogDurumlar[i] ? "HIGH" : "LOW");
  }

  for (int i = 0; i < 12; i++) {
    Serial.print("D"); Serial.print(32 + i); Serial.print(" = ");
    Serial.println(giris.dijitalDurumlar[i] ? "HIGH" : "LOW");
  }


  Serial.println("===========================");
}
