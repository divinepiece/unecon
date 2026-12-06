#ifndef UNECON_ADC_H
#define UNECON_ADC_H

#include <stdint.h>

// Initialize the shared ADC1 unit.
void adc_init(void);

// Configure a GPIO pin for analog input.
void adc_configure_pin(int gpio);

// Read raw ADC value from a configured GPIO (0-4095).
uint16_t adc_read(int gpio);

#endif // UNECON_ADC_H