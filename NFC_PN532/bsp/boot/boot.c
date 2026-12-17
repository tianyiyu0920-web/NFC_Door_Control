#include "boot.h"

BOOT_Mode_Type BOOT_Mode = 0;

GPIO_InitTypeDef BOOT_Init_Struct = {0};

void boot_init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    BOOT_Init_Struct.Mode = GPIO_MODE_INPUT;
    BOOT_Init_Struct.Pin = BOOT_PIN;
    BOOT_Init_Struct.Pull = GPIO_PULLDOWN;
    BOOT_Init_Struct.Speed = GPIO_SPEED_FREQ_MEDIUM;
    HAL_GPIO_Init(BOOT_PORT, &BOOT_Init_Struct);
}