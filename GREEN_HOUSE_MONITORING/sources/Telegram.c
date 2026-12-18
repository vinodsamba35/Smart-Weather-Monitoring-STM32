#include "STM32F401RBT6.h"
#include "SYS_TICK_TIMER.h"
#include "USART6.h"
#include "ESP8266.h"
#include "TELEGRAM.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

/* Telegram EEPROM allocation */

#define TELEGRAM_EEPROM_MAGIC       0x90
#define TELEGRAM_EEPROM_OFFSET      0x91
#define TELEGRAM_EEPROM_CHECKSUM    0x95

#define TELEGRAM_EEPROM_VALID       0xA7

#define TELEGRAM_EEPROM_ADDRESS     0x50

 
/* Telegram configuration */

#define TELEGRAM_BOT_TOKEN  "9276670769:AAFfTXS5XW37vzULBLx8aSA1VGUE0TvTTQs"
#define TELEGRAM_CHAT_ID    "1669367100"

#define AUTHORIZED_CHAT_ID  1669367100UL

/* Telegram update offset */

static unsigned long telegram_next_offset = 0;

static int Telegram_EEPROM_Write(
    unsigned short address,
    unsigned char *data,
    unsigned short length
)
{
    unsigned char device_address;

    device_address = TELEGRAM_EEPROM_ADDRESS |
                     ((address >> 8) & 0x03);

    if (KM_I2C_Mem_Write(
            device_address,
            address & 0xFF,
            1,
            data,
            length
        ) != 1)
    {
        return 0;
    }

    KM_Delay_ms(10);

    return 1;
}

static int Telegram_EEPROM_Read(
    unsigned short address,
    unsigned char *data,
    unsigned short length
)
{
    unsigned char device_address;

    device_address = TELEGRAM_EEPROM_ADDRESS |
                     ((address >> 8) & 0x03);

    if (KM_I2C_Mem_Read(
            device_address,
            address & 0xFF,
            1,
            data,
            length
        ) != 1)
    {
        return 0;
    }

    return 1;
}

static int Telegram_SaveOffset(unsigned long offset)
{
    unsigned char data[5];
    unsigned char invalid = 0x00;
    unsigned char valid = TELEGRAM_EEPROM_VALID;

    /* Convert offset into four bytes */

    data[0] = (unsigned char)(offset);
    data[1] = (unsigned char)(offset >> 8);
    data[2] = (unsigned char)(offset >> 16);
    data[3] = (unsigned char)(offset >> 24);

    /* Calculate checksum */

    data[4] = data[0] ^ data[1] ^
              data[2] ^ data[3] ^ 0x5A;


    /* Invalidate old record */

    if (!Telegram_EEPROM_Write(
            TELEGRAM_EEPROM_MAGIC,
            &invalid,
            1
        ))
    {
        return 0;
    }


    /* Write offset and checksum */

    if (!Telegram_EEPROM_Write(
            TELEGRAM_EEPROM_OFFSET,
            data,
            5
        ))
    {
        return 0;
    }


    /* Mark record valid after successful write */

    if (!Telegram_EEPROM_Write(
            TELEGRAM_EEPROM_MAGIC,
            &valid,
            1
        ))
    {
        return 0;
    }

    return 1;
}

static int Telegram_LoadOffset(void)
{
    unsigned char magic;
    unsigned char data[5];

    unsigned char checksum;

    /* Read validity marker */

    if (!Telegram_EEPROM_Read(
            TELEGRAM_EEPROM_MAGIC,
            &magic,
            1
        ))
    {
        return 0;
    }

    if (magic != TELEGRAM_EEPROM_VALID)
    {
        return 0;
    }


    /* Read offset and checksum */

    if (!Telegram_EEPROM_Read(
            TELEGRAM_EEPROM_OFFSET,
            data,
            5
        ))
    {
        return 0;
    }


    /* Verify checksum */

    checksum = data[0] ^ data[1] ^
               data[2] ^ data[3] ^ 0x5A;

    if (checksum != data[4])
    {
        return 0;
    }


    /* Reconstruct 32-bit offset */

    telegram_next_offset =
          (unsigned long)data[0]
        | ((unsigned long)data[1] << 8)
        | ((unsigned long)data[2] << 16)
        | ((unsigned long)data[3] << 24);

    return 1;
}

static int Telegram_AcknowledgeUpdate(
    unsigned long update_id
)
{
    unsigned long new_offset;

    new_offset = update_id + 1;

    if (!Telegram_SaveOffset(new_offset))
    {
        return 0;
    }

    telegram_next_offset = new_offset;

    return 1;
}


int Telegram_Init(void)
{
    telegram_next_offset = 0;

    if (Telegram_LoadOffset())
    {
        return 1;
    }

    /* No valid previous offset */

    telegram_next_offset = 0;

    return 0;
}


/*--------------------------------------------------
  1. SEND GREENHOUSE SENSOR DATA
--------------------------------------------------*/

