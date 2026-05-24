/*
 * tim.c
 *
 *  Created on: May 8, 2026
 *      Author: ASUS
 */
#include "tim.h"

static void TIM1_GPIO_Init(void)
{
    RCC->APB2ENR |= (1 << 2); // I/O port A clock enable

    // CNF: 01 Floating input - MODE: 00 Input mode

    // PA8 - TIM1_CH1 (Encoder phase A)
    GPIOA->CRH &= ~(15 << ((8 - 8) * 4)); // Reset
    GPIOA->CRH |=  ( 4 << ((8 - 8) * 4)); // CNF: 01, MODE: 00

    // PA9 - TIM1_CH2 (Encoder phase B)
    GPIOA->CRH &= ~(15 << ((9 - 8) * 4)); // Reset
    GPIOA->CRH |=  ( 4 << ((9 - 8) * 4)); // CNF: 01, MODE: 00
}


/* TIM1 - Encoder Mode (Right)
 * PA0=CH1 (phase A), PA1=CH2 (phase B)
 */
void TIM1_Init(void)
{
    TIM1_GPIO_Init();

    RCC->APB2ENR |= (1 << 11); // TIM1 timer clock enable

    TIM1->PSC = 0;     // Prescaler: no prescaler
    TIM1->ARR = 65535; // Auto-reload: max

    // CC1S: IC1 mapped on TI1 | CC2S: IC2 mapped on TI2
    TIM1->CCMR1 &= ~(3 << 0); // CC1S reset
    TIM1->CCMR1 |=  (1 << 0); // CC1S: IC1 -> TI1
    TIM1->CCMR1 &= ~(3 << 8); // CC2S reset
    TIM1->CCMR1 |=  (1 << 8); // CC2S: IC2 -> TI2

    // Input filter: 8 samples
    TIM1->CCMR1 &= ~(15 << 4);  // IC1F reset
    TIM1->CCMR1 |=  ( 3 << 4);  // IC1F: 8 samples
    TIM1->CCMR1 &= ~(15 << 12); // IC2F reset
    TIM1->CCMR1 |=  ( 3 << 12); // IC2F: 8 samples

    // Polarity: rising edge
    TIM1->CCER  &= ~(1 << 1); // CC1P: non-inverted (rising)
    TIM1->CCER  &= ~(1 << 5); // CC2P: non-inverted (rising)

    TIM1->CCER  |=  (1 << 0); // CC1E: CH1 capture enable
    TIM1->CCER  |=  (1 << 4); // CC2E: CH2 capture enable

    // SMS: Encoder Mode 3 (count on both TI1 and TI2 edges -> x4)
    TIM1->SMCR  &= ~(7 << 0); // SMS reset
    TIM1->SMCR  |=  (3 << 0); // SMS: 011 = Encoder Mode 3

    TIM1->CNT    =  32767;    // Giữa 0..65535 để đếm cả + và -
    TIM1->CR1   |=  (1 << 0); // CEN: counter enable

}

static void TIM2_GPIO_Init(void)
{
    RCC->APB2ENR |= (1 << 2); // I/O port A clock enable

    // CNF: 01 Floating input - MODE: 00 Input mode

    // PA0 - TIM2_CH1 (Encoder Left phase A)
    GPIOA->CRL &= ~(15 << (0 * 4)); // Reset
    GPIOA->CRL |=  ( 4 << (0 * 4)); // CNF: 01, MODE: 00

    // PA1 - TIM2_CH2 (Encoder Left phase B)
    GPIOA->CRL &= ~(15 << (1 * 4)); // Reset
    GPIOA->CRL |=  ( 4 << (1 * 4)); // CNF: 01, MODE: 00
}


