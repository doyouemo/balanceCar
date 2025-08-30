#include "Mpu6050.h"
#include "delay.h"  // 假设存在基本的延时函数


/**
 * @brief  向MPU6050寄存器写入数据
 * @param  RegAddress: 寄存器地址
 * @param  Data: 要写入的数据
 * @retval 无
 */
void MPU6050_WriteReg(uint8_t RegAddress, uint8_t Data)
{
    I2C_Start();
    I2C_SendByte(MPU6050_WRITE_ADDR);  // 发送设备地址（写操作）
    I2C_SendByte(RegAddress);          // 发送寄存器地址
    I2C_SendByte(Data);                // 发送数据
    I2C_Stop();
    delay_ms(1);  // 稍作延时
}

/**
 * @brief  从MPU6050寄存器读取数据
 * @param  RegAddress: 寄存器地址
 * @retval 读取到的数据
 */
uint8_t MPU6050_ReadReg(uint8_t RegAddress)
{
    uint8_t Data;
    
    I2C_Start();
    I2C_SendByte(MPU6050_WRITE_ADDR);  // 发送设备地址（写操作）
    I2C_SendByte(RegAddress);          // 发送寄存器地址
    
    I2C_Start();
    I2C_SendByte(MPU6050_READ_ADDR);   // 发送设备地址（读操作）
    Data = I2C_ReceiveByte(1);         // 读取数据，发送非应答
    I2C_Stop();
    
    return Data;
}

/**
 * @brief  设置MPU6050的电源模式
 * @param  mode: 电源模式配置值
 * @retval 无
 */
void MPU6050_SetPowerMode(uint8_t mode)
{
    MPU6050_WriteReg(MPU6050_PWR_MGMT_1, mode);
}

/**
 * @brief  设置MPU6050的采样率
 * @param  div: 采样率分频值
 * @retval 无
 */
void MPU6050_SetSampleRate(uint8_t div)
{
    MPU6050_WriteReg(MPU6050_SMPLRT_DIV, div);
}

/**
 * @brief  启用MPU6050传感器
 * @param  无
 * @retval 无
 */
void MPU6050_EnableSensors(void)
{
    MPU6050_WriteReg(MPU6050_PWR_MGMT_1, 0x00);  // 启用设备
}

/**
 * @brief  读取加速度计数据
 * @param  ax, ay, az: 存储加速度数据的指针
 * @retval 无
 */
void MPU6050_ReadAccel(int16_t *ax, int16_t *ay, int16_t *az)
{

    uint8_t buffer[6];
    
    // 连续读取6个字节的数据
    // 设置要读取的寄存器地址
    I2C_Start();
    I2C_SendByte(MPU6050_WRITE_ADDR);
    I2C_SendByte(MPU6050_ACCEL_XOUT_H);
    I2C_Stop();
    
    I2C_Start();
    I2C_SendByte(MPU6050_READ_ADDR);
    
    // 读取前5个字节，发送应答
    for(uint8_t i = 0; i < 5; i++)
    {
        buffer[i] = I2C_ReceiveByte(0);  // 发送应答
    }
    // 读取第6个字节，发送非应答
    buffer[5] = I2C_ReceiveByte(1);
    
    I2C_Stop();
    
    // 组合为16位数据
    *ax = (buffer[0] << 8) | buffer[1];
    *ay = (buffer[2] << 8) | buffer[3];
    *az = (buffer[4] << 8) | buffer[5];
		
}

/**
 * @brief  读取陀螺仪数据
 * @param  gx, gy, gz: 存储陀螺仪数据的指针
 * @retval 无
 */
void MPU6050_ReadGyro(int16_t *gx, int16_t *gy, int16_t *gz)
{
    uint8_t buffer[6];
    
    // 连续读取6个字节的数据
    I2C_Start();
    I2C_SendByte(MPU6050_WRITE_ADDR);
    I2C_SendByte(MPU6050_GYRO_XOUT_H);
    I2C_Stop();
    
    I2C_Start();
    I2C_SendByte(MPU6050_READ_ADDR);
    I2C_WaitAck();
    
    // 读取前5个字节，发送应答
    for(uint8_t i = 0; i < 5; i++)
    {
        buffer[i] = I2C_ReceiveByte(0);  // 发送应答
    }
    // 读取第6个字节，发送非应答
    buffer[5] = I2C_ReceiveByte(1);
    
    I2C_Stop();
    
    // 组合为16位数据
    *gx = (buffer[0] << 8) | buffer[1];
    *gy = (buffer[2] << 8) | buffer[3];
    *gz = (buffer[4] << 8) | buffer[5];
}

/**
 * @brief  将加速度原始值转换为g单位
 * @param  value: 原始加速度值
 * @param  range: 加速度计量程
 * @retval 转换后的加速度值（单位：g）
 */
float MPU6050_ConvertAccel(int16_t value, uint8_t range)
{
    float factor;
    
    switch(range)
    {
        case MPU6050_ACCEL_RANGE_2G:  factor = 16384.0f; break;
        case MPU6050_ACCEL_RANGE_4G:  factor = 8192.0f;  break;
        case MPU6050_ACCEL_RANGE_8G:  factor = 4096.0f;  break;
        case MPU6050_ACCEL_RANGE_16G: factor = 2048.0f;  break;
        default:                      factor = 16384.0f; break;
    }
    
    return (float)value / factor;
}

/**
 * @brief  将陀螺仪原始值转换为°/s单位
 * @param  value: 原始陀螺仪值
 * @param  range: 陀螺仪量程
 * @retval 转换后的角速度值（单位：°/s）
 */
float MPU6050_ConvertGyro(int16_t value, uint8_t range)
{
    float factor;
    
    switch(range)
    {
        case MPU6050_GYRO_RANGE_250:  factor = 131.0f; break;
        case MPU6050_GYRO_RANGE_500:  factor = 65.5f;  break;
        case MPU6050_GYRO_RANGE_1000: factor = 32.8f;  break;
        case MPU6050_GYRO_RANGE_2000: factor = 16.4f;  break;
        default:                      factor = 131.0f; break;
    }
    
    return (float)value / factor;
}

/**
 * @brief  初始化MPU6050
 * @param  无
 * @retval 无
 */
void MPU6050_Init(void)
{
    // 复位设备
    MPU6050_WriteReg(MPU6050_PWR_MGMT_1, 0x80);
    delay_ms(100);
    
    // 唤醒设备，选择时钟源
    MPU6050_WriteReg(MPU6050_PWR_MGMT_1, 0x01);  // 使用X轴陀螺仪作为时钟源
    delay_ms(10);
    
    // 设置采样率分频器
    MPU6050_WriteReg(MPU6050_SMPLRT_DIV, 0x07);  // 1kHz/(7+1)=125Hz
    delay_ms(10);
    
    // 设置数字低通滤波器
    MPU6050_WriteReg(MPU6050_CONFIG, 0x06);      // 5Hz低通滤波器
    delay_ms(10);
    
    // 配置陀螺仪量程
    MPU6050_WriteReg(MPU6050_GYRO_CONFIG, Gyro_Range);
    delay_ms(10);
    
    // 配置加速度计量程
    MPU6050_WriteReg(MPU6050_ACCEL_CONFIG, Accel_Range);
    delay_ms(10);
    
    // 禁用所有中断
    MPU6050_WriteReg(0x38, 0x00);
    delay_ms(10);
    
    // 禁用FIFO
    MPU6050_WriteReg(0x23, 0x00);
    delay_ms(10);
    
    // 启用所有传感器
    MPU6050_WriteReg(MPU6050_PWR_MGMT_2, 0x00);
    delay_ms(100);  // 等待传感器稳定
}

/**
 * @brief  读取所有传感器数据并转换为物理单位
 * @param  ax, ay, az: 存储加速度数据的指针（单位：g）
 * @param  gx, gy, gz: 存储陀螺仪数据的指针（单位：°/s）
 * @retval 无
 */
void MPU6050_ReadSensors(float *ax, float *ay, float *az, float *gx, float *gy, float *gz)
{
	
    int16_t raw_ax, raw_ay, raw_az;
    int16_t raw_gx, raw_gy, raw_gz;
    
    // 读取原始数据
    MPU6050_ReadAccel(&raw_ax, &raw_ay, &raw_az);
    MPU6050_ReadGyro(&raw_gx, &raw_gy, &raw_gz);
    
    // 转换为物理单位
    *ax = MPU6050_ConvertAccel(raw_ax, Accel_Range);
    *ay = MPU6050_ConvertAccel(raw_ay, Accel_Range);
    *az = MPU6050_ConvertAccel(raw_az, Accel_Range);
    
    *gx = MPU6050_ConvertGyro(raw_gx, Gyro_Range);
    *gy = MPU6050_ConvertGyro(raw_gy, Gyro_Range);
    *gz = MPU6050_ConvertGyro(raw_gz, Gyro_Range);
	
}
