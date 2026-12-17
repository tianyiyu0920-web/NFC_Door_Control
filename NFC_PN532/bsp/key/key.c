#include "key.h"
#include "led.h"

static void key_time_init(void);

TIM_HandleTypeDef htim_key = {0};

GPIO_InitTypeDef KEY_GPIO_Init_Struct = {0};
void key_init(KEY_MODE key_mode)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();

    KEY_GPIO_Init_Struct.Mode = GPIO_MODE_INPUT;
    KEY_GPIO_Init_Struct.Pin = GPIO_PIN_0;
    KEY_GPIO_Init_Struct.Pull = GPIO_PULLDOWN;
    KEY_GPIO_Init_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &KEY_GPIO_Init_Struct);

    key_time_init();

    if(key_mode == key_mode_interrupt)
    {
        /* configure the EXTI */
        /* Interrupt mask enable */
        EXTI->IMR |= (1U << 0);
        /* Select Rising Trigger */
        EXTI->RTSR |= (1U << 0);
        /* enable AFIO clk */
        __HAL_RCC_AFIO_CLK_ENABLE();
        /* configure exti mux */
        AFIO->EXTICR[0] &= ~(0xfU << 0);
        /* enable NVIC IRQn */
        NVIC_EnableIRQ(EXTI0_IRQn);
        NVIC_SetPriority(EXTI0_IRQn, 4U);

        /* set TIM as onpulse_mode */
        htim_key.Instance->CR1 |= (1U << 3);
        /* enable TIM update Interrtupt */
        htim_key.Instance->SR &= ~(1U << 0);
        htim_key.Instance->DIER |= (1U << 0);
        NVIC_EnableIRQ(TIM3_IRQn);
        NVIC_SetPriority(TIM3_IRQn, 4U);
    }
}

uint8_t key_scan(void)
{
    uint8_t state = 0;
    if((GPIOA->IDR & (1U << 0)) == 0)return state;
    /* key debounce time 20ms */
    htim_key.Instance->CNT = 199;
    /* enable tim_key */
    htim_key.Instance->CR1 |= (1U << 0);
    while((htim_key.Instance->SR & (1U << 0)) == 0);
    /* clear tim_key update flag */
    htim_key.Instance->SR &= ~(1U << 0);
    /* set messure time 500ms */
    htim_key.Instance->CNT = 4999;
    htim_key.Instance->CR1 |= (1U << 0);
    while((htim_key.Instance->SR & (1U << 0)) == 0)
    {
        if((GPIOA->IDR & (1U << 0)) == 0)
        {
            state |= KEY_PRESS_TIP;
            /* disable tim_key */
            htim_key.Instance->CR1 &= ~(1U << 0);
            return state;
        }
    }
    /* clear tim_key update flag */
    htim_key.Instance->SR &= ~(1U << 0);
    state |= KEY_PRESS_HOLD;
    /* wait till the key release */
    while(GPIOA->IDR & (1U << 0));
    /* key debounce time 20ms again */
    htim_key.Instance->CNT = 199;
    htim_key.Instance->CR1 |= (1U << 0);
    while((htim_key.Instance->SR & (1U << 0)) == 0);
    return state;
}

static void key_time_init(void)
{
    __HAL_RCC_TIM3_CLK_ENABLE();
    /* update period 10ms */
    htim_key.Instance = TIM3;
    htim_key.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    htim_key.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim_key.Init.CounterMode = TIM_COUNTERMODE_DOWN;
    htim_key.Init.Period = 65535;
    htim_key.Init.Prescaler = 7199;
    HAL_TIM_Base_Init(&htim_key);
}

void EXTI0_IRQHandler(void)
{
    /* clear flag */
    EXTI->PR = (1U << 0);
    /* set TIMER_CNT 99 (update come in 10ms) */
    htim_key.Instance->CNT = 99;
    /* enable TIMER */
    htim_key.Instance->CR1 |= (1U << 0);
}

void TIM3_IRQHandler(void)
{
    if(htim_key.Instance->SR & (1U << 0))
    {
        /* clear flag */
        htim_key.Instance->SR &= ~(1U << 0);

        if (GPIOA->IDR & (1U << 0))
        {
            /* program interface */
            /*----------------------------------------------------*/

            /*----------------------------------------------------*/
        }
    }
}