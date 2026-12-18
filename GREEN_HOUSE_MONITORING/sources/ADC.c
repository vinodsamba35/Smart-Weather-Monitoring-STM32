 
#include "STM32F401RBT6.h"
#include "ADC.h"

/*-----------------------------------------
        ADC Initialization
        PC2 = ADC1_IN12
        12-bit ADC
-----------------------------------------*/

void ADC_INIT(void)
{
    /* Enable GPIOC clock */

    RCC_AHB1ENR |= (1U << 2);

    /* Enable ADC1 clock */

    RCC_APB2ENR |= (1U << 8);

    /* PC2 analog mode */

    GPIOC_MODER &= ~(3U << 4);
    GPIOC_MODER |=  (3U << 4);

    /* Disable pull-up/pull-down */

    GPIOC_PUPDR &= ~(3U << 4);

    /* ADC prescaler = PCLK2 / 4 */

    ADC_CCR &= ~(3U << 16);
    ADC_CCR |=  (1U << 16);

    /* Channel 12 sampling time = 480 cycles */

    ADC_SMPR1 &= ~(7U << 6);
    ADC_SMPR1 |=  (7U << 6);

    /* One conversion in regular sequence */

    ADC_SQR1 &= ~(15U << 20);

    /* First conversion = Channel 12 */

    ADC_SQR3 &= ~(31U << 0);
    ADC_SQR3 |=  (12U << 0);

    /* Disable continuous conversion */

    ADC_CR2 &= ~(1U << 1);

    /* Enable ADC1 */

    ADC_CR2 |= (1U << 0);
}


/*-----------------------------------------
        Read ADC Value
        Returns 0 to 4095
-----------------------------------------*/

unsigned int ADC_READ(void)
{
    unsigned int timeout = 1000000U;

    /* Start conversion */

    ADC_CR2 |= (1U << 30);

    /* Wait for conversion complete */

    while (!(ADC_SR & (1U << 1)))
    {
        if (timeout == 0U)
        {
            return 0U;
        }

        timeout--;
    }

    /* Read conversion result */

    return ADC_DR & 0x0FFFU;
}
 


 
		
 


 