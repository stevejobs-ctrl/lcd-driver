/**
 * @file    systeminit.c
 * @brief   72 MHz clock setup and SysTick-based delays.
 */
#include "systeminit.h"
#include "stm32f103xb.h"

static volatile uint32_t ms_ticks;

void clock_init(void)
{
    RCC->CR &= ~RCC_CR_HSEBYP;
    RCC->CR |= RCC_CR_HSEON;
    while ((RCC->CR & RCC_CR_HSERDY) == 0U) { }

    /* Flash: prefetch, 2 wait states (required above 48 MHz) */
    FLASH->ACR = (FLASH->ACR & ~FLASH_ACR_LATENCY) |
                 FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY_2;

    /* PLL = HSE x 9; AHB /1, APB1 /2, APB2 /1, ADC /6 */
    RCC->CFGR = RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL9 |
                RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_ADCPRE_DIV6;

    RCC->CR |= RCC_CR_PLLON;
    while ((RCC->CR & RCC_CR_PLLRDY) == 0U) { }

    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) { }
}

void systick_init(void)
{
    (void)SysTick_Config(SYSCLK_HZ / 1000U);
}

void SysTick_Handler(void)
{
    ms_ticks++;
}

void delay_ms(uint32_t ms)
{
    uint32_t start = ms_ticks;
    /* <= because the first tick may arrive almost immediately */
    while ((ms_ticks - start) <= ms) { }
}

void delay_us(uint32_t us)
{
    const uint32_t target = us * (SYSCLK_HZ / 1000000U);
    const uint32_t period = SysTick->LOAD + 1U;
    uint32_t previous = SysTick->VAL;
    uint32_t elapsed = 0U;

    /* SysTick counts down; accumulate so delays over 1 ms also work */
    while (elapsed < target) {
        uint32_t current = SysTick->VAL;
        elapsed += (previous >= current) ? (previous - current)
                                         : (previous + period - current);
        previous = current;
    }
}
