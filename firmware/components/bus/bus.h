#ifndef BUS_H
#define BUS_H

#include "driver/i2c.h"
#include "esp_err.h"


void init_i2c_bus(i2c_port_t i2c_num, int sda_io_num, int scl_io_num, uint32_t clk_speed);


#endif 