#ifndef KUMANDA_MODUL_H
#define KUMANDA_MODUL_H
#include "Arduino.h"

class KumandaModul {
public:
    KumandaModul(int c1, int c3, int c7, int c10, int r1, int tp, int d1, int d2, int dp1, int dp2, int eb);
    void kanal(int& ch1Value, int& ch3Value, bool& ch7Value, bool& ch10Value);
    void Dumenleme(int ch1Value, int derece);
    void tahrik(bool ch7Value, bool ch10Value, int ch3Value, int& ileri);
    void yazdir(int ileri, int ch3Value, bool ch7Value, bool ch10Value, int ch1Value, int derece, int pc_aci, int imuaci);
    void begin();
private:
    int CH1, CH3, CH7, CH10, role1, tahrikPwm, dumenyon1, dumenyon2, dumenPwm1, dumenPwm2, ebrake;
   int readChannel(int channelInput, int minLimit, int maxLimit, int defaultValue);
    bool readSwitch(byte channelInput, bool defaultValue);
    void Role(uint8_t rPin);
    void Role2(uint8_t rPin);
};
#endif