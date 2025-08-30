#include "Sys.h"
#include <stdio.h>
#include "usart.h"

/**
 * @brief 配置STM32F103C8T6系统时钟为72MHz
 *        外部高速时钟(HSE 8MHz) → PLL(9倍频) → 72MHz系统时钟
 */
void SystemClock_Config(void) {
    // 1. 复位RCC寄存器到默认值
    RCC->CR |= RCC_CR_HSION;          // 使能HSI
    while(!(RCC->CR & RCC_CR_HSIRDY)); // 等待HSI就绪
    
    // 设置SW为HSI，确保切换PLL前使用HSI
    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= RCC_CFGR_SW_HSI;
    while((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_HSI); // 等待切换完成
    
    // 复位RCC相关寄存器
    RCC->CR &= ~RCC_CR_HSEON;         // 关闭HSE
    RCC->CR &= ~RCC_CR_PLLON;         // 关闭PLL
    RCC->CR &= ~(RCC_CR_CSSON | RCC_CR_HSEBYP); // 关闭时钟安全系统和HSE旁路
    
    // 复位CFGR寄存器
    RCC->CFGR = 0x00000000;
    
    // 清除所有中断标志和时钟中断
    RCC->CIR = 0x00000000;
    
    // 2. 启用HSE并等待就绪
    RCC->CR |= RCC_CR_HSEON;          // 开启HSE
    while(!(RCC->CR & RCC_CR_HSERDY)); // 等待HSE就绪
    
    // 3. 配置FLASH预取指和延迟
    FLASH->ACR |= FLASH_ACR_PRFTBE;   // 启用预取指缓冲区
    FLASH->ACR &= ~FLASH_ACR_LATENCY; // 清除延迟设置
    FLASH->ACR |= FLASH_ACR_LATENCY_2; // 设置2个等待状态（72MHz需要）
    
    // 4. 配置AHB、APB1和APB2分频器
    RCC->CFGR &= ~RCC_CFGR_HPRE;      // AHB不分频 (72MHz)
    RCC->CFGR &= ~RCC_CFGR_PPRE1;     // 清除APB1设置
    RCC->CFGR |= RCC_CFGR_PPRE1_DIV2; // APB1 = AHB/2 (36MHz)
    RCC->CFGR &= ~RCC_CFGR_PPRE2;     // APB2不分频 (72MHz)
    
    // 5. 配置PLL：HSE作为输入，9倍频 (8MHz * 9 = 72MHz)
    RCC->CFGR &= ~(RCC_CFGR_PLLSRC | RCC_CFGR_PLLXTPRE | RCC_CFGR_PLLMULL);
    RCC->CFGR |= RCC_CFGR_PLLSRC_HSE; // HSE作为PLL源
    RCC->CFGR |= RCC_CFGR_PLLMULL9;   // 9倍频
    
    // 6. 启用PLL并等待就绪
    RCC->CR |= RCC_CR_PLLON;          // 开启PLL
    while(!(RCC->CR & RCC_CR_PLLRDY)); // 等待PLL就绪
    
    // 7. 切换系统时钟到PLL
    RCC->CFGR &= ~RCC_CFGR_SW;        // 清除时钟源选择
    RCC->CFGR |= RCC_CFGR_SW_PLL;     // 选择PLL作为系统时钟
    while((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL); // 等待切换完成
    
    // 更新SystemCoreClock变量（如果使用）
    SystemCoreClock = 72000000;
}

/**
 * @brief 获取当前系统时钟频率
 * @return 系统时钟频率(Hz)
 */
uint32_t GetSystemClockFreq(void)
{
    return SystemCoreClock;
}
