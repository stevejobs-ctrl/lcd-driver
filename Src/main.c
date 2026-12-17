/**
 * @file    main.c
 * @brief   Demo: scroll a message across a 16x2 LCD.
 */
#include "lcd.h"
#include "systeminit.h"
#include "stm32f103xb.h"

#define SCROLL_PERIOD_MS 500U

int main(void)
{
    clock_init();
    systick_init();
    __enable_irq();
    lcd_init();

    lcd_set_cursor(0U, 0U);
    lcd_write_string("WELCOME TO :OMOLLO'S LAB");

    while (1) {
        delay_ms(SCROLL_PERIOD_MS);
        lcd_scroll_left();
    }
}
