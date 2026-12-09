#include "measure.h"

volatile uint8_t measureChannel = 0;

volatile uint16_t measureResults[5];

static void measureTimerInit(void);

void measureInit(){

    TRISA |= (_TRISA_TRISA0_MASK |
            _TRISA_TRISA1_MASK |
            _TRISA_TRISA2_MASK |
            _TRISA_TRISA3_MASK |
            _TRISA_TRISA5_MASK );
    
    
    ADCON0bits.CHS = 0;

    ADCON1bits.VCFG1 = 0;
    ADCON1bits.VCFG0 = 0;

    ADCON2bits.ADFM = 1;

    ADCON2bits.ACQT = 0b101;

    ADCON2bits.ADCS = 0b110;

    ADCON0bits.ADON = 1;
    
    PIE1bits.ADIE = 1;
    measureTimerInit();
}

#define TIM3_PERIOD (65536-1000)

static void measureTimerInit(void)
{

    T3CONbits.TMR3ON = 0;
 
    T3CONbits.T3CKPS = 0b01;  
    T3CONbits.RD16 = 1;  
    TMR3 = TIM3_PERIOD;    //1 кГц         
    
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;

    PIR2bits.TMR3IF = 0;   
    PIE2bits.TMR3IE = 1;   

}

void startMeasure(){
    measureChannel = 0;
    T3CONbits.TMR3ON = 1;
}
void stopMeasure(){
    T3CONbits.TMR3ON = 0;
}

void adcInterruptHandler(){
    measureResults[measureChannel] = ((uint16_t)ADRESH << 8) | ADRESL;
    measureChannel = measureChannel<(MEASURE_COUNT-1)? measureChannel+1:0;
}

void measureTimerInterruptHandler(){
    TMR3 = TIM3_PERIOD; 
    ADCON0bits.CHS = measureChannel;
    ADCON0bits.GO = 1;
}