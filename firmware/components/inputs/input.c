#include "inputs.h"
#include "adc.h"
#include "mux.h"

#define ADC_THRESHOLD 2048

// MUX channel assignments
#define POT_START         0
#define NAV_START         2
#define SWITCH_START      7
#define JOYSTICK_SW_START 13

// Private component variables
static int joystick_pins[4];
static input_state_t state;

// Individual 8-bit debounce registers
static uint8_t nav_history[5];
static uint8_t sw_history[2];
static uint8_t switch_history[6];

// Initialize the four joystick ADC pins
void inputs_init(int lx, int ly, int rx, int ry)
{
    joystick_pins[0] = lx;
    joystick_pins[1] = ly;
    joystick_pins[2] = rx;
    joystick_pins[3] = ry;

    for (int i = 0; i < 4; i++)
    {
        adc_configure_pin(joystick_pins[i]);
    }
}

// Convert 12-bit ADC value to 10-bit
static uint16_t normalize(uint16_t raw)
{
    return raw >> 2;
}

// Shift-register debouncing for active-low inputs
static bool debounce(uint16_t raw, uint8_t *history,
                     bool previous)
{
    bool pressed = raw < ADC_THRESHOLD;

    *history = (*history << 1) | pressed;

    if (*history == 0xFF)
        return true;

    if (*history == 0x00)
        return false;

    return previous;
}

// Acquire and process all control inputs
void inputs_update(void)
{
    // Read four joystick axes directly from ADC
    for (int i = 0; i < 4; i++)
    {
        state.joystick[i] =
            normalize(adc_read(joystick_pins[i]));
    }

    // Read two auxiliary potentiometers
    for (int i = 0; i < 2; i++)
    {
        state.pot[i] =
            normalize(mux_get_value(POT_START + i));
    }

    // Process five navigation buttons
    for (int i = 0; i < 5; i++)
    {
        state.navigation[i] = debounce(
            mux_get_value(NAV_START + i),
            &nav_history[i],
            state.navigation[i]);
    }

    // Process six SPDT switches
    for (int i = 0; i < 6; i++)
    {
        state.switches[i] = debounce(
            mux_get_value(SWITCH_START + i),
            &switch_history[i],
            state.switches[i]);
    }

    // Process two joystick push buttons
    for (int i = 0; i < 2; i++)
    {
        state.joystick_sw[i] = debounce(
            mux_get_value(JOYSTICK_SW_START + i),
            &sw_history[i],
            state.joystick_sw[i]);
    }
}

// Return a copy of the processed input state
input_state_t inputs_get_state(void)
{
    return state;
}