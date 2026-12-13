#include "interrupts.h"
#include "timer.h"
#include "gpio.h"

void enableInterrupts(){
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;
}
void __interrupt() ISR(void)
{
    if (INTCONbits.INT0IF && INTCONbits.INT0IE)
    {
        INTCONbits.INT0IF = 0;
        startButtonPressed();
    }
    if (INTCON3bits.INT1IF && INTCON3bits.INT1IE)
    {
        INTCON3bits.INT1IF = 0;
        saveButtonPressed();
    }
    if (PIR1bits.TMR2IF && PIE1bits.TMR2IE)
    {
        PIR1bits.TMR2IF = 0;
        buttonsDebounsInterrupt();
    }

    if (PIR5bits.TMR4IF && PIE5bits.TMR4IE)
    {
        PIR5bits.TMR4IF = 0;
        timerInterrupt();
    }
}