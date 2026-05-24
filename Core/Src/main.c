#include "main.h"
#include "gpio.h"
#include "i2c.h"
#include "systick.h"
#include "tim.h"
#include "usart.h"

#include <stdio.h>

#include "display.h"
#include "motors.h"
#include "mpu6050.h"
#include "pid.h"
#include "sensor.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include "velocity.h"

PID_t pid_straight;

int main(void)
{
    SysTick_Init();

    GPIO_Init();
    I2C2_Init();
    TIM3_Init();
    TIM1_Init();
    TIM2_Init();
    TIM4_Init();
    USART2_UART_Init();

    MPU6050_Init();
    ssd1306_Init();
    PID_Init(&pid_straight,
             PID_STRAIGHT_KP,
             PID_STRAIGHT_KI,
             PID_STRAIGHT_KD,
             PID_STRAIGHT_INT_LIMIT,
             PID_STRAIGHT_OUT_LIMIT);
//    Velocity_Init();
    Init_OK();

    MPU6050_ResetAngle();
    PID_Reset(&pid_straight);

    uint16_t d_front = 0, d_right = 0, d_left = 0, d_safe = 15;
    uint16_t speed = SPEED_SLOW;

    char buf[50];

    delay_ms(1000);

	while (1)
	{
		Sensor_TrigAll();
		delay_ms(25);
		Sensor_GetAll(&d_front, &d_right, &d_left);
		MPU6050_Update();
		Velocity_Update();
		d_safe = Velocity_SafeDistance();
		snprintf(buf, sizeof(buf), "D_safe: %d", d_safe);
		USART2_SendString(buf);
		Display_MPU6050();

		if (d_front < d_safe)
		{
			PID_Stop();
			Danger_State();
			if (d_right > d_left)
			{
				Turn_Right_90(500);
				delay_ms(25);
				MPU6050_ResetAngle();
			}
			else
			{
				Turn_Left_90(500);
				delay_ms(25);
				MPU6050_ResetAngle();
			}
		}
		else
		{
			if (d_front > 100)
			{
				speed = SPEED_FAST;
				Safe_State();
			}
			else if (d_front >= 50)
			{
				speed = SPEED_MEDIUM;
				Waring_State();
			}
			else
			{
				speed = SPEED_SLOW;
				Waring_State();
			}
			PID_GoStraight(&pid_straight, speed);
		}
	}
}
