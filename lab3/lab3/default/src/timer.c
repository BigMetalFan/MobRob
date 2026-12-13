#include "timer.h"
#include "stdio.h"

void timerInit(void){
    T4CONbits.TMR4ON = 0;

    T4CONbits.T4CKPS = 0b10;    // Prescaler 1:16
    T4CONbits.T4OUTPS = 0b0000; // Postscaler 1:1

    PR4 = 249;             // Период 1 мс до postscaler
    TMR4 = 0;              

    PIR5bits.TMR4IF = 0;   
    PIE5bits.TMR4IE = 1; 

}

volatile uint32_t timerMs;
volatile uint32_t savedTime;


void timerInterrupt(){
    if(timerMs == UINT32_MAX) return;
    timerMs++;
}


void timerEnable(){
    T4CONbits.TMR4ON^=1;
}

void timerSaveTime(){
    if(T4CONbits.TMR4ON){
        savedTime = timerMs;
    }
    else{
        timerMs = 0;
        savedTime = 0;
        TMR4 = 0;
        PIR5bits.TMR4IF = 0;
    }
}

void msToTime(uint32_t ms, char *time){
    uint32_t lastTime = ms;
    uint16_t milis = lastTime%1000;
    lastTime = lastTime/1000;
    uint8_t seconds = lastTime%60;
    lastTime = lastTime/60;
    uint8_t minutes = lastTime%60;
    lastTime = lastTime/60;
    uint16_t hours = lastTime;

    sprintf(time,"%04d:%02d:%02d:%03d",hours,minutes,seconds,milis);
}
