#include "otonom.h"

// P kontrol sabitleri
static const int DUMEN_KP        = 6;    // PWM/derece — hedef=10° → 60 PWM, hedef=30° → 180 PWM
static const int DUMEN_PWM_MIN   = 200;  // MANUEL=230 PWM kullanıyor; 75 motorun statik sürtünmesini yetemiyordu
static const int DUMEN_PWM_MAX   = 230;  // MANUEL ile aynı tavan
static const int DUMEN_DEADZONE  = 2;    // ±2° altı hata sıfır sayılır
static const int DUMEN_SLEW_RATE = 60;   // 200 minimuma 4 döngüde ulaş (~80ms)

OtonomModul::OtonomModul(int tp, int dp1, int dp2, int dy1, int dy2)
    : tahrikPwm(tp), dumenPwm1(dp1), dumenPwm2(dp2), dumenyon1(dy1), dumenyon2(dy2),
      hedef(0), _last_pwm(0) {}

void OtonomModul::otonom(int pc_aci, int derece, int hiz) {
    if (pc_aci == 100) {
        // Acil fren komutu: her şeyi durdur, slew sıfırla
        analogWrite(tahrikPwm, 0);
        analogWrite(dumenPwm1, 0); analogWrite(dumenPwm2, 0);
        digitalWrite(dumenyon1, LOW); digitalWrite(dumenyon2, LOW);
        _last_pwm = 0;
        return;
    }

    hedef = pc_aci - derece;

    // Deadzone: küçük hataları yoksay, direksiyon merkeze dönsün
    if (hedef > -DUMEN_DEADZONE && hedef < DUMEN_DEADZONE) {
        analogWrite(tahrikPwm, hiz);
        analogWrite(dumenPwm1, 0); analogWrite(dumenPwm2, 0);
        digitalWrite(dumenyon1, LOW); digitalWrite(dumenyon2, LOW);
        _last_pwm = 0;
        return;
    }

    // P Kontrol: hata büyüdükçe PWM artar
    int ham_pwm = abs(hedef) * DUMEN_KP;

    // Alt sınır: hesaplanan değer çok küçükse motoru döndürecek minimum PWM'e çek
    if (ham_pwm < DUMEN_PWM_MIN) ham_pwm = DUMEN_PWM_MIN;

    // Üst sınır
    if (ham_pwm > DUMEN_PWM_MAX) ham_pwm = DUMEN_PWM_MAX;

    // Slew-rate limiter: önceki PWM'den en fazla SLEW_RATE kadar değişime izin ver
    // Bu otonoma ilk geçişteki direksiyon şokunu ve ani yön değişimlerini yumuşatır
    if (ham_pwm > _last_pwm + DUMEN_SLEW_RATE) ham_pwm = _last_pwm + DUMEN_SLEW_RATE;

    _last_pwm = ham_pwm;

    // Yön: hedef > 0 → sağa kır, hedef < 0 → sola kır
    analogWrite(tahrikPwm, hiz);
    if (hedef > 0 && derece < 55) {
        digitalWrite(dumenyon1, HIGH); digitalWrite(dumenyon2, LOW);
        analogWrite(dumenPwm1, ham_pwm); analogWrite(dumenPwm2, ham_pwm);
    } else if (hedef < 0 && derece > -55) {
        digitalWrite(dumenyon1, LOW); digitalWrite(dumenyon2, HIGH);
        analogWrite(dumenPwm1, ham_pwm); analogWrite(dumenPwm2, ham_pwm);
    } else {
        // derece sınırı aşıldı: direksiyonu serbest bırak
        analogWrite(dumenPwm1, 0); analogWrite(dumenPwm2, 0);
        digitalWrite(dumenyon1, LOW); digitalWrite(dumenyon2, LOW);
        _last_pwm = 0;
    }
}