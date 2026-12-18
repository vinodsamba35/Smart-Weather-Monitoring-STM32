#include "STM32F401RBT6.h"
#include "USART6.h"

void USART6_Init(void)
{
    /* Enable GPIOC clock */
    RCC_AHB1ENR |= (1U << 2);

    /* Enable USART6 clock */
    RCC_APB2ENR |= (1U << 5);

    /* Configure PC6 and PC7 as Alternate Function */

    GPIOC_MODER &= ~(3U << 12);
    GPIOC_MODER &= ~(3U << 14);

    GPIOC_MODER |= (2U << 12);
    GPIOC_MODER |= (2U << 14);

    /* Select AF8 for PC6 and PC7 */

    GPIOC_AFRL &= ~(0xFU << 24);
    GPIOC_AFRL &= ~(0xFU << 28);

    GPIOC_AFRL |= (8U << 24);
    GPIOC_AFRL |= (8U << 28);

    /* Configure baud rate: 115200 */
    USART6_BRR = 0x008B;

    /* Configure 1 stop bit */
    USART6_CR2 &= ~(3U << 12);

    /* Configure USART6 */

    USART6_CR1 = 0;

    USART6_CR1 |= (1U << 13);  // USART Enable
    USART6_CR1 |= (1U << 3);   // Transmitter Enable
    USART6_CR1 |= (1U << 2);   // Receiver Enable
}


/* Transmit one character */

void USART6_Transmit(char data)
{
    /* Wait until transmit data register is empty */
    while (!(USART6_SR & (1U << 7)));

    USART6_DR = (unsigned char)data;
}


/* Receive one character */

char USART6_Receive(void)
{
    /* Wait until receive data is available */
    while (!(USART6_SR & (1U << 5)));

    return (char)USART6_DR;
}


/* Transmit a complete string */

void USART6_SendString(char *str)
{
    while (*str)
    {
        USART6_Transmit(*str);
        str++;
    }
}