#include "delay_time2.h"

/* call this function with the parameter that the sys_clk_freq
   in unit_Mhz */
void delay_time2_init(uint16_t sys_clk_freq_mhz)
{
    if(sys_clk_freq_mhz == 0)return;
    /* enable rcc_tim2 */
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    /* Only counter overflow/underflow generates an update  */
    TIM2->CR1 |= (1U << 2);
    TIM2->CR1 &= ~(1U << 1);
    /* enable auto prelaod */
    TIM2->CR1 |= (1U << 7);
    /* set count mode Edge-aligned mode */
    TIM2->CR1 &= ~(3U << 5);
    /* set count mode count down */
    TIM2->CR1 |= (1U << 4);
    TIM2->ARR = (sys_clk_freq_mhz - 1);
    TIM2->PSC = 0;
    /* enable TIM2 */
    TIM2->CR1 |= (1U << 0);
}

void delay_time2_us(uint32_t us)
{
    if(us == 0)return;
    /* generate update to reload the counter */
    TIM2->EGR = (1U << 0);
    /* clear flag */
    TIM2->SR &= ~(1U << 0);
    while(us--)
    {
        while((TIM2->SR & 1U) == 0);
        /* clear flag */
        TIM2->SR &= ~(1U >> 0);
    } 
}

void delay_time2_ms(uint32_t ms)
{
    delay_time2_us(ms * 1000);
}