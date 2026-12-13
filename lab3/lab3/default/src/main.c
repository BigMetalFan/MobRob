/**
 * @file main.c
 * @author Shash
 * @date 2026-11-22
 * @brief Main function
 */
#include "main.h"
#include "lcd.h"
#include "interrupts.h"
#include "timer.h"
#include "gpio.h"


int main(){
    lcdPortInit();
    lcdInit();
    gpioInit();
    timerInit();
    buttonDebounceInit();
    enableInterrupts();
    
    while(1) {
        char firstRow[16];
        char secondRow[16];
        uint8_t gie = INTCONbits.GIE;
        INTCONbits.GIE = 0;

        uint32_t currentTime = timerMs;
        uint32_t storedTime = savedTime;

        INTCONbits.GIE = gie;

        msToTime(currentTime,firstRow);
        msToTime(storedTime,secondRow);

        lcdSetCursor(0,0);
        lcdSendString(firstRow);
        lcdSetCursor(1,0);
        lcdSendString(secondRow);
        _delay(50);
    }

    return 0;
}
