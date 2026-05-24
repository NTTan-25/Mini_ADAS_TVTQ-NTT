/*
 * MPU6050.h
 *
 *  Created on: May 6, 2026
 *      Author: ASUS
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#include "main.h"

#define MPU6050_CALIB_SAMPLES   200
#define MPU6050_DEADBAND        0.1f
#define GYRO_SCALE              131.0f

void  MPU6050_Init      (void);
void  MPU6050_Update    (void);
void  MPU6050_ResetAngle(void);
float MPU6050_GetGz     (void);
float MPU6050_GetAngle  (void);

#endif /* INC_MPU6050_H_ */
