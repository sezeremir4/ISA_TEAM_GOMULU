#ifndef ACI_SENSORU_H
#define ACI_SENSORU_H
#include "Arduino.h"
#include <Wire.h>
#include <AS5600.h>

class AciSensoru {
public:
    int derece; 
    AciSensoru(); 
    void begin(); 
    int aci_alma1();
    void aci_alma2();
private:
    AS5600 as5600;
    int angle; 
};
extern AciSensoru sensorModul;
#endif