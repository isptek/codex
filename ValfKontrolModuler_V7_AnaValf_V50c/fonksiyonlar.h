#ifndef FONKSIYONLAR_H
#define FONKSIYONLAR_H
void ekstraCikisHazirla();
void tumCikislariSifirla();
void setEkstraCikisByAnyLock();
#include <Arduino.h>

enum Ayak { ON_SAG = 0, ARKA_SAG = 1, ON_SOL = 2, ARKA_SOL = 3, NONE = 255 };
extern const int ekstraCikisPin;

extern const int cikisPinleri[4][4];
extern bool kilitli[4][4];

int tusToIslem(char tus);
int karsitIslem(int islem);
const char* fonksiyonAd(int islem);
void ekranDurumu(const char* satir1, const char* satir2);
void islemYurut(Ayak ayak, int islem, bool uzunBasma, unsigned long simdi, int &pulsePin, unsigned long &pulseBaslama);

#endif
