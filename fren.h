#ifndef FREN_H
#define FREN_H
#include "Arduino.h"

class FrenSistemi {
public:
    int in1, in2, ena, enb;
    FrenSistemi(int p1, int p2, int pa, int pb);
    void frenle();
    void frenibirak();
};
#endif