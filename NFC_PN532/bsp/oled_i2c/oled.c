#include "oled.h"
#include "delay_time2.h"
#include "oledfont.h"


static uint8_t cmd=0x00;
static uint8_t data=0x40;
static uint8_t init_init_cmds[25] = {
    0xAE, // 1. �ر���ʾ (Sleep Mode)
    
    0xD5, // 2. ����ʱ�ӷ�Ƶ����/��Ƶ��
    0x80, //    [Ĭ��ֵ] ��Ƶ1, Ƶ�����
    
    0xA8, // 3. ���ö�·������ (Multiplex Ratio)
    0x3F, //    1/64 ���� (��Ӧ 64 ��ȫ��ʾ)
    
    0xD3, // 4. ������ʾƫ�� (Display Offset)
    0x00, //    ��ƫ��
    
    0x40, // 5. ������ʾ��ʼ�� (Display Start Line)
          //    �� RAM �ĵ� 0 �п�ʼ��ȡ��ʾ
          
    0x8D, // 6. ���ģ���ɱ����� (Charge Pump Setting) ??��ؼ���һ��
    0x14, //    0x14 ����������ɱ� (������������Ļ��������ѹ�����Բ���)
    
    0x20, // 7. �����ڴ�Ѱַģʽ (Memory Addressing Mode)
    0x02, //    ˮƽѰַģʽ (�����������ˢд)
    
    0xA1, // 8. ����ӳ�� (Segment Remap)
          //    0xA0���ҷ���, 0xA1���� (��� 0xC8 ʵ��˳ʱ�� 180 �ȷ�ת)
          
    0xC8, // 9. COM ���ɨ�跽�� (COM Output Scan Direction)
          //    0xC0���·���, 0xC8����
          
    0xDA, // 10. COM Ӳ���������� (COM Pins Hardware Configuration)
    0x12, //     ��� 128x64 ����Ľ�����������
    0x81, // 11. �Աȶ����� (Contrast Control)
    0xCF, //     ����ֵ (0x00~0xFF)��0xCF �Ǻ�������԰�ȫ������
    0xD9, // 12. ����Ԥ������� (Pre-charge Period)
    0xF1, //     ������������ȶ���
    0xDB, // 13. VCOMH ��ѹ�������� (VCOMH Deselect Level)
    0x30, //     ~0.83 x VCC
    0xA4, // 14. ȫ����ʾ���� (��� RAM �е�����)
    0xA6, // 15. ����������ʾ (0xA6 ������ʾ, 0xA7 ������ʾ)
    0xAF, // 16. ������ʾ (Display ON) ??����оƬ

};


void I2C_Delay()
{
    delay_time2_us(2);
}


I2C_StateTypeDef I2C_WaitAck(uint16_t timeout)
{
    uint16_t timestart = HAL_GetTick();
    uint16_t timenow = 0;
    while(I2C_SDA_RD())
    {
        timenow = HAL_GetTick();
        if((timenow - timestart)>timeout)
        {
            return I2C_TIMEOUT;
        }
    }
    return I2C_OK;
}


void I2C_ReleaseBus()
{
    I2C_SDA_WR(1);
    I2C_SCL_WR(1);
}


void I2C_Start()
{
    I2C_SDA_WR(1);
    I2C_SCL_WR(1);
    I2C_Delay(); 
    
    I2C_SDA_WR(0);
    I2C_Delay();
    I2C_SCL_WR(0);
    I2C_Delay();
}


I2C_StateTypeDef I2C_CallSlave(uint8_t add, uint8_t cmd)
{
    I2C_Start();
    uint8_t temp = ((add<<1)|cmd);
    for(uint8_t i=0; i<8;i++)
    {
        if(!(temp&0x80))
        {
            I2C_SDA_WR(0);
            I2C_Delay();
        }
        else
        {
            I2C_SDA_WR(1);
            I2C_Delay();
        }
        I2C_SCL_WR(1);
        I2C_Delay();
        I2C_SCL_WR(0);
        I2C_Delay();
        temp = (temp<<1);
    }
    I2C_SDA_WR(1);
    I2C_Delay();
    I2C_SCL_WR(1);
    I2C_Delay();
    if(I2C_WaitAck(500) == I2C_OK)
    {
        I2C_SCL_WR(0);
        I2C_Delay();
        return I2C_OK;
    }
    else
    {
        I2C_SCL_WR(0);
        I2C_Delay();
        return I2C_TIMEOUT;
    }
}


