#pragma once
#include <xc.h>

void gpioInit(void);
void buttonDebounceInit(void);
void startButtonPressed();
void saveButtonPressed();
void buttonsDebounsInterrupt();