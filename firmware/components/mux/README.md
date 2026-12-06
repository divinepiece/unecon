# Analog Multiplexer (MUX)

## Overview

The MUX component handles 16 analog inputs using a single ESP32 ADC pin.

It manages channel selection, settling delay and storage of channel readings. ADC configuration and acquisition are handled by the shared `adc` component.

## Hardware Interface

| Pin | Description |
|---|---|
| S0 | Select bit 0 (LSB) |
| S1 | Select bit 1 |
| S2 | Select bit 2 |
| S3 | Select bit 3 (MSB) |
| SIG | Analog signal connected to an ADC1 GPIO |
| EN | Active-low enable pin (optional) |

All GPIO pins are configurable during initialization.

## How It Works

To read a channel, the component:

1. Sets S0–S3 according to the channel number.
2. Waits for the analog signal to settle.
3. Reads the signal using `adc_read()`.
4. Returns the raw ADC value.

The component maintains a private array of 16 values, which is updated whenever `mux_scan()` is called.

## API Reference

### Header File

```c
#include "mux.h"
```

### mux_init()

```c
void mux_init(int s0, int s1, int s2, int s3,
              int sig, int en, uint32_t settling_us);
```

Initializes the MUX GPIO pins and configures the signal pin using the shared ADC component.

The ADC component must be initialized before calling this function.

**Parameters**

| Parameter | Description |
|---|---|
| `s0`–`s3` | Channel selection GPIO pins |
| `sig` | ADC GPIO connected to SIG |
| `en` | Enable GPIO. Pass `-1` if externally controlled |
| `settling_us` | Settling delay in microseconds |

**Returns:** Nothing.

### mux_select()

```c
void mux_select(uint8_t channel);
```

Selects a MUX channel by setting S0–S3.

**Parameters**

- `channel`: Channel number (0–15).

**Returns:** Nothing.

This function only selects the channel. It does not wait for the signal to settle or read the ADC.

### mux_read()

```c
uint16_t mux_read(uint8_t channel);
```

Selects a channel, waits for the settling delay and reads the signal using the ADC component.

**Parameters**

- `channel`: Channel number (0–15).

**Returns:** Raw ADC value.

This function does not update the stored channel values.

### mux_scan()

```c
void mux_scan(void);
```

Reads all 16 channels sequentially and stores their values in the internal array.

**Returns:** Nothing.

This is a blocking function. It returns once all channels have been read.

### mux_get_value()

```c
uint16_t mux_get_value(uint8_t channel);
```

Returns the last stored value of a channel without reading the ADC again.

**Parameters**

- `channel`: Channel number (0–15).

**Returns:** Stored ADC value.

Call `mux_scan()` to refresh the stored values. All stored values are initially zero.

## Usage Examples

### Initialization

```c
#include "adc.h"
#include "mux.h"

adc_init();
mux_init(s0, s1, s2, s3, sig, en, settling_us);
```

### Read a Single Channel

```c
uint16_t value = mux_read(3);
```

### Read All Channels

```c
mux_scan();

for (uint8_t i = 0; i < 16; i++)
{
    uint16_t value = mux_get_value(i);
}
```

## Internal Variables

All internal variables are private to `mux.c`.

| Variable | Purpose |
|---|---|
| `select_pins[4]` | Stores selection GPIO numbers |
| `sig_pin` | Stores the ADC signal GPIO |
| `settling_delay` | Stores the settling delay |
| `mux_values[16]` | Stores the channel readings |

## Timing

The component does not have a fixed scan frequency. The calling task decides when to scan.

The approximate scan time is:

```
T_scan ≈ 16 × (T_select + T_settle + T_ADC + T_overhead)
```

## Error Handling

The component uses `ESP_ERROR_CHECK()` for GPIO operations and channel validation.

Invalid channel numbers and GPIO driver errors trigger the ESP-IDF error handler.

ADC-related error handling is managed by the ADC component.

## Dependencies

- `adc` — Analog pin configuration and acquisition.
- `esp_driver_gpio` — GPIO configuration and control.
