/**
 * @file    systeminit.h
 * @brief   72 MHz clock setup and SysTick-based delays.
 */
#ifndef SYSTEMINIT_H_
#define SYSTEMINIT_H_

#include <stdint.h>

#define SYSCLK_HZ 72000000U

void clock_init(void);          /* 8 MHz HSE x 9 */
void systick_init(void);        /* 1 ms tick */
void delay_ms(uint32_t ms);     /* at least ms milliseconds */
void delay_us(uint32_t us);     /* busy-wait, needs SysTick running */

#endif /* SYSTEMINIT_H_ */
