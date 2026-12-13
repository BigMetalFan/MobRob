#include "gpio.h"
#include "main.h"
#include "timer.h"

void gpioInit(void){

    //Кнопка
    TRISBbits.TRISB0 = 1;
    ANSELBbits.ANSB0 = 0;
    TRISBbits.TRISB1 = 1;
    ANSELBbits.ANSB1 = 0;

    //Прерывание по кнопке
    INTCON2bits.INTEDG0 = 0;
    INTCONbits.INT0IF = 0;
    INTCONbits.INT0IE = 1;

    INTCON2bits.INTEDG1 = 0;
    INTCON3bits.INT1IF = 0;
    INTCON3bits.INT1IE = 1;
}

void buttonDebounceInit(void)
{
    T2CONbits.TMR2ON = 0;

    T2CONbits.T2CKPS = 0b10;    // Prescaler 1:16
    T2CONbits.T2OUTPS = 0b0100; // Postscaler 1:5

    PR2 = 249;             // Период 1 мс до postscaler
    TMR2 = 0;              

    PIR1bits.TMR2IF = 0;   
    PIE1bits.TMR2IE = 1;   
}

volatile uint8_t pressStart = 0;

void startButtonPressed(){
    INTCONbits.INT0IE = 0;
    INTCON3bits.INT1IE = 0;

    TMR2 = 0;
    PIR1bits.TMR2IF = 0;
    T2CONbits.TMR2ON = 1;
    pressStart = 1;
}

void saveButtonPressed(){
    INTCONbits.INT0IE = 0;
    INTCON3bits.INT1IE = 0;

    TMR2 = 0;
    PIR1bits.TMR2IF = 0;
    T2CONbits.TMR2ON = 1;
    pressStart = 0;
}


void buttonsDebounsInterrupt(){
    T2CONbits.TMR2ON = 0;
    INTCONbits.INT0IF = 0; 
    INTCON3bits.INT1IE = 0; 
    INTCONbits.INT0IE = 1;
    INTCON3bits.INT1IE = 1;
    if(pressStart){
        if(!PORTBbits.RB0)
            timerEnable();
    }
    else{
        if(!PORTBbits.RB1)
            timerSaveTime();
    }
}