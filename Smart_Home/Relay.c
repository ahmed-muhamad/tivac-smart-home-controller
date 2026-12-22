#include "Relay.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "inc/hw_memmap.h"

#define LAMP_RELAY_PIN GPIO_PIN_1  // PF1
#define PLUG_RELAY_PIN GPIO_PIN_2  // PF2

void Relay_Init(void) {
  
    // Enable CLK for the GPIOF (SYSCTL_PERIPH_GPIOF is a macro that tells the system we want to enable Port F.)
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF); 
    
    //configures specific pins of Port F as outputs.
    //LAMP_RELAY_PIN and PLUG_RELAY_PIN are defined as [GPIO_PIN_1 (PF1) and GPIO_PIN_2 (PF2)].
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, LAMP_RELAY_PIN | PLUG_RELAY_PIN); 
}


// State of the lamp (1 or 0)
void Relay_Control_Lamp(uint8_t state) {
  
  //writes a value to a pin.
  //If state is 1, it writes LAMP_RELAY_PIN (turning ON the lamp).
  //If state is 0, it writes 0 (turning OFF the lamp).
    GPIOPinWrite(GPIO_PORTF_BASE, LAMP_RELAY_PIN, state ? LAMP_RELAY_PIN : 0);
}

// State of the plug (1 or 0)
void Relay_Control_Plug(uint8_t state) {
    GPIOPinWrite(GPIO_PORTF_BASE, PLUG_RELAY_PIN, state ? PLUG_RELAY_PIN : 0);
}
