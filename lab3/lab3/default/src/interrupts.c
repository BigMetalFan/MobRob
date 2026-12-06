#include "interrupts.h"

void enableInterrupts(){
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;
}
void __interrupt() ISR(void)
{
    if (INTCONbits.INT0IF)
    {
        INTCONbits.INT0IF = 0;
        INTCONbits.INT0IE = 0;

        TMR2 = 0;
        PIR1bits.TMR2IF = 0;
        T2CONbits.TMR2ON = 1;
    }

    if (PIR1bits.TMR2IF &&
        PIE1bits.TMR2IE)
    {
        INTCONbits.INT0IE = 0;
        PIR1bits.TMR2IF = 0;
        T2CONbits.TMR2ON = 0;  
        if(!PORTBbits.RB0){
            state  = (state+1) %STATE_ENUM_COUNT;
        }

    }
    if (PIR1bits.TMR1IF &&
        PIE1bits.TMR1IE)
    {
        PIR1bits.TMR1IF = 0;
        if(!timCount){
            blink(state);
        }
        timCount = !timCount? 4: 0;
    }
}