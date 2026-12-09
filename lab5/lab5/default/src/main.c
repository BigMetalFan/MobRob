/**
 * @file main.c
 * @author Shash
 * @date 2026-11-25
 * @brief Main function
 */
#include "main.h"
#include "motor.h"
#include "measure.h"
#include "interrupts.h"
#include "movementControl.h"

int main(){

    enableInterrupts();
    initMotors();
    measureInit();
    startMeasure();

    _delay(100);
    initMovementControl();
    // Add your code here and press Ctrl + Shift + B to build
    while(1) {
        
    }
    
    return 0;
}
