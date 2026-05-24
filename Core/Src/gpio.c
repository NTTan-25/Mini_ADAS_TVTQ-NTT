/*
 * gpio.c
 *
 *  Created on: May 8, 2026
 *      Author: ASUS
 */
#include "gpio.h"
#include "systick.h"

void RCC_Enable(void)
{
	RCC->APB2ENR |= (1 << 2); // I/O port A clock enable
	RCC->APB2ENR |= (1 << 3); // I/O port B clock enable
	RCC->APB2ENR |= (1 << 4); // I/O port C clock enable
}

void LED_Init(void)
{
	// CNF: 00 General purpose output push-pull - MODE: 10 Output mode, max speed 2 MHz

    // PA10 - LED_Green
    GPIOA->CRH &= ~(15 << ((10 - 8) * 4)); // Reset
    GPIOA->CRH |=  ( 2 << ((10 - 8) * 4)); // CNF: 00, MODE: 10
    GPIOA->ODR &= ~( 1 << 10);             // Default OFF

    // PB14 - LED_Red | PB15 - LED_Yellow
    GPIOB->CRH &= ~((15 << ((14 - 8) * 4)) | (15 << ((15 - 8) * 4))); // Reset
    GPIOB->CRH |=  (( 2 << ((14 - 8) * 4)) | ( 2 << ((15 - 8) * 4))); // CNF: 00, MODE: 10
    GPIOB->ODR &= ~((1 << 14) | (1 << 15));                           // Default OFF

    // PC13 - LED_OnBoard (active-low)
    GPIOC->CRH &= ~(15 << ((13 - 8) * 4)); // Reset
    GPIOC->CRH |=  ( 2 << ((13 - 8) * 4)); // CNF: 00, MODE: 10
    GPIOC->ODR |=  ( 1 << 13);             // Default OFF (active-low)
}

void Button_Init(void)
{
	RCC->APB2ENR |= (1 << 0); // Alternate function I/O clock enable

    // CNF: 10 Input with pull-up / pull-down - MODE: 00 Input mode
    GPIOA->CRL &= ~(15 << (4 * 4)); // Reset PA4
    GPIOA->CRL |=  ( 8 << (4 * 4)); // CNF: 10, MODE: 00
    GPIOA->ODR |=  (1 << 4);        // Set pull-up

    // Map EXTI4 → PA4
    AFIO->EXTICR[1] &= ~(15 << 0); // EXTICR[1] quản lý EXTI4–7
    AFIO->EXTICR[1] |=  ( 0 << 0); // 0000 = PA

    EXTI->IMR  |=  (1 << 4); // Unmask EXTI
    EXTI->FTSR |=  (1 << 4); // Kích hoạt cạnh xuống (nhấn)
    EXTI->RTSR &= ~(1 << 4); // Tắt cạnh lên

    NVIC_EnableIRQ(EXTI4_IRQn);
}

void Buzzer_Init(void)
{
    // CNF: 00 General purpose output push-pull - MODE: 10 Output mode, max speed 2 MHz
    GPIOA->CRH &= ~(15 << ((11 - 8) * 4)); // Reset PA11
    GPIOA->CRH |=  ( 2 << ((11 - 8) * 4)); // CNF: 00, MODE: 10
    GPIOA->ODR &= ~( 1 << 11);             // Default OFF
}

void Trig_Init(void)
{
    // CNF: 00 General purpose output push-pull - MODE: 10 Output mode, max speed 2 MHz

    // PA12 - Trig_Front
    GPIOA->CRH &= ~(15 << ((12 - 8) * 4)); // Reset
    GPIOA->CRH |=  ( 2 << ((12 - 8) * 4)); // CNF: 00, MODE: 10
    GPIOA->ODR &= ~( 1 << 12);             // Default LOW

    // PB9 - Trig_Left | PB13 - Trig_Right
    GPIOB->CRH &= ~((15 << (( 9 - 8) * 4)) | (15 << ((13 - 8) * 4))); // Reset
    GPIOB->CRH |=  (( 2 << (( 9 - 8) * 4)) | ( 2 << ((13 - 8) * 4))); // CNF: 00, MODE: 10
    GPIOB->ODR &= ~((1 << 9) | (1 << 13));                            // Default LOW
}


void GPIO_Init(void)
{
	RCC_Enable();
	LED_Init();
	Button_Init();
	Buzzer_Init();
	Trig_Init();
}

void Danger_State(void)
{
	GPIOA->ODR |=  (1 << Buzzer);
	GPIOA->ODR &= ~(1 << LED_Green);
	GPIOB->ODR &= ~(1 << LED_Yellow);
	GPIOB->ODR |=  (1 << LED_Red);
}

void Waring_State(void)
{
	GPIOA->ODR &= ~(1 << Buzzer);
	GPIOA->ODR &= ~(1 << LED_Green);
	GPIOB->ODR |=  (1 << LED_Yellow);
	GPIOB->ODR &= ~(1 << LED_Red);
}

void Safe_State(void)
{
	GPIOA->ODR &= ~(1 << Buzzer);
	GPIOA->ODR |=  (1 << LED_Green);
	GPIOB->ODR &= ~(1 << LED_Yellow);
	GPIOB->ODR &= ~(1 << LED_Red);
}

void Init_OK(void)
{
	GPIOA->ODR |=  (1 << Buzzer);
	GPIOC->ODR &= ~(1 << LED_OnBroad);
	delay_ms(100);
	GPIOA->ODR &= ~(1 << Buzzer);
	GPIOC->ODR |=  (1 << LED_OnBroad);

}
