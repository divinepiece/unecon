#include "oled.h"
#include "esp_log.h"
#include "esp_err.h"

static const char *TAG = "OLED";
#define OLED_I2C_ADDRESS 0x3C

// Internal helper function to send a command byte to the OLED
static void oled_send_cmd(i2c_port_t i2c_num, uint8_t cmd)
{
    i2c_cmd_handle_t handle = i2c_cmd_link_create();
    i2c_master_start(handle);
    i2c_master_write_byte(handle, (OLED_I2C_ADDRESS << 1) | I2C_MASTER_WRITE, true);

    // 0x00 indicates the next byte is a command, not pixel data
    i2c_master_write_byte(handle, 0x00, true);
    i2c_master_write_byte(handle, cmd, true);

    i2c_master_stop(handle);

    // Execute the command queue
    ESP_ERROR_CHECK(i2c_master_cmd_begin(i2c_num, handle, 1000 / portTICK_PERIOD_MS));
    i2c_cmd_link_delete(handle);
}

void init_oled(i2c_port_t i2c_num)
{
    // Basic SSD1306 startup sequence
    uint8_t init_cmds[] = {
        0xAE,       // Display OFF
        0x20, 0x00, // Set Memory Addressing Mode to Horizontal
        0x8D, 0x14, // Enable charge pump (Required to actually turn the screen on)
        0xA1,       // Set Segment Re-map (flips horizontally)
        0xC8,       // Set COM Output Scan Direction (flips vertically)
        0x81, 0xCF, // Set contrast
        0xAF        // Display ON
    };

    for (int i = 0; i < sizeof(init_cmds); i++)
    {
        oled_send_cmd(i2c_num, init_cmds[i]);
    }

    ESP_LOGI(TAG, "SSD1306 OLED initialized successfully on I2C Port %d", i2c_num);
}
// Internal helper to move the drawing cursor to a specific row and column
static void oled_set_cursor(i2c_port_t i2c_num, uint8_t page, uint8_t col)
{
    oled_send_cmd(i2c_num, 0xB0 | (page & 0x07));       // Set Page (Row 0 to 7)
    oled_send_cmd(i2c_num, 0x00 | (col & 0x0F));        // Set lower column nibble
    oled_send_cmd(i2c_num, 0x10 | ((col >> 4) & 0x0F)); // Set upper column nibble
}

// Draws a custom horizontal row (page) of data.
// page: 0 to 7 (vertical position)
// start_col: 0 to 127 (horizontal starting point)
// num_cols: How many columns wide the array is
void oled_draw_row(i2c_port_t i2c_num, uint8_t page, uint8_t start_col, uint8_t *data, uint8_t num_cols)
{
    // Safety check so we don't draw outside the screen memory
    if (page > 7 || start_col > 127 || num_cols == 0)
        return;
    if (start_col + num_cols > 128)
        num_cols = 128 - start_col;

    // 1. Set bounding box: Lock to 1 page (row), span across requested columns
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (OLED_I2C_ADDRESS << 1) | I2C_MASTER_WRITE, true);

    i2c_master_write_byte(cmd, 0x00, true);

    i2c_master_write_byte(cmd, 0x21, true); // Column Address
    i2c_master_write_byte(cmd, start_col, true);
    i2c_master_write_byte(cmd, start_col + num_cols - 1, true);

    i2c_master_write_byte(cmd, 0x22, true); // Page Address
    i2c_master_write_byte(cmd, page, true);
    i2c_master_write_byte(cmd, page, true);

    i2c_master_stop(cmd);
    ESP_ERROR_CHECK(i2c_master_cmd_begin(i2c_num, cmd, 1000 / portTICK_PERIOD_MS));
    i2c_cmd_link_delete(cmd);

    // 2. Blast the array horizontally across the screen
    cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (OLED_I2C_ADDRESS << 1) | I2C_MASTER_WRITE, true);

    i2c_master_write_byte(cmd, 0x40, true);
    i2c_master_write(cmd, data, num_cols, true);

    i2c_master_stop(cmd);
    ESP_ERROR_CHECK(i2c_master_cmd_begin(i2c_num, cmd, 1000 / portTICK_PERIOD_MS));
    i2c_cmd_link_delete(cmd);
}
void oled_clear(i2c_port_t i2c_num)
{
    // 1. Set the bounding box to the maximum screen size (128x64 max resolution)
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (OLED_I2C_ADDRESS << 1) | I2C_MASTER_WRITE, true);

    i2c_master_write_byte(cmd, 0x00, true); // Command stream

    i2c_master_write_byte(cmd, 0x21, true); // Column Address
    i2c_master_write_byte(cmd, 0, true);    // Start Column 0
    i2c_master_write_byte(cmd, 127, true);  // End Column 127

    i2c_master_write_byte(cmd, 0x22, true); // Page Address
    i2c_master_write_byte(cmd, 0, true);    // Start Page 0
    i2c_master_write_byte(cmd, 7, true);    // End Page 7 (Covers both 32 & 64 height screens)

    i2c_master_stop(cmd);
    ESP_ERROR_CHECK(i2c_master_cmd_begin(i2c_num, cmd, 1000 / portTICK_PERIOD_MS));
    i2c_cmd_link_delete(cmd);

    // 2. Create an array of 128 blank pixels
    uint8_t zero_buffer[128] = {0};

    // 3. Send the blank row 8 times to clear all pages
    for (int i = 0; i < 8; i++)
    {
        cmd = i2c_cmd_link_create();
        i2c_master_start(cmd);
        i2c_master_write_byte(cmd, (OLED_I2C_ADDRESS << 1) | I2C_MASTER_WRITE, true);

        i2c_master_write_byte(cmd, 0x40, true); // Data stream
        i2c_master_write(cmd, zero_buffer, 128, true);

        i2c_master_stop(cmd);
        ESP_ERROR_CHECK(i2c_master_cmd_begin(i2c_num, cmd, 1000 / portTICK_PERIOD_MS));
        i2c_cmd_link_delete(cmd);
    }
}
