#include "Buzzer.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "inc/hw_memmap.h"
#include "driverlib/pin_map.h"

#define BUZZER_PIN GPIO_PIN_3  // PF3

// Initialize Buzzer
void Buzzer_init(void) {
    // Enable the GPIOF peripheral
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);

    // Wait for the GPIOF module to be ready
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}

    // Configure P as an input pin for the door sensor
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, BUZZER_PIN);
}

// Write a signal to the buzzer
void Buzzer_Write(bool state) {
    GPIOPinWrite(GPIO_PORTF_BASE, BUZZER_PIN, state ? BUZZER_PIN : 0);
}
