/*
 * motors.c
 *
 *  Created on: May 14, 2026
 *      Author: ASUS
 */
#include "motors.h"

/* Motor R: IN1 = TIM3_CH1(PA7), IN2 = TIM3_CH2(PA6) */
void MotorR_Forward(uint16_t pwm)
{
    TIM3->CCR1 = pwm;
    TIM3->CCR2 = 0;
}

void MotorR_Backward(uint16_t pwm)
{
    TIM3->CCR1 = 0;
    TIM3->CCR2 = pwm;
}

void MotorR_Stop(void)
{
    TIM3->CCR1 = 0;
    TIM3->CCR2 = 0;
}

void MotorR_Brake(void)
{
    TIM3->CCR1 = PWM_PERIOD - 1;
    TIM3->CCR2 = PWM_PERIOD - 1;
}

/* Motor R: IN1 = TIM3_CH1(PA7), IN2 = TIM3_CH2(PA6) */
void MotorL_Forward(uint16_t pwm)
{
    TIM3->CCR3 = 0;
    TIM3->CCR4 = pwm;
}

void MotorL_Backward(uint16_t pwm)
{
    TIM3->CCR3 = pwm;
    TIM3->CCR4 = 0;
}

void MotorL_Stop(void)
{
    TIM3->CCR3 = 0;
    TIM3->CCR4 = 0;
}

void MotorL_Brake(void)
{
    TIM3->CCR3 = PWM_PERIOD - 1;
    TIM3->CCR4 = PWM_PERIOD - 1;
}

int16_t Encoder_Right_Read(void)
{
	return (int16_t)(TIM1->CNT - 32767);
}

void Encoder_Right_Reset(void)
{
	TIM1->CNT = 32767;
}

int16_t Encoder_Left_Read(void)
{
    return (int16_t)(TIM2->CNT - 32767);
}

void Encoder_Left_Reset(void)
{
    TIM2->CNT = 32767;
}

void Turn_Right_90(uint16_t pwm)
{
    Encoder_Left_Reset();
    Encoder_Right_Reset();

    MotorL_Forward(pwm);
    MotorR_Backward(pwm);

    uint8_t L_done = 0, R_done = 0;

    while (!L_done || !R_done)
    {
        if (!L_done && abs(Encoder_Left_Read()) >= COUNTS_90DEG)
        {
            MotorL_Brake();
            L_done = 1;
        }
        if (!R_done && abs(Encoder_Right_Read()) >= COUNTS_90DEG)
        {
            MotorR_Brake();
            R_done = 1;
        }
    }

    Encoder_Left_Reset();
    Encoder_Right_Reset();
}

void Turn_Left_90(uint16_t pwm)
{
    Encoder_Left_Reset();
    Encoder_Right_Reset();

    MotorR_Forward(pwm);
    MotorL_Backward(pwm);

    uint8_t L_done = 0, R_done = 0;

    while (!L_done || !R_done)
    {
        if (!L_done && abs(Encoder_Left_Read()) >= COUNTS_90DEG)
        {
            MotorL_Brake();
            L_done = 1;
        }
        if (!R_done && abs(Encoder_Right_Read()) >= COUNTS_90DEG)
        {
            MotorR_Brake();
            R_done = 1;
        }
    }

    Encoder_Left_Reset();
    Encoder_Right_Reset();
}