void TIM2_Init(void)
{
    TIM2_GPIO_Init();

    RCC->APB1ENR |= (1 << 0); // TIM2 timer clock enable

    TIM2->PSC = 0;     // Prescaler: no prescaler
    TIM2->ARR = 65535; // Auto-reload: max

    // CC1S: IC1 mapped on TI1 | CC2S: IC2 mapped on TI2
    TIM2->CCMR1 &= ~(3 << 0); // CC1S reset
    TIM2->CCMR1 |=  (1 << 0); // CC1S: IC1 -> TI1
    TIM2->CCMR1 &= ~(3 << 8); // CC2S reset
    TIM2->CCMR1 |=  (1 << 8); // CC2S: IC2 -> TI2

    // Input filter: 8 samples
    TIM2->CCMR1 &= ~(15 << 4);  // IC1F reset
    TIM2->CCMR1 |=  ( 3 << 4);  // IC1F: 8 samples
    TIM2->CCMR1 &= ~(15 << 12); // IC2F reset
    TIM2->CCMR1 |=  ( 3 << 12); // IC2F: 8 samples

    // Polarity: rising edge
    TIM2->CCER  &= ~(1 << 1); // CC1P: non-inverted (rising)
    TIM2->CCER  &= ~(1 << 5); // CC2P: non-inverted (rising)

    TIM2->CCER  |=  (1 << 0); // CC1E: CH1 capture enable
    TIM2->CCER  |=  (1 << 4); // CC2E: CH2 capture enable

    // SMS: Encoder Mode 3 (count on both TI1 and TI2 edges -> x4)
    TIM2->SMCR  &= ~(7 << 0); // SMS reset
    TIM2->SMCR  |=  (3 << 0); // SMS: 011 = Encoder Mode 3

    TIM2->CNT    =  32767;    // Giữa 0..65535 để đếm cả + và -
    TIM2->CR1   |=  (1 << 0); // CEN: counter enable
}

 static void TIM3_GPIO_Init(void)
{
    RCC->APB2ENR |= (1 << 2);   // I/O port A clock enable
    RCC->APB2ENR |= (1 << 3);   // I/O port B clock enable

    // CNF: 10 Alternate function output Push-pull - MODE: 10 Output mode, max speed 2MHz

    // PA6 - TIM3_CH1
    GPIOA->CRL &= ~(15 << (6 * 4));  // Reset
    GPIOA->CRL |=  (10 << (6 * 4));  // CNF: 10, MODE: 10

    // PA7 - TIM3_CH2
    GPIOA->CRL &= ~(15 << (7 * 4)); // Reset
    GPIOA->CRL |=  (10 << (7 * 4)); // CNF: 10, MODE: 10

    // PB0 - TIM3_CH3
    GPIOB->CRL &= ~(15 << (0 * 4)); // Reset
    GPIOB->CRL |=  (10 << (0 * 4)); // CNF: 10, MODE: 10

    // PB1 - TIM3_CH4
    GPIOB->CRL &= ~(15 << (1 * 4)); // Reset
    GPIOB->CRL |=  (10 << (1 * 4)); // CNF: 10, MODE: 10
}


void TIM3_Init(void)
{
	TIM3_GPIO_Init();

	RCC->APB1ENR |= (1 << 1); // TIM3 timer clock enable

    TIM3->PSC = 1 - 1; 			// Prescaler: 8MHz / 2 = 4MHz
    TIM3->ARR = PWM_PERIOD - 1;	// ARR = 799 -> 4MHz / 2 = 5000Hz

    TIM3->CR1 &= ~(3 << 5); // CMS: edge-aligned mode
    TIM3->CR1 &= ~(1 << 4); // DIR: up-counting

    // --------------------------------------------------

    // CH1: PWM Mode 1, preload enable
    TIM3->CCMR1 &= ~(7 << 4); // OC1M reset
    TIM3->CCMR1 |=  (6 << 4); // OC1M: PWM Mode 1 (110)
    TIM3->CCMR1 |=  (1 << 3); // OC1PE: preload enable
    TIM3->CCR1   =  0;        // Duty = 0%

    // CH2: PWM Mode 1, preload enable
    TIM3->CCMR1 &= ~(7 << 12); // OC2M reset
    TIM3->CCMR1 |=  (6 << 12); // OC2M: PWM Mode 1 (110)
    TIM3->CCMR1 |=  (1 << 11); // OC2PE: preload enable
    TIM3->CCR2   =  0;         // Duty = 0%

    // --------------------------------------------------

    // CH3: PWM Mode 1, preload enable
    TIM3->CCMR2 &= ~(7 << 4); // OC3M reset
    TIM3->CCMR2 |=  (6 << 4); // OC3M: PWM Mode 1 (110)
    TIM3->CCMR2 |=  (1 << 3); // OC3PE: preload enable
    TIM3->CCR3   =  0;        // Duty = 0%

    // CH4: PWM Mode 1, preload enable
    TIM3->CCMR2 &= ~(7 << 12); // OC4M reset
    TIM3->CCMR2 |=  (6 << 12); // OC4M: PWM Mode 1 (110)
    TIM3->CCMR2 |=  (1 << 11); // OC4PE: preload enable
    TIM3->CCR4   =  0;         // Duty = 0%

    // --------------------------------------------------

    TIM3->CCER  |=  (1 << 0);  // CC1E: CH1 output enable
    TIM3->CCER  |=  (1 << 4);  // CC2E: CH2 output enable
    TIM3->CCER  |=  (1 << 8);  // CC3E: CH3 output enable
    TIM3->CCER  |=  (1 << 12); // CC4E: CH4 output enable

    TIM3->CR1   |=  (1 << 7); // ARPE: auto-reload preload enable
    TIM3->EGR   |=  (1 << 0); // UG: update generation (load preload regs)
    TIM3->CR1   |=  (1 << 0); // CEN: counter enable
}

