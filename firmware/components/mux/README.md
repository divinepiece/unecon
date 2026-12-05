# Analog Multiplexer (MUX)

## Overview

The MUX component handles 16 analog inputs using a single ESP32 ADC pin.

It takes care of channel selection, ADC configuration, settling delay and storing channel readings. Other components can access these readings through the MUX API without dealing directly with GPIO or ADC drivers.

## Hardware Interface

| Pin | Description |
|---|---|
| S0 | Select bit 0 (LSB) |
| S1 | Select bit 1 |
| S2 | Select bit 2 |
| S3 | Select bit 3 (MSB) |
| SIG | Analog signal connected to ESP32 ADC1 |
| EN | Active-low enable pin (optional) |

All GPIO pins are configurable during initialization.

## ADC Configuration

| Parameter | Value |
|---|---|
| ADC unit | ADC1 |
| Mode | Oneshot |
| Resolution | 12-bit |
| Attenuation | 12 dB |
| Raw value range | 0–4095 |
| Channels | 16 |
| Settling delay | Configurable |

## How It Works

To read a channel, the component:

1. Sets S0–S3 according to the channel number.
2. Waits for the analog signal to settle.
3. Reads the ADC.
4. Returns the raw ADC value.

The component also maintains a private array of 16 values, which is updated whenever `mux_scan()` is called.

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

Initializes the MUX GPIO pins and ADC.

Call this function once before using any other MUX function.

**Parameters**

| Parameter | Description |
|---|---|
| `s0`–`s3` | Channel selection GPIO pins |
| `sig` | ADC1 GPIO connected to SIG |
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

Selects a channel, waits for the settling delay and reads the ADC.

**Parameters**

- `channel`: Channel number (0–15).

**Returns:** Raw ADC value (0–4095).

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

**Returns:** Stored ADC value (0–4095).

Call `mux_scan()` to refresh the stored values. All stored values are initially zero.

## Usage Examples

### Initialize the MUX

```c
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
| `settling_delay` | Stores the settling delay |
| `mux_values[16]` | Stores the last scan |
| `adc_handle` | ADC oneshot handle |
| `adc_channel` | ADC channel connected to SIG |

## Timing

The component does not have a fixed scan frequency. The calling task decides when to scan.

The approximate scan time is:

```
T_scan ≈ 16 × (T_select + T_settle + T_ADC + T_overhead)
```

The actual scan time has not been measured yet.

## Error Handling

The component uses `ESP_ERROR_CHECK()`.

Invalid channel numbers, non-ADC1 signal pins and GPIO or ADC driver errors trigger the ESP-IDF error handler rather than returning an error code.

## Dependencies

- `driver/gpio.h`
- `esp_adc/adc_oneshot.h`
- `esp_rom_sys.h`
- `esp_err.h`

## Current Limitations

- Only one MUX instance is supported.
- ADC1 only.
- Fixed 12-bit ADC resolution.
- No ADC calibration or filtering.
- No deinitialization API.
- Not safe for concurrent access without external synchronization.
- Scan scheduling is handled by the application.

## Status

- Firmware implementation: Complete.
- Hardware testing: Pending.
- Scan frequency measurement: Pending.