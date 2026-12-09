#pragma once
#include <xc.h>




typedef struct{
    float power;
    float steering;
}control_t;

typedef struct{
    uint8_t motorPwmLeft;
    uint8_t motorPwmRight;
    uint8_t motorSmoothPwmLeft;
    uint8_t motorSmoothPwmRight;

    uint8_t leftDir;
    uint8_t rightDir;
}motors_t;

void initMotors();
void smoothSet(uint8_t set, volatile uint8_t *smoothSet);
void calculatePwmSet(control_t *control,motors_t *motors);
void applyMotorsDirection(control_t *control, motors_t *motors);
void smoothTimerInterruptHandler();

extern volatile control_t control;
extern volatile motors_t motors;