static void TIM4_GPIO_Init(void)
{
    RCC->APB2ENR |= (1 << 3); // I/O port B clock enable

    // Echo pins: CNF: 01 Floating input - MODE: 00 Input mode

    // PB6 - TIM4_CH1 (Echo_Front)
    GPIOB->CRL &= ~(15 << (6 * 4)); // Reset
    GPIOB->CRL |=  ( 4 << (6 * 4)); // CNF: 01, MODE: 00

    // PB7 - TIM4_CH2 (Echo_Left)
    GPIOB->CRL &= ~(15 << (7 * 4)); // Reset
    GPIOB->CRL |=  ( 4 << (7 * 4)); // CNF: 01, MODE: 00

    // PB8 - TIM4_CH3 (Echo_Right)
    GPIOB->CRH &= ~(15 << ((8 - 8) * 4)); // Reset
    GPIOB->CRH |=  ( 4 << ((8 - 8) * 4)); // CNF: 01, MODE: 00
}

void TIM4_Init(void)
{
	TIM4_GPIO_Init();

	RCC->APB1ENR |= (1 << 2); // TIM4 timer clock enable

	TIM4->PSC = 7;     // Prescaler: 8MHz / 8 = 1MHz -> 1 tick = 1us
	TIM4->ARR = 65535; // Auto-reload: max

	// CH1 (Echo_Right): Input capture, IC1 -> TI1
	TIM4->CCMR1 &= ~(3 << 0);    // CC1S reset
	TIM4->CCMR1 |=  (1 << 0);    // CC1S: IC1 mapped on TI1
	TIM4->CCMR1 &= ~(15 << 4);   // IC1F reset
	TIM4->CCMR1 |=  ( 3 << 4);   // IC1F: 8 samples filter
	TIM4->CCER  &= ~(1 << 1);    // CC1P: rising edge
	TIM4->CCER  |=  (1 << 0);    // CC1E: CH1 capture enable

	// CH2 (Echo_Front): Input capture, IC2 -> TI2
	TIM4->CCMR1 &= ~(3 << 8);    // CC2S reset
	TIM4->CCMR1 |=  (1 << 8);    // CC2S: IC2 mapped on TI2
	TIM4->CCMR1 &= ~(15 << 12);  // IC2F reset
	TIM4->CCMR1 |=  ( 3 << 12);  // IC2F: 8 samples filter
	TIM4->CCER  &= ~(1 << 5);    // CC2P: rising edge
	TIM4->CCER  |=  (1 << 4);    // CC2E: CH2 capture enable

	// CH3 (Echo_Left): Input capture, IC3 -> TI3
	TIM4->CCMR2 &= ~(3 << 0);    // CC3S reset
	TIM4->CCMR2 |=  (1 << 0);    // CC3S: IC3 mapped on TI3
	TIM4->CCMR2 &= ~(15 << 4);   // IC3F reset
	TIM4->CCMR2 |=  ( 3 << 4);   // IC3F: 8 samples filter
	TIM4->CCER  &= ~(1 << 9);    // CC3P: rising edge
	TIM4->CCER  |=  (1 << 8);    // CC3E: CH3 capture enable

	TIM4->CR1   |=  (1 << 0); // CEN: counter enable

	NVIC->ISER[0] |= (1 << 30); // TIM4 IRQ = 30 enable
}

