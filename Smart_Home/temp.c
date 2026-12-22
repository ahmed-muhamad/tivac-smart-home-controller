#include "temp.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/timer.h"
#include "utils/uartstdio.h"


#define DHT_PORT GPIO_PORTC_BASE
#define DHT_PIN GPIO_PIN_7
#define TEMP_THRESHOLD 30.0

#define ALARM_PORT GPIO_PORTA_BASE
#define ALARM_PIN GPIO_PIN_5


// Function to apply delay
void delay_us(uint32_t us) {
    SysCtlDelay((SysCtlClockGet() / 3 / 1000000) * us);
}

// Module Initializations
void Temp_Init(void) {
    // Enabling clk to PortC
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOC);
    // Wait untill enabled
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOC));
    // Define as output to write on pin
    GPIOPinTypeGPIOOutput(DHT_PORT, DHT_PIN);
    GPIOPinWrite(DHT_PORT, DHT_PIN, DHT_PIN);
    
    // Enabling clk to PortA
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    // Wait untill enabled
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA));
    // Define as output to write on pin
    GPIOPinTypeGPIOOutput(ALARM_PORT, ALARM_PIN);
    // Writing the start state of Alarm as 0
    GPIOPinWrite(ALARM_PORT, ALARM_PIN, 0);
}

// Function to read the temperature reading
float Temp_Read(void) {
    uint8_t data[5] = {0};
    int i, j;
    float temp;
    
    // Define pin as output to write on it
    GPIOPinTypeGPIOOutput(DHT_PORT, DHT_PIN);
    // Make the pin low
    GPIOPinWrite(DHT_PORT, DHT_PIN, 0);
    // delay to let MCU send signal &  DHT detect it
    delay_us(18000); 
    // Make the pin high
    GPIOPinWrite(DHT_PORT, DHT_PIN, DHT_PIN); 
    
    delay_us(20); 
    // define pin as input to recive data
    GPIOPinTypeGPIOInput(DHT_PORT, DHT_PIN);
    
    // DHT sends response signal
    while (GPIOPinRead(DHT_PORT, DHT_PIN));   
    while (!GPIOPinRead(DHT_PORT, DHT_PIN));  
    while (GPIOPinRead(DHT_PORT, DHT_PIN));   
    
    // Start data transmission
    // Defining 5-byte of data
    for (i = 0; i < 5; i++) {
        // start capturing bit by bit for each byte
        for (j = 0; j < 8; j++) {
            // Wait untill capturing data
            while (!GPIOPinRead(DHT_PORT, DHT_PIN));  
            // Delay to ensure data is transmited
            delay_us(40);    

            // Check if we read data
            if (GPIOPinRead(DHT_PORT, DHT_PIN)) {   
                // Start filling the array of data (MSP)
                data[i] |= (1 << (7 - j));          
                // wait till data is read
                while (GPIOPinRead(DHT_PORT, DHT_PIN)); 
            }
        }
    }

    // Check that data is transmited correctly by (checksum)
    if ((data[0] + data[1] + data[2] + data[3]) != data[4]) {
        return -1.1;
    }
    else{
      // Calculating the Temp value by dividing the by 10 to convert to float
      temp = data[2] + data[3] * 0.1;
      printf("Temperature: %.1f°C\n", temp); 
    }
    return temp;
}

// Function to check the temperature threshold
float Temp_Alarm(void) {
        float temp = Temp_Read();
        // If the temperature is high, Alarm beeps
        if (temp > TEMP_THRESHOLD) {
            GPIOPinWrite(ALARM_PORT, ALARM_PIN, ALARM_PIN);
        } else {
            GPIOPinWrite(ALARM_PORT, ALARM_PIN, 0);
        }
        return temp;
}
