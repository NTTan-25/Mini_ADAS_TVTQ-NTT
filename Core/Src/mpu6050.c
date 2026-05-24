/*
 * mpu6050.c
 *
 *  Created on: May 22, 2026
 *      Author: ASUS
 */
#include "mpu6050.h"
#include "i2c.h"
#include "systick.h"

#include <stdint.h>


#define MPU6050_ADDR 0xD0

#define SMPLRT_DIV_REG 0x19
#define GYRO_CONFIG_REG 0x1B
#define ACCEL_CONFIG_REG 0x1C
#define ACCEL_XOUT_H_REG 0x3B
#define TEMP_OUT_H_REG 0x41
#define GYRO_XOUT_H_REG 0x43
#define PWR_MGMT_1_REG 0x6B
#define WHO_AM_I_REG 0x75

static float    s_gyroZ_offset = 0.0f;
static float    s_gyroZ_dps    = 0.0f;
static float    s_angle_deg    = 0.0f;
static uint32_t s_lastTime     = 0;

static int16_t MPU6050_ReadRawGz(void)
{
    uint8_t buf[2];
    I2C2_Mem_Read(MPU6050_ADDR, 0x47, buf, 2);
    return (int16_t)(buf[0] << 8 | buf[1]);
}

void MPU6050_Init(void)
{
	uint8_t check, data;
	I2C2_Mem_Read(MPU6050_ADDR, WHO_AM_I_REG, &check, 1);
	if (check == 104)
	{
		// Power management register write all 0's to wake up sensor
		data = 0;
		I2C2_Mem_Write(MPU6050_ADDR, PWR_MGMT_1_REG, &data, 1);
		// Set data rate of 1KHz by writing SMPRT_DIV register
		data = 0x07;
		I2C2_Mem_Write(MPU6050_ADDR, SMPLRT_DIV_REG, &data, 1);
		// Writing both register with 0 to set full scale range
		data = 0x00;
		I2C2_Mem_Write(MPU6050_ADDR, ACCEL_CONFIG_REG, &data, 1);

		data = 0x00;
		I2C2_Mem_Write(MPU6050_ADDR, GYRO_CONFIG_REG, &data, 1);
	}

    long sum = 0;
    for (uint16_t i = 0; i < MPU6050_CALIB_SAMPLES; i++)
    {
        sum += MPU6050_ReadRawGz();
        delay_ms(5);
    }
    s_gyroZ_offset = (float)sum / (float)MPU6050_CALIB_SAMPLES;

    s_gyroZ_dps = 0.0f;
    s_angle_deg = 0.0f;
    s_lastTime  = tick_ms;
}

void MPU6050_Update(void)
{
    uint32_t now = tick_ms;
    float dt = (float)(now - s_lastTime) * 0.001f;
    s_lastTime = now;

    if (dt <= 0.0f || dt > 0.5f) return;

    int16_t raw = MPU6050_ReadRawGz();
    s_gyroZ_dps = ((float)raw - s_gyroZ_offset) / GYRO_SCALE;

    if (s_gyroZ_dps > -MPU6050_DEADBAND && s_gyroZ_dps < MPU6050_DEADBAND)
        s_gyroZ_dps = 0.0f;

    s_angle_deg += s_gyroZ_dps * dt;
}

void  MPU6050_ResetAngle(void)
{
	s_angle_deg = 0.0f;
	s_lastTime = tick_ms;
}

float MPU6050_GetGz (void)
{
	return s_gyroZ_dps;
}

float MPU6050_GetAngle(void)
{
	return s_angle_deg;
}

