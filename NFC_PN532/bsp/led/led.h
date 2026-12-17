#ifndef __BSP_LED_H
#define __BSP_LED_H
#include "main.h"

#define LED(x)  (GPIOB->BSRR = (1U << (2 + 16*(!(x)))))

void led_init(void);
void led_toggle(void);
void led_blink(uint8_t time);

#endif 
