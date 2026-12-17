#include "main.h"
#include "clk.h"
#include "delay_time2.h"
#include "oled.h"
#include "led.h"
#include "key.h"
#include "flash_internal.h"
#include "spi_pn532.h"
#include "boot.h"
#include "key_organize.h"
#include "iwdg.h"

#define KEY_STORE_SECTION   0x0800FC00U
#define MAX_KEY_BLOCK       15U

uint8_t key_state = KEY_NO_PRESS;
const Key_Store_TypeDef Key_Store_Flash __attribute__((section(".user_key"), used)) = {
    .valid_key_number = 1,
    .key_store[0] = 0x0709E0C2U,
    .key_store[1] = 0xFFFFFFFFU,
    .key_store[2] = 0xFFFFFFFFU,
    .key_store[3] = 0xFFFFFFFFU,
    .key_store[4] = 0xFFFFFFFFU,
    .key_store[5] = 0xFFFFFFFFU,
    .key_store[6] = 0xFFFFFFFFU,
    .key_store[7] = 0xFFFFFFFFU,
    .key_store[8] = 0xFFFFFFFFU,
    .key_store[9] = 0xFFFFFFFFU,
    .key_store[10] = 0xFFFFFFFFU,
    .key_store[11] = 0xFFFFFFFFU,
    .key_store[12] = 0xFFFFFFFFU,
    .key_store[13] = 0xFFFFFFFFU,
    .key_store[14] = 0xFFFFFFFFU,
};

const uint16_t factory_setting[4] = {
    1, 0, 0xE0C2, 0x0709,
};

Key_Store_TypeDef Key_Store_Ram = {0};

Key_Store_TypeDef* key_find(Key_Store_TypeDef *p_find, uint8_t *count)
{
    uint8_t _count = 0;
    while(*(uint32_t*)p_find != 0xFFFFFFFFU)
    {
        p_find ++;
        _count ++;
    }
    *count = _count;
    return -- p_find;
}

void key_block_load_to_ram(Key_Store_TypeDef *p_find)
{
    Key_Store_Ram.valid_key_number = p_find->valid_key_number;
    for(uint8_t i=0;i<(p_find->valid_key_number);i++)
    {
        Key_Store_Ram.key_store[i] = p_find->key_store[i];
    }
}

int main(void)
{
    HAL_Init();
    rcc_init();
    delay_time2_init(72);
    led_init();
    boot_init();
    BOOT_Mode = BOOT_READ();
    led_blink(10);
    /* find the last valid key_store_section */
    uint8_t key_block_number = 0;
    Key_Store_TypeDef* key_store_flash = key_find((Key_Store_TypeDef*)KEY_STORE_SECTION, &key_block_number);
    /* load the key_block from Flash to Ram */
    key_block_load_to_ram(key_store_flash);
    OLED_Init();
    key_init(key_mode_block);
    pn532_init();
    iwdg_init(2499, DIV_16);
    pn532_command_blocking(SAM_Configuration, 12);
    uint8_t x=0,y=0;
    while(1)
    {
        switch(BOOT_Mode)
        {
            case BOOT_Mode_Edit:
                if(key_state == KEY_NO_PRESS)
                {
                    x=0;
                    y=0;
                    OLED_WriteString(&x,&y,"tip-new key");
                    x=0;
                    y=1;
                    OLED_WriteString(&x,&y,"hold-resetall");
                }
                if(key_state == KEY_NO_PRESS)
                {
                    key_state = key_scan();
                }
                if(key_state == KEY_PRESS_TIP)
                {
                    pn532_command_noblocking(InListPassiveTarget, 11);
                    OLED_Clear();
                    x=0;
                    y=0;
                    OLED_WriteString(&x,&y, "search card...");
                    if(pn532_state_global == PN532_PAYLOAD_VALID)
                    {
                        if(pn532_rx_buff[2] == 1)
                        {
                            uint32_t key_to_add = (pn532_rx_buff[11] << 24 |
                                                pn532_rx_buff[10] << 16 |
                                                pn532_rx_buff[9] << 8 |
                                                pn532_rx_buff[8]);
                            if(key_block_number >= MAX_KEY_BLOCK ||
                               Key_Store_Ram.valid_key_number >= 15)
                            {
                                OLED_Clear();
                                x=0;
                                y=2;
                                OLED_WriteString(&x,&y,"sector full");
                                x=0;
                                y=3;
                                OLED_WriteString(&x,&y,"hold key->rest");
                                key_state = KEY_NO_PRESS;
                            }
                            else
                            {
                                uint8_t compare_result = 1;
                                for(uint8_t i=0;i<Key_Store_Ram.valid_key_number;i++)
                                {
                                    if(key_to_add == Key_Store_Ram.key_store[i])compare_result = 0;
                                }
                                if(compare_result == 1)
                                {
                                    Key_Store_Ram.key_store[Key_Store_Ram.valid_key_number] = key_to_add;
                                    Key_Store_Ram.valid_key_number ++;
                                    Key_Store_TypeDef* key_next_block_add = key_store_flash + 1;
                                    flash_programming((uint32_t)key_next_block_add, (uint16_t *)&Key_Store_Ram, (2*(Key_Store_Ram.valid_key_number + 1)));
                                    OLED_Clear();
                                    x=0;
                                    y=0;
                                    OLED_WriteString(&x,&y,"new key store");
                                    x=0;
                                    y=1;
                                    OLED_WriteString(&x,&y,"please reset");
                                    while(1);
                                }
                                else
                                {
                                    OLED_Clear();
                                    x=0;
                                    y=0;
                                    OLED_WriteString(&x,&y,"key already exist");
                                    delay_time2_ms(2000);
                                    key_state = KEY_NO_PRESS;
                                }
                            }
                        }
                        pn532_state_global = PN532_IDLE;
                    }
                }
                if(key_state == KEY_PRESS_HOLD)
                {
                    OLED_Clear();
                    x=0;
                    y=0;
                    OLED_WriteString(&x,&y,"RST fasct_set");
                    flash_erase_single_sector(KEY_STORE_SECTION);
                    flash_programming(KEY_STORE_SECTION, factory_setting, 4);
                    x=0;
                    y=1;
                    OLED_WriteString(&x,&y,"reset success");
                    x=0;
                    y=2;
                    OLED_WriteString(&x,&y, "please reset");
                    while(1);
                }
                break;
            case BOOT_Mode_Normal:
                IWDG_START();
                IWDG_FEED();
                pn532_command_noblocking(InListPassiveTarget, 11);
                if(pn532_state_global == PN532_PAYLOAD_VALID)
                {
                    if(pn532_rx_buff[2] == 1)
                    {
                        uint8_t check_result = 0;
                        uint32_t key_finded = (pn532_rx_buff[11] << 24 |
                                               pn532_rx_buff[10] << 16 |
                                               pn532_rx_buff[9] << 8 |
                                               pn532_rx_buff[8]);
                        for(uint32_t i=0;i<Key_Store_Ram.valid_key_number;i++)
                        {
                            if(key_finded == Key_Store_Ram.key_store[i])
                            {
                                check_result = 1;
                            }
                        }
                        if(check_result == 1)
                        {
                            LED(1);
                            delay_time2_ms(1000);
                            LED(0);
                        }
                        else led_blink(5);
                    }
                    else
                    {
                        delay_time2_ms(500);
                    }
                    pn532_state_global = PN532_IDLE;
                }
                break;
        }        
    }
}