#ifndef __BSP_BOOT_H
#define __BSP_BOOT_H
#include "main.h"

#define BOOT_PORT   GPIOA
#define BOOT_PIN    GPIO_PIN_0
#define BOOT_READ() ((BOOT_PORT->IDR & BOOT_PIN)?1:0)

typedef enum
{
    BOOT_Mode_Normal = 0,
    BOOT_Mode_Edit = 1,
}BOOT_Mode_Type;

extern BOOT_Mode_Type BOOT_Mode;

void boot_init(void);

#endif
