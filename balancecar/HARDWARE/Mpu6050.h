#ifndef __MPU6050_H
#define __MPU6050_H

#include "stm32f10x.h"
#include "i2c.h"

// MPU6050 基础信息寄存器
#define MPU6050_WHO_AM_I        0x75  // 设备ID寄存器，默认值0x68

// MPU6050 地址定义
#define MPU6050_ADDR        0x68  // 7位地址
#define MPU6050_WRITE_ADDR  (MPU6050_ADDR << 1)     // 写地址：0xD0
#define MPU6050_READ_ADDR   ((MPU6050_ADDR << 1) | 1) // 读地址：0xD1

// 电源管理寄存器
#define MPU6050_PWR_MGMT_1      0x6B  // 电源管理1，控制设备复位、时钟源选择
#define MPU6050_PWR_MGMT_2      0x6C  // 电源管理2，控制各轴传感器休眠状态

// 配置与采样率寄存器
#define MPU6050_SMPLRT_DIV      0x19  // 采样率分频器，采样率 = 陀螺仪输出率 / (1 + 分频值)
#define MPU6050_CONFIG          0x1A  // 配置寄存器，控制低通滤波器设置

// 传感器配置寄存器
#define MPU6050_GYRO_CONFIG     0x1B  // 陀螺仪配置，控制量程选择、自检设置
#define MPU6050_ACCEL_CONFIG    0x1C  // 加速度计配置，控制量程选择、自检设置

// 加速度计数据寄存器（16位数据，高8位在前）
#define MPU6050_ACCEL_XOUT_H    0x3B  // X轴加速度高8位
#define MPU6050_ACCEL_XOUT_L    0x3C  // X轴加速度低8位
#define MPU6050_ACCEL_YOUT_H    0x3D  // Y轴加速度高8位
#define MPU6050_ACCEL_YOUT_L    0x3E  // Y轴加速度低8位
#define MPU6050_ACCEL_ZOUT_H    0x3F  // Z轴加速度高8位
#define MPU6050_ACCEL_ZOUT_L    0x40  // Z轴加速度低8位

// 陀螺仪数据寄存器（16位数据，高8位在前）
#define MPU6050_GYRO_XOUT_H     0x43  // X轴陀螺仪高8位
#define MPU6050_GYRO_XOUT_L     0x44  // X轴陀螺仪低8位
#define MPU6050_GYRO_YOUT_H     0x45  // Y轴陀螺仪高8位
#define MPU6050_GYRO_YOUT_L     0x46  // Y轴陀螺仪低8位
#define MPU6050_GYRO_ZOUT_H     0x47  // Z轴陀螺仪高8位
#define MPU6050_GYRO_ZOUT_L     0x48  // Z轴陀螺仪低8位

// 陀螺仪量程定义（对应MPU6050_GYRO_CONFIG寄存器的FS_SEL位）
#define MPU6050_GYRO_RANGE_250  0x00  // ±250°/s，灵敏度131 LSB/(°/s)
#define MPU6050_GYRO_RANGE_500  0x08  // ±500°/s，灵敏度65.5 LSB/(°/s)
#define MPU6050_GYRO_RANGE_1000 0x10  // ±1000°/s，灵敏度32.8 LSB/(°/s)
#define MPU6050_GYRO_RANGE_2000 0x18  // ±2000°/s，灵敏度16.4 LSB/(°/s)

// 加速度计量程定义（对应MPU6050_ACCEL_CONFIG寄存器的AFS_SEL位）
#define MPU6050_ACCEL_RANGE_2G  0x00  // ±2g，灵敏度16384 LSB/g
#define MPU6050_ACCEL_RANGE_4G  0x08  // ±4g，灵敏度8192 LSB/g
#define MPU6050_ACCEL_RANGE_8G  0x10  // ±8g，灵敏度4096 LSB/g
#define MPU6050_ACCEL_RANGE_16G 0x18  // ±16g，灵敏度2048 LSB/g

// 选择使用的量程
#define Gyro_Range  MPU6050_GYRO_RANGE_2000
#define Accel_Range MPU6050_ACCEL_RANGE_16G

// 函数声明
void MPU6050_WriteReg(uint8_t RegAddress, uint8_t Data);
uint8_t MPU6050_ReadReg(uint8_t RegAddress);
void MPU6050_SetPowerMode(uint8_t mode);
void MPU6050_SetSampleRate(uint8_t div);
void MPU6050_EnableSensors(void);
void MPU6050_ReadAccel(int16_t *ax, int16_t *ay, int16_t *az);
void MPU6050_ReadGyro(int16_t *gx, int16_t *gy, int16_t *gz);
float MPU6050_ConvertAccel(int16_t value, uint8_t range);
float MPU6050_ConvertGyro(int16_t value, uint8_t range);
void MPU6050_Init(void);
void MPU6050_ReadSensors(float *ax, float *ay, float *az, float *gx, float *gy, float *gz);

#endif /* __MPU6050_H */
