#include "mpu6050.h"
#include "mpu6050_reg.h"

void MPU6050_Init(MPU6050_I2C_Interface *mpu6050_i2c_if)
{
    mpu6050_i2c_if->I2C_Init(); // 初始化底层I2C

    // 下面对MPU6050的寄存器初始化，对照MPU6050手册的寄存器描述配置
    // 此处仅配置部分重要寄存器
    mpu6050_i2c_if->I2C_WriteRegByte(MPU6050_ADDRESS, MPU6050_PWR_MGMT_1, 0x01);  // 电源管理寄存器1，取消睡眠模式，选择时钟源为X轴陀螺仪
    mpu6050_i2c_if->I2C_WriteRegByte(MPU6050_ADDRESS, MPU6050_PWR_MGMT_2, 0X00);  // 电源管理寄存器2，保持默认值0，所有轴均不待机
    mpu6050_i2c_if->I2C_WriteRegByte(MPU6050_ADDRESS, MPU6050_SMPLRT_DIV, 0X09);  // 采样率分频寄存器，配置采样率
    mpu6050_i2c_if->I2C_WriteRegByte(MPU6050_ADDRESS, MPU6050_CONFIG, 0x06);      // 配置寄存器，配置DLPF
    mpu6050_i2c_if->I2C_WriteRegByte(MPU6050_ADDRESS, MPU6050_GYRO_CONFIG, 0x18); // 陀螺仪配置寄存器，选择满量程为±2000°/s
    mpu6050_i2c_if->I2C_WriteRegByte(MPU6050_ADDRESS, MPU6050_GYRO_CONFIG, 0x18); // 加速度计配置寄存器，选择满量程为±16g
}

uint8_t MPU6050_GetID(MPU6050_I2C_Interface *mpu6050_i2c_if)
{
    return mpu6050_i2c_if->I2C_ReadRegByte(MPU6050_ADDRESS, MPU6050_WHO_AM_I);
}
void MPU6050_GetData(int16_t *AccX, int16_t *AccY, int16_t *AccZ, int16_t *GyroX, int16_t *GyroY, int16_t *GyroZ);