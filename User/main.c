#include "stm32f10x.h"
#include "Delay.h"
#include "Serial.h"
#include <stdio.h>

#define I2C_TIMEOUT 10000

/**********************************************************
* I2C1 初始化（PB6/PB7）--- OLED
**********************************************************/
void I2C1_Init_Custom(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB , ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    I2C_InitTypeDef I2C_InitStructure;
    I2C_InitStructure.I2C_ClockSpeed = 100000;
    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStructure.I2C_OwnAddress1 = 0x00;
    I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;

    I2C_Init(I2C1, &I2C_InitStructure);
    I2C_Cmd(I2C1, ENABLE);
}

/**********************************************************
* I2C2 初始化（PB10/PB11）--- MPR121
**********************************************************/
void I2C2_Init_Custom(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C2, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    I2C_InitTypeDef I2C_InitStructure;
    I2C_InitStructure.I2C_ClockSpeed = 100000;
    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStructure.I2C_OwnAddress1 = 0x00;
    I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;

    I2C_Init(I2C2, &I2C_InitStructure);
    I2C_Cmd(I2C2, ENABLE);
}

/**********************************************************
* 通用扫描函数
**********************************************************/
uint8_t I2C_CheckDevice(I2C_TypeDef* I2Cx, uint8_t addr)
{
    uint32_t timeout = I2C_TIMEOUT;

    while(I2C_GetFlagStatus(I2Cx, I2C_FLAG_BUSY))
        if(--timeout == 0) return 0;

    I2C_GenerateSTART(I2Cx, ENABLE);

    timeout = I2C_TIMEOUT;
    while(!I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_MODE_SELECT))
        if(--timeout == 0) return 0;

    I2C_Send7bitAddress(I2Cx, addr << 1, I2C_Direction_Transmitter);

    timeout = I2C_TIMEOUT;
    while(1)
    {
        if(I2C_CheckEvent(I2Cx, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED))
        {
            I2C_GenerateSTOP(I2Cx, ENABLE);
            return 1;
        }

        if(I2C_GetFlagStatus(I2Cx, I2C_FLAG_AF))
        {
            I2C_ClearFlag(I2Cx, I2C_FLAG_AF);
            I2C_GenerateSTOP(I2Cx, ENABLE);
            return 0;
        }

        if(--timeout == 0)
        {
            I2C_GenerateSTOP(I2Cx, ENABLE);
            return 0;
        }
    }
}

/**********************************************************
* 扫描某条总线
**********************************************************/
void ScanBus(I2C_TypeDef* I2Cx, char* name)
{
    uint8_t found = 0;
    uint8_t addr;

    Serial_Printf("\r\n--- Scan %s ---\r\n", name);

    for(addr = 0; addr < 128; addr++)
    {
        if(I2C_CheckDevice(I2Cx, addr))
        {
            found = 1;
            Serial_Printf("Found: 0x%02X\r\n", addr);
        }
        Delay_ms(5);
    }

    if(!found)
    {
        Serial_Printf("No device found\r\n");
    }
}

/**********************************************************
* 主函数
**********************************************************/
int main(void)
{
    Serial_Init();
    Delay_ms(200);

    I2C1_Init_Custom();
    I2C2_Init_Custom();

    while(1)
    {
        ScanBus(I2C1, "I2C1 PB8/PB9");
        Delay_ms(500);

        ScanBus(I2C2, "I2C2 PB10/PB11");
        Delay_ms(1000);
    }
}