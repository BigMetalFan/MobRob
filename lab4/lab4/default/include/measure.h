#pragma once
#include <xc.h>
#include "config.h"

#define MEASURE_COUNT 2

extern volatile uint8_t measureChannel;
extern volatile uint16_t measureResults[2];
extern uint8_t setVel;

void measureInit();
void startMeasure();
void stopMeasure();
