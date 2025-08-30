#include "led.h"
#include "stm32f10x.h"

// Led.c：提供LED初始化函数及相关的函数

/**
 * @brief  初始化PC13引脚为推挽输出（控制LED）
 * @param  无
 * @retval 无
 */
 void LED_Init(void){
	// 1. 使能GPIOC时钟（APB2总线外设）
	RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;  // 置位GPIOC时钟使能位
	 
	// 2. 配置PC13引脚（端口配置高寄存器，因为13>7）
	// 清空原有配置（PC13对应位26-27）
	GPIOC->CRH &= ~(GPIO_CRH_MODE13 | GPIO_CRH_CNF13);
	 
	// 配置为推挽输出，速度50MHz
	// MODE13=11（输出模式，最大50MHz），CNF13=00（通用推挽输出）
	GPIOC->CRH |= GPIO_CRH_MODE13;
	GPIOC->CRH &= ~GPIO_CRH_CNF13;
	 
	// 3. 初始状态：LED熄灭（假设高电平熄灭，低电平点亮，可根据硬件修改）
	GPIOC->BSRR = GPIO_BSRR_BS13;  // 置位PC13（输出高电平）
 }
 
 /**
 * @brief  点亮LED（PC13输出低电平）
 * @param  无
 * @retval 无
 */
void LED_On(void) {
    GPIOC->BSRR = GPIO_BSRR_BR13;  // 复位PC13（输出低电平）
}

/**
 * @brief  熄灭LED（PC13输出高电平）
 * @param  无
 * @retval 无
 */
void LED_Off(void) {
    GPIOC->BSRR = GPIO_BSRR_BS13;  // 置位PC13（输出高电平）
}

/**
 * @brief  翻转LED状态
 * @param  无
 * @retval 无
 */
void LED_Toggle(void) {
    if (GPIOC->ODR & GPIO_ODR_ODR13) {
        // 当前为高电平，翻转为低电平
        LED_On();
    } else {
        // 当前为低电平，翻转为高电平
        LED_Off();
    }
}
