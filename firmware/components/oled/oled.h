#ifndef OLED_H
#define OLED_H

#include "driver/i2c.h"

void init_oled(i2c_port_t i2c_num);
void oled_draw_row(i2c_port_t i2c_num, uint8_t page, uint8_t start_col, uint8_t *data, uint8_t num_cols);
void oled_clear(i2c_port_t i2c_num);

#endif