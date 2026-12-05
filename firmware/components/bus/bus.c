#include "bus.h"
#include "esp_log.h"
#include "esp_err.h"
#include <stdbool.h>

static const char *TAG = "I2C_BUS";

// Tracks the initialization state for available I2C hardware ports
static bool i2c_initialized[I2C_NUM_MAX] = {false};

void init_i2c_bus(i2c_port_t i2c_num, int sda_io_num, int scl_io_num, uint32_t clk_speed)
{

    // Safety check: Ensure port number is valid for the chip
    if (i2c_num >= I2C_NUM_MAX)
    {
        ESP_LOGE(TAG, "Invalid I2C port number!");
        return;
    }

    // Double Initialization Prevention
    if (i2c_initialized[i2c_num])
    {
        ESP_LOGW(TAG, "I2C Port %d is already initialized. Skipping hardware setup.", i2c_num);
        return;
    }

    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = sda_io_num,
        .scl_io_num = scl_io_num,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = clk_speed,
        .clk_flags = 0,
    };

    ESP_ERROR_CHECK(i2c_param_config(i2c_num, &conf));
    ESP_ERROR_CHECK(i2c_driver_install(i2c_num, conf.mode, 0, 0, 0));

    // Lock this bus port so it cannot be re-initialized by another component
    i2c_initialized[i2c_num] = true;

    ESP_LOGI(TAG, "I2C bus %d initialized successfully on SDA : %d, SCL : %d at %lu Hz",
             i2c_num, sda_io_num, scl_io_num, (unsigned long)clk_speed);
}