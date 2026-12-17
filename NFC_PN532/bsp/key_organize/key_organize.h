#ifndef __BSP_KEY_ORGANIZE_H
#define __BSP_KEY_ORGANIZE_H
#include "main.h"

typedef unsigned int    UID;

typedef struct
{
    uint32_t valid_key_number;
    UID key_store[15];
}Key_Store_TypeDef;

#endif
