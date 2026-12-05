#include "mux.h"
#include "adc.h"
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "esp_err.h"

#define MUX_CHANNELS 16

// Private component variables
static int select_pins[4];
static int sig_pin;
static uint32_t settling_delay;
static uint16_t mux_values[MUX_CHANNELS];

// Initialize MUX GPIOs and configure ADC pin
void mux_init(int s0, int s1, int s2, int s3,
              int sig, int en, uint32_t settling_us)
{
    // Store GPIO assignments
    select_pins[0] = s0;
    select_pins[1] = s1;
    select_pins[2] = s2;
    select_pins[3] = s3;

    sig_pin = sig;
    settling_delay = settling_us;

    // Configure selection pins as outputs
    for (int i = 0; i < 4; i++)
    {
        ESP_ERROR_CHECK(gpio_reset_pin(select_pins[i]));
        ESP_ERROR_CHECK(gpio_set_direction(
            select_pins[i], GPIO_MODE_OUTPUT));
        ESP_ERROR_CHECK(gpio_set_level(select_pins[i], 0));
    }

    // Configure active-low enable pin, if connected
    if (en != -1)
    {
        ESP_ERROR_CHECK(gpio_reset_pin(en));
        ESP_ERROR_CHECK(gpio_set_direction(en, GPIO_MODE_OUTPUT));
        ESP_ERROR_CHECK(gpio_set_level(en, 0));
    }

    // Configure signal pin using shared ADC component
    adc_configure_pin(sig_pin);
}

// Select one of the 16 MUX channels
void mux_select(uint8_t channel)
{
    ESP_ERROR_CHECK(channel < MUX_CHANNELS
                    ? ESP_OK : ESP_ERR_INVALID_ARG);

    // Extract individual bits of the channel number
    for (int i = 0; i < 4; i++)
    {
        ESP_ERROR_CHECK(gpio_set_level(
            select_pins[i], (channel >> i) & 1));
    }
}

// Select and read an individual channel
uint16_t mux_read(uint8_t channel)
{
    mux_select(channel);

    // Allow analog signal to settle
    esp_rom_delay_us(settling_delay);

    // Read using shared ADC component
    return adc_read(sig_pin);
}

// Scan and store all 16 channels
void mux_scan(void)
{
    for (int i = 0; i < MUX_CHANNELS; i++)
    {
        mux_values[i] = mux_read(i);
    }
}

// Retrieve the last stored channel value
uint16_t mux_get_value(uint8_t channel)
{
    ESP_ERROR_CHECK(channel < MUX_CHANNELS
                    ? ESP_OK : ESP_ERR_INVALID_ARG);

    return mux_values[channel];
}