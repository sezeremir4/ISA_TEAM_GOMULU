// serial header ve serial cpp düzenlendi. serial monitördeki süreyi uzatıcaz (50). serial monütörü aç kapa yaptığımızda sorun giderilecek.
//pytondan veri gelirken  port ardunio port haberleşme ekrana yazdırma (acm0 acm1)serial1.begin (seriali tekrar düzenleyeceğiz )




#include "aci_sensoru.h"  // Direksiyonun kaç derece döndüğünü anlayan sensör kütüphanesi
#include "kumanda.h"     // Uzaktan kumanda ile haberleşmeyi sağlayan kütüphane
#include "otonom.h"      // Bilgisayardan gelen komutla kendi kendine gitme kütüphanesi
#include "serial_modul.h" // Bilgisayarla (PC) kablolu/kablosuz veri alışverişi kütüphanesi
#include "imu.h"          // Aracın dengesini ve yönünü (pusula gibi) ölçen sensör
#include "fren.h"         // Fren mekanizmasını kontrol eden kütüphane

// Cihazları (Modülleri) tanımlıyoruz. Hangi parça hangi pine bağlı burada belirleniyor.
KumandaModul rc(2, 3, 25, 2, 12, 9, 24, 4, 10, 11, 21); // Kumandanın tüm kablo bağlantıları
OtonomModul otoModul(9, 10, 11, 24, 4);                // Otonom sürüş için gerekli çıkış pinleri
FrenSistemi fren(39, 40, 28, 29);                      // Fren motoru veya pistonu pinleri

// Değişkenler: Kumandadan gelen verileri ve aracın durumunu burada tutuyoruz
int ch1Value, ch3Value, ileri = 1; // ch1: Direksiyon, ch3: Gaz, ileri: Vites durumu
bool ch7Value, ch10Value;          // ch7 ve ch10 kumandadaki aç-kapa anahtarları (mod seçimi için)

void setup() {
  serialModul.begin(115200);
  rc.begin();
  sensorModul.begin();     // Açı sensörünü çalıştır
  imuModul.begin();        // Denge sensörünü (IMU) çalıştır
}

void loop() {
  sensorModul.aci_alma2();
  imuModul.imuOku();
  serialModul.dataAl();
  ch1Value = serialModul.rc_ch1;
  ch3Value = serialModul.rc_ch3;
  ch7Value = serialModul.rc_ch7;
  ch10Value = serialModul.rc_ch10;

  if (ch10Value == 0) {
    // ── MANUEL MOD ──
    static unsigned long sonYazdir = 0;
    if (millis() - sonYazdir >= 100) {
      sonYazdir = millis();
      rc.yazdir(ileri, ch3Value, ch7Value, ch10Value, ch1Value,
                sensorModul.derece, serialModul.pc_aci, imuModul.imuaci);
    }
    rc.tahrik(ch7Value, ch10Value, ch3Value, ileri);
    rc.Dumenleme(ch1Value, sensorModul.derece);
  } else {
    // ── OTONOM MOD ──
    // FIX: ebrake (pin 21) HIGH yapılmadan motor ESC frene karşı çalışıp tekliyor.
    // Manuel modda rc.tahrik() ch3>200 iken ebrake=HIGH yapıyor; otonom modda da gerekli.
    digitalWrite(21, HIGH);  // ebrake: elektronik freni çöz, motor çalışsın

    int tempAci = serialModul.pc_aci;
    if (tempAci > 32 && tempAci < 99)   tempAci = 32;
    else if (tempAci < -32 && tempAci > -99) tempAci = -32;

    if (tempAci == 100) {
      fren.frenle();
      digitalWrite(21, LOW);   // acil duruşta motoru da frenle
    } else {
      fren.frenibirak();
    }

    otoModul.otonom(tempAci, sensorModul.derece);

    static unsigned long sonPrint = 0;
    if (millis() - sonPrint >= 100) {
      sonPrint = millis();
      Serial.println(imuModul.imuaci);
    }
  }
}