#ifndef __PROTOCOL_H
#define __PROTOCOL_H

#include <stdint.h>

/************************ 协议配置 ************************/
#define FRAME_HEAD        0xAA      // 帧头（固定）
#define FRAME_TAIL        0xDD      // 帧尾（固定）
#define PROTOCOL_MAX_DATA 8         // 最大数据长度

/************************ 命令码定义 ************************/
#define CMD_SENSOR_DATA   0x01      // 上传：温湿度 + 光敏数据
#define CMD_HEARTBEAT     0x02      // 心跳包

/************************ 协议帧结构体 ************************/
typedef struct
{
    uint8_t head;         // 帧头 0xAA
    uint8_t cmd;          // 命令码
    uint8_t data_len;     // 数据长度
    uint8_t data[PROTOCOL_MAX_DATA]; // 数据域
    uint8_t check_sum;    // 校验和
    uint8_t tail;         // 帧尾 0xDD
} Protocol_Frame;

/************************ 外部接口函数 ************************/

/**
 * @brief  打包并发送【温湿度+光敏】数据帧
 * @param  temp: 滤波后温度
 * @param  humi: 滤波后湿度
 * @param  light: 滤波后光敏值
 */
void Protocol_Send_SensorData(float temp, float humi, uint16_t light);

/**
 * @brief  解析串口收到的单字节数据
 * @param  byte: 串口收到的1个字节
 * @param  frame: 解析完成后输出的帧
 * @retval 1=解析成功 0=继续等待
 */
uint8_t Protocol_Parse_Byte(uint8_t byte, Protocol_Frame *frame);

#endif