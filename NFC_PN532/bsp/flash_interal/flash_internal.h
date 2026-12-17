#ifndef __BSP_FLASH_INTERNAL_H
#define __BSP_FLASH_INTERNAL_H
#include "main.h"

#define KEY1    0x45670123U
#define KEY2    0xCDEF89ABU
#define RDPRT   0x00A5U

#define FLASH_UNLOCK() \
do{ \
    FLASH->KEYR = KEY1; \
    FLASH->KEYR = KEY2; \
}while(0)

void flash_erase_single_sector(uint32_t add);
void flash_programming(uint32_t add, uint16_t *buff, uint32_t size);

#endif
