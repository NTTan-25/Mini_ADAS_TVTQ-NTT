/*
 * systick.h
 *
 *  Created on: May 14, 2026
 *      Author: ASUS
 */

#ifndef INC_SYSTICK_H_
#define INC_SYSTICK_H_

#include "main.h"

extern volatile uint32_t tick_ms;

void SysTick_Init(void);
void delay_ms(uint32_t ms);
void delay_us(uint32_t ms);

#endif /* INC_SYSTICK_H_ */
