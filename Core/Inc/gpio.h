/*
 * gpio.h
 *
 *  Created on: May 8, 2026
 *      Author: ASUS
 */

#ifndef INC_GPIO_H_
#define INC_GPIO_H_

#include "main.h"

#define LED_Green   10 // PA10
#define LED_Yellow  15 // PB15
#define LED_Red     14 // PB14
#define LED_OnBroad 13 // PC13

#define Button 4  // PA4
#define Buzzer 11 // PA11

#define Trig_F 12 // PA12
#define Trig_L  9 // PB9
#define Trig_R 13 // PB13

void RCC_Enable(void);
void LED_Init(void);
void Button_Init(void);
void Buzzer_Init(void);
void Trig_Init(void);
void GPIO_Init(void);

void Danger_State(void);
void Waring_State(void);
void Safe_State(void);

void Init_OK(void);

#endif /* INC_GPIO_H_ */

