#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include "relay.h"
#include "temp.h"
#include "door.h"
#include "Buzzer.h"
#include "switch.h"
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/uart.h"
#include "driverlib/pin_map.h"

#define TEMP_THRESHOLD 30

bool UART_SWITCH = false;
bool PHYSICAL_SWITCH = false;

// Function to toggle the UART signal 
void switch_lamp_UART(void){
  UART_SWITCH = !UART_SWITCH;
}

// Function to toggle the Switch signal
void switch_lamp_PHYSICAL(void){
  PHYSICAL_SWITCH = !PHYSICAL_SWITCH;
}

// Function to toggle the lamp when any of the signals changes,
// Using XOR-ing between the uart signal and the switch signal
void switch_lamp(){
  if(UART_SWITCH ^ PHYSICAL_SWITCH) 
    Relay_Control_Lamp(1);
  else
    Relay_Control_Lamp(0);
}

int main(void) {
    uint8_t doorStatus;    // Door status variable

    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);
    
    Relay_Init();        // Initialize the relay module
    Temp_Init();         // Initialize the Temperature sensor
    DoorStatus_Init();   // Initialize the Limit switch
    UART_Init();         // Initialize the UART
    Buzzer_init();       // Initialize the Buzzer
    Switch_init();       // Initialize the physical switch
    
    
    while (1){
      //////////////////////// UART //////////////////////////
      // UART Buffer capture
      if (UARTCharsAvail(UART0_BASE)){ 
        char c = UART_ReceiveChar();  // Wait for data
        
        // Turn-off lamp uart signal
        if(c == '0'){
          switch_lamp_UART();
          switch_lamp();
        }
        // Turn-on lamp uart signal
        else if (c == '1'){
          switch_lamp_UART();
          switch_lamp();
        }
        // Turn-off the plug
        else if(c == 'a'){
          Relay_Control_Plug(0);
        }
        // Turn-on the plug
        else if (c == 'b'){
          Relay_Control_Plug(1);
        }
      }
      
      
        /////////////////// Physical lamp switch //////////////////
      // Read the physical switch signal
      PHYSICAL_SWITCH = Switch_Read();
      switch_lamp();
      
      //////////////////// Temperature ///////////////////////////
      // Read Temperature
      float temp = Temp_Alarm();
      
      // Form a string to send temperature data to the uart buffer
      char tempStr[20];
      sprintf(tempStr, " temp: %.1f", temp);
      SysCtlDelay(500);
      UART_SendString(tempStr);
      
    
      
      
      /////////////////// Door Limit Switch /////////////////////
      // Read Door Status
      doorStatus = DoorStatus_Read();
      printf("%d\n", doorStatus);

      // Form a string to send door status to the uart buffer
      char doorStr[20];
      if(doorStatus == 1)
        sprintf(doorStr, " door: open");
      else if(doorStatus == 0)
        sprintf(doorStr, " door: closed");
      
      SysCtlDelay(500);
      UART_SendString(doorStr);
  }
}
