#ifndef DOOR_STATUS_H
#define DOOR_STATUS_H

#include <stdint.h>
#include <stdbool.h>

void DoorStatus_Init(void);       // Initialize GPIO for door sensor
uint8_t DoorStatus_Read(void);    // Read door status

#endif
