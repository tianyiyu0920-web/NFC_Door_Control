#ifndef __BSP_SPI_PN532_H
#define __BSP_SPI_PN532_H
#include "main.h"

#define PN532_IRQ_PORT  GPIOA
#define PN532_NSS_PORT  GPIOA
#define PN532_RST_PORT  GPIOA

#define PN532_IRQ_PIN   GPIO_PIN_4
#define PN532_NSS_PIN   GPIO_PIN_3
#define PN532_RST_PIN   GPIO_PIN_2

#define PN532_NSS(x)    PN532_NSS_PORT->BSRR = (PN532_NSS_PIN << (16*(!(x))))
#define PN532_RST(x)    PN532_RST_PORT->BSRR = (PN532_RST_PIN << (16*(!(x))))

typedef enum
{
    PN532_IDLE = 0,
    PN532_WAIT_ACK_IRQ = 1,
    PN532_WAIT_PAYLOAD_IRQ = 2,
    PN532_ACK_READY = 3,
    PN532_PAYLOAD_READY = 4,
    PN532_PAYLOAD_VALID = 5,
}pn532_state;

extern uint8_t pn532_rx_buff[30];
extern volatile pn532_state pn532_state_global;
extern volatile uint16_t payload_len;
extern const uint8_t Get_Firmware_Version[9];
extern const uint8_t SAM_Configuration[12];
extern const uint8_t InListPassiveTarget[11];
void pn532_init(void);
uint8_t pn532_command_blocking(const uint8_t *command_buff, uint16_t size);
void pn532_command_noblocking(const uint8_t *command, uint16_t size);

#endif
