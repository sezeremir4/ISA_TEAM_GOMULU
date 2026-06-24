#ifndef IMU_MODUL_H
#define IMU_MODUL_H
#include "Arduino.h"
#include <Adafruit_BNO055.h>

class ImuModul {
public:
    int imuaci; 
    ImuModul();
    void begin();
    void imuOku();
private:
    Adafruit_BNO055 bno;
};
extern ImuModul imuModul;
#endif