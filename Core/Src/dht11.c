#include "dht11.h"
#include "stm32f1xx_hal.h"

// PB10引脚
#define DHT_PIN     GPIO_PIN_10
#define DHT_PORT    GPIOB

// 简单微秒延时（72MHz系统）
static void DHT_Delay_Us(uint32_t us)
{
    // 每个循环约1us（72MHz系统）
    volatile uint32_t count = us * 9;
    while(count--) { __NOP(); }
}

// 设置为输出模式
static void DHT11_Out(void)
{
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = DHT_PIN;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(DHT_PORT, &gpio);
}

// 设置为输入模式
static void DHT11_In(void)
{
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = DHT_PIN;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(DHT_PORT, &gpio);
}

// 初始化
void DHT11_Init(void)
{
    __HAL_RCC_GPIOB_CLK_ENABLE();
    DHT11_Out();
    HAL_GPIO_WritePin(DHT_PORT, DHT_PIN, GPIO_PIN_SET);
    HAL_Delay(1000);
}

// 读取温湿度
uint8_t DHT11_Read(uint8_t *temp, uint8_t *humi)
{
    uint8_t buf[5] = {0};
    uint8_t i, j;

    // 启动信号
    DHT11_Out();
    HAL_GPIO_WritePin(DHT_PORT, DHT_PIN, GPIO_PIN_RESET);
    HAL_Delay(20);
    HAL_GPIO_WritePin(DHT_PORT, DHT_PIN, GPIO_PIN_SET);
    DHT_Delay_Us(30);
    DHT11_In();

    // 等待响应
    if(HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN) == GPIO_PIN_RESET)
    {
        // 等待低电平结束（约80us）
        while(HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN) == GPIO_PIN_RESET);
        // 等待高电平结束（约80us）
        while(HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN) == GPIO_PIN_SET);

        // 读取40位数据
        for(i = 0; i < 5; i++)
        {
            for(j = 0; j < 8; j++)
            {
                buf[i] <<= 1;
                // 等待低电平结束
                while(HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN) == GPIO_PIN_RESET);
                // 延时40us后采样
                DHT_Delay_Us(40);
                if(HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN) == GPIO_PIN_SET)
                {
                    buf[i] |= 1;
                }
                // 等待高电平结束
                while(HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN) == GPIO_PIN_SET);
            }
        }

        // 校验
        if(buf[0]+buf[1]+buf[2]+buf[3] == buf[4])
        {
            *humi = buf[0];
            *temp = buf[2];
            return 1;
        }
    }

    return 0;
}