#include "STM32F401RBT6.h"
#include "PUMP_CONTROL.h"

#define RELAY_PIN (1U << 13)

#define PUMP_ON_THRESHOLD   30U
#define PUMP_OFF_THRESHOLD  45U


/*-----------------------------------------
        Pump Initialization
-----------------------------------------*/

void PUMP_INIT(void)
{
    /* Enable GPIOB clock */

    RCC_AHB1ENR |= (1U << 1);

    /* Set initial output LOW: Pump OFF */

    GPIOB_ODR &= ~RELAY_PIN;

    /* PB13 = General purpose output */

    GPIOB_MODER &= ~(3U << 26);
    GPIOB_MODER |=  (1U << 26);

    /* Push-pull output */

    GPIOB_OTYPER &= ~RELAY_PIN;
}


/*-----------------------------------------
        Automatic Pump Control
-----------------------------------------*/

void PUMP_CONTROL(unsigned int moisture)
{
    /* Soil moisture <= 30% */

    if (moisture <= PUMP_ON_THRESHOLD)
    {
        GPIOB_ODR |= RELAY_PIN;
    }

    /* Soil moisture >= 45% */

    else if (moisture >= PUMP_OFF_THRESHOLD)
    {
        GPIOB_ODR &= ~RELAY_PIN;
    }

    /*
       Between 31% and 44%:
       Maintain previous pump state.
    */
}