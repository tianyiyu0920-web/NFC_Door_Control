#ifndef __BSP_KEY_H
#define __BSP_KEY_H
#include "main.h"

#define KEY_NO_PRESS    0U
#define KEY_PRESS_TIP   (1U << 0)
#define KEY_PRESS_HOLD  (1U << 1)
typedef enum
{
    key_mode_block = 0,
    key_mode_interrupt = 1,
}KEY_MODE;

void key_init(KEY_MODE key_mode);
uint8_t key_scan(void);

#endif
