#ifndef USART6_H
#define USART6_H

void USART6_Init(void);
void USART6_Transmit(char data);
char USART6_Receive(void);
void USART6_SendString(char *str);

#endif