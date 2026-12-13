#pragma once
#include <xc.h>

void msToTime(uint32_t ms, char *time);
void timerInit(void);
void timerInterrupt();
void timerEnable();
void timerSaveTime();

extern volatile uint32_t timerMs;
extern volatile uint32_t savedTime;