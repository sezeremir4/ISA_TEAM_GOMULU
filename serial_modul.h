#ifndef SERIAL_MODUL_H
#define SERIAL_MODUL_H

#include <Arduino.h>

class SerialModul {
public:
    int pc_aci;
    int rc_ch1;     // YENİ: Kumanda CH1
    int rc_ch3;     // YENİ: Kumanda CH3
    bool rc_ch7;    // YENİ: Kumanda CH7
    bool rc_ch10;   // YENİ: Kumanda CH10

    SerialModul();
    void begin(int baudRate);
    void dataAl();
};

extern SerialModul serialModul;

#endif