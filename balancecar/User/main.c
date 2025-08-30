#include "stm32f10x.h"
#include "Led.h"
#include "mpu6050.h"
#include "i2c.h"
#include "usart.h"
#include "delay.h"
#include "Sys.h"
#include <stdio.h>  // 保留用于sprintf格式化字符串

// 全局变量存储传感器数据
float ax, ay, az;  // 加速度数据(g)
float gx, gy, gz;  // 陀螺仪数据(°/s)


/**
 * @brief  初始化系统外设
 * @param  无
 * @retval 无
 */
void System_Init(void)
{
    SystemClock_Config();  // 配置系统时钟为72MHz
    LED_Init();
    delay_init();         // 延时函数初始化
    Usart1_Init(115200);  // 串口初始化
    
    // 初始化I2C
    Usart1_Send_String((u8*)"Initializing I2C...\r\n");
    I2C_Init();
    
    // 初始化MPU6050
    Usart1_Send_String((u8*)"Initializing MPU6050...\r\n");
    MPU6050_Init();
    
    Usart1_Send_String((u8*)"System initialization completed\r\n");
}

uint8_t I2C_CheckDevice(uint8_t devAddr) {
    uint8_t ack;
    uint32_t timeout = 100000; // 超时计数器
    
    I2C_Start();                  // 发送起始信号
    
    // 添加超时机制
    while(timeout--) {
        ack = I2C_SendByte(devAddr); // 发送设备地址并获取应答
        if(ack == 0 || ack == 1) break; // 如果收到应答或确定无应答，退出循环
    }
    
    I2C_Stop();                   // 发送停止信号
    
    if(timeout == 0) {
        Usart1_Send_String((u8*)"I2C communication timeout!\r\n");
        return 0;
    }
    
    return ack; // 返回应答结果（1-存在，0-不存在）
}


/**
 * @brief  主函数
 * @param  无
 * @retval 0
 */

int main(void)
{
    uint8_t mpu_id;
    char tx_buf[128];
    
    // 初始化系统外设
    System_Init();
		Usart1_Send_String((u8*)"system clock = 8000...\r\n");
    delay_ms(50);
    
    // 检查MPU6050是否存在
    Usart1_Send_String((u8*)"Checking for MPU6050...\r\n");
    
    
		Usart1_Send_String((u8*)"MPU6050 detected successfully!\r\n");
		
		// 读取设备ID
		mpu_id = MPU6050_ReadReg(MPU6050_WHO_AM_I);
		sprintf(tx_buf, "MPU6050 Device ID: 0x%02X\r\n", mpu_id);
		Usart1_Send_String((u8*)tx_buf);
		
		if(mpu_id == 0x68)
		{
				Usart1_Send_String((u8*)"Device ID is correct!\r\n");
		}
		else
		{
				Usart1_Send_String((u8*)"Unexpected device ID!\r\n");
		}
		delay_ms(500);
    
    // 主循环，周期性读取传感器数据
    while(1)
    {
				// 读取传感器数据（转换为物理单位：g和°/s）
				MPU6050_ReadSensors(&ax, &ay, &az, &gx, &gy, &gz);
				
				// 格式化数据为字符串（保留2位小数）
				/*
				sprintf(tx_buf, 
                "Accel: X=%.2f g, Y=%.2f g, Z=%.2f g | Gyro: X=%.2f °/s, Y=%.2f °/s, Z=%.2f °/s\r\n",
                ax, ay, az, gx, gy, gz);
			*/
			//vofa能接收的格式
			sprintf(tx_buf, 
			"%.2f,%.2f,%.2f\r\n",
                gx, gy, gz);
			
        // 通过串口发送数据
        Usart1_Send_String((u8*)tx_buf);
        delay_ms(20);
    }
}
