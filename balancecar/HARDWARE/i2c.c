// i2c.c
#include "i2c.h"
#include "delay.h"
#include <stddef.h>

/**
 * @brief  初始化I2C接口（寄存器操作方式）
 * @param  无
 * @retval 无
 */
// i2c.c - 修改I2C_Init函数
void I2C_Init(void)
{
    // 使能GPIOB时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    
    // 配置SCL引脚(PB10)为开漏输出，50MHz
    GPIOB->CRH &= ~(0xF << 8);  // 清空PB10的配置位（位8-11）
    GPIOB->CRH |= (0x3 << 8) | (0x1 << 10);  // 输出模式50MHz + 开漏输出
    
    // 配置SDA引脚(PB11)为开漏输出，50MHz
    GPIOB->CRH &= ~(0xF << 12); // 清空PB11的配置位（位12-15）
    GPIOB->CRH |= (0x3 << 12) | (0x1 << 14); // 输出模式50MHz + 开漏输出
    
    // 初始电平拉高
    I2C_SCL_HIGH();
    I2C_SDA_HIGH();
    delay_ms(1);  // 等待稳定
}

// 以下函数实现与原代码一致，省略重复内容...
/**
 * @brief  发送I2C起始信号
 * @param  无
 * @retval 无
 */
void I2C_Start(void)
{
    I2C_SDA_HIGH();
    I2C_SCL_HIGH();
    delay_us(5);
    I2C_SDA_LOW();  // SDA线从高到低变化，产生起始信号
    delay_us(5);
    I2C_SCL_LOW();  // 钳位SCL线，准备发送数据
}

/**
 * @brief  发送I2C停止信号
 * @param  无
 * @retval 无
 */
void I2C_Stop(void)
{
    I2C_SDA_LOW();
    I2C_SCL_HIGH();
    delay_us(5);
    I2C_SDA_HIGH();  // SDA线从低到高变化，产生停止信号
    delay_us(5);
}

/**
 * @brief  发送一个字节并等待应答
 * @param  data: 要发送的字节
 * @retval 1-收到应答，0-未收到应答
 */
uint8_t I2C_SendByte(uint8_t data)
{
    uint8_t i;
    
    for(i = 0; i < 8; i++)
    {
        // 发送高位在前
        if(data & 0x80)
            I2C_SDA_HIGH();
        else
            I2C_SDA_LOW();
            
        data <<= 1;
        delay_us(5);
        I2C_SCL_HIGH();  // 时钟线高电平，从机读取数据
        delay_us(5);
        I2C_SCL_LOW();   // 时钟线低电平，准备下一位数据
        delay_us(5);
    }
    
    return I2C_WaitAck();  // 等待从机应答
}

/**
 * @brief  接收一个字节并发送应答
 * @param  ack: 1-发送非应答，0-发送应答
 * @retval 接收到的字节
 */
uint8_t I2C_ReceiveByte(uint8_t ack)
{
    uint8_t i, data = 0;
    
    I2C_SDA_HIGH();  // 释放SDA线，准备接收数据
    
    for(i = 0; i < 8; i++)
    {
        data <<= 1;
        I2C_SCL_HIGH();  // 时钟线高电平，读取数据
        delay_us(5);
        
        if(I2C_SDA_READ())
            data |= 0x01;
            
        I2C_SCL_LOW();  // 时钟线低电平，准备下一位
        delay_us(5);
    }
    
    // 发送应答信号
    if(ack)
        I2C_SDA_HIGH();  // 非应答
    else
        I2C_SDA_LOW();   // 应答
        
    delay_us(5);
    I2C_SCL_HIGH();
    delay_us(5);
    I2C_SCL_LOW();
    I2C_SDA_HIGH();  // 释放SDA线
    
    return data;
}

/**
 * @brief  等待应答信号
 * @param  无
 * @retval 1-收到应答，0-未收到应答
 */
uint8_t I2C_WaitAck(void)
{
    uint8_t timeout = 0;
    
    I2C_SDA_HIGH();  // 释放SDA线
    delay_us(5);
    I2C_SCL_HIGH();  // 时钟线高电平，等待应答
    delay_us(5);
    
    // 等待应答（从机拉低SDA）
    while(I2C_SDA_READ())
    {
        timeout++;
        if(timeout > 20)
        {
            I2C_Stop();
            return 0;  // 超时未收到应答
        }
        delay_us(5);
    }
    
    I2C_SCL_LOW();  // 时钟线低电平
    return 1;       // 收到应答
}

/**
 * @brief  向指定设备寄存器写入一个字节
 * @param  devAddr: 设备地址（7位）
 * @param  regAddr: 寄存器地址
 * @param  data: 要写入的数据
 * @retval 1-成功，0-失败
 */
uint8_t I2C_Write(uint8_t devAddr, uint8_t regAddr, uint8_t data)
{
    I2C_Start();
    
    // 发送设备写地址（7位地址+写位0）
    if(!I2C_SendByte((devAddr << 1) | 0))
    {
        I2C_Stop();
        return 0;
    }
    
    // 发送寄存器地址
    if(!I2C_SendByte(regAddr))
    {
        I2C_Stop();
        return 0;
    }
    
    // 发送数据
    if(!I2C_SendByte(data))
    {
        I2C_Stop();
        return 0;
    }
    
    I2C_Stop();
    return 1;
}

/**
 * @brief  向指定设备寄存器写入多个字节
 * @param  devAddr: 设备地址（7位）
 * @param  regAddr: 寄存器地址
 * @param  pBuf: 数据缓冲区
 * @param  len: 数据长度
 * @retval 1-成功，0-失败
 */
uint8_t I2C_WriteBuffer(uint8_t devAddr, uint8_t regAddr, uint8_t *pBuf, uint16_t len)
{
    uint16_t i;
    
    if(pBuf == NULL || len == 0)
        return 0;
        
    I2C_Start();
    
    // 发送设备写地址
    if(!I2C_SendByte((devAddr << 1) | 0))
    {
        I2C_Stop();
        return 0;
    }
    
    // 发送寄存器地址
    if(!I2C_SendByte(regAddr))
    {
        I2C_Stop();
        return 0;
    }
    
    // 发送数据
    for(i = 0; i < len; i++)
    {
        if(!I2C_SendByte(pBuf[i]))
        {
            I2C_Stop();
            return 0;
        }
    }
    
    I2C_Stop();
    return 1;
}

/**
 * @brief  从指定设备寄存器读取一个字节
 * @param  devAddr: 设备地址（7位）
 * @param  regAddr: 寄存器地址
 * @param  pData: 接收数据缓冲区
 * @retval 1-成功，0-失败
 */
uint8_t I2C_Read(uint8_t devAddr, uint8_t regAddr, uint8_t *pData)
{
    if(pData == NULL)
        return 0;
        
    I2C_Start();
    
    // 发送设备写地址
    if(!I2C_SendByte((devAddr << 1) | 0))
    {
        I2C_Stop();
        return 0;
    }
    
    // 发送寄存器地址
    if(!I2C_SendByte(regAddr))
    {
        I2C_Stop();
        return 0;
    }
    
    // 重复起始信号
    I2C_Start();
    
    // 发送设备读地址（7位地址+读位1）
    if(!I2C_SendByte((devAddr << 1) | 1))
    {
        I2C_Stop();
        return 0;
    }
    
    // 读取数据（发送非应答）
    *pData = I2C_ReceiveByte(1);
    I2C_Stop();
    
    return 1;
}

/**
 * @brief  从指定设备寄存器读取多个字节
 * @param  devAddr: 设备地址（7位）
 * @param  regAddr: 寄存器地址
 * @param  pBuf: 接收数据缓冲区
 * @param  len: 数据长度
 * @retval 1-成功，0-失败
 */
uint8_t I2C_ReadBuffer(uint8_t devAddr, uint8_t regAddr, uint8_t *pBuf, uint16_t len)
{
    uint16_t i;
    
    if(pBuf == NULL || len == 0)
        return 0;
        
    I2C_Start();
    
    // 发送设备写地址
    if(!I2C_SendByte((devAddr << 1) | 0))
    {
        I2C_Stop();
        return 0;
    }
    
    // 发送寄存器地址
    if(!I2C_SendByte(regAddr))
    {
        I2C_Stop();
        return 0;
    }
    
    // 重复起始信号
    I2C_Start();
    
    // 发送设备读地址
    if(!I2C_SendByte((devAddr << 1) | 1))
    {
        I2C_Stop();
        return 0;
    }
    
    // 读取数据
    for(i = 0; i < len; i++)
    {
        // 最后一个字节发送非应答，其余发送应答
        pBuf[i] = I2C_ReceiveByte((i == len - 1) ? 1 : 0);
    }
    
    I2C_Stop();
    return 1;
}
