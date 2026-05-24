/*
 * display.h
 *
 *  Created on: May 22, 2026
 *      Author: ASUS
 */

#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_

#include "main.h"

/* Vị trí cột (pixel) */
#define COL_1  0
#define COL_2  64

/* Vị trí hàng (pixel) – Font_7x10 cao 10px, khoảng cách 1px */
#define ROW_1  0
#define ROW_2  11
#define ROW_3  22

void Display_MPU6050 (void);

#endif /* INC_DISPLAY_H_ */
