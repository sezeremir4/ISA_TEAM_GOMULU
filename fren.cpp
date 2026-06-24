#include "fren.h"

FrenSistemi::FrenSistemi(int p1, int p2, int pa, int pb) : in1(p1), in2(p2), ena(pa), enb(pb) {
    pinMode(in1, OUTPUT); 
    pinMode(in2, OUTPUT);
    pinMode(ena, OUTPUT);
    pinMode(enb, OUTPUT);
}

void FrenSistemi::frenle() {
    digitalWrite(in1, HIGH); 
    digitalWrite(in2, LOW);
    analogWrite(ena, 255);
    analogWrite(enb, 255);
}

void FrenSistemi::frenibirak() {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(ena, 255);
    analogWrite(enb, 255);
}