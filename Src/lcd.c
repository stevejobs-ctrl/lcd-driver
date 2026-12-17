/**
 * @file    lcd.c
 * @brief   HD44780 driver for STM32F103.
 *
 * Wiring: RS = PB0, E = PA0, D4..D7 = PA4..PA7, RW = GND.
 */
#include "lcd.h"
#include "stm32f103xb.h"
#include "systeminit.h"

/* Pin numbers */
#define PIN_RS          0U      /* GPIOB */
#define PIN_EN          0U      /* GPIOA */
#define PIN_D4          4U      /* GPIOA, D4..D7 consecutive */
#define DATA_MASK       (0xFU << PIN_D4)

/* HD44780 commands */
#define CMD_CLEAR           0x01U
#define CMD_ENTRY_INC       0x06U
#define CMD_DISPLAY_ON      0x0CU
#define CMD_SHIFT_LEFT      0x18U
#define CMD_SHIFT_RIGHT     0x1CU
#define CMD_4BIT_2LINE      0x28U
#define CMD_SET_DDRAM       0x80U
#define ROW1_ADDRESS        0x40U

static void gpio_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN;

    /* 2 MHz push-pull outputs (CNF=00, MODE=10) */
    GPIOA->CRL = (GPIOA->CRL & ~0xFFFF000FU) | 0x22220002U;
    GPIOB->CRL = (GPIOB->CRL & ~0x0000000FU) | 0x00000002U;

    GPIOA->BRR = (1U << PIN_EN) | DATA_MASK;
    GPIOB->BRR = (1U << PIN_RS);
}

static void pulse_enable(void)
{
    GPIOA->BSRR = 1U << PIN_EN;
    delay_us(1U);
    GPIOA->BRR = 1U << PIN_EN;
    delay_us(1U);
}

/* Put the low 4 bits of value on D4..D7 and latch them. */
static void write_nibble(uint8_t value)
{
    /* One BSRR write: set bits win over reset bits, so the update is atomic. */
    GPIOA->BSRR = (DATA_MASK << 16U) | (((uint32_t)value & 0xFU) << PIN_D4);
    pulse_enable();
}

static void write_byte(uint8_t value)
{
    write_nibble(value >> 4U);
    write_nibble(value);
    delay_us(50U);              /* standard execution time is about 37 us */
}

static void write_command(uint8_t cmd)
{
    GPIOB->BRR = 1U << PIN_RS;
    write_byte(cmd);
}

void lcd_init(void)
{
    gpio_init();
    delay_ms(50U);              /* power-on settling */

    /* Reset sequence from the HD44780 datasheet, then switch to 4-bit */
    write_nibble(0x3U);
    delay_ms(5U);
    write_nibble(0x3U);
    delay_us(150U);
    write_nibble(0x3U);
    delay_us(150U);
    write_nibble(0x2U);
    delay_us(150U);

    write_command(CMD_4BIT_2LINE);
    write_command(CMD_DISPLAY_ON);
    lcd_clear();
    write_command(CMD_ENTRY_INC);
}

void lcd_clear(void)
{
    write_command(CMD_CLEAR);
    delay_ms(2U);
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    if (row >= LCD_ROWS) {
        return;
    }
    uint8_t base = (row == 0U) ? 0U : ROW1_ADDRESS;
    write_command((uint8_t)(CMD_SET_DDRAM | (base + col)));
}

void lcd_write_char(char c)
{
    GPIOB->BSRR = 1U << PIN_RS;
    write_byte((uint8_t)c);
}

void lcd_write_string(const char *str)
{
    while (*str != '\0') {
        lcd_write_char(*str++);
    }
}

void lcd_scroll_left(void)
{
    write_command(CMD_SHIFT_LEFT);
}

void lcd_scroll_right(void)
{
    write_command(CMD_SHIFT_RIGHT);
}
