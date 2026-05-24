/*
 * display.c
 *
 *  Created on: May 22, 2026
 *      Author: ASUS
 */
#include "display.h"
#include "systick.h"
#include "i2c.h"

#include <stdio.h>

#include "mpu6050.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"

char buf[50];

void Display_MPU6050(void)
{
	float gz = MPU6050_GetGz();
	float AgZ = MPU6050_GetAngle();
	ssd1306_Fill(Black);

	ssd1306_SetCursor(COL_1, ROW_1);
	snprintf(buf, sizeof(buf), "GyroZ : %.2f", gz);
	ssd1306_WriteString(buf, Font_7x10, White);

	ssd1306_SetCursor(COL_1, ROW_2);
	snprintf(buf, sizeof(buf), "AngleZ: %.2f", AgZ);
	ssd1306_WriteString(buf, Font_7x10, White);

	ssd1306_UpdateScreen();
}