I2C_StateTypeDef I2C_SendByte(uint8_t data)
{
        for(uint8_t i=0; i<8;i++)
    {
        if(!(data&0x80))
        {
            I2C_SDA_WR(0);
            I2C_Delay();
        }
        else
        {
            I2C_SDA_WR(1);
            I2C_Delay();
        }
        I2C_SCL_WR(1);
        I2C_Delay();
        I2C_SCL_WR(0);
        I2C_Delay();
        data = (data<<1);
    }
    I2C_SDA_WR(1);
    I2C_Delay();
    I2C_SCL_WR(1);
    I2C_Delay();
    if(I2C_WaitAck(500) == I2C_OK)
    {
        I2C_SCL_WR(0);
        I2C_Delay();
        return I2C_OK;
    }
    else
    {
        I2C_SCL_WR(0);
        I2C_Delay();
        return I2C_TIMEOUT;
    }

}


void I2C_Stop()
{
    I2C_SDA_WR(0);
    I2C_Delay();
    I2C_SCL_WR(1);
    I2C_Delay();
    I2C_SDA_WR(1);
    I2C_Delay();
}


void OLED_Clear(void)
{
    I2C_ReleaseBus();
    for(uint8_t i=0;i<8;i++)
    {
        I2C_CallSlave(0x3C,0);
        I2C_SendByte(0x00);
        I2C_SendByte(0xB0|i);
        I2C_SendByte(0x02);
        I2C_SendByte(0x10);
        I2C_Stop();
        I2C_CallSlave(0x3C,0);
        I2C_SendByte(0x40);
        for(uint8_t j=0;j<128;j++)
        {
            I2C_SendByte(0);
        }
        I2C_Stop();
    }
}


void OLED_Init(void)
{
    __HAL_RCC_GPIOB_CLK_ENABLE();
    
    GPIO_InitTypeDef GPIO_Init;
    GPIO_Init.Pin=I2C_SDA_PIN;
    GPIO_Init.Mode=GPIO_MODE_OUTPUT_OD;
    GPIO_Init.Speed=GPIO_SPEED_FREQ_MEDIUM;
    GPIO_Init.Pull=GPIO_PULLUP;
    
    HAL_GPIO_Init(I2C_SDA_PORT, &GPIO_Init);
    
    GPIO_Init.Pin=I2C_SCL_PIN;
    HAL_GPIO_Init(I2C_SCL_PORT, &GPIO_Init);
    
    I2C_ReleaseBus();
    
    I2C_CallSlave(0x3C, 0);
    I2C_SendByte(0x00);
    for(uint8_t i=0;i<25;i++)
    {


        I2C_SendByte(init_init_cmds[i]);

    }
    I2C_Stop();
    
    OLED_Clear();
}


void OLED_Refresh(void)
{
    I2C_ReleaseBus();
    
    for(uint8_t i=0;i<8;i++)
    {
        uint8_t page=(0xB0+i);
        I2C_CallSlave(0x3C,0);
        I2C_SendByte(0x00);
        I2C_SendByte(page);
        I2C_SendByte(0x02);
        I2C_SendByte(0x10);
        I2C_Stop();
        I2C_CallSlave(0x3C,0);
        I2C_SendByte(0x40);
        for(uint8_t j=0;j<128;j++)
        {
            I2C_SendByte(oled_gram[i][j]);
        }
        I2C_Stop();
    }
}


void OLED_WritePoint(uint8_t x, uint8_t y)
{
    uint8_t page;
    uint8_t col=x;
    uint8_t data;
    page=y/8;
    data=1<<(y%8);
    oled_gram[page][col]=data;
    OLED_Refresh();
}


void OLED_WriteImage(uint8_t *pixelbyte)
{
    I2C_ReleaseBus();
    for(uint8_t i=0;i<8;i++)
    {
        uint8_t page=(0xB0+i);
        I2C_CallSlave(0x3C,0);
        I2C_SendByte(0x00);
        I2C_SendByte(page);
        I2C_SendByte(0x02);
        I2C_SendByte(0x10);
        I2C_Stop();
        I2C_CallSlave(0x3C,0);
        I2C_SendByte(0x40);
        for(uint8_t j=0;j<128;j++)
        {
            I2C_SendByte(*pixelbyte);
            pixelbyte++;
        }
        I2C_Stop();
    }
}


