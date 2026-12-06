# Communication Bus

## Overview

The bus component handles the initialization of I2C and SPI buses on the ESP32.

Other components can use these buses without managing the ESP-IDF bus initialization themselves.

## Component Structure

```text
bus/
├── CMakeLists.txt
├── i2c_bus.h
├── i2c_bus.c
├── spi_bus.h
└── spi_bus.c
```

## I2C Bus

The I2C interface supports both ESP32 I2C controllers. Each bus handle is stored internally and can be accessed by other components.

### Configuration

| Parameter           | Value                 |
| ------------------- | --------------------- |
| Mode                | Master                |
| Supported ports     | 0 and 1               |
| Clock source        | Default               |
| Internal pull-up    | Enabled               |
| Glitch ignore count | 7                     |
| GPIO assignment     | Configurable          |
| Clock frequency     | Configured per device |

### Hardware Interface

| Pin | Description  |
| --- | ------------ |
| SDA | Serial data  |
| SCL | Serial clock |

### API Reference

**Header file**

```c
#include "i2c_bus.h"
```

#### i2c_bus_init()

```c
void i2c_bus_init(i2c_port_num_t port, int sda, int scl);
```

Initializes an I2C master bus and stores its handle internally.

**Parameters**

| Parameter | Description                    |
| --------- | ------------------------------ |
| `port`    | I2C controller number (0 or 1) |
| `sda`     | Serial data GPIO               |
| `scl`     | Serial clock GPIO              |

**Returns:** Nothing.

Each I2C port must be initialized only once.

#### i2c_bus_get_handle()

```c
i2c_master_bus_handle_t i2c_bus_get_handle(i2c_port_num_t port);
```

Returns the handle of an initialized I2C bus. Other components can use this handle to register and communicate with I2C devices.

**Parameters**

- `port`: I2C controller number (0 or 1).

**Returns:** I2C master bus handle.

The requested bus must be initialized before calling this function.

### Internal Variables

| Variable         | Purpose                                 |
| ---------------- | --------------------------------------- |
| `bus_handles[2]` | Stores handles for both I2C controllers |

### Usage Examples

**Initialize an I2C bus**

```c
i2c_bus_init(I2C_NUM_0, 21, 22);
```

**Get the bus handle**

```c
i2c_master_bus_handle_t handle =
    i2c_bus_get_handle(I2C_NUM_0);
```

**Initialize both I2C buses**

```c
i2c_bus_init(I2C_NUM_0, sda0, scl0);
i2c_bus_init(I2C_NUM_1, sda1, scl1);
```

###

## SPI Bus

The SPI interface initializes an SPI bus for use by external devices.

GPIO assignments and the SPI host are specified during initialization. Device-specific settings are handled separately by the device driver.

### Configuration

| Parameter       | Value        |
| --------------- | ------------ |
| Mode            | Master       |
| SPI host        | Configurable |
| DMA             | Disabled     |
| Quad SPI        | Disabled     |
| GPIO assignment | Configurable |

### Hardware Interface

| Pin  | Description                |
| ---- | -------------------------- |
| MOSI | Master output, slave input |
| MISO | Master input, slave output |
| SCLK | Serial clock               |

Chip select (CS) is configured separately for each SPI device.

### API Reference

**Header file**

```c
#include "spi_bus.h"
```

#### spi_bus_init()

```c
void spi_bus_init(spi_host_device_t host,
                  int mosi, int miso, int sclk);
```

Initializes the specified SPI host with the supplied GPIO pins.

**Parameters**

| Parameter | Description       |
| --------- | ----------------- |
| `host`    | SPI host device   |
| `mosi`    | MOSI GPIO         |
| `miso`    | MISO GPIO         |
| `sclk`    | Serial clock GPIO |

**Returns:** Nothing.

Initialize the bus before registering any SPI devices.

### Usage Example

```c
spi_bus_init(SPI2_HOST, mosi, miso, sclk);
```

## Error Handling

Both interfaces use `ESP_ERROR_CHECK()`.

I2C checks for invalid port numbers, duplicate initialization and requests for uninitialized bus handles.

SPI initialization errors are handled by the ESP-IDF driver.

Errors trigger the ESP-IDF error handler rather than returning an error code.

## Dependencies

- `esp_driver_i2c` — I2C bus management.
- `esp_driver_spi` — SPI bus management.