int Telegram_SendSensorData(
    int temperature_x10,
    int humidity,
    int soil_moisture,
    int pump_status,
    int fan_status
)
{
    char telegram_request[512];

    int request_length;
    int ssl_status;
    int send_status;


    /* Establish SSL connection */

    ssl_status = ESP8266_SendCommandTimeout(
                     "AT+CIPSTART=\"SSL\",\"api.telegram.org\",443",
                     20000
                 );

    if (ssl_status != ESP_OK)
    {
        return ESP_ERROR;
    }


    /* Construct Telegram HTTPS request */

    request_length = snprintf(
        telegram_request,
        sizeof(telegram_request),

        "GET /bot%s/sendMessage?chat_id=%s&text="
        "GREENHOUSE%%20MONITORING"
        "%%0ATemperature:%%20%d.%d%%20C"
        "%%0AHumidity:%%20%d%%25"
        "%%0ASoil%%20Moisture:%%20%d%%25"
        "%%0APump:%%20%s"
        "%%0AFan:%%20%s"
        " HTTP/1.1\r\n"
        "Host: api.telegram.org\r\n"
        "Connection: close\r\n"
        "\r\n",

        TELEGRAM_BOT_TOKEN,
        TELEGRAM_CHAT_ID,

        temperature_x10 / 10,
        abs(temperature_x10 % 10),

        humidity,
        soil_moisture,

        pump_status ? "ON" : "OFF",
        fan_status ? "ON" : "OFF"
    );


    if (request_length < 0 ||
        request_length >= sizeof(telegram_request))
    {
        return ESP_ERROR;
    }


    /* Send HTTPS request */

    send_status = ESP8266_SendTelegramRequest(
                      telegram_request,
                      15000
                  );

    if (send_status != ESP_OK)
    {
        return send_status;
    }

    return ESP_OK;
}


/*--------------------------------------------------
  2. RETRIEVE TELEGRAM UPDATES
--------------------------------------------------*/

int Telegram_GetUpdates(void)
{
    char telegram_request[512];

    int request_length;
    int ssl_status;
    int send_status;


    /* Establish SSL connection */

    ssl_status = ESP8266_SendCommandTimeout(
                     "AT+CIPSTART=\"SSL\",\"api.telegram.org\",443",
                     20000
                 );

    if (ssl_status != ESP_OK)
    {
        return ESP_ERROR;
    }


    /* Construct getUpdates request */

    request_length = snprintf(
        telegram_request,
        sizeof(telegram_request),

        "GET /bot%s/getUpdates?offset=%lu&limit=1&timeout=0 HTTP/1.1\r\n"
        "Host: api.telegram.org\r\n"
        "Connection: close\r\n"
        "\r\n",

        TELEGRAM_BOT_TOKEN,
        telegram_next_offset
    );


    if (request_length < 0 ||
        request_length >= sizeof(telegram_request))
    {
        return ESP_ERROR;
    }


    /* Send HTTPS request */

    send_status = ESP8266_SendTelegramRequest(
                      telegram_request,
                      15000
                  );

    if (send_status != ESP_OK)
    {
        return ESP_ERROR;
    }

    return ESP_OK;
}


int Telegram_ProcessOnce(
    int temperature_x10,
    int humidity,
    int soil_moisture,
    int pump_status,
    int fan_status
)
{
    char *update_ptr;
    char *chat_ptr;
    char *text_ptr;

    unsigned long received_update_id;
    unsigned long received_chat_id;

    char command[32];

    int response_status;


    /* 1. Retrieve one Telegram update */

    response_status = Telegram_GetUpdates();

    if (response_status != ESP_OK)
    {
        return ESP_ERROR;
    }


    /* 2. Find update_id */

    update_ptr = strstr(
                     esp_response,
                     "\"update_id\":"
                 );

    if (update_ptr == NULL)
    {
        return 0;
    }


    received_update_id = strtoul(
                             update_ptr + 12,
                             NULL,
                             10
                         );


    /* 3. Find chat ID */

    chat_ptr = strstr(
                   update_ptr,
                   "\"chat\":{\"id\":"
               );

    if (chat_ptr == NULL)
    {
        if (!Telegram_AcknowledgeUpdate(received_update_id))
        {
            return ESP_ERROR;
        }

        return 0;
    }


    received_chat_id = strtoul(
                           chat_ptr + 13,
                           NULL,
                           10
                       );


    /* 4. Validate authorized chat ID */

    if (received_chat_id != AUTHORIZED_CHAT_ID)
    {
        if (!Telegram_AcknowledgeUpdate(received_update_id))
        {
            return ESP_ERROR;
        }

        return 0;
    }


    /* 5. Find message text */

    text_ptr = strstr(
                   chat_ptr,
                   "\"text\":\""
               );

    if (text_ptr == NULL)
    {
        if (!Telegram_AcknowledgeUpdate(received_update_id))
        {
            return ESP_ERROR;
        }

        return 0;
    }


    text_ptr += 8;


    /* 6. Extract command */

    if (sscanf(text_ptr, "%31[^\"]", command) != 1)
    {
        if (!Telegram_AcknowledgeUpdate(received_update_id))
        {
            return ESP_ERROR;
        }

        return 0;
    }


    /* 7. Process /data command */

    if (strcmp(command, "/data") == 0)
    {
        response_status = Telegram_SendSensorData(
                              temperature_x10,
                              humidity,
                              soil_moisture,
                              pump_status,
                              fan_status
                          );

        if (response_status != ESP_OK)
        {
            return ESP_ERROR;
        }
    }


    /* 8. Save successfully processed update */

    if (!Telegram_AcknowledgeUpdate(received_update_id))
    {
        return ESP_ERROR;
    }

    return 1;
}