/*
 * mpu6050.h
 *
 *  Created on: 10 Jun 2026
 *      Author: Hamid
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#define MPU6050_ADDR         	0x68 << 1  // 0xD0 (8-bit for HAL)
#define MPU6050_WHO_AM_I     	0x75
#define MPU6050_PWR_MGMT_1   	0x6B
#define MPU6050_ACCEL_XOUT_H 	0x3B
#define MPU6050_GYRO_XOUT_H  	0x43
#define SAMPLE_TIME				5e-3
#define ACC_MAX					2.0
#define GYRO_MAX				250.0

typedef struct {
    float acc_x;
    float acc_y;
    float acc_z;
    float gyro_x;
    float gyro_y;
    float gyro_z;
} MPU6050_Data_t;

void MPU6050_Init(I2C_HandleTypeDef *hi2c);
void MPU6050_Read_Raw(I2C_HandleTypeDef *hi2c);
void MPU6050_Convert_To_Physical(MPU6050_Data_t* data);


#endif /* INC_MPU6050_H_ */
