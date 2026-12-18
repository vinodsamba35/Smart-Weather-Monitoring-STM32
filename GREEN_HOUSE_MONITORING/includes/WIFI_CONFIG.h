#ifndef WIFI_CONFIG_H
#define WIFI_CONFIG_H

int EEPROM_SAVE_CREDENTIALS(
    const char *username,
    const char *ssid,
    const char *password
);

int EEPROM_READ_CREDENTIALS(
    char *username,
    char *ssid,
    char *password
);

#endif