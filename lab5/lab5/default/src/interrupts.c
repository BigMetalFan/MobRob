#include "interrupts.h"
#include "measure.h"
#include "motor.h"
#include "movementControl.h"

void enableInterrupts(){
    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;
}
void __interrupt() ISR(void)
{
    if (PIR2bits.TMR3IF &&      //Таймер запуска измерений
        PIR2bits.TMR3IF)
    {
        PIR2bits.TMR3IF = 0;
        measureTimerInterruptHandler();
    }
    if (PIR1bits.ADIF &&    //Окончание измерения
        PIE1bits.ADIE)
    {
        PIR1bits.ADIF = 0;
        adcInterruptHandler();
    }

    if (INTCONbits.TMR0IF &&    //Система управления двигателями (низкий уровень)
    INTCONbits.TMR0IF){
        INTCONbits.TMR0IF = 0;
        smoothTimerInterruptHandler();

    }
        if (PIR1bits.TMR1IF &&      //Таймер основной системы управления
        PIR1bits.TMR1IF){
        PIR1bits.TMR1IF = 0;
        controlSystemHandler();
        }
}