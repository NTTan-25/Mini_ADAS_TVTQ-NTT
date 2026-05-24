/*
 * systick.c
 *
 *  Created on: May 14, 2026
 *      Author: ASUS
 */
// systick.c
#include "systick.h"
#include <stdint.h>

volatile uint32_t tick_ms = 0;

void SysTick_Init(void)
{
    // 8MHz / 8 = 1MHz -> mỗi tick = 1us
    // Reload = 1000 -> ngắt mỗi 1ms
    SysTick->LOAD = 1000;  // Reload value
    SysTick->VAL  = 0;         // Clear current value
    SysTick->CTRL = (1 << 1)   // TICKINT: enable interrupt
                  | (1 << 0);  // ENABLE: start counter
                               // CLKSOURCE = 0: AHB/8 = 1MHz
}

void delay_ms(uint32_t ms)
{
    uint32_t start = tick_ms;
    while ((tick_ms - start) < ms);
}

void delay_us(uint32_t ms)
{
	for(int i = 0; i < ms; i++) {}
}
