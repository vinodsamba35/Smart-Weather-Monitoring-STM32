//#ifndef ESP8266_H
//#define ESP8266_H

//#define ESP_BUFFER_SIZE 256

//#define ESP_OK       1
//#define ESP_ERROR   -1
//#define ESP_TIMEOUT  0

//extern char esp_response[ESP_BUFFER_SIZE];
//extern volatile int esp_status;

//void ESP8266_Init(void);

//int ESP8266_SendCommandTimeout(
//    char *command,
//    unsigned int timeout_ms
//);

//#endif

#ifndef ESP8266_H
#define ESP8266_H

 
#define ESP_BUFFER_SIZE 1024

#define ESP_OK       1
#define ESP_ERROR   -1
#define ESP_TIMEOUT  0
#define ESP_PROMPT   2

extern char esp_response[ESP_BUFFER_SIZE];
extern volatile int esp_status;

void ESP8266_Init(void);

int ESP8266_SendCommandTimeout(
    char *command,
    unsigned int timeout_ms
);

int ESP8266_SendTelegramRequest(
    char *request,
    unsigned int timeout_ms
);

#endif