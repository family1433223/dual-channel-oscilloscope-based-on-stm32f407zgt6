# Dual-channel Oscilloscope Based on STM32F407ZGT6

## Overview

This project is a simple dual-channel oscilloscope prototype built around the `STM32F407ZGT6`.
It uses `ADC1 + DMA` for continuous dual-channel sampling and drives an `ST7789` LCD over `SPI2`
to display waveforms in real time.

The repository contains a rebuilt and compilable `Keil MDK-ARM` project, together with supporting
hardware notes and input protection documentation.

## Current Features

- Dual-channel sampling on `PA0` and `PA1`
- Continuous conversion using `ADC1 + DMA`
- Software split of interleaved DMA samples into two channel buffers
- Real-time waveform drawing on a `240 x 320` `ST7789` LCD
- Grid rendering and two-channel waveform display
- Keil project ready for `STM32F407ZGT6`

## Project Structure

```text
Project/STM32F407ZGT6-Oscilloscope/
+- Application/
|  +- Inc/        # Application headers
|  `- Src/        # Main logic, ADC processing, LCD drawing
+- Drivers/
|  +- CMSIS/      # CMSIS core and device files
|  `- STM32F4xx_HAL_Driver/
+- MDK-ARM/       # Keil project files
`- Supporting project notes and hardware protection documents
```

## Hardware Configuration

### ADC Inputs

- `PA0`: Channel 1 input
- `PA1`: Channel 2 input

### LCD Interface

- `SPI2_SCK`: `PB13`
- `SPI2_MOSI`: `PB15`
- `LCD_CS`: `PB12`
- `LCD_DC`: `PC0`
- `LCD_RST`: `PC1`
- `LCD_BL`: `PC2`

### Display Parameters

- Controller: `ST7789`
- Resolution: `240 x 320`

## Software Notes

The current firmware logic is straightforward:

1. Initialize `HAL`, clock, GPIO, SPI, ADC, and LCD
2. Start continuous `ADC1 DMA` sampling
3. Split interleaved samples into `adc_buffer_ch1[]` and `adc_buffer_ch2[]`
4. Redraw the grid and both waveforms when a frame is ready

Relevant constants:

- `ADC_BUF_SIZE = 512`
- `ADC_DMA_BUF_SIZE = 1024`
- `ADC_REFERENCE_VOLTAGE = 3.3V`
- `ADC_MAX_INPUT_VOLTAGE = 12V`

## Build Environment

Verified environment:

- `Keil MDK`
- `ARM Compiler 5.06 update 5`
- `STM32F4xx_DFP 2.17.0`

Open the project in Keil:

```text
F:\trae\stm32f407kaifa\Project\STM32F407ZGT6-Oscilloscope\MDK-ARM\STM32F407ZGT6-Oscilloscope.uvprojx
```

Command-line build example:

```powershell
C:\Keil_v5\UV4\uVision.com -b F:\trae\stm32f407kaifa\Project\STM32F407ZGT6-Oscilloscope\MDK-ARM\STM32F407ZGT6-Oscilloscope.uvprojx
```

## Hardware Protection

This repository also includes input protection notes for a `0~12V` single-ended signal front end.
The recommended protection idea includes:

- Resistor divider
- ADC series current-limiting resistor
- External clamp diodes
- ESD/TVS protection
- Optional small compensation capacitor

Additional hardware notes and BOM documents are included in:

```text
Project/STM32F407ZGT6-Oscilloscope/
```

## Current Limitations

- This is still a prototype-level oscilloscope project
- LCD pin definitions should be checked against the actual board wiring
- Input protection is documented, but hardware implementation must still be validated on the real board
- Sampling speed, trigger functions, timebase, scaling, and measurement features are not yet fully developed
- The included Chinese documentation appears to have encoding issues in some environments

## Suggested Next Steps

- Verify actual LCD and ADC wiring on hardware
- Test LCD initialization and waveform rendering on the board
- Measure real sampling performance
- Improve trigger, scaling, and timebase features
- Refine the analog front-end for better bandwidth and robustness

## License and Disclaimer

This project is provided for learning, academic study, and personal research only.
Commercial use is not permitted.

See [LICENSE](./LICENSE) for the full disclaimer and usage restrictions.
