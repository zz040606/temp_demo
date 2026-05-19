#include "protocol.h"
#include "usart.h"  // 依赖串口发送函数

/************************ 内部工具函数 ************************/

/**
 * @brief  计算校验和
 */
static uint8_t Calc_CheckSum(uint8_t *buf, uint8_t len)
{
    uint8_t sum = 0;
    for(uint8_t i=0; i<len; i++)
    {
        sum += buf[i];
    }
    return sum;
}

/**
 * @brief  浮点数转4个字节（用于协议发送）
 */
static void Float_To_Bytes(float num, uint8_t *bytes)
{
    uint8_t *p = (uint8_t*)&num;
    bytes[0] = p[0];
    bytes[1] = p[1];
    bytes[2] = p[2];
    bytes[3] = p[3];
}

/************************ 发送数据帧 ************************/

/**
 * @brief  发送温湿度+光敏传感器数据
 */
void Protocol_Send_SensorData(float temp, float humi, uint16_t light)
{
    uint8_t send_buf[16];  // 发送缓冲区
    uint8_t index = 0;

    // 1. 帧头
    send_buf[index++] = FRAME_HEAD;

    // 2. 命令码
    send_buf[index++] = CMD_SENSOR_DATA;

    // 3. 数据长度：温度4字节 + 湿度4字节 + 光敏2字节 = 10字节
    send_buf[index++] = 10;

    // 4. 温度（4字节）
    Float_To_Bytes(temp, &send_buf[index]);
    index += 4;

    // 5. 湿度（4字节）
    Float_To_Bytes(humi, &send_buf[index]);
    index += 4;

    // 6. 光敏（2字节）
    send_buf[index++] = (uint8_t)(light >> 8);
    send_buf[index++] = (uint8_t)light;

    // 7. 校验和（前面所有数据）
    send_buf[index] = Calc_CheckSum(send_buf, index);
    index++;

    // 8. 帧尾
    send_buf[index++] = FRAME_TAIL;

    // 9. 通过串口发送整帧
    USART_Send_Buf(send_buf, index);
}

/************************ 接收解析（状态机）************************/
uint8_t Protocol_Parse_Byte(uint8_t byte, Protocol_Frame *frame)
{
    // 解析状态
    typedef enum
    {
        WAIT_HEAD,
        WAIT_CMD,
        WAIT_LEN,
        WAIT_DATA,
        WAIT_CHECK,
        WAIT_TAIL
    } Parse_State;

    static Parse_State state = WAIT_HEAD;
    static uint8_t buf[16];
    static uint8_t buf_index = 0;
    static uint8_t data_cnt = 0;

    switch(state)
    {
        // 等待帧头 0xAA
        case WAIT_HEAD:
            if(byte == FRAME_HEAD)
            {
                buf[0] = byte;
                buf_index = 1;
                state = WAIT_CMD;
            }
            break;

        // 等待命令码
        case WAIT_CMD:
            buf[buf_index++] = byte;
            frame->cmd = byte;
            state = WAIT_LEN;
            break;

        // 等待数据长度
        case WAIT_LEN:
            buf[buf_index++] = byte;
            frame->data_len = byte;
            state = WAIT_DATA;
            break;

        // 等待数据
        case WAIT_DATA:
            buf[buf_index++] = byte;
            frame->data[data_cnt++] = byte;
            if(data_cnt >= frame->data_len)
            {
                data_cnt = 0;
                state = WAIT_CHECK;
            }
            break;

        // 等待校验
        case WAIT_CHECK:
            buf[buf_index++] = byte;
            frame->check_sum = byte;

            // 校验正确
            if(frame->check_sum == Calc_CheckSum(buf, buf_index-1))
            {
                state = WAIT_TAIL;
            }
            else
            {
                state = WAIT_HEAD; // 校验失败，重置
            }
            break;

        // 等待帧尾
        case WAIT_TAIL:
            if(byte == FRAME_TAIL)
            {
                // 一帧解析完成
                frame->head = FRAME_HEAD;
                frame->tail = FRAME_TAIL;
                state = WAIT_HEAD;
                return 1;
            }
            state = WAIT_HEAD;
            break;
    }

    return 0;
}