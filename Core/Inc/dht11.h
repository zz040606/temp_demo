#ifndef __DHT11_H
#define __DHT11_H

#include "main.h"

#define DHT11_OK     0
#define DHT11_ERROR  1

// 初始化DHT11
// 返回值：DHT11_OK=成功，DHT11_ERROR=失败
uint8_t DHT11_Init(void);

// 读取温湿度数据
// @param temp   温度指针（整数部分）
// @param humi   湿度指针（整数部分）
// @retval DHT11_OK=成功，DHT11_ERROR=失败
uint8_t DHT11_ReadData(uint8_t *temp, uint8_t *humi);

#endif /* __DHT11_H */
