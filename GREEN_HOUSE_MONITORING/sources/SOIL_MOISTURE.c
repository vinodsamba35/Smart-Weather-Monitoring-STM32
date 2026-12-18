#include "SOIL_MOISTURE.h"

#define SOIL_DRY_ADC    2515U
#define SOIL_WET_ADC     986U

unsigned int SOIL_MOISTURE_PERCENT(unsigned int adc_value)
{
    if (adc_value >= SOIL_DRY_ADC)
    {
        return 0U;
    }

    if (adc_value <= SOIL_WET_ADC)
    {
        return 100U;
    }

    return ((SOIL_DRY_ADC - adc_value) * 100U) /
           (SOIL_DRY_ADC - SOIL_WET_ADC);
}




