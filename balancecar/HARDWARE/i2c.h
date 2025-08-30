// i2c.h - 添加缺失的宏和函数声明
#ifndef __I2C_H
#define __I2C_H

#include "stm32f10x.h"
#include "Sys.h"
#include <stdint.h>

// I2C引脚定义
#define I2C_SCL_PORT GPIOB
#define I2C_SCL_PIN  GPIO_Pin_10
#define I2C_SDA_PORT GPIOB
#define I2C_SDA_PIN  GPIO_Pin_11

// 寄存器操作宏
#define I2C_SCL_HIGH() (I2C_SCL_PORT->BSRR = I2C_SCL_PIN)
#define I2C_SCL_LOW()  (I2C_SCL_PORT->BRR = I2C_SCL_PIN)
#define I2C_SDA_HIGH() (I2C_SDA_PORT->BSRR = I2C_SDA_PIN)
#define I2C_SDA_LOW()  (I2C_SDA_PORT->BRR = I2C_SDA_PIN)
#define I2C_SDA_READ() (I2C_SDA_PORT->IDR & I2C_SDA_PIN)

// 函数声明
void I2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
uint8_t I2C_SendByte(uint8_t data);
uint8_t I2C_ReceiveByte(uint8_t ack);
uint8_t I2C_WaitAck(void);
void I2C_SendAck(uint8_t ack);  // 添加缺失的声明
uint8_t I2C_Write(uint8_t devAddr, uint8_t regAddr, uint8_t data);
uint8_t I2C_WriteBuffer(uint8_t devAddr, uint8_t regAddr, uint8_t *pBuf, uint16_t len);
uint8_t I2C_Read(uint8_t devAddr, uint8_t regAddr, uint8_t *pData);
uint8_t I2C_ReadBuffer(uint8_t devAddr, uint8_t regAddr, uint8_t *pBuf, uint16_t len);

#endif /* __I2C_H */
