#ifndef UNECON_I2C_BUS_H
#define UNECON_I2C_BUS_H

#include "driver/i2c_master.h"

// Initialize an I2C bus with specified GPIO pins.
void i2c_bus_init(i2c_port_num_t port, int sda, int scl);

// Return the handle of an initialized I2C bus.
i2c_master_bus_handle_t i2c_bus_get_handle(i2c_port_num_t port);

#endif // UNECON_I2C_BUS_H