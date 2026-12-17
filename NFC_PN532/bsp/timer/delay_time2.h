#ifndef __BSP_DELAY_TIME2_H
#define __BSP_DELAY_TIME2_H
#include "main.h"

/* call this function with the parameter that the sys_clk_freq
   in unit_Mhz */
void delay_time2_init(uint16_t sys_clk_freq_mhz);
void delay_time2_us(uint32_t us);
void delay_time2_ms(uint32_t ms);

#endif