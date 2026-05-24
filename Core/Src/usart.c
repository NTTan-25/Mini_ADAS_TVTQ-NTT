/*
 * usart.c
 *
 *  Created on: May 8, 2026
 *      Author: ASUS
 */
#include "usart.h"

void USART2_UART_Init(void)
{
	RCC->APB2ENR |= (1 << 2);  // Enable GPIOA clock (using RCC->APB2ENR register)
	RCC->APB1ENR |= (1 << 17); // Enable USART2 clock (using RCC->APB1ENR register)

	// Set PA2 to Alternate Function
	GPIOA->CRL &= ~(0xF << 8); // Clear PA2 configure bits
	GPIOA->CRL |=  (0xB << 8); // Set: CNF=10, MODE=11 → 0b1011

	USART2->BRR = 69; // Set baud rate: BRR = 69 decimal → for 8 MHz HSI → 115200 baud
	USART2->CR1 |= (1 << 3);  // TE: Enable Transmitter
	USART2->CR1 |= (1 << 13); // UE: Enable USART2
}

void USART2_SendChar(char c)
{
    while (!(USART2->SR & (1 << 7))); // Wait until TXE (Transmit Data Register Empty)
    USART2->DR = c; // Write data to send (using USART2->DR register)
}

void USART2_SendString(char *str)
{
    while (*str)
    {
        USART2_SendChar(*str++); // Send each character in the string
    }
}
