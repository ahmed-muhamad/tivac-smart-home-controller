#ifndef DOOR_STATUS_H
#define DOOR_STATUS_H

#include <stdint.h>
#include <stdbool.h>

void UART_Init(void);
void UART_SendChar(char c);
void UART_SendString(const char *str);
char UART_ReceiveChar(void);

#endif