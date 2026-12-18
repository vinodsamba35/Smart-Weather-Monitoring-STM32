#ifndef DHT22_H
#define DHT22_H

#include <stdint.h>

typedef struct
{
    int16_t temperature_x10;

    uint16_t humidity_x10;

} DHT22_Data;


/*
   Return values:

   1 = Successful reading
   2 = Sensor response LOW timeout
   3 = Sensor response HIGH timeout
   4 = Sensor response end timeout
   5 = Data bit timeout
   6 = Checksum error
*/

void DHT22_INIT(void);

uint8_t DHT22_READ(DHT22_Data *data);

#endif
 