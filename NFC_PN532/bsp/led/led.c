#include "led.h"
#include "delay_time2.h"

static GPIO_InitTypeDef LED_GPIO_Init_Struct = {0};

void led_init(void)
{
    __HAL_RCC_GPIOB_CLK_ENABLE();
    /* IDLE state off */
    GPIOB->ODR &= ~(1U << 2);
    LED_GPIO_Init_Struct.Mode = GPIO_MODE_OUTPUT_PP;
    LED_GPIO_Init_Struct.Pin = GPIO_PIN_2;
    LED_GPIO_Init_Struct.Pull = GPIO_NOPULL;
    LED_GPIO_Init_Struct.Speed = GPIO_SPEED_FREQ_MEDIUM;
    HAL_GPIO_Init(GPIOB, &LED_GPIO_Init_Struct);
}

void led_toggle(void)
{
    static uint8_t state = 0;
    state = !state;
    LED(state);
}

void led_blink(uint8_t time)
{
    uint8_t _time = time * 2;
    while(_time --)
    {
        led_toggle();
        delay_time2_ms(50);
    }
}