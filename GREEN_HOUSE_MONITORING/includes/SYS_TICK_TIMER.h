//void KM_Systick_Init(void);
//void KM_mdelay(int);
//void KM_udelay(int);
//void KM_mdelay_IT(int);
//void KM_udelay_IT(int);

#ifndef SYS_TICK_TIMER_H
#define SYS_TICK_TIMER_H

#include "STM32F401RBT6.h"
#include <stdint.h>

void KM_Systick_Init(void);

void KM_udelay(uint32_t us);

void KM_Delay_ms(uint32_t ms);

uint32_t KM_Systick_GetValue(void);

uint32_t KM_Systick_Elapsed(uint32_t start);

#endif