#include "stdint.h"

/*********************************************************
* 均值滤波 配置
* 取多少次数据平均：数字越大越平稳，但反应越慢
* 一般 5~10 次最合适
*********************************************************/
#define FILTER_NUM    10    // 滤波次数（可改）

/*********************************************************
* 函数：温度数据 均值滤波
* 入口：new_temp 最新采集的温度
* 返回：滤波后的平稳温度
*********************************************************/
float filter_temperature(float new_temp)
{
    static float temp_buf[FILTER_NUM];  // 存最近10次温度
    static unsigned char index = 0;     // 数组下标
    static float sum = 0;               // 总和

    // 1. 减去最旧的数据（让窗口滑动）
    sum -= temp_buf[index];

    // 2. 存入最新温度
    temp_buf[index] = new_temp;

    // 3. 加上新数据
    sum += temp_buf[index];

    // 4. 下标循环 0~9
    index = (index + 1) % FILTER_NUM;

    // 5. 返回平均值（滤波结果）
    return sum / FILTER_NUM;
}

/*********************************************************
* 函数：湿度数据 均值滤波
* 入口：new_humi 最新采集的湿度
* 返回：滤波后的平稳湿度
*********************************************************/
float filter_humidity(float new_humi)
{
    static float humi_buf[FILTER_NUM];  // 存最近10次湿度
    static unsigned char index = 0;
    static float sum = 0;

    sum -= humi_buf[index];
    humi_buf[index] = new_humi;
    sum += humi_buf[index];

    index = (index + 1) % FILTER_NUM;

    return sum / FILTER_NUM;
}

/*********************************************************
* 函数：光敏电阻 均值滤波
* 入口：new_light 最新采集的光敏值（0~4095 或 0~1024）
* 返回：平稳的光敏值
*********************************************************/
uint16_t filter_light(uint16_t new_light)
{
    static uint16_t light_buf[FILTER_NUM];  // 存最近10次光敏
    static unsigned char index = 0;
    static uint32_t sum = 0;  // 使用uint32_t防止溢出

    sum -= light_buf[index];
    light_buf[index] = new_light;
    sum += light_buf[index];

    index = (index + 1) % FILTER_NUM;

    return (uint16_t)(sum / FILTER_NUM);
}

/*********************************************************
* 包装函数：温度数据 均值滤波（对外接口）
* 入口：new_temp 最新采集的温度
* 返回：滤波后的平稳温度
*********************************************************/
float Filter_Temp_Average(float new_temp)
{
    return filter_temperature(new_temp);
}

/*********************************************************
* 包装函数：湿度数据 均值滤波（对外接口）
* 入口：new_humi 最新采集的湿度
* 返回：滤波后的平稳湿度
*********************************************************/
float Filter_Humi_Average(float new_humi)
{
    return filter_humidity(new_humi);
}

/*********************************************************
* 包装函数：光敏ADC值 均值滤波（对外接口）
* 入口：new_light 最新采集的光敏值
* 返回：滤波后的平稳光敏值
*********************************************************/
uint16_t Filter_Light_Average(uint16_t new_light)
{
    return filter_light(new_light);
}