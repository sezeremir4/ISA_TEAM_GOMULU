#include "otonom.h"

OtonomModul::OtonomModul(int tp, int dp1, int dp2, int dy1, int dy2)
    : tahrikPwm(tp), dumenPwm1(dp1), dumenPwm2(dp2), dumenyon1(dy1), dumenyon2(dy2), hedef(0) {}

void OtonomModul::otonom(int pc_aci, int derece, int hiz) {
    if (pc_aci == 100) {
        analogWrite(tahrikPwm, 0);
        analogWrite(dumenPwm1, 0); analogWrite(dumenPwm2, 0);
        digitalWrite(dumenyon1, LOW); digitalWrite(dumenyon2, LOW);
    } else {
        hedef = pc_aci - derece;
        if ((hedef < 2 && hedef > -2) || pc_aci > 99 || pc_aci < -99) {
            analogWrite(tahrikPwm, hiz);
            analogWrite(dumenPwm1, 0); analogWrite(dumenPwm2, 0);
            digitalWrite(dumenyon1, LOW); digitalWrite(dumenyon2, LOW);
        } else if (hedef >= 2 && derece < 40 && pc_aci < 99) {
            analogWrite(tahrikPwm, hiz);
            digitalWrite(dumenyon1, HIGH); digitalWrite(dumenyon2, LOW);
            analogWrite(dumenPwm1, 220); analogWrite(dumenPwm2, 220);
        } else if (hedef <= -2 && derece > -40 && pc_aci > -99) {
            analogWrite(tahrikPwm, hiz);
            digitalWrite(dumenyon1, LOW); digitalWrite(dumenyon2, HIGH);
            analogWrite(dumenPwm1, 220); analogWrite(dumenPwm2, 220);
        }
    }
}