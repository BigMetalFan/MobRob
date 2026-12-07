#include "interrupts.h"
#include "measure.h"
#include "motor.h"

void enableInterrupts(){
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;
}
void __interrupt() ISR(void)
{
    if (PIR1bits.TMR2IF &&
        PIE1bits.TMR2IE)
    {
        PIR1bits.TMR2IF = 0;
        ADCON0bits.CHS = measureChannel;
        ADCON0bits.GO = 1;
    }
        if (PIR1bits.ADIF &&
        PIE1bits.ADIE)
    {
        PIR1bits.ADIF = 0;
        measureResults[measureChannel] = ((uint16_t)ADRESH << 8) | ADRESL;
        measureChannel = measureChannel<(MEASURE_COUNT-1)? measureChannel+1:0;
    }
    if (PIR5bits.TMR4IF &&
    PIE5bits.TMR4IE){
        PIR5bits.TMR4IF = 0;
    }

    if (PIR5bits.TMR6IF &&
    PIE5bits.TMR6IE){
        PIR5bits.TMR6IF = 0;
        control.power = (((int16_t)measureResults[0])-512)/512.f;
        control.steering = (((int16_t)measureResults[1])-512)/512.f;

        calculatePwmSet(&control, &motors);
        applyMotorsDirection(&control, &motors);

        smoothSet(motors.motorPwmLeft, &motors.motorSmoothPwmLeft);
        smoothSet(motors.motorPwmRight, &motors.motorSmoothPwmRight);

        CCPR1L = motors.motorSmoothPwmLeft;
        CCPR2L = motors.motorSmoothPwmRight;
    }
}