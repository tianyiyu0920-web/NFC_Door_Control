#include "spi_pn532.h"
#include "delay_time2.h"

uint8_t pn532_rx_buff[30] = {0};
const uint8_t pn532_write = 0x01U;
const uint8_t pn532_read = 0x03U;
const uint8_t pn532_getsr = 0x02U;
volatile pn532_state pn532_state_global = PN532_IDLE;
volatile uint16_t payload_len = 0;
const uint8_t Get_Firmware_Version[9] = {
    0x00, 0x00, 0xFF, 0x02, 0xFE, 0xD4, 0x02, 0x2A, 0x00
};
const uint8_t SAM_Configuration[12] = {
    0x00, 0x00, 0xFF, 0x05, 0xFB, 0xD4, 0x14, 0x01, 0x14, 0x01, 0x02, 0x00
};
const uint8_t InListPassiveTarget[11] = {
    0x00, 0x00, 0xFF, 0x04, 0xFC, 0xD4, 0x4A, 0x01, 0x00, 0xE1, 0x00
};

GPIO_InitTypeDef pn532_GPIO_Struct = {0};
void spi_init(void)
{
    /* enable spi1 clk */
    __HAL_RCC_SPI1_CLK_ENABLE();
    /* set SPI Full Duplex */
    SPI1->CR1 &= ~(1U << 15);
    /* data frame 8 bit */
    SPI1->CR1 &= ~(1U << 11);
    /* set transmit and receive */
    SPI1->CR1 &= ~(1U << 10);
    /* set Master NSS_soft */
    SPI1->CR1 |= (1U << 9);
    SPI1->CR1 |= (1U << 8);
    SPI1->CR1 |= (1U << 2);
    /* set LSB */
    SPI1->CR1 |= (1U << 7);
    /* configure baudrate /64 */
    SPI1->CR1 &= ~(7U << 3);
    SPI1->CR1 |= (5U << 3);
    /* set CPOL CPHA 0 */
    SPI1->CR1 &= ~(3U << 0);

    /* Configure the GPIO */
    __HAL_RCC_AFIO_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    pn532_GPIO_Struct.Mode = GPIO_MODE_AF_PP;
    pn532_GPIO_Struct.Pull = GPIO_NOPULL;
    pn532_GPIO_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    pn532_GPIO_Struct.Pin = GPIO_PIN_5 | GPIO_PIN_7;
    HAL_GPIO_Init(GPIOA, &pn532_GPIO_Struct);

    pn532_GPIO_Struct.Pin = GPIO_PIN_6;
    pn532_GPIO_Struct.Mode = GPIO_MODE_AF_INPUT;
    HAL_GPIO_Init(GPIOA, &pn532_GPIO_Struct);

    /* SPI1 enable */
    SPI1->CR1 |= (1U << 6);
}

void spi1_transmit_receive(const uint8_t *tx_buff, uint8_t *rx_buff, uint16_t size)
{
    const uint8_t *_tx = NULL;
    uint8_t dummy_byte = 0x00;
    if(tx_buff == NULL)_tx = &dummy_byte;
    else _tx = tx_buff;
    for(uint16_t i=0;i<size;i++)
    {
        /* check if there is data left in tx_buff */
        while(((SPI1->SR >> 1) & 1U) == 0U);
        SPI1->DR = *_tx;
        /* wait till transmit receive complete */
        while(((SPI1->SR >> 0) & 1U) == 0U);
        if(rx_buff == NULL)(void)SPI1->DR;
        else *rx_buff = SPI1->DR;
        if(tx_buff != NULL)_tx ++;
        if(rx_buff != NULL)rx_buff ++;
    }
    while(((SPI1->SR >> 7) & 1U) == 1U);
}

static void spi_delay(void)
{
    delay_time2_us(2);
}

void pn532_init(void)
{
    spi_init();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    /* configure NSS RST pin */
    PN532_NSS(1);
    pn532_GPIO_Struct.Mode = GPIO_MODE_OUTPUT_PP;
    pn532_GPIO_Struct.Pin = PN532_RST_PIN | PN532_NSS_PIN;
    pn532_GPIO_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    pn532_GPIO_Struct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(PN532_NSS_PORT, &pn532_GPIO_Struct);
    /* configure IRQ Input enable EXTI */
    pn532_GPIO_Struct.Mode = GPIO_MODE_INPUT;
    pn532_GPIO_Struct.Pin = PN532_IRQ_PIN;
    pn532_GPIO_Struct.Pull = GPIO_NOPULL;
    pn532_GPIO_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(PN532_IRQ_PORT, &pn532_GPIO_Struct);

    /* Interrupt mask enable */
    EXTI->IMR |= (1U << 4);
    /* Select Rising Trigger */
    EXTI->FTSR |= (1U << 4);
    __HAL_RCC_AFIO_CLK_ENABLE();
    /* configure exti mux */
    AFIO->EXTICR[1] &= ~(0xfU << 0);
    /* enable NVIC IRQn */
    NVIC_EnableIRQ(EXTI4_IRQn);
    NVIC_SetPriority(EXTI4_IRQn, 5U);
    /* reset PN532 */
    PN532_RST(0);
    delay_time2_ms(100);
    PN532_RST(1);
    delay_time2_ms(100);
    /* awake pn532 */
    PN532_NSS(0);
    delay_time2_ms(3);
    PN532_NSS(1);
}

void EXTI4_IRQHandler(void)
{
    /* clear flag */
    EXTI->PR = (1U << 4);
    switch(pn532_state_global)
    {
        case PN532_WAIT_ACK_IRQ:
            pn532_state_global = PN532_ACK_READY;
            break;
        case PN532_WAIT_PAYLOAD_IRQ:
            pn532_state_global = PN532_PAYLOAD_READY;
            break;
        default:
            break;
    }
}

uint8_t pn532_command_blocking(const uint8_t *command_buff, uint16_t size)
{
    PN532_NSS(0);
    spi_delay();
    spi1_transmit_receive(&pn532_write, NULL, 1);
    spi1_transmit_receive(command_buff, NULL, size);
    PN532_NSS(1);
    /* wait ACK IRQ */
    while(PN532_IRQ_PORT->IDR & PN532_IRQ_PIN);
    /* receive ACK */
    PN532_NSS(0);
    spi_delay();
    spi1_transmit_receive(&pn532_read, NULL, 1);
    spi1_transmit_receive(NULL, pn532_rx_buff, 6);
    PN532_NSS(1);
    /* wait command excute */
    while(PN532_IRQ_PORT->IDR & PN532_IRQ_PIN);
    /* get reply frame size */
    PN532_NSS(0);
    spi_delay();
    spi1_transmit_receive(&pn532_read, NULL, 1);
    spi1_transmit_receive(NULL, pn532_rx_buff, 5);
    uint8_t reply_len = pn532_rx_buff[3] + 2;
    spi1_transmit_receive(NULL, pn532_rx_buff, reply_len);
    PN532_NSS(1);
    return (reply_len - 2);
}

void pn532_command_noblocking(const uint8_t *command, uint16_t size)
{
    switch(pn532_state_global)
    {
        case PN532_IDLE:
            pn532_state_global = PN532_WAIT_ACK_IRQ;
            PN532_NSS(0);
            spi_delay();
            spi1_transmit_receive(&pn532_write, NULL, 1);
            spi1_transmit_receive(command, NULL, size);
            PN532_NSS(1);
            break;
        case PN532_ACK_READY:
            PN532_NSS(0);
            spi_delay();
            spi1_transmit_receive(&pn532_read, NULL, 1);
            spi1_transmit_receive(NULL, pn532_rx_buff, 6);
            uint16_t ack = ((pn532_rx_buff[3]<<8) | pn532_rx_buff[4]);
            if(ack == 0xFF)pn532_state_global = PN532_WAIT_PAYLOAD_IRQ;
            else pn532_state_global = PN532_IDLE;
            PN532_NSS(1);
            break;
        case PN532_PAYLOAD_READY:
            PN532_NSS(0);
            spi_delay();
            spi1_transmit_receive(&pn532_read, NULL, 1);
            spi1_transmit_receive(NULL, pn532_rx_buff, 5);
            payload_len = pn532_rx_buff[3];
            spi1_transmit_receive(NULL, pn532_rx_buff, payload_len + 2);
            uint8_t check = 0;
            for(uint16_t i=0;i<payload_len+1;i++)
            {
                check += pn532_rx_buff[i];
            }
            if(check == 0)
            {
                pn532_state_global = PN532_PAYLOAD_VALID;
            }
            else
            {
                pn532_state_global = PN532_IDLE;
            } 
            PN532_NSS(1);
            break;
        default:
            break;
    }
}