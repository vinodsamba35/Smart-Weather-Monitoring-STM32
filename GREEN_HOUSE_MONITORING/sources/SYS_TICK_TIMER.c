 


#include "STM32F401RBT6.h"
#include "SYS_TICK_TIMER.h"

/*
   STM32F401RBT6
   HSI = 16 MHz

   SysTick frequency = 16 MHz
   One clock cycle = 62.5 ns

   SysTick is configured as a free-running counter.
   Interrupt is disabled.
*/

#define SYSTICK_MAX_VALUE    0x00FFFFFFU
#define SYSTICK_PERIOD       0x01000000U
#define CPU_CLOCK            16000000U


/*-----------------------------------------
        SysTick Initialization
-----------------------------------------*/

void KM_Systick_Init(void)
{
    /* Disable SysTick before configuration */

    STK_CTRL = 0U;

    /* Maximum reload value: 24-bit */

    STK_LOAD = SYSTICK_MAX_VALUE;

    /* Clear current counter */

    STK_VAL = 0U;

    /*
       Bit 2 = 1 : Processor clock (16 MHz)
       Bit 1 = 0 : Interrupt disabled
       Bit 0 = 1 : Counter enabled
    */

    STK_CTRL = (1U << 2) | (1U << 0);
}


/*-----------------------------------------
        Read Current SysTick Value
-----------------------------------------*/

uint32_t KM_Systick_GetValue(void)
{
    return STK_VAL;
}


/*-----------------------------------------
        Calculate Elapsed Clock Cycles
-----------------------------------------*/

uint32_t KM_Systick_Elapsed(uint32_t start)
{
    uint32_t current;

    current = STK_VAL;

    if (start >= current)
    {
        return start - current;
    }
    else
    {
        return start + (SYSTICK_PERIOD - current);
    }
}


/*-----------------------------------------
        Microsecond Delay
-----------------------------------------*/

void KM_udelay(uint32_t us)
{
    uint32_t start;
    uint32_t required_cycles;

    if (us == 0U)
    {
        return;
    }

    /*
       Maximum supported single delay:
       Less than one SysTick period.
    */

    if (us > 1000000U)
    {
        return;
    }

    required_cycles = (CPU_CLOCK / 1000000U) * us;

    start = KM_Systick_GetValue();

    while (KM_Systick_Elapsed(start) < required_cycles)
    {
        /* Wait */
    }
}


/*-----------------------------------------
        Millisecond Delay
-----------------------------------------*/

void KM_Delay_ms(uint32_t ms)
{
    while (ms > 0U)
    {
        KM_udelay(1000U);

        ms--;
    }
}
 
