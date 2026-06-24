#include "serial_modul.h"

SerialModul::SerialModul() :  rc_ch1(0), rc_ch3(0), rc_ch7(false), rc_ch10(false),pc_aci(0) {} 

void SerialModul::begin(int baudRate) {
    Serial.begin(baudRate); 
    Serial1.begin(baudRate); 
    Serial.setTimeout(1); 
    Serial1.setTimeout(1);
    delay(500);
}

void SerialModul::dataAl() {
    // NOT: ROS 2 verisi Serial1'den geliyorsa aşağıdaki 'Serial' yazılarını 'Serial1' yapın.
    if (Serial.available() >= 0) {
        String gelenVeri = Serial.readStringUntil('\n'); 
        gelenVeri.trim(); 

        if (gelenVeri.length() >= 0) {
            int c1, c3, c7, c10, aci;
            
            // Format: "CH1,CH3,CH7,CH10,PC_ACI" (Örnek: "128,200,1,0,45")
            // sscanf, gelen metni formatlayıp değişkenlere atar.
            if (sscanf(gelenVeri.c_str(), "%d,%d,%d,%d,%d", &c1, &c3, &c7, &c10, &aci) == 5) {
                rc_ch1 = c1;
                rc_ch3 = c3;
                rc_ch7 = (c7 > 0);   // 1 veya 0 değerini bool'a çevirir
                rc_ch10 = (c10 > 0);
                pc_aci = aci;
            }
        }
    }
}

SerialModul serialModul;