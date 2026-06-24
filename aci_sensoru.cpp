#include "aci_sensoru.h"

AciSensoru::AciSensoru() : derece(0), angle(0) {}

void AciSensoru::begin() {
    Wire1.begin();
    as5600.begin();
}

int AciSensoru::aci_alma1() {
    Wire1.beginTransmission(0x36); 
    Wire1.write(0x0C); 
    Wire1.endTransmission();
    Wire1.requestFrom(0x36, 2);
    angle = 0;
    if (Wire1.available() >= 2) {
        angle = Wire1.read() << 8;
        angle |= Wire1.read();
    }
    return angle;
}

void AciSensoru::aci_alma2() {
    angle = aci_alma1(); 
    derece = ((angle * 360.0) / 4096.0); 
    if (derece <= 0.0) { derece = 0.0 - derece; } 
    else { derece = 360.0 - derece; } 
    if (derece > 0) { derece = map(derece, 180, 360, 0, 50); } 
    else if (derece < 0) { derece = map(derece, 0, 180, 0, -50); }
}
AciSensoru sensorModul;