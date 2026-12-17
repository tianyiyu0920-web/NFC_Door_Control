#include "clk.h"

void rcc_init(void)
{
    /* enable flash_prefetch and config access_latency 2 wait_state */
    FLASH->ACR |= (1U << 4);
    FLASH->ACR &= ~(7U << 0);
    FLASH->ACR |= (2U << 0);
    /* enable HSE */
    RCC->CR |= (1U << 16);
    while(((RCC->CR >> 17) & 1U) == 0);
    /* select PLL_entry as HSE*/
    RCC->CFGR |= (1U << 16);
    /* config PLL multiplication factor */
    RCC->CFGR &= ~(0xfU << 18);
    RCC->CFGR |= (0x7U << 18);
    /* enable pll */
    RCC->CR |= (1U << 24);
    while(((RCC->CR >> 25) & 1U) == 0);
    /* config APB1 APB2 AHB prescaler */
    RCC->CFGR &= ~(0x3ffU << 4);
    RCC->CFGR |= (4U << 8);
    /* Systick select PLL */
    RCC->CFGR &= ~(3U << 0);
    RCC->CFGR |= (2U << 0);
    while(((RCC->CFGR >> 2) & 3U) != 2U);
}