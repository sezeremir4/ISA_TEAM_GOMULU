#include "imu.h"

ImuModul::ImuModul() : bno(55, 0x28, &Wire), imuaci(0) {}

void ImuModul::begin() {
    Wire.begin(); 
    bno.begin();
    bno.setExtCrystalUse(true);
}

void ImuModul::imuOku() {
    sensors_event_t event;
    bno.getEvent(&event); 
    imuaci = (int)event.orientation.x;
}
ImuModul imuModul;