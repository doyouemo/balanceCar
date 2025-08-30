#ifndef __USART_H
#define __USART_H

#include "stm32f10x.h"
#include <stdint.h>

#define USART1_RECV_BUFFER_SIZE 128

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

// 串口接收缓冲区结构
typedef struct {
    u8 buffer[USART1_RECV_BUFFER_SIZE];
    u16 write_index;
    u16 read_index;
    u16 data_count;
} USART1_RxBuffer_t;

// 函数声明
void Usart1_Init(u32 bound);
void Usart1_Send_Byte(u8 data);
void Usart1_Send_String(u8 *str);
void Usart1_Send_Data(u8 *data, u16 len);
u8 Usart1_Receive_Byte(void);
u16 Usart1_Receive_String(u8 *buf, u16 max_len);
u16 Usart1_Get_RxDataCount(void);
void USART1_IRQHandler(void);

// 添加调试函数声明
void Usart1_Send_Hex(u8 data);  // 发送16进制数据

extern USART1_RxBuffer_t USART1_RxBuffer;

#endif
