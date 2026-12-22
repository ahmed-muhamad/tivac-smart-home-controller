#include "door.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "inc/hw_memmap.h"
#include "driverlib/pin_map.h"

#define DOOR_SENSOR_PIN GPIO_PIN_4  // PF4

void DoorStatus_Init(void) {
    // Enable the GPIOF peripheral
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);

    // Wait for the GPIOF module to be ready
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}

    // Configure PF4 as an input pin for the door sensor
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, DOOR_SENSOR_PIN);

    // Enable the internal pull-up resistor for PF4 (if the limit switch is active low)
    GPIOPadConfigSet(GPIO_PORTF_BASE, DOOR_SENSOR_PIN, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
}

uint8_t DoorStatus_Read(void) {
    // Read the value of the door sensor pin (PF4)
    // The door is open when the pin is low (active low)
    return (GPIOPinRead(GPIO_PORTF_BASE, DOOR_SENSOR_PIN)) ? 1 : 0;
}
