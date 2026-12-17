# STM32F103 HD44780 LCD Driver

A small register-level (CMSIS, no HAL) driver for 16x2 HD44780 character LCDs on the **STM32F103C8T6**, using the 4-bit write-only interface.

<img src="docs/images/demo.jpg" alt="LCD on a breadboard showing TEST" width="350">

## Wiring

| LCD pin | Connect to |
| :--- | :--- |
| `VSS` | GND |
| `VDD` | 5 V |
| `V0` | Wiper of a 5 kΩ potentiometer between 5 V and GND (contrast) |
| `RS` | `PB0` |
| `RW` | GND |
| `E` | `PA0` |
| `D4`–`D7` | `PA4`–`PA7` |
| `A` / `K` | 5 V / GND (backlight) |

<img src="docs/images/wiring.jpg" alt="Hand-drawn wiring diagram" width="350">

## Usage

```c
clock_init();               /* 72 MHz from an 8 MHz crystal */
systick_init();             /* needed by the delays */
__enable_irq();
lcd_init();

lcd_set_cursor(1U, 0U);     /* row, column, both from 0 */
lcd_write_string("Hello");
```

| Function | Action |
| :--- | :--- |
| `lcd_init()` | Configure pins and initialise the display |
| `lcd_clear()` | Clear the display |
| `lcd_set_cursor(row, col)` | Move the cursor |
| `lcd_write_char(c)` / `lcd_write_string(s)` | Write text |
| `lcd_scroll_left()` / `lcd_scroll_right()` | Shift the display |

## Build and flash

Needs `arm-none-eabi-gcc`, `make`, OpenOCD, and the headers from [cmsis_device_f1](https://github.com/STMicroelectronics/cmsis_device_f1) and [CMSIS_5](https://github.com/ARM-software/CMSIS_5).

```bash
make CMSIS_DEVICE=path/to/cmsis_device_f1 CMSIS_CORE=path/to/CMSIS_5/CMSIS/Core
make flash
```

## Layout

```text
Inc/       headers
Src/       driver (lcd.c), clock and delays (systeminit.c), demo (main.c)
Startup/   vector table and reset handler
```

## Limitations
- Blocking; fixed delays are used instead of reading the busy flag.
- Pins are fixed at compile time in `Src/lcd.c`.
