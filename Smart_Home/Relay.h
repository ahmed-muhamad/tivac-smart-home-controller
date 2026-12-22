#ifndef RELAY_H
#define RELAY_H

#include <stdint.h>
#include <stdbool.h>

void Relay_Init(void);                  // Initialize relay pins
void Relay_Control_Lamp(uint8_t state); // Turn lamp ON/OFF
void Relay_Control_Plug(uint8_t state); // Turn plug ON/OFF

#endif
