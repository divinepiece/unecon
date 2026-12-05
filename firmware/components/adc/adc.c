#include "adc.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_err.h"

// Shared ADC1 handle
static adc_oneshot_unit_handle_t adc_handle;

// Initialize ADC1 in oneshot mode
void adc_init(void)
{
    adc_oneshot_unit_init_cfg_t config = {
        .unit_id = ADC_UNIT_1,
        .ulp_mode = ADC_ULP_MODE_DISABLE
    };

    ESP_ERROR_CHECK(adc_oneshot_new_unit(
        &config, &adc_handle));
}

// Convert GPIO number into ADC channel
static adc_channel_t get_channel(int gpio)
{
    adc_unit_t unit;
    adc_channel_t channel;

    ESP_ERROR_CHECK(adc_oneshot_io_to_channel(
        gpio, &unit, &channel));

    // Ensure GPIO belongs to ADC1
    ESP_ERROR_CHECK(unit == ADC_UNIT_1
                    ? ESP_OK : ESP_ERR_INVALID_ARG);

    return channel;
}

// Configure an individual ADC pin
void adc_configure_pin(int gpio)
{
    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_12,
        .atten = ADC_ATTEN_DB_12
    };

    ESP_ERROR_CHECK(adc_oneshot_config_channel(
        adc_handle, get_channel(gpio), &config));
}

// Read raw ADC value from a GPIO
uint16_t adc_read(int gpio)
{
    int raw_value;

    ESP_ERROR_CHECK(adc_oneshot_read(
        adc_handle, get_channel(gpio), &raw_value));

    return (uint16_t)raw_value;
}