/**
 * @file    lcd.h
 * @brief   HD44780 16x2 character LCD driver, 4-bit write-only mode.
 *
 * systick_init() must run before lcd_init(), with interrupts enabled.
 * All functions block; do not call them from an interrupt handler.
 */
#ifndef LCD_H_
#define LCD_H_

#include <stdint.h>

#define LCD_ROWS 2U
#define LCD_COLS 16U

/** Configure the GPIO pins and initialise the display. */
void lcd_init(void);

/** Clear the display and return the cursor home. */
void lcd_clear(void);

/** Move the cursor. row and col start at 0; out-of-range rows are ignored. */
void lcd_set_cursor(uint8_t row, uint8_t col);

/** Write one character at the cursor. */
void lcd_write_char(char c);

/** Write a null-terminated string at the cursor. */
void lcd_write_string(const char *str);

/** Shift the whole display by one column. */
void lcd_scroll_left(void);
void lcd_scroll_right(void);

#endif /* LCD_H_ */
