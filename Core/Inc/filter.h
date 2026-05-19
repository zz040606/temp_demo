#ifndef __FILTER_H
#define __FILTER_H

#include "stdint.h"

// 滤波采样个数：数值越大越平稳，响应越慢
#define FILTER_SAMPLE_NUM    10  

// 温度均值滤波
float Filter_Temp_Average(float new_temp);

// 湿度均值滤波
float Filter_Humi_Average(float new_humi);

// 光敏ADC值均值滤波（整型）
uint16_t Filter_Light_Average(uint16_t new_light);

// 内部函数声明（供.c文件使用）
float filter_temperature(float new_temp);
float filter_humidity(float new_humi);
uint16_t filter_light(uint16_t new_light);

#endif