#include "Motor.h"
#include "Sys.h"

void MOTOR_GPIO_Init(void){
	//1.使能GPIO时钟
	RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;		//置位GPIOB时钟使能位
	
	// 2. 配置PB5、PB6、PB7、PB8为推挽输出（50MHz）
	// PB5、PB6、PB7属于GPIOB_CRL（低8位引脚配置寄存器）
	// PB8属于GPIOB_CRH（高8位引脚配置寄存器）
	// 清除PB5原有配置，设置为推挽输出、50MHz
	GPIOB->CRL &= ~(0xF << (5*4));  // 清除PB5的MODE和CNF位（每4位控制一个引脚）
	GPIOB->CRL |= (0x3 << (5*4));   // MODE5[1:0] = 11（50MHz输出速率）
	GPIOB->CRL |= (0x0 << (5*4 + 2));// CNF5[1:0] = 00（通用推挽输出）
	
	// 配置PB6
	GPIOB->CRL &= ~(0xF << (6*4));
	GPIOB->CRL |= (0x3 << (6*4));
	GPIOB->CRL |= (0x0 << (6*4 + 2));
	
	// 配置PB7
	GPIOB->CRL &= ~(0xF << (7*4));
	GPIOB->CRL |= (0x3 << (7*4));
	GPIOB->CRL |= (0x0 << (7*4 + 2));
	
	// 配置PB8（属于CRH寄存器，第0位对应PB8）
	GPIOB->CRH &= ~(0xF << (0*4));  // 清除PB8的配置（CRH中第0组4位控制PB8）
	GPIOB->CRH |= (0x3 << (0*4));   // MODE8[1:0] = 11（50MHz）
	GPIOB->CRH |= (0x0 << (0*4 + 2));// CNF8[1:0] = 00（通用推挽输出）
}

void Set_Car_PWM(int PWM1, int PWM2){
	if(PWM1 > 0){
		// 正转：设置PWM占空比，AIN2=高，AIN1=低
		TIM3->CCR1 = PWM1;                  // 寄存器方式设置通道1比较值
		GPIOB->BSRR = GPIO_Pin_5;           // PB5(AIN2)置高 (BSRR寄存器置位)
		GPIOB->BRR = GPIO_Pin_6;            // PB6(AIN1)置低 (BRR寄存器复位)
	}
	else if (PWM1 < 0)
	{
			// 反转：设置PWM占空比(取绝对值)，AIN2=低，AIN1=高
			TIM3->CCR1 = -PWM1;                 // 寄存器方式设置通道1比较值
			GPIOB->BRR = GPIO_Pin_5;            // PB5(AIN2)置低
			GPIOB->BSRR = GPIO_Pin_6;           // PB6(AIN1)置高
	}
	else  // PWM1 == 0
	{
			// 停止：PWM输出0，AIN1和AIN2都置高(刹车状态)
			TIM3->CCR1 = 0;                     // 寄存器方式设置通道1比较值为0
			GPIOB->BSRR = GPIO_Pin_5 | GPIO_Pin_6;  // PB5和PB6都置高
	}

	// 处理第二个电机(PWM2控制)
	if (PWM2 > 0)
	{
			// 正转：设置PWM占空比，BIN2=高，BIN1=低
			TIM3->CCR2 = PWM2;                  // 寄存器方式设置通道2比较值
			GPIOB->BSRR = GPIO_Pin_8;           // PB8(BIN2)置高
			GPIOB->BRR = GPIO_Pin_7;            // PB7(BIN1)置低
	}
	else if (PWM2 < 0)
	{
			// 反转：设置PWM占空比(取绝对值)，BIN2=低，BIN1=高
			TIM3->CCR2 = -PWM2;                 // 寄存器方式设置通道2比较值
			GPIOB->BRR = GPIO_Pin_8;            // PB8(BIN2)置低
			GPIOB->BSRR = GPIO_Pin_7;           // PB7(BIN1)置高
	}
	else  // PWM2 == 0
	{
			// 停止：PWM输出0，BIN1和BIN2都置高(刹车状态)
			TIM3->CCR2 = 0;                     // 寄存器方式设置通道2比较值为0
			GPIOB->BSRR = GPIO_Pin_7 | GPIO_Pin_8;  // PB7和PB8都置高
	}
}
