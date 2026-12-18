#include "STM32F401RBT6.h"
#include "DHT11.h"
#include "SYS_TICK_TIMER.h"


#define DHT_PIN          (1U << 1)

#define DHT_TIMEOUT_US   120U

#define DHT_BIT_THRESHOLD_US  40U


/*-----------------------------------------
        GPIO Configuration
-----------------------------------------*/

static void DHT_OUTPUT(void)
{
    /*
       PA1 = General purpose output
    */

    GPIOA_MODER &= ~(3U << 2);

    GPIOA_MODER |= (1U << 2);
}


static void DHT_INPUT(void)
{
    /*
       PA1 = Input mode
    */

    GPIOA_MODER &= ~(3U << 2);
}


/*-----------------------------------------
        Read PA1
-----------------------------------------*/

static uint8_t DHT_READ_PIN(void)
{
    return (uint8_t)((GPIOA_IDR >> 1) & 1U);
}


/*-----------------------------------------
        Wait For Required Logic Level

        level = 0 : LOW
        level = 1 : HIGH

        timeout_us = Maximum waiting time
-----------------------------------------*/

static uint8_t DHT_WAIT_LEVEL(uint8_t level,
                              uint32_t timeout_us)
{
    uint32_t start;

    start = KM_Systick_GetValue();

    while (DHT_READ_PIN() != level)
    {
        if (KM_Systick_Elapsed(start) >=(16U * timeout_us))
            
        {
            return 0U;
        }
    }

    return 1U;
}


/*-----------------------------------------
        DHT22 Initialization
-----------------------------------------*/

void DHT22_INIT(void)
{
    /* Enable GPIOA clock */

    RCC_AHB1ENR |= (1U << 0);

    /* Configure PA1 as open-drain */

    GPIOA_OTYPER |= DHT_PIN;

    /* No internal pull-up/down */

    GPIOA_PUPDR &= ~(3U << 2);

    /* Release data line */

    GPIOA_ODR |= DHT_PIN;

    DHT_INPUT();
}


/*-----------------------------------------
        Read One Data Bit
-----------------------------------------*/

static uint8_t DHT_READ_BIT(uint8_t *bit)
{
    uint32_t start;
    uint32_t high_time;

    /*
       At the beginning of each bit,
       sensor DATA is LOW.
    */

    /* Wait for LOW pulse to finish */

    if (!DHT_WAIT_LEVEL(1U, DHT_TIMEOUT_US))
    {
        return 0U;
    }

    /* Capture rising-edge timing */

    start = KM_Systick_GetValue();

    /* Wait until HIGH pulse finishes */

    if (!DHT_WAIT_LEVEL(0U, DHT_TIMEOUT_US))
    {
        return 0U;
    }

    /* Calculate HIGH pulse duration */

    high_time = KM_Systick_Elapsed(start);

    /*
       0 bit = approximately 26-28 us
       1 bit = approximately 70 us

       Threshold = 40 us
    */

    if (high_time > (16U * DHT_BIT_THRESHOLD_US))
    {
        *bit = 1U;
    }
    else
    {
        *bit = 0U;
    }

    return 1U;
}


/*-----------------------------------------
        Read 40 Bits
-----------------------------------------*/

static uint8_t DHT_READ_DATA(uint8_t *buffer)
{
    uint8_t i;
    uint8_t bit;

    for (i = 0U; i < 5U; i++)
    {
        buffer[i] = 0U;
    }

    for (i = 0U; i < 40U; i++)
    {
        if (!DHT_READ_BIT(&bit))
        {
            return 0U;
        }

        buffer[i / 8U] <<= 1;

        buffer[i / 8U] |= bit;
    }

    return 1U;
}


/*-----------------------------------------
        DHT22 Main Reading Function
-----------------------------------------*/

uint8_t DHT22_READ(DHT22_Data *data)
{
    uint8_t buffer[5];

    uint16_t raw_humidity;
    uint16_t raw_temperature;

    int16_t temperature_value;

    uint8_t status;

    if (data == 0)
    {
        return 0U;
    }

    /*---------------------------------
        STEP 1: Send Start Signal
    ---------------------------------*/

    DHT_OUTPUT();

    /* Pull DATA LOW */

    GPIOA_ODR &= ~DHT_PIN;

    /* Minimum 1 ms; using 2 ms */

    KM_udelay(2000U);

    /* Release DATA line */

    DHT_INPUT();


    /*---------------------------------
        STEP 2: Sensor Response

        Expected:
        LOW  = 80 us
        HIGH = 80 us
        LOW  = Start of first data bit
    ---------------------------------*/

    if (!DHT_WAIT_LEVEL(0U, DHT_TIMEOUT_US))
    {
        return 2U;
    }

    if (!DHT_WAIT_LEVEL(1U, DHT_TIMEOUT_US))
    {
        return 3U;
    }

    if (!DHT_WAIT_LEVEL(0U, DHT_TIMEOUT_US))
    {
        return 4U;
    }


    /*---------------------------------
        STEP 3: Receive 40 Bits
    ---------------------------------*/

    status = DHT_READ_DATA(buffer);

    if (!status)
    {
        return 5U;
    }


    /*---------------------------------
        STEP 4: Checksum Verification
    ---------------------------------*/

    if ((uint8_t)(buffer[0] +  buffer[1] +buffer[2] + buffer[3]) != buffer[4])              
    {
        return 6U;
    }


    /*---------------------------------
        STEP 5: Decode Humidity
    ---------------------------------*/

    raw_humidity = ((uint16_t)buffer[0] << 8) |  buffer[1];
                  


    /*---------------------------------
        STEP 6: Decode Temperature
    ---------------------------------*/

    raw_temperature = ((uint16_t)(buffer[2] & 0x7FU) << 8) |
                       buffer[3];

    temperature_value = (int16_t)raw_temperature;

    /* Check temperature sign bit */

    if (buffer[2] & 0x80U)
    {
        temperature_value = -temperature_value;
    }


    /*---------------------------------
        STEP 7: Store Valid Data
    ---------------------------------*/

    data->humidity_x10 = raw_humidity;

    data->temperature_x10 = temperature_value;

    return 1U;
}