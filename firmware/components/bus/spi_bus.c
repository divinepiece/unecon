#include "spi_bus.h"
#include "esp_err.h"

// Initialize SPI bus
void spi_bus_init(spi_host_device_t host,
                  int mosi, int miso, int sclk)
{
    // Configure SPI bus pins
    spi_bus_config_t config = {
        .mosi_io_num = mosi,
        .miso_io_num = miso,
        .sclk_io_num = sclk,

        // Quad SPI pins are not used
        .quadwp_io_num = -1,
        .quadhd_io_num = -1
    };

    // Initialize SPI bus without DMA
    ESP_ERROR_CHECK(spi_bus_initialize(
        host, &config, SPI_DMA_DISABLED));
}