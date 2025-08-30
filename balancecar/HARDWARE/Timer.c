#include "Timer.h"

volatile u32 ms_counter = 0;  // 毫秒计数器

/*
*** TIM3  配置定时器3 PWM控制TB6612电机驱动调速 ***
*** PWM频率：10kHz ***
*** 接口：PA6->PWMB   PA7->PWMA ***
*/
void TIM3_PWM_Init(u16 arr, u16 psc)
{
	// 1. 使能时钟
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;  // 使能TIM3时钟
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;  // 使能GPIOA时钟
	
	// 2. 配置GPIOA引脚 (PA6: TIM3_CH1, PA7: TIM3_CH2)
	// PA6配置为复用推挽输出
	GPIOA->CRL &= ~(GPIO_CRL_CNF6 | GPIO_CRL_MODE6);  // 清除原有配置
	GPIOA->CRL |= GPIO_CRL_MODE6;                     // 输出模式，50MHz
	GPIOA->CRL |= GPIO_CRL_CNF6_1;                    // 复用推挽输出
	
	// PA7配置为复用推挽输出
	GPIOA->CRL &= ~(GPIO_CRL_CNF7 | GPIO_CRL_MODE7);  // 清除原有配置
	GPIOA->CRL |= GPIO_CRL_MODE7;                     // 输出模式，50MHz
	GPIOA->CRL |= GPIO_CRL_CNF7_1;                    // 复用推挽输出
	
	// 3. 配置TIM3时基
	TIM3 -> CR1 &= ~TIM_CR1_CEN;
}

// 在 main_Init() 中添加定时器初始化
void TIM2_Init(void)
{
    // 使能TIM2时钟
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    
    // 定时器配置：1ms中断
    TIM2->PSC = 7200 - 1;      // 72MHz/7200 = 10kHz
    TIM2->ARR = 10 - 1;        // 10kHz/10 = 1kHz (1ms)
    
    // 使能更新中断
    TIM2->DIER |= TIM_DIER_UIE;
    
    // 设置NVIC中断
    NVIC->IP[28] = 0x20;       // 设置优先级
    NVIC->ISER[0] |= (1 << 28); // 使能TIM2中断
    
    // 启动定时器
    TIM2->CR1 |= TIM_CR1_CEN;
}

// TIM2中断服务函数（在stm32f10x_it.c中）
void TIM2_IRQHandler(void)
{
    if(TIM2->SR & TIM_SR_UIF)
    {
        TIM2->SR &= ~TIM_SR_UIF;  // 清除中断标志
        ms_counter++;             // 毫秒计数器递增
    }
}
