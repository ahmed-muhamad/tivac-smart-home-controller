#ifndef SWITCH_H
#define SWITCH_H

#include <stdint.h>
#include <stdbool.h>

void Switch_init(void);       // Initialize GPIO for switch sensor
uint8_t Switch_Read(void);    // Read switch status

#endif
