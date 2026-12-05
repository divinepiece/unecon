#ifndef MUX_H
#define MUX_H

#include <stdint.h>

// Initialize MUX selection pins, enable pin and ADC.
// settling_us: Delay after switching channels (microseconds).
// en = -1 if the enable pin is permanently grounded.
void mux_init(int s0, int s1, int s2, int s3,
              int sig, int en, uint32_t settling_us);

// Select a MUX channel (0-15).
void mux_select(uint8_t channel);

// Select a channel and take a fresh ADC reading.
uint16_t mux_read(uint8_t channel);

// Scan all 16 channels and store their ADC readings.
void mux_scan(void);

// Return the last stored ADC reading of a channel.
uint16_t mux_get_value(uint8_t channel);

#endif // MUX_H