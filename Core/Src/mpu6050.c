/*
 * mpu6050.c
 *
 *  Created on: 10 Jun 2026
 *      Author: Hamid
 */
#include "main.h"
#include "mpu6050.h"
#include <stdio.h>

static int16_t Accel_X, Accel_Y, Accel_Z;
static int16_t Gyro_X, Gyro_Y, Gyro_Z;

void MPU6050_Init(I2C_HandleTypeDef *hi2c)
{
    uint8_t check;
    uint8_t data = 0x00;

    /* Check if MPU6050 is connected */
    if(HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, MPU6050_WHO_AM_I,
                        I2C_MEMADD_SIZE_8BIT, &check, 1, 100) == HAL_OK)
    {
        if(check == 0x68)
            printf("MPU6050 detected!\r\n");
        else
            printf("Wrong device ID: 0x%02X\r\n", check);
    }
    else
    {
        printf("MPU6050 not found!\r\n");
        return;
    }

    /* Wake up MPU6050 (write 0x00 to power management register) */
    HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, MPU6050_PWR_MGMT_1,
                      I2C_MEMADD_SIZE_8BIT, &data, 1, 100);
}

void MPU6050_Read_Raw(I2C_HandleTypeDef *hi2c)
{
    uint8_t data[14];

    /* Read 14 bytes starting from ACCEL_XOUT_H */
    HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, MPU6050_ACCEL_XOUT_H,
                     I2C_MEMADD_SIZE_8BIT, data, 14, 100);

    /* Combine high and low bytes for accelerometer */
    Accel_X = (int16_t)((data[0] << 8) | data[1]);
    Accel_Y = (int16_t)((data[2] << 8) | data[3]);
    Accel_Z = (int16_t)((data[4] << 8) | data[5]);

    /* Combine high and low bytes for gyroscope */
    Gyro_X = (int16_t)((data[8] << 8) | data[9]);
    Gyro_Y = (int16_t)((data[10] << 8) | data[11]);
    Gyro_Z = (int16_t)((data[12] << 8) | data[13]);
}

void MPU6050_Convert_To_Physical(MPU6050_Data_t* data)
{
    /* Accelerometer: ±2g range → 16384 LSB/g */
    data->acc_x = Accel_X / 16384.0;
    data->acc_y = Accel_Y / 16384.0;
    data->acc_z = Accel_Z / 16384.0;

    /* Gyroscope: ±250°/s range → 131 LSB/°/s */
    data->gyro_x = Gyro_X / 131.0;
    data->gyro_y = Gyro_Y / 131.0;
    data->gyro_z = Gyro_Z / 131.0;
}
