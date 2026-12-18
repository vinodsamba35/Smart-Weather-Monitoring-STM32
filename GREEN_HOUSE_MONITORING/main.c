 
// #include "STM32F401RBT6.h"

//#include "SYS_TICK_TIMER.h"
//#include "DHT11.h"
//#include "ADC.h"
//#include "SOIL_MOISTURE.h"
//#include "PUMP_CONTROL.h"


//DHT22_Data dht_data;

//volatile int temperature = 0;
//volatile unsigned int humidity = 0;

//volatile unsigned int soil_adc = 0;
//volatile unsigned int soil_moisture = 0;

//volatile unsigned int sensor_status = 0;

//volatile unsigned int read_count = 0;
//volatile unsigned int fail_count = 0;

//volatile unsigned int pump_state = 0;


//int main(void)
//{
//    /* Initialize SysTick */

//    KM_Systick_Init();

//    /* Initialize DHT22 */

//    DHT22_INIT();

//    /* Initialize ADC */

//    ADC_INIT();

//    /* Initialize pump relay */

//    PUMP_INIT();

//    /* Wait for sensor stabilization */

//    KM_mdelay(2000U);


//    while (1)
//    {
//        /*--------------------------------
//                READ DHT22
//        --------------------------------*/

//        sensor_status = DHT22_READ(&dht_data);

//        if (sensor_status == 1U)
//        {
//            temperature = dht_data.temperature_x10;

//            humidity = dht_data.humidity_x10;

//            read_count++;
//        }
//        else
//        {
//            fail_count++;
//        }


//        /*--------------------------------
//                READ SOIL MOISTURE
//        --------------------------------*/

//        soil_adc = ADC_READ();

//        soil_moisture =
//            SOIL_MOISTURE_PERCENT(soil_adc);


//        /*--------------------------------
//                AUTOMATIC PUMP CONTROL
//        --------------------------------*/

//        PUMP_CONTROL(soil_moisture);

//        /* Monitor relay output */

//        pump_state = (GPIOB_ODR & (1U << 13)) ? 1U : 0U;


//        /*--------------------------------
//                NEXT READING
//        --------------------------------*/

//        KM_mdelay(2000U);
//    }
//}

#include "STM32F401RBT6.h"
#include "SYS_TICK_TIMER.h"
#include "I2C.h"
#include "WIFI_CONFIG.h"
#include "USART6.h"
#include "ESP8266.h"
#include "TELEGRAM.h"

#include <stdio.h>
#include <string.h>


/* Global variables */

char username[32];
char ssid[32];
char password[64];

char wifi_command[128];

int read_status = 0;
int command_status = 0;
int wifi_status = 0;
int command_length = 0;

int ip_status = 0;
int dns_status = 0;

int telegram_status = 0;


int main(void)
{
    /* 1. Initialize SysTick */

    KM_Systick_Init();


    /* 2. Initialize I2C */

    KM_I2C1_Init();
    KM_I2C1_Config();

    KM_Delay_ms(10);


    /* 3. Initialize USART6 */

    USART6_Init();


    /* 4. Enable ESP8266 interrupt reception */

    ESP8266_Init();

    KM_Delay_ms(1000);


    /* 5. Read credentials from EEPROM */

    read_status = EEPROM_READ_CREDENTIALS(
                      username,
                      ssid,
                      password
                  );

    if (read_status != 1)
    {
        while (1);
    }


    /* 6. Validate credentials */

    if (ssid[0] == '\0' ||
        strchr(ssid, '"') != NULL ||
        strchr(password, '"') != NULL ||
        strchr(ssid, '\r') != NULL ||
        strchr(ssid, '\n') != NULL ||
        strchr(password, '\r') != NULL ||
        strchr(password, '\n') != NULL)
    {
        while (1);
    }


    /* 7. Set ESP8266 Station Mode */

    command_status = ESP8266_SendCommandTimeout(
                         "AT+CWMODE=1",
                         2000
                     );

    if (command_status != ESP_OK)
    {
        while (1);
    }

    KM_Delay_ms(500);


    /* 8. Construct Wi-Fi command */

    command_length = snprintf(
                         wifi_command,
                         sizeof(wifi_command),
                         "AT+CWJAP=\"%s\",\"%s\"",
                         ssid,
                         password
                     );

    if (command_length < 0 ||
        command_length >= sizeof(wifi_command))
    {
        while (1);
    }


    /* 9. Connect to Wi-Fi */

    wifi_status = ESP8266_SendCommandTimeout(
                      wifi_command,
                      40000
                  );

    if (wifi_status != ESP_OK)
    {
        while (1);
    }


    /* 10. Get ESP8266 IP address */

    ip_status = ESP8266_SendCommandTimeout(
                    "AT+CIFSR",
                    3000
                );

    if (ip_status != ESP_OK)
    {
        while (1);
    }


    /* 11. Test DNS resolution */

    dns_status = ESP8266_SendCommandTimeout(
                     "AT+CIPDOMAIN=\"api.telegram.org\"",
                     10000
                 );

    if (dns_status != ESP_OK)
    {
        while (1);
    }
		
		/* Initialize Telegram update tracking */

     telegram_status = Telegram_Init();


    /* 12. Continuously process Telegram commands */

    while (1)
    {
        telegram_status = Telegram_ProcessOnce(
                              305,  // Temperature: 30.5 C
                              65,   // Humidity: 65%
                              42,   // Soil moisture: 42%
                              1,    // Pump ON
                              0     // Fan OFF
                          );

        KM_Delay_ms(2000);
    }
}

	