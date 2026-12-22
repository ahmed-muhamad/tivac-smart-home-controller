#include "switch.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "inc/hw_memmap.h"
#include "driverlib/pin_map.h"

#define SWITCH_PIN GPIO_PIN_3 // PF3

void Switch_init(void) {
    // Enable the GPIOF peripheral
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);

    // Wait for the GPIOF module to be ready
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}

    // Configure PF3 as an input pin for the switch
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, SWITCH_PIN);

    // Enable the internal pull-up resistor for PF3 (if the limit switch is active low)
    GPIOPadConfigSet(GPIO_PORTF_BASE, SWITCH_PIN, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
}

uint8_t Switch_Read(void) {
    // Read the value of the Limit switch pin (PF3) (0 or 1)
    return (GPIOPinRead(GPIO_PORTF_BASE, SWITCH_PIN)) ? 1 : 0;
}
