/*
 * sensor.h
 *
 *  Created on: May 17, 2026
 *      Author: ASUS
 */

#ifndef INC_SENSOR_H_
#define INC_SENSOR_H_

#include "main.h"
#include "gpio.h"
#include "tim.h"
#include "systick.h"
#include <stdint.h>

/* Bắn cả 3 Trig cùng lúc */
void Sensor_TrigAll(void);

/* Đọc kết quả cả 3 kênh cùng lúc (cm), 0 = không có vật cản */
void Sensor_GetAll(uint16_t *d_front, uint16_t *d_right, uint16_t *d_left);

/* API riêng lẻ – vẫn dùng được nếu cần */
uint16_t Right_GetDistance(void);
uint16_t Front_GetDistance(void);
uint16_t Left_GetDistance(void);

#endif /* INC_SENSOR_H_ */
