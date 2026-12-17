#ifndef __BSP_IWDG_H
#define __BSP_IWDG_H
#include "main.h"

#define IWDG_START() \
do{IWDG->KR = 0xCCCCU;}while(0)

#define IWDG_FEED() \
do{IWDG->KR = 0xAAAAU;}while(0)

#define IWDG_UNLOCK() \
do{IWDG->KR = 0x5555U;}while(0)

typedef enum
{
    DIV_4 = 0,
    DIV_8 = 1,
    DIV_16 = 2,
    DIV_32 = 3,
    DIV_64 = 4,
    DIV_128 = 5,
    DIV_256 = 6,
}iwdg_prescaler_div;

void iwdg_init(uint16_t reload, iwdg_prescaler_div prescaler);

#endif
