#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f10x.h"

// 定义使用的定时器
#define DELAY_TIMER TIM2

// 函数声明
uint8_t delay_init(void);
void delay_us(uint32_t us);
void delay_ms(uint32_t ms);
void delay_s(uint32_t s);

#endif /* __DELAY_H */
