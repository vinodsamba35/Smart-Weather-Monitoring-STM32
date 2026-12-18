#ifndef PUMP_CONTROL_H
#define PUMP_CONTROL_H

#include "STM32F401RBT6.h"

void PUMP_INIT(void);

void PUMP_CONTROL(unsigned int moisture);

#endif