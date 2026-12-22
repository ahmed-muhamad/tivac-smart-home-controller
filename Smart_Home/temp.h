#ifndef DHT22_H
#define DHT22_H

#include <stdint.h>
#include <stdbool.h>

// Function prototypes
void Temp_Init(void);
float Temp_Read();
float Temp_Alarm();


#endif
