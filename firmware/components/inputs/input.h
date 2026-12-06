#ifndef UNECON_INPUTS_H
#define UNECON_INPUTS_H

#include <stdint.h>
#include <stdbool.h>

// Processed physical input values
typedef struct
{
    uint16_t joystick[4]; // 0-1023
    uint16_t pot[2];      // 0-1023
    bool navigation[5];   // UP, DOWN, LEFT, RIGHT, CENTER
    bool joystick_sw[2];  // Joystick push buttons
    bool switches[6];     // ON or OFF
} input_state_t;

// Configure four joystick ADC pins
void inputs_init(int lx, int ly, int rx, int ry);

// Acquire and process all control inputs
void inputs_update(void);

// Return the latest processed input state
input_state_t inputs_get_state(void);

#endif // UNECON_INPUTS_H