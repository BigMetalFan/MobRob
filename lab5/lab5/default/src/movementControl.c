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

    T1CONbits.TMR1ON = 1;
}

#define DT    0.001f

#define ANG_P       1.5f
#define ANG_I       0.0f
#define ANG_D       0.0f

#define ANG_OUT_MAX 1.0f
#define ANG_I_MAX   0.3f

float angI = 0.0f;
float lastAngErr = 0.0f;

static float clampSymmetric(float value, float limit)
{
    if (value > limit)
        return limit;
    if (value < -limit)
        return -limit;
    return value;
}

static float pid(float set, float value, float *lastI, float kp, float ki, float kd, float maxI, float maxOut)
{
    float err = set - value;
    float p = kp * err;

    *lastI = clampSymmetric(*lastI + ki * err * DT, maxI);

    float d = kd * (err - lastAngErr) / DT;
    lastAngErr = err;

    return clampSymmetric(p + *lastI + d, maxOut);
}

// float angularVelPid(float set, float value)
// {
//     float err = set - value;
//     float p = ANG_P * err;

//     angI = clampSymmetric(angI + ANG_I * err * DT, ANG_I_MAX);

//     float d = ANG_D * (err - lastAngErr) / DT;
//     lastAngErr = err;

//     return clampSymmetric(p + angI + d, ANG_OUT_MAX);
// }

static lineDetector_t getLine(volatile uint16_t* measure){
    lineDetector_t line = {0};
    line.leftSensor = measure[3];
    line.middleSensor = measure[2];
    line.rightSensor = measure[4];
    return line;
}

float leftI, rightI;

#define STOP_WAIT_MS 1000

volatile lineDetector_t lastDetect;
volatile uint16_t stopCounter = STOP_WAIT_MS;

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

    if(line.leftSensor > 1020 && line.middleSensor > 1020 && line.rightSensor > 1020){
        line = lastDetect;

        if(stopCounter){
            stopCounter--;
            control.steering = 0;
            control.power = 0;
            return;
        }
        
        control.steering = ((float)line.leftSensor - (float)line.rightSensor) < 0.f? 0.5f: -0.5f;
        control.power = 0;
        return;
        
    }
    if(line.leftSensor == line.rightSensor && line.middleSensor > 1020){
        control.steering = 0.5;
        control.power = 0;
        return;
    }
    stopCounter = STOP_WAIT_MS;

    float leftErr =  ((float)line.leftSensor/1024.f);
    float rightErr = ((float)line.rightSensor/1024.f);
    float leftPid = pid(1,leftErr,&leftI, ANG_P, ANG_I, ANG_D, ANG_I_MAX, ANG_OUT_MAX);
    float rightPid = pid(1,rightErr,&rightI, ANG_P, ANG_I, ANG_D, ANG_I_MAX, ANG_OUT_MAX);
    control.steering = (leftPid - rightPid)/2;
    control.power = (1024.f-(float)line.middleSensor)/1024.f/5.f;


    lastDetect = line;
}