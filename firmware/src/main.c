#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lvgl.h"
#include "bus.h"
#include "oled.h"

#define I2C_PORT_0 I2C_NUM_0
#define I2C_PORT_1 I2C_NUM_1
#define I2C_0_SDA_PIN 21
#define I2C_0_SCL_PIN 22
#define I2C_1_SDA_PIN 18
#define I2C_1_SCL_PIN 19
#define I2C_FREQ 400000

// Custom tick function so LVGL knows how much time has passed
uint32_t custom_tick_get(void)
{
    return xTaskGetTickCount() * portTICK_PERIOD_MS;
}

// Universal Flush Callback - Handles both screens dynamically
void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    // Retrieve which I2C port this display is assigned to
    i2c_port_t port = (i2c_port_t)lv_display_get_user_data(disp);
    uint8_t page_buffer[128];

    for (uint8_t page = 0; page < 8; page++)
    {
        for (uint8_t col = 0; col < 128; col++)
        {
            uint8_t page_byte = 0;
            for (uint8_t y = 0; y < 8; y++)
            {
                uint8_t abs_y = (page * 8) + y;
                uint16_t map_idx = (abs_y * 128) + col;

                // If pixel is bright, turn on the OLED bit
                if (px_map[map_idx] > 128)
                {
                    page_byte |= (1 << y);
                }
            }
            page_buffer[col] = page_byte;
        }
        // Send data to the correct screen port
        oled_draw_row(port, page, 0, page_buffer, 128);
    }

    lv_display_flush_ready(disp);
}

void app_main(void)
{
    // 1. Initialize Hardware (Port 0 commented out until physically connected)
    // init_i2c_bus(I2C_PORT_0, I2C_0_SDA_PIN, I2C_0_SCL_PIN, I2C_FREQ);
    init_i2c_bus(I2C_PORT_1, I2C_1_SDA_PIN, I2C_1_SCL_PIN, I2C_FREQ);

    // init_oled(I2C_PORT_0);
    // oled_clear(I2C_PORT_0);
    init_oled(I2C_PORT_1);
    oled_clear(I2C_PORT_1);

    // 2. Initialize LVGL 9 Core & Timer
    lv_init();
    lv_tick_set_cb(custom_tick_get);

    // --- 3. SETUP RIGHT SCREEN (PORT 1) ---
    lv_display_t *disp_right = lv_display_create(128, 64);
    lv_display_set_color_format(disp_right, LV_COLOR_FORMAT_L8);

    // Pass I2C_PORT_1 into the display object so the flush callback can read it
    lv_display_set_user_data(disp_right, (void *)I2C_PORT_1);

    static uint8_t draw_buf_right[8192];
    lv_display_set_buffers(disp_right, draw_buf_right, NULL, sizeof(draw_buf_right), LV_DISPLAY_RENDER_MODE_FULL);
    lv_display_set_flush_cb(disp_right, my_disp_flush);

    // Set Base Theme Colors
    lv_obj_set_style_bg_color(lv_screen_active(), lv_color_black(), 0);
    lv_obj_set_style_text_color(lv_screen_active(), lv_color_white(), 0);

    // Draw Right Screen UI
    lv_obj_t *label_right = lv_label_create(lv_screen_active());
    lv_label_set_text(label_right, "hsbdfhyabshaghoafhugv");
    lv_obj_align(label_right, LV_ALIGN_CENTER, 0, 0);

    lv_obj_t *bar_right = lv_bar_create(lv_screen_active());
    lv_obj_set_size(bar_right, 50, 10);

    lv_obj_align(bar_right, LV_ALIGN_CENTER, 0, 10);
    lv_bar_set_value(bar_right, 20, LV_ANIM_OFF);

    // 4. FreeRTOS Main Loop
    while (1)
    {
        lv_timer_handler();
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}