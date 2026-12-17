#include "flash_internal.h"

void flash_erase_single_sector(uint32_t add)
{
    /* check if the add not legal */
    if(add < 0x08000000U || add > 0x0800ffffU)return;
    /* check if the flash is lock */
    if(FLASH->CR & (1U << 7))
    {
        FLASH_UNLOCK();
    }
    /* unlock unsuccessful FLASH in error */
    if(FLASH->CR & (1U << 7))return;
    /* wait till flash not busy */
    while(FLASH->SR & (1U << 0));
    /* set FLASH CR page_erase control bit */
    FLASH->CR |= (1U << 1);
    /* write the erase_page add to FLASH_AR */
    FLASH->AR = add;
    /* start erasing */
    FLASH->CR |= (1U << 6);
    /* wait till erase finish */
    while(FLASH->CR & (1U << 0));
    /* reset FLASH CR page_erase control bit */
    FLASH->CR &= ~(1U << 1);
    /* lock FLASH */
    FLASH->CR |= (1U << 7);
}

void flash_programming(uint32_t add, uint16_t *buff, uint32_t size)
{
    /* program_access only half_word */
    if(add % 2)return;
    /* check if the flash is lock */
    if(FLASH->CR & (1U << 7))
    {
        FLASH_UNLOCK();
    }
    /* unlock unsuccessful FLASH in error */
    if(FLASH->CR & (1U << 7))return;
    /* wait till flash not busy */
    while(FLASH->SR & (1U << 0));
    /* set FLASH_CR program_controlbit */
    FLASH->CR |= (1U << 0);
    for(uint32_t i=0;i<size;i++)
    {
        *(__IO uint16_t*)add = *buff;
        while(FLASH->SR & (1U << 0));
        if(*(__IO uint16_t*)add != *buff)return;
        add += 2;
        buff ++;
    }
    FLASH->CR &= ~(1U << 0);
    FLASH->CR &= ~(1U << 7);
}