void OLED_WriteGif(uint8_t *pixelbyte)
{
    uint8_t lengh= *pixelbyte;
    pixelbyte++;
    for(int i=0; i<lengh;i++)
    {
        OLED_WriteImage(pixelbyte);
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_7);
        HAL_Delay(20);
        pixelbyte+=1024;
    }
}




void OLED_WriteChar(uint8_t* x, uint8_t* y, char c)
{
    I2C_ReleaseBus();
    uint8_t char_array_nr= c- ' ';
    uint8_t page= (*y)*2;
    uint8_t col= ((*x)*8)+2;
    for(uint8_t i=0;i<2;i++)
    {
        I2C_CallSlave(0x3C, 0);
        I2C_SendByte(0x00);
        I2C_SendByte(0xB0|(page+i));
        I2C_SendByte(0x00|(col&0x0F));
        I2C_SendByte(0x10|((col&0xF0)>>4));
        I2C_Stop();
        I2C_CallSlave(0x3C, 0);
        I2C_SendByte(0x40);
        for(uint8_t j=0;j<8;j++)
        {
            I2C_SendByte(oled_asc2_1608[char_array_nr][j+8*i]);
        }
        I2C_Stop();
    }
    (*x)+=1;
    if((*x)>15)
    {
        (*y)+=1;
        *x = 0;
        if((*y)>3)
        {
            *y = 0;
        }
    }
}


void OLED_WriteString(uint8_t *x, uint8_t *y, char* str)
{
    uint8_t i=0;
    while(str[i]!='\0')
    {
        if((*x)>15)
        {
            (*x)=0;
            (*y)++;
        }
        OLED_WriteChar(x, y, str[i]);
        i++;
    }
}


void OLED_WriteNumber_DEC(uint8_t *x, uint8_t *y, int32_t number)
{
    if(number!=0)
    {
        if(number< 0)
        {
            OLED_WriteChar(x, y, '-');
            number = -number;
        }
        char number_string[10]={0};
        for(uint8_t i=0;i<10;i++)
        {
            number_string[i]=((number%10)+48);
            number=number/10;
        }
        uint8_t j=9;
        while(number_string[j]==48)
        {
            j--;
        }
        for(int i=j; i>=0;i--)
        {
            OLED_WriteChar(x, y, number_string[i]);
        }
        
    }
    else
    {
        OLED_WriteChar(x, y, '0');
    }
}


void OLED_WriteNumber_HEX(uint8_t *x, uint8_t *y, uint32_t number)
{
    if(number!= 0)
    {
        //OLED_WriteString(x, y, "0x");
        char number_string[8]={0};
        for(uint8_t i=0; i<8; i++)
        {
            uint8_t asc2_number;
            if(number%16<10)
            {
                asc2_number= ((number%16)+'0');
            }
            else
            {
                asc2_number= ((number%16)-10+'A');
            }
            number_string[i]= asc2_number;
            number= number/16;
        }
        uint8_t j=7;
        while(number_string[j]=='0')
        {
            j--;
        }
        for(int i=j; i>=0; i--)
        {
            OLED_WriteChar(x, y, number_string[i]);
        }
    }
    else
    {
        OLED_WriteString(x, y, "0");
    }
}
    

void OLED_WriteFloat(uint8_t *x, uint8_t *y, float number)
{
    if(number<0)
    {
        OLED_WriteChar(x, y, '-');
        number = -number;
    }
    int32_t Integer=(int32_t)number;
    uint32_t Decimal=(uint32_t)((number- Integer)*100.0+0.5);
    if (Decimal >= 100) 
    {
        Integer += 1;
        Decimal -= 100;
    }
    OLED_WriteNumber_DEC(x, y, Integer);
    OLED_WriteChar(x, y, '.');
    uint8_t j= (Decimal/10)+'0';
    OLED_WriteChar(x, y, j);
    uint8_t k= (Decimal%10)+'0';
    OLED_WriteChar(x, y, k);
}