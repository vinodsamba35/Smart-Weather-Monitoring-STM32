#ifndef TELEGRAM_H
#define TELEGRAM_H

int Telegram_Init(void);

int Telegram_SendSensorData(
    int temperature_x10,
    int humidity,
    int soil_moisture,
    int pump_status,
    int fan_status
);

int Telegram_GetUpdates(void);

int Telegram_ProcessOnce(
    int temperature_x10,
    int humidity,
    int soil_moisture,
    int pump_status,
    int fan_status
);

#endif