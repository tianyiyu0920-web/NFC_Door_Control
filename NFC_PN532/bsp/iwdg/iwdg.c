#include "iwdg.h"

void iwdg_init(uint16_t reload, iwdg_prescaler_div prescaler)
{
    if(reload > 4095)reload = 4095;
    /* enable LSI */
    RCC->CSR |= RCC_CSR_LSION;
    /* check if there is reload update ongoing */
    while(IWDG->SR & (1U << 1));
    IWDG_UNLOCK();
    IWDG->RLR = reload;
    /* check if there is prescaler update ongoing */
    while(IWDG->SR & (1U << 0));
    IWDG_UNLOCK();
    IWDG->PR = prescaler;
}