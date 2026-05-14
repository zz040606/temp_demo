#include "stdio.h"
#include "dht11.h"
#include "stm32f1xx_hal.h"

#define DHT11_GPIO_PIN  GPIO_PIN_10
#define DHT11_GPIO_PORT GPIOB
#define DHT11_GPIO_CLK  __HAL_RCC_GPIOB_CLK_ENABLE()

#define DHT11_OK        0
#define DHT11_ERROR     1

// 72M 精准微秒延时
void DHT11_Delay_us(uint32_t us)
{
    uint32_t delay = us * (SystemCoreClock / 1000000);
    while (delay--)
    {
        __NOP();
    }
}

// 输出模式
static void DHT11_Pin_Output(void)
{
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = DHT11_GPIO_PIN;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(DHT11_GPIO_PORT, &gpio);
}

// 输入模式
static void DHT11_Pin_Input(void)
{
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = DHT11_GPIO_PIN;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(DHT11_GPIO_PORT, &gpio);
}

// 复位
static void DHT11_Reset(void)
{
    DHT11_Pin_Output();
    HAL_GPIO_WritePin(DHT11_GPIO_PORT, DHT11_GPIO_PIN, 0);
    HAL_Delay(18);
    HAL_GPIO_WritePin(DHT11_GPIO_PORT, DHT11_GPIO_PIN, 1);
    DHT11_Delay_us(30);
    DHT11_Pin_Input();
}

// 等待响应
static uint8_t DHT11_WaitResponse(void)
{
    uint32_t retry = 0;

    while(HAL_GPIO_ReadPin(DHT11_GPIO_PORT, DHT11_GPIO_PIN) == 1)
    {
        retry++;
        DHT11_Delay_us(1);
        if(retry>500) return DHT11_ERROR;
    }

    retry=0;
    while(HAL_GPIO_ReadPin(DHT11_GPIO_PORT, DHT11_GPIO_PIN) == 0)
    {
        retry++;
        DHT11_Delay_us(1);
        if(retry>500) return DHT11_ERROR;
    }
    return DHT11_OK;
}

// 读位（带超时，稳定版）
static uint8_t DHT11_ReadBit(void)
{
    uint32_t retry = 0;

    while(HAL_GPIO_ReadPin(DHT11_GPIO_PORT,DHT11_GPIO_PIN)==1)
    {
        retry++;
        DHT11_Delay_us(1);
        if(retry>500)return 0;
    }

    retry=0;
    while(HAL_GPIO_ReadPin(DHT11_GPIO_PORT,DHT11_GPIO_PIN)==0)
    {
        retry++;
        DHT11_Delay_us(1);
        if(retry>500)return 0;
    }

    DHT11_Delay_us(35);

    return HAL_GPIO_ReadPin(DHT11_GPIO_PORT,DHT11_GPIO_PIN);
}

// 读字节
static uint8_t DHT11_ReadByte(void)
{
    uint8_t i,dat=0;
    for(i=0;i<8;i++)
    {
        dat <<= 1;
        dat |= DHT11_ReadBit();
    }
    return dat;
}

// 初始化
uint8_t DHT11_Init(void)
{
    DHT11_GPIO_CLK;
    DHT11_Pin_Output();
    HAL_GPIO_WritePin(DHT11_GPIO_PORT,DHT11_GPIO_PIN,1);
    DHT11_Reset();
    return DHT11_WaitResponse();
}

// 读取数据
uint8_t DHT11_ReadData(uint8_t *temp, uint8_t *humi)
{
    uint8_t buf[5]={0};

    DHT11_Reset();
    if(DHT11_WaitResponse() != DHT11_OK)
    {
        return DHT11_ERROR;
    }

    buf[0]=DHT11_ReadByte();
    buf[1]=DHT11_ReadByte();
    buf[2]=DHT11_ReadByte();
    buf[3]=DHT11_ReadByte();
    buf[4]=DHT11_ReadByte();

    if(buf[0]+buf[1]+buf[2]+buf[3]==buf[4])
    {
        *humi=buf[0];
        *temp=buf[2];
        return DHT11_OK;
    }
    return DHT11_ERROR;
}