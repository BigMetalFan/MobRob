#include "movementControl.h"
#include "measure.h"
#include "motor.h"
#include <math.h>
#define TIM1_PERIOD  (65536-1000)
void initMovementControl(){
    
    T1CONbits.TMR1ON = 0;

    T1CONbits.T1CKPS = 0b01; // 1:1
    T1CONbits.RD16 = 1;
    TMR1 = TIM1_PERIOD; //1кГц
    
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;

    PIR1bits.TMR1IF = 0;   
    PIE1bits.TMR1IE = 1;  
}

#define DT    0.001f

#define ANG_P 1
#define ANG_I 1
#define ANG_D 0 


float angI = 0;
float lastAngErr = 0;

float angularVelPid(float set, float value){
    float err = set-value;
    float p = err * ANG_P;
    angI +=  err * DT + angI;
    float d = (err-lastAngErr)/DT * ANG_D;
    lastAngErr = err;

    return p+angI+d;
}


static lineDetector_t getLine(volatile uint16_t* measure){
    lineDetector_t line = {0};
    line.leftSensor = measure[2];
    line.middleSensor = measure[3];
    line.rightSensor = measure[4];
    return line;
}


void controlSystemHandler(){
    TMR1 = TIM1_PERIOD;

    float manualPower = (((int16_t)measureResults[0])-512)/512.f;
    float manualSteering = (((int16_t)measureResults[1])-512)/512.f;

    if(fabsf(manualPower)>0.2||fabsf(manualSteering)>0.2){   // Ручное управление
        control.power = manualPower;
        control.steering = manualSteering;

        return;
    }

    lineDetector_t line = getLine(measureResults);

    if(line.leftSensor >1000 && line.middleSensor > 1000 && line.rightSensor > 1000){
        control.steering = -1;
        control.power = 0;
    }

    float angError = line.rightSensor - line.leftSensor;

    
    control.steering = angularVelPid(0, angError);

    control.power = (1024-line.middleSensor)/1024.f;
}