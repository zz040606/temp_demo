#ifndef __RINGBUF_H
#define __RINGBUF_H

#include <stdint.h>

// 缓冲区大小（可改，建议 64/128）
#define RINGBUF_SIZE 64

// 环形缓冲区结构体
typedef struct
{
    uint8_t buffer[RINGBUF_SIZE];
    uint16_t head;  // 头指针：写入
    uint16_t tail;  // 尾指针：读出
} RingBuf_t;

// 初始化缓冲区
void RingBuf_Init(RingBuf_t *rb);

// 往缓冲区写入1个字节
uint8_t RingBuf_Write(RingBuf_t *rb, uint8_t byte);

// 从缓冲区读出1个字节
uint8_t RingBuf_Read(RingBuf_t *rb, uint8_t *byte);

// 判断缓冲区是否为空
uint8_t RingBuf_IsEmpty(RingBuf_t *rb);

#endif