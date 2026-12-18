//#include "STM32F401RBT6.h"
//#include "SYS_TICK_TIMER.h"
//#include "USART6.h"
//#include "ESP8266.h"

//char esp_response[ESP_BUFFER_SIZE];
//volatile int esp_status = 0;

//static unsigned int rx_index = 0;


///* Initialize ESP8266 interrupt reception */

//void ESP8266_Init(void)
//{
//    rx_index = 0;
//    esp_status = 0;
//    esp_response[0] = '\0';

//    /* Enable USART6 RXNE interrupt */

//    USART6_CR1 |= (1U << 5);

//    /* Enable USART6 interrupt in NVIC
//       USART6 IRQ number = 71
//       NVIC ISER2 bit = 7
//    */

//    NVIC_ISER2 |= (1U << 7);
//}


///* USART6 interrupt handler */

//void USART6_IRQHandler(void)
//{
//    char data;

//    if (USART6_SR & (1U << 5))
//    {
//        data = (char)USART6_DR;

//        if (rx_index < ESP_BUFFER_SIZE - 1)
//        {
//            esp_response[rx_index++] = data;
//            esp_response[rx_index] = '\0';
//        }

//        /* Detect successful response */

//        if (rx_index >= 4 &&
//            esp_response[rx_index - 4] == 'O' &&
//            esp_response[rx_index - 3] == 'K' &&
//            esp_response[rx_index - 2] == '\r' &&
//            esp_response[rx_index - 1] == '\n')
//        {
//            esp_status = ESP_OK;
//        }

//        /* Detect error response */

//        if (rx_index >= 7 &&
//            esp_response[rx_index - 7] == 'E' &&
//            esp_response[rx_index - 6] == 'R' &&
//            esp_response[rx_index - 5] == 'R' &&
//            esp_response[rx_index - 4] == 'O' &&
//            esp_response[rx_index - 3] == 'R')
//        {
//            esp_status = ESP_ERROR;
//        }
//    }
//}


///* Send command and wait for interrupt response */

//int ESP8266_SendCommandTimeout(
//    char *command,
//    unsigned int timeout_ms)
//{
//    unsigned int elapsed = 0;

//    rx_index = 0;
//    esp_response[0] = '\0';
//    esp_status = 0;

//    /* Send AT command */

//    USART6_SendString(command);
//    USART6_SendString("\r\n");

//    /* Wait for interrupt to receive response */

//    while (esp_status == 0 && elapsed < timeout_ms)
//    {
//        KM_Delay_ms(1);
//        elapsed++;
//    }

//    if (esp_status == ESP_OK)
//        return ESP_OK;

//    if (esp_status == ESP_ERROR)
//        return ESP_ERROR;

//    return ESP_TIMEOUT;
//}

#include "STM32F401RBT6.h"
#include "SYS_TICK_TIMER.h"
#include "USART6.h"
#include "ESP8266.h"

#include <stdio.h>
#include <string.h>

char esp_response[ESP_BUFFER_SIZE];

volatile int esp_status = 0;

static volatile unsigned int rx_index = 0;

static volatile int waiting_prompt = 0;
static volatile int waiting_telegram_response = 0;


/* Initialize ESP8266 interrupt reception */

void ESP8266_Init(void)
{
    rx_index = 0;
    esp_status = 0;

    waiting_prompt = 0;
    waiting_telegram_response = 0;

    esp_response[0] = '\0';

    /* Enable USART6 RXNE interrupt */

    USART6_CR1 |= (1U << 5);

    /* Enable USART6 interrupt in NVIC */

    NVIC_ISER2 |= (1U << 7);
}


/* USART6 interrupt handler */

void USART6_IRQHandler(void)
{
    char data;

    if (USART6_SR & (1U << 5))
    {
        data = (char)USART6_DR;

        if (rx_index < ESP_BUFFER_SIZE - 1)
        {
            esp_response[rx_index++] = data;
            esp_response[rx_index] = '\0';
        }
        else
        {
            esp_status = ESP_ERROR;
            return;
        }


        /* Detect CIPSEND prompt */

        if (waiting_prompt && data == '>')
        {
            esp_status = ESP_PROMPT;
        }


        /* Detect completion of Telegram HTTP response */

        if (waiting_telegram_response)
        {
            if (rx_index >= 6 &&
                esp_response[rx_index - 6] == 'C' &&
                esp_response[rx_index - 5] == 'L' &&
                esp_response[rx_index - 4] == 'O' &&
                esp_response[rx_index - 3] == 'S' &&
                esp_response[rx_index - 2] == 'E' &&
                esp_response[rx_index - 1] == 'D')
            {
                if (strstr(esp_response, "\"ok\":true") != NULL)
                {
                    esp_status = ESP_OK;
                }
                else
                {
                    esp_status = ESP_ERROR;
                }
            }
        }


        /* Detect normal AT command responses */

        if (!waiting_prompt && !waiting_telegram_response)
        {
            /* Detect OK */

            if (rx_index >= 4 &&
                esp_response[rx_index - 4] == 'O' &&
                esp_response[rx_index - 3] == 'K' &&
                esp_response[rx_index - 2] == '\r' &&
                esp_response[rx_index - 1] == '\n')
            {
                esp_status = ESP_OK;
            }

            /* Detect ERROR */

            if (rx_index >= 5 &&
                esp_response[rx_index - 5] == 'E' &&
                esp_response[rx_index - 4] == 'R' &&
                esp_response[rx_index - 3] == 'R' &&
                esp_response[rx_index - 2] == 'O' &&
                esp_response[rx_index - 1] == 'R')
            {
                esp_status = ESP_ERROR;
            }

            /* Detect FAIL */

            if (rx_index >= 4 &&
                esp_response[rx_index - 4] == 'F' &&
                esp_response[rx_index - 3] == 'A' &&
                esp_response[rx_index - 2] == 'I' &&
                esp_response[rx_index - 1] == 'L')
            {
                esp_status = ESP_ERROR;
            }
        }
    }
}

/* Send normal AT command */

int ESP8266_SendCommandTimeout(
    char *command,
    unsigned int timeout_ms)
{
    unsigned int elapsed = 0;

    waiting_prompt = 0;
    waiting_telegram_response = 0;

    rx_index = 0;
    esp_response[0] = '\0';
    esp_status = 0;

    USART6_SendString(command);
    USART6_SendString("\r\n");

    while (esp_status == 0 && elapsed < timeout_ms)
    {
        KM_Delay_ms(1);
        elapsed++;
    }

    if (esp_status == ESP_OK)
        return ESP_OK;

    if (esp_status == ESP_ERROR)
        return ESP_ERROR;

    return ESP_TIMEOUT;
}


/* Send HTTPS request to Telegram */

int ESP8266_SendTelegramRequest(
    char *request,
    unsigned int timeout_ms)
{
    unsigned int elapsed = 0;

    char send_command[24];

    int request_length;

    /* Calculate HTTP request length */

    request_length = strlen(request);

    if (request_length <= 0)
        return ESP_ERROR;

    /* Prepare to detect the > prompt */

    rx_index = 0;
    esp_response[0] = '\0';

    esp_status = 0;

    waiting_telegram_response = 0;
    waiting_prompt = 1;

    /* Construct AT+CIPSEND command */

    sprintf(
        send_command,
        "AT+CIPSEND=%d",
        request_length
    );

    /* Send CIPSEND command */

    USART6_SendString(send_command);
    USART6_SendString("\r\n");

    /* Wait for > prompt */

    while (esp_status == 0 && elapsed < 5000)
    {
        KM_Delay_ms(1);
        elapsed++;
    }

    waiting_prompt = 0;

    if (esp_status != ESP_PROMPT)
    {
        return ESP_TIMEOUT;
    }


    /* Prepare to receive Telegram HTTP response */

    rx_index = 0;
    esp_response[0] = '\0';

    esp_status = 0;

    waiting_telegram_response = 1;

    /* Send actual HTTP request */

    USART6_SendString(request);


    /* Wait for Telegram JSON response */

    elapsed = 0;

    while (esp_status == 0 && elapsed < timeout_ms)
    {
        KM_Delay_ms(1);
        elapsed++;
    }

    waiting_telegram_response = 0;

    if (esp_status == ESP_OK)
        return ESP_OK;

    if (esp_status == ESP_ERROR)
        return ESP_ERROR;

    return ESP_TIMEOUT;
}