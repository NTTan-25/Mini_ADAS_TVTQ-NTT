/*
 * motor.h
 *
 *  Created on: May 14, 2026
 *      Author: ASUS
 */

#ifndef INC_MOTORS_H_
#define INC_MOTORS_H_

#include "main.h"
#include "tim.h"

#include <stdint.h>
#include <stdlib.h>

#define COUNTS_90DEG  1175u

// Motor R: IN1 = TIM3_CH1(PA7), IN2 = TIM3_CH2(PA6)
void MotorR_Forward (uint16_t duty);
void MotorR_Backward(uint16_t duty);
void MotorR_Stop    (void);
void MotorR_Brake   (void);

// Motor L: IN1 = TIM3_CH1(PA7), IN2 = TIM3_CH2(PA6)
void MotorL_Forward (uint16_t duty);
void MotorL_Backward(uint16_t duty);
void MotorL_Stop    (void);
void MotorL_Brake   (void);

// Encoder right: TIM1_CH1(PA8), TIM1_CH2(PA9)
int16_t Encoder_Right_Read (void);
void    Encoder_Right_Reset(void);

// Encoder left: TIM1_CH1(PA0), TIM1_CH2(PA1)
int16_t Encoder_Left_Read (void);
void    Encoder_Left_Reset(void);

void Turn_Right_90(uint16_t pwm);
void Turn_Left_90 (uint16_t pwm);

#endif /* INC_MOTORS_H_ */
