#include "kumanda.h"
#include "aci_sensoru.h"
#include "Arduino.h"

// Constructor SADECE pin numaralarını kaydeder, işlem yapmaz.
KumandaModul::KumandaModul(int c1, int c3, int c7, int c10, int r1, int tp, int d1, int d2, int dp1, int dp2, int eb) 
    : CH1(c1), CH3(c3), CH7(c7), CH10(c10), role1(r1), tahrikPwm(tp), dumenyon1(d1), dumenyon2(d2), dumenPwm1(dp1), dumenPwm2(dp2), ebrake(eb) {
}

// YENİ EKLENEN FONKSİYON: Pin ayarları burada yapılır (setup içinde çağrılacak).
void KumandaModul::begin() {
    pinMode(CH1, INPUT); 
    pinMode(CH3, INPUT); 
    pinMode(CH7, INPUT); 
    pinMode(CH10, INPUT);
    
    pinMode(role1, OUTPUT); 
    pinMode(tahrikPwm, OUTPUT); 
    pinMode(dumenyon1, OUTPUT);
    pinMode(dumenyon2, OUTPUT); 
    pinMode(dumenPwm1, OUTPUT); 
    pinMode(dumenPwm2, OUTPUT);
    pinMode(ebrake, OUTPUT);
    
    digitalWrite(ebrake, LOW);
    digitalWrite(role1, HIGH); // Başlangıçta rölenin kapalı/güvenli kalmasını sağlar.
}

// DİKKAT: Başına KumandaModul:: eklendi ve EMI (Parazit) filtresi konuldu!
int KumandaModul::readChannel(int channelInput, int minLimit, int maxLimit, int defaultValue) {
    int ch = pulseIn(channelInput, HIGH, 30000);
    
    // Röle parazitinden veya sinyal kopmasından dolayı oluşan 
    // 950 altı ve 2050 üstü saçma değerleri yoksayıp varsayılan (merkez) değeri dönüyoruz.
    if (ch < 950 || ch > 2050) {
        return defaultValue; 
    }
    
    // Geçerli sinyali haritala ve min/max sınırlarına kilitle
    int mappedValue = map(ch, 1000, 2000, minLimit, maxLimit);
    if (mappedValue < minLimit) return minLimit;
    if (mappedValue > maxLimit) return maxLimit;
    
    return mappedValue;
}

bool KumandaModul::readSwitch(byte channelInput, bool defaultValue) {
    int ch = readChannel(channelInput, 0, 100, (defaultValue ? 100 : 0));
    return (ch > 50);
}

// Röle mekanizmasının vites değiştirmesi için tetikli kalmasını sağlayan fonksiyonlar
void KumandaModul::Role(uint8_t rPin) { digitalWrite(rPin, LOW); }
void KumandaModul::Role2(uint8_t rPin) { digitalWrite(rPin, HIGH); }

void KumandaModul::kanal(int& ch1Value, int& ch3Value, bool& ch7Value, bool& ch10Value) {
    ch1Value = readChannel(CH1, 0, 255, 127); // Sinyal koparsa direksiyon sola kitlemez, merkezde (127) kalır
    ch3Value = readChannel(CH3, 0, 255, 0);   // Sinyal koparsa gaz 0'a çekilir
    ch7Value = readSwitch(CH7, true);
    ch10Value = readSwitch(CH10, true);
}

void KumandaModul::Dumenleme(int ch1Value, int derece) {
    if (ch1Value > 150 && derece < 30) {
        digitalWrite(dumenyon1, HIGH); digitalWrite(dumenyon2, LOW);
        analogWrite(dumenPwm1, 230); analogWrite(dumenPwm2, 230);
    } else if (ch1Value < 80 && derece > -30) {
        digitalWrite(dumenyon1, LOW); digitalWrite(dumenyon2, HIGH);
        analogWrite(dumenPwm1, 230); analogWrite(dumenPwm2, 230);
    } else {
        digitalWrite(dumenyon1, LOW); digitalWrite(dumenyon2, LOW);
        analogWrite(dumenPwm1, 0); analogWrite(dumenPwm2, 0);
    }
}

void KumandaModul::tahrik(bool ch7Value, bool ch10Value, int ch3Value, int& ileri) {
    if (ch10Value == 0) { // Sadece manuel sürüş modundayken
        
        // --- VİTES KONTROLÜ (YÖNÜ RÖLE BELİRLER) ---
        if (ch7Value == 0 && ileri == 0) { 
            Role(role1); 
            ileri = 1; 
        } else if (ch7Value == 1 && ileri == 1) { 
            Role2(role1); 
            ileri = 0; 
        }

        // --- GAZ KONTROLÜ (STANDARTLAŞTIRILDI) ---
        // Vites (röle) ne yönde olursa olsun, aracı hareket ettirmek için joystick İLERİ itilmelidir.
        if (ch3Value > 200) { 
            analogWrite(tahrikPwm, 119); 
            digitalWrite(ebrake, HIGH); 
        } else { 
            analogWrite(tahrikPwm, 0); 
            digitalWrite(ebrake, LOW); 
        }
        
    } else { 
        // Otonom veya nötr mod
        analogWrite(tahrikPwm, 0);
        digitalWrite(ebrake, LOW);
    }
}

void KumandaModul::yazdir(int ileri, int ch3Value, bool ch7Value, bool ch10Value, int ch1Value, int derece, int pc_aci, int imuaci) {
    Serial.print(" ileri="); Serial.print(ileri); Serial.print(" hiz="); Serial.print(ch3Value);
    Serial.print(" vites="); Serial.print(ch7Value); Serial.print(" otonom="); Serial.print(ch10Value);
    Serial.print(" derece="); Serial.print(derece); Serial.print(" pc_aci="); Serial.print(pc_aci);
    Serial.print(" imu_aci="); Serial.println(imuaci);
}