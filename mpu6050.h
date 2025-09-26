#ifndef __MPU6050_H__
#define __MPU6050_H__

#define AD0_LOW//如果MPU6050的AD0口接低电平，则定义AD0_LOW，反之定义AD0_HIGH

#if defined(AD0_LOW)

#define MPU6050_ADDRESS 0x68
#define MPU6050_READ_ADDRESS 0xD0
#define MPU6050_WRITE_ADDRESS 0xD1

#elif defined(AD0_HIGH)

#define MPU6050_ADDRESS 0x69
#define MPU6050_READ_ADDRESS 0xD2
#define MPU6050_WRITE_ADDRESS 0xD3

#endif

#include<stdint.h>

extern MPU6050_I2C_Interface mpu6050_i2c_if;
//MPU6050需要用到I2C通信，MPU6050_Interface为用到的I2C相关操作函数的接口
//用户使用本驱动时，需在mpu6050_config.h文件中
typedef struct
{
    void (*I2C_Init)(void);
    uint8_t (*I2C_ReadRegByte)(uint8_t deviceAddress,uint8_t regAddress);
    uint8_t (*I2C_WriteRegByte)(uint8_t deviceAddress,uint8_t regAddress,uint8_t data);
}MPU6050_I2C_Interface;

void MPU6050_Init(MPU6050_I2C_Interface* mpu6050_i2c_if);
uint8_t MPU6050_GetID(MPU6050_I2C_Interface *mpu6050_i2c_if);
void MPU6050_GetData(int16_t *AccX,int16_t *AccY,int16_t *AccZ,int16_t *GyroX,int16_t *GyroY,int16_t *GyroZ);

#endif