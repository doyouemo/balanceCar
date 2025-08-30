#include "Usart.h"
#include <string.h>  // 添加字符串处理函数
#include <Delay.h>
#include <Mpu6050.h>

// 串口接收缓冲区
USART1_RxBuffer_t USART1_RxBuffer;



void Usart1_Init(u32 bound)
{
    // 初始化接收缓冲区
    USART1_RxBuffer.write_index = 0;
    USART1_RxBuffer.read_index = 0;
    USART1_RxBuffer.data_count = 0;
    
    //1.使能时钟
    RCC->APB2ENR |= (1 << 2);        //使能GPIOA
    RCC->APB2ENR |= (1 << 14);       //使能USART1时钟
    RCC->APB2RSTR |= (1 << 14);      //复位USART1
    RCC->APB2RSTR &= ~(1 << 14);     //结束复位
    
    // 2. 配置GPIO
    // PA9 配置为复用推挽输出 (50MHz)
    GPIOA->CRH &= ~(0XF << 4);       //清除原来配置
    GPIOA->CRH |= (0xB << 4);        // MODE9[1:0]=11(50MHz), CNF9[1:0]=10(复用推挽)
    
    // PA10 配置为浮空输入
    GPIOA->CRH &= ~(0xF << 8);       // 清除原来的配置
    GPIOA->CRH |= (0x4 << 8);        // CNF10[1:0]=01(浮空输入), MODE10[1:0]=00(输入模式)
    
    //3.配置波特率
    u32 USARTDIV = (72000000 + bound / 2) / bound;
    USART1->BRR = (USARTDIV / 16) << 4 | (USARTDIV % 16);
    
    //配置控制寄存器
    USART1->CR1 &= ~(1 << 12);       // 8位数据位
    USART1->CR1 &= ~(1 << 10);       // 无奇偶校验
    USART1->CR2 &= ~(3 << 12);       // 1位停止位
    
    // 使能发送、接收和USART模块
    USART1->CR1 |= (1 << 3);         // 使能发送 (TE=1)
    USART1->CR1 |= (1 << 2);         // 使能接收 (RE=1)
    USART1->CR1 |= (1 << 13);        // 使能USART模块 (UE=1)
    
    // 使能接收中断
    USART1->CR1 |= (1 << 5);         // 使能接收中断 (RXNEIE=1)
    
    // 配置NVIC中断
    NVIC->IP[37] = 0x80;             // 设置优先级
    NVIC->ISER[1] |= (1 << 5);       // 使能USART1中断
}

void Usart1_Send_Byte(u8 data)
{
    while(!(USART1->SR & (1<<6)));   // 等待发送缓冲区空
    USART1->DR = data;
}

void Usart1_Send_String(u8 *str)
{
    while(*str != '\0')
    {
        Usart1_Send_Byte(*str++);
    }
}

void Usart1_Send_Data(u8 *data, u16 len)
{
    u16 i;
    for(i = 0; i < len; i++)
    {
        Usart1_Send_Byte(data[i]);
    }
}

u8 Usart1_Receive_Byte(void)
{
    while(USART1_RxBuffer.data_count == 0); // 等待有数据
    u8 data = USART1_RxBuffer.buffer[USART1_RxBuffer.read_index];
    USART1_RxBuffer.read_index = (USART1_RxBuffer.read_index + 1) % USART1_RECV_BUFFER_SIZE;
    USART1_RxBuffer.data_count--;
    return data;
}

u16 Usart1_Receive_String(u8 *buf, u16 max_len)
{
    u16 i = 0;
    while(i < max_len - 1 && USART1_RxBuffer.data_count > 0)
    {
        buf[i] = USART1_RxBuffer.buffer[USART1_RxBuffer.read_index];
        USART1_RxBuffer.read_index = (USART1_RxBuffer.read_index + 1) % USART1_RECV_BUFFER_SIZE;
        USART1_RxBuffer.data_count--;
        
        if(buf[i] == '\n' || buf[i] == '\r') 
        {
            i++;
            break;
        }
        i++;
    }
    buf[i] = '\0';
    return i;
}

u16 Usart1_Get_RxDataCount(void)
{
    return USART1_RxBuffer.data_count;
}

// USART1中断服务函数
void USART1_IRQHandler(void)
{
    if(USART1->SR & (1 << 5)) // 接收中断
    {
        u8 data = USART1->DR;
        
        if(USART1_RxBuffer.data_count < USART1_RECV_BUFFER_SIZE)
        {
            USART1_RxBuffer.buffer[USART1_RxBuffer.write_index] = data;
            USART1_RxBuffer.write_index = (USART1_RxBuffer.write_index + 1) % USART1_RECV_BUFFER_SIZE;
            USART1_RxBuffer.data_count++;
        }
    }
}

// 发送16进制数据函数
void Usart1_Send_Hex(u8 data)
{
    u8 hex_chars[] = "0123456789ABCDEF";
    Usart1_Send_Byte(hex_chars[data >> 4]);    // 发送高4位
    Usart1_Send_Byte(hex_chars[data & 0x0F]);  // 发送低4位
}


// 发送16位数据
void Usart1_Send_Short(short data)
{
    Usart1_Send_Byte((data >> 8) & 0xFF);
    Usart1_Send_Byte(data & 0xFF);
}
