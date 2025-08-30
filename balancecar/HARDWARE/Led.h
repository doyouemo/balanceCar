#ifndef __LED_H
#define __LED_H

/**
 * @brief  初始化PC13引脚为输出模式
 * @param  无
 * @retval 无
 */
void LED_Init(void);

/**
 * @brief  点亮LED
 * @param  无
 * @retval 无
 */
void LED_On(void);

/**
 * @brief  熄灭LED
 * @param  无
 * @retval 无
 */
void LED_Off(void);

/**
 * @brief  翻转LED状态
 * @param  无
 * @retval 无
 */
void LED_Toggle(void);

#endif /* __LED_H */
