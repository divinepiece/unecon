#include "i2c_bus.h"
#include "esp_err.h"

// Store handles for both I2C controllers
static i2c_master_bus_handle_t bus_handles[2];

// Initialize an I2C bus
void i2c_bus_init(i2c_port_num_t port, int sda, int scl)
{
    // Validate port number
    ESP_ERROR_CHECK((unsigned)port < 2
                    ? ESP_OK : ESP_ERR_INVALID_ARG);

    // Prevent duplicate initialization
    ESP_ERROR_CHECK(!bus_handles[port]
                    ? ESP_OK : ESP_ERR_INVALID_STATE);

    // Configure I2C hardware
    i2c_master_bus_config_t config = {
        .i2c_port = port,
        .sda_io_num = sda,
        .scl_io_num = scl,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true
    };

    // Initialize bus and store its handle
    ESP_ERROR_CHECK(i2c_new_master_bus(
        &config, &bus_handles[port]));
}

// Return the requested bus handle
i2c_master_bus_handle_t i2c_bus_get_handle(i2c_port_num_t port)
{
    ESP_ERROR_CHECK((unsigned)port < 2
                    ? ESP_OK : ESP_ERR_INVALID_ARG);

    ESP_ERROR_CHECK(bus_handles[port]
                    ? ESP_OK : ESP_ERR_INVALID_STATE);

    return bus_handles[port];
}