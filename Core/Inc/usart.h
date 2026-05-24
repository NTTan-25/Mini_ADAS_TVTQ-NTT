/*
 * usart.h
 *
 *  Created on: May 8, 2026
 *      Author: ASUS
 */

#ifndef INC_USART_H_
#define INC_USART_H_

#include "main.h"

void USART2_UART_Init(void);
void USART2_SendChar(char c);
void USART2_SendString(char *str);

#endif /* INC_USART_H_ */
