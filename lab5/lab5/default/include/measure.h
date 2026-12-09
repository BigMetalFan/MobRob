#pragma once
#include <xc.h>

#define MEASURE_COUNT 5

extern volatile uint8_t measureChannel;
extern volatile uint16_t measureResults[5];

extern uint8_t setVel;



void measureInit();
void startMeasure();
void stopMeasure();

void adcInterruptHandler();
void measureTimerInterruptHandler();