/*
 * velocity.h
 *
 *  Created on: May 18, 2026
 *      Author: ASUS
 */
#ifndef INC_VELOCITY_H_
#define INC_VELOCITY_H_

#include "main.h"

#define PPR_X4       2750    // Số xung/vòng
#define GEAR_RATIO   1.0f    // Tỷ số truyền hộp số (nếu không có hộp số thì = 1.0f)
#define WHEEL_RADIUS 0.0215f // Bán kính bánh xe (m) - dùng để tính vận tốc dài

typedef struct {
    float rpm;          // Vòng/phút (trục bánh xe)
    float rad_s;        // Rad/giây
    float m_s;          // Mét/giây (vận tốc dài)
    int16_t raw_pulse;  // Xung thô mỗi chu kỳ (debug)
} Velocity_t;


void Velocity_Init(void);
void Velocity_Update(void);

Velocity_t Velocity_GetRight(void);
Velocity_t Velocity_GetLeft(void);

float Velocity_GetAverage_ms(void);
uint16_t Velocity_SafeDistance(void);

#endif /* INC_VELOCITY_H_ */
