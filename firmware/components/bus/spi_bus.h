#ifndef UNECON_SPI_BUS_H
#define UNECON_SPI_BUS_H

#include "driver/spi_master.h"

// Initialize SPI bus with specified GPIO pins.
void spi_bus_init(spi_host_device_t host,
                  int mosi, int miso, int sclk);

#endif // UNECON_SPI_BUS_H