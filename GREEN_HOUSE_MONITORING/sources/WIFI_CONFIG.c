#include "STM32F401RBT6.h"
#include "I2C.h"
#include "SYS_TICK_TIMER.h"
#include "WIFI_CONFIG.h"

#include <string.h>

/* EEPROM Configuration */

#define EEPROM_BASE       0x50

#define MAGIC_ADDRESS     0x00
#define USER_ADDRESS      0x10
#define SSID_ADDRESS      0x30
#define PASS_ADDRESS      0x50

#define USER_SIZE         32
#define SSID_SIZE         32
#define PASS_SIZE         64

#define CONFIG_MAGIC      0xA5

#define EEPROM_PAGE_SIZE  16


/*========================================
       EEPROM WRITE FUNCTION
========================================*/

int EEPROM_WRITE_BYTES(
    unsigned short address,
    unsigned char *data,
    unsigned short length
)
{
    unsigned short count = 0;
    unsigned short remaining;
    unsigned short chunk;
    unsigned short page_remaining;
    unsigned short block_remaining;

    unsigned char device_address;

    while(count < length)
    {
        remaining = length - count;

        /* Select EEPROM memory block */

        device_address = EEPROM_BASE |
                         ((address >> 8) & 0x03);

        /* Remaining bytes in current page */

        page_remaining =
            EEPROM_PAGE_SIZE - (address & 0x0F);

        /* Remaining bytes in current 256-byte block */

        block_remaining = 256 - (address & 0xFF);

        /* Determine write chunk */

        chunk = remaining;

        if(chunk > page_remaining)
            chunk = page_remaining;

        if(chunk > block_remaining)
            chunk = block_remaining;

        /* Write EEPROM */

        if(KM_I2C_Mem_Write(
            device_address,
            address & 0xFF,
            1,
            &data[count],
            chunk
        ) != 1)
        {
            return 0;
        }

        /* Wait for internal EEPROM write cycle */

        KM_Delay_ms(10);

        address += chunk;
        count += chunk;
    }

    return 1;
}


/*========================================
       EEPROM READ FUNCTION
========================================*/

int EEPROM_READ_BYTES(
    unsigned short address,
    unsigned char *data,
    unsigned short length
)
{
    unsigned short count = 0;
    unsigned short remaining;
    unsigned short chunk;
    unsigned short block_remaining;

    unsigned char device_address;

    while(count < length)
    {
        remaining = length - count;

        /* Select EEPROM memory block */

        device_address = EEPROM_BASE |
                         ((address >> 8) & 0x03);

        /* Avoid crossing memory block boundary */

        block_remaining = 256 - (address & 0xFF);

        chunk = remaining;

        if(chunk > EEPROM_PAGE_SIZE)
            chunk = EEPROM_PAGE_SIZE;

        if(chunk > block_remaining)
            chunk = block_remaining;

        /* Read EEPROM */

        if(KM_I2C_Mem_Read(
            device_address,
            address & 0xFF,
            1,
            &data[count],
            chunk
        ) != 1)
        {
            return 0;
        }

        address += chunk;
        count += chunk;
    }

    return 1;
}


/*========================================
       SAVE WIFI CREDENTIALS
========================================*/

int EEPROM_SAVE_CREDENTIALS(
    const char *username,
    const char *ssid,
    const char *password
)
{
    unsigned char magic;

    unsigned char user_data[USER_SIZE] = {0};
    unsigned char ssid_data[SSID_SIZE] = {0};
    unsigned char pass_data[PASS_SIZE] = {0};

    unsigned char verify_user[USER_SIZE] = {0};
    unsigned char verify_ssid[SSID_SIZE] = {0};
    unsigned char verify_pass[PASS_SIZE] = {0};

    /* Check input pointers */

    if(username == 0 || ssid == 0 || password == 0)
        return 0;

    /* Check credential lengths */

    if(strlen(username) >= USER_SIZE)
        return 0;

    if(strlen(ssid) >= SSID_SIZE)
        return 0;

    if(strlen(password) >= PASS_SIZE)
        return 0;

    /*----------------------------------
       STEP 1: Invalidate configuration
    ----------------------------------*/

    magic = 0x00;

    if(!EEPROM_WRITE_BYTES(  MAGIC_ADDRESS,
      
        &magic,
        1
    ))
    {
        return 0;
    }


    /*----------------------------------
       STEP 2: Copy credentials to RAM
    ----------------------------------*/

    strncpy(
        (char *)user_data,
        username,
        USER_SIZE - 1
    );

    strncpy(
        (char *)ssid_data,
        ssid,
        SSID_SIZE - 1
    );

    strncpy(
        (char *)pass_data,
        password,
        PASS_SIZE - 1
    );


    /*----------------------------------
       STEP 3: Write username
    ----------------------------------*/

    if(!EEPROM_WRITE_BYTES(
        USER_ADDRESS,
        user_data,
        USER_SIZE
    ))
    {
        return 0;
    }


    /*----------------------------------
       STEP 4: Write SSID
    ----------------------------------*/

    if(!EEPROM_WRITE_BYTES(
        SSID_ADDRESS,
        ssid_data,
        SSID_SIZE
    ))
    {
        return 0;
    }


    /*----------------------------------
       STEP 5: Write password
    ----------------------------------*/

    if(!EEPROM_WRITE_BYTES(
        PASS_ADDRESS,
        pass_data,
        PASS_SIZE
    ))
    {
        return 0;
    }


    /*----------------------------------
       STEP 6: Read back credentials
    ----------------------------------*/

    if(!EEPROM_READ_BYTES(
        USER_ADDRESS,
        verify_user,
        USER_SIZE
    ))
    {
        return 0;
    }

    if(!EEPROM_READ_BYTES(
        SSID_ADDRESS,
        verify_ssid,
        SSID_SIZE
    ))
    {
        return 0;
    }

    if(!EEPROM_READ_BYTES(
        PASS_ADDRESS,
        verify_pass,
        PASS_SIZE
    ))
    {
        return 0;
    }


    /*----------------------------------
       STEP 7: Compare written and read data
    ----------------------------------*/

    if(memcmp(user_data, verify_user, USER_SIZE) != 0)
        return 0;

    if(memcmp(ssid_data, verify_ssid, SSID_SIZE) != 0)
        return 0;

    if(memcmp(pass_data, verify_pass, PASS_SIZE) != 0)
        return 0;


    /*----------------------------------
       STEP 8: Mark configuration valid
    ----------------------------------*/

    magic = CONFIG_MAGIC;

    if(!EEPROM_WRITE_BYTES(
        MAGIC_ADDRESS,
        &magic,
        1
    ))
    {
        return 0;
    }

    /* Verify magic number */

    magic = 0;

    if(!EEPROM_READ_BYTES(
        MAGIC_ADDRESS,
        &magic,
        1
    ))
    {
        return 0;
    }

    if(magic != CONFIG_MAGIC)
        return 0;

    return 1;
}


/*========================================
       READ WIFI CREDENTIALS
========================================*/

int EEPROM_READ_CREDENTIALS(
    char *username,
    char *ssid,
    char *password
)
{
    unsigned char magic;

    /* Check input pointers */

    if(username == 0 || ssid == 0 || password == 0)
        return 0;

    /*----------------------------------
       STEP 1: Read magic number
    ----------------------------------*/

    if(!EEPROM_READ_BYTES(
        MAGIC_ADDRESS,
        &magic,
        1
    ))
    {
        return 0;
    }

    /*----------------------------------
       STEP 2: Validate configuration
    ----------------------------------*/

    if(magic != CONFIG_MAGIC)
        return 0;


    /*----------------------------------
       STEP 3: Read username
    ----------------------------------*/

    if(!EEPROM_READ_BYTES(
        USER_ADDRESS,
        (unsigned char *)username,
        USER_SIZE
    ))
    {
        return 0;
    }


    /*----------------------------------
       STEP 4: Read SSID
    ----------------------------------*/

    if(!EEPROM_READ_BYTES(
        SSID_ADDRESS,
        (unsigned char *)ssid,
        SSID_SIZE
    ))
    {
        return 0;
    }


    /*----------------------------------
       STEP 5: Read password
    ----------------------------------*/

    if(!EEPROM_READ_BYTES(
        PASS_ADDRESS,
        (unsigned char *)password,
        PASS_SIZE
    ))
    {
        return 0;
    }


    /*----------------------------------
       STEP 6: Add null terminators
    ----------------------------------*/

    username[USER_SIZE - 1] = '\0';
    ssid[SSID_SIZE - 1] = '\0';
    password[PASS_SIZE - 1] = '\0';


    /*----------------------------------
       STEP 7: Return success
    ----------------------------------*/

    return 1;
}