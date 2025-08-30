#ifndef __SYS_H
#define __SYS_H

#include "stm32f10x.h"  // 包含STM32寄存器定义

// 手动定义寄存器操作的GPIO引脚位掩码定义
#define GPIO_Pin_0                 ((uint16_t)0x0001)  // 第0位
#define GPIO_Pin_1                 ((uint16_t)0x0002)  // 第1位
#define GPIO_Pin_2                 ((uint16_t)0x0004)  // 第2位
#define GPIO_Pin_3                 ((uint16_t)0x0008)  // 第3位
#define GPIO_Pin_4                 ((uint16_t)0x0010)  // 第4位
#define GPIO_Pin_5                 ((uint16_t)0x0020)  // 第5位
#define GPIO_Pin_6                 ((uint16_t)0x0040)  // 第6位
#define GPIO_Pin_7                 ((uint16_t)0x0080)  // 第7位
#define GPIO_Pin_8                 ((uint16_t)0x0100)  // 第8位
#define GPIO_Pin_9                 ((uint16_t)0x0200)  // 第9位
#define GPIO_Pin_10                ((uint16_t)0x0400)  // 第10位（IIC SCL）
#define GPIO_Pin_11                ((uint16_t)0x0800)  // 第11位（IIC SDA）
#define GPIO_Pin_12                ((uint16_t)0x1000)  // 第12位
#define GPIO_Pin_13                ((uint16_t)0x2000)  // 第13位
#define GPIO_Pin_14                ((uint16_t)0x4000)  // 第14位
#define GPIO_Pin_15                ((uint16_t)0x8000)  // 第15位

void SystemClock_Config(void);
uint32_t GetSystemClock(void);

#endif  /* __SYS_H */
