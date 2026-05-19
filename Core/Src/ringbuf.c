#include "ringbuf.h"

// 初始化
void RingBuf_Init(RingBuf_t *rb)
{
    rb->head = 0;
    rb->tail = 0;
}

// 写入一个字节
uint8_t RingBuf_Write(RingBuf_t *rb, uint8_t byte)
{
    uint16_t next_head = (rb->head + 1) % RINGBUF_SIZE;
    
    // 如果满了，不写入
    if(next_head == rb->tail) return 0;
    
    rb->buffer[rb->head] = byte;
    rb->head = next_head;
    return 1;
}

// 读取一个字节
uint8_t RingBuf_Read(RingBuf_t *rb, uint8_t *byte)
{
    // 空的，读不到
    if(rb->head == rb->tail) return 0;
    
    *byte = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % RINGBUF_SIZE;
    return 1;
}

// 判断是否为空
uint8_t RingBuf_IsEmpty(RingBuf_t *rb)
{
    return (rb->head == rb->tail);
}