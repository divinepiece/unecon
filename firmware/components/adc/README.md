# Analog-to-Digital Converter (ADC)

## Overview

The ADC component provides a common interface for reading analog signals on the ESP32.

It manages a shared ADC1 handle, GPIO-to-channel mapping, channel configuration and ADC readings. Other components can use the ADC API without directly interacting with the ESP-IDF ADC driver.

## ADC Configuration

| Parameter | Value |
|---|---|
| ADC unit | ADC1 |
| Mode | Oneshot |
| Resolution | 12-bit |
| Attenuation | `ADC_ATTEN_DB_12` |
| Raw value range | 0–4095 |
| ULP mode | Disabled |

All configured ADC pins use the same resolution and attenuation.

## How It Works

1. Initialize the shared ADC1 unit.
2. Configure the required analog GPIO pins.
3. Read individual pins whenever needed.

The component automatically converts GPIO numbers into ADC channel numbers. Only GPIOs belonging to ADC1 are supported.

## API Reference

### Header File

```c
#include "adc.h"
```

### adc_init()

```c
void adc_init(void);
```

Initializes ADC1 in oneshot mode and stores the ADC handle internally.

Call this function once before configuring or reading any ADC pin.

**Parameters:** None.

**Returns:** Nothing.

### adc_configure_pin()

```c
void adc_configure_pin(int gpio);
```

Configures a GPIO pin for analog input with 12-bit resolution and 12 dB attenuation.

**Parameters**

- `gpio`: ADC1-compatible GPIO number.

**Returns:** Nothing.

Each analog input pin must be configured before reading it.

### adc_read()

```c
uint16_t adc_read(int gpio);
```

Performs a single ADC conversion on the specified GPIO pin.

**Parameters**

- `gpio`: Previously configured ADC1 GPIO number.

**Returns:** Raw ADC value (0–4095).

The returned value is a raw ADC reading, not a voltage measurement.

## Internal Functions

### get_channel()

```c
static adc_channel_t get_channel(int gpio);
```

Converts a GPIO number into its corresponding ADC channel and checks whether it belongs to ADC1.

This function is private to `adc.c` and is used internally by `adc_configure_pin()` and `adc_read()`.

## Internal Variables

| Variable | Purpose |
|---|---|
| `adc_handle` | Stores the shared ADC1 oneshot handle |

The ADC handle is private to `adc.c`.

## Usage Examples

### Initialize the ADC

```c
adc_init();
```

### Configure an Analog Input

```c
adc_configure_pin(34);
```

### Read an Analog Input

```c
uint16_t value = adc_read(34);
```

### Configure Multiple Inputs

```c
adc_init();

adc_configure_pin(34);
adc_configure_pin(35);

uint16_t value1 = adc_read(34);
uint16_t value2 = adc_read(35);
```

All configured pins share the same ADC1 handle.

## Integration with MUX

The MUX component uses the ADC component to configure and read its signal pin.

- `mux_init()` calls `adc_configure_pin()`.
- `mux_read()` calls `adc_read()`.

The ADC component must be initialized before initializing the MUX.

```c
adc_init();
mux_init(s0, s1, s2, s3, sig, en, settling_us);
```

## Error Handling

The component uses `ESP_ERROR_CHECK()` for ADC operations and GPIO validation.

Invalid GPIO numbers, non-ADC1 pins and ADC driver errors trigger the ESP-IDF error handler rather than returning an error code.

## Dependencies

- `esp_adc` — ADC initialization, configuration and acquisition.
