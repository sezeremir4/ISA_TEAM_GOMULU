#ifndef OTONOM_MODUL_H
#define OTONOM_MODUL_H
#include "Arduino.h"

class OtonomModul {
public:
    OtonomModul(int tp, int dp1, int dp2, int dy1, int dy2);
    void otonom(int pc_aci, int derece, int hiz = 115);
private:
    int tahrikPwm, dumenPwm1, dumenPwm2, dumenyon1, dumenyon2;
    int hedef;
    int _last_pwm;
};
#endif