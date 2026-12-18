#include "LM35.h"

unsigned int LM35_TEMPERATURE(unsigned int adc_value)
{
    unsigned int voltage_mv;
    unsigned int temperature;

    voltage_mv = (adc_value * 3300U) / 4095U;

    temperature = voltage_mv / 10U;

    return temperature;
}