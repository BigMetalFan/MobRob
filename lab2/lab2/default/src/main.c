/**
 * @file main.c
 * @author Shash
 * @date 2026-10-28
 * @brief Main function
 */

#include "main.h"
#include "lcd.h"
#include "interrupts.h"
#include "measure.h"
#include "string.h"
#include "stdio.h"

uint8_t lastChannel = 0;
uint16_t lastChannelSelectResult = 0;

int main(){
    lcdPortInit();
    lcdInit();

    enableInterrupts();
    measureInit();
    
    startMeasure();
    
    while(1) {
        char valStr[16];
        char chStr[16];
        uint8_t channel = measureResults[0]/342+1;

        if(channel!=lastChannel){
            int diff = (int)lastChannelSelectResult - (int)measureResults[0];
            diff = diff<0 ? -diff : diff;
            if(diff<20){
                channel = lastChannel;
            }
            else{
                lastChannelSelectResult = measureResults[0];
                lastChannel = channel;
            }
        }

        sprintf(chStr, "channel: %d",channel);
        sprintf(valStr, "val: %d",measureResults[channel]);

        lcdClear();
        lcdSendString(chStr);
        lcdSetCursor(1,0);
        lcdSendString(valStr);
        
        __delay_ms(100);

    }
    

    return 0;
}
