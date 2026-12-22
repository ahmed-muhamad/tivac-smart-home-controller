#include "UART.h"
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/uart.h"
#include "driverlib/pin_map.h"

void UART_Init(void) {
    // Enable Port-A peripheral
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    // Enable the UART 0 peripheral
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);

    // Configure GPIO pins for UART
    GPIOPinConfigure(GPIO_PA0_U0RX);    // Receiver 
    GPIOPinConfigure(GPIO_PA1_U0TX);    // Transmitter
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);

    // Configure UART clock
    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600, 
                        (UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE));

    // Enable UART
    UARTEnable(UART0_BASE);
}

// Send a character to the UART buffer
void UART_SendChar(char c) {
    UARTCharPut(UART0_BASE, c);
}

// Send a string of characters to the UART buffer
void UART_SendString(const char *str) {
    while (*str) {
        UARTCharPut(UART0_BASE, *(str++));
    }
}

//Receive a character from UART buffer
char UART_ReceiveChar(void) {
    return UARTCharGet(UART0_BASE);
}