#pragma once
#include <xc.h>

typedef struct{
    uint16_t leftSensor;
    uint16_t middleSensor;
    uint16_t rightSensor;
}lineDetector_t;

void initMovementControl();
void controlSystemHandler();