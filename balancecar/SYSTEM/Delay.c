#include "delay.h"

// 定时器时钟频率（单位：Hz）
static uint32_t timer_clock_freq = 0;

/**
 * @brief 初始化TIM2定时器用于延时功能
 * @return 0-成功, 1-失败
 */
uint8_t delay_init(void)
{
    // 1. 使能TIM2时钟 (APB1)
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    
    // 2. 计算定时器时钟频率
    // 检查APB1预分频器设置
    uint32_t ppre1 = (RCC->CFGR & RCC_CFGR_PPRE1) >> 8;
    if (ppre1 & 0x4) {
        // APB1预分频系数不为1，TIM2时钟为APB1时钟的2倍
        timer_clock_freq = SystemCoreClock / ((ppre1 & 0x3) + 1) * 2;
    } else {
        // APB1预分频系数为1，TIM2时钟等于APB1时钟
        timer_clock_freq = SystemCoreClock / ((ppre1 & 0x3) + 1);
    }
    
    // 3. 配置TIM2
    // 停止定时器
    TIM2->CR1 &= ~TIM_CR1_CEN;
    
    // 设置预分频器，使计数器频率为1MHz (1us计数一次)
    TIM2->PSC = (timer_clock_freq / 1000000) - 1;
    
    // 设置自动重装载值为最大值
    TIM2->ARR = 0xFFFFFFFF;
    
    // 清除计数器
    TIM2->CNT = 0;
    
    // 4. 生成更新事件以应用设置
    TIM2->EGR |= TIM_EGR_UG;
    
    // 5. 启动定时器
    TIM2->CR1 |= TIM_CR1_CEN;
    
    return 0;
}

/**
 * @brief 微秒级延时
 * @param us 延时的微秒数
 */
void delay_us(uint32_t us)
{
    // 计算需要等待的计数次数
    uint32_t ticks = us;
    
    // 获取当前计数器值
    uint32_t start = TIM2->CNT;
    
    // 等待计数器达到目标值
    // 使用无符号减法处理溢出
    while ((TIM2->CNT - start) < ticks) {
        // 空循环等待
    }
}

/**
 * @brief 毫秒级延时
 * @param ms 延时的毫秒数
 */
void delay_ms(uint32_t ms)
{
    while (ms--) {
        delay_us(1000);
    }
}

/**
 * @brief 秒级延时
 * @param s 延时的秒数
 */
void delay_s(uint32_t s)
{
    while (s--) {
        delay_ms(1000);
    }
}
