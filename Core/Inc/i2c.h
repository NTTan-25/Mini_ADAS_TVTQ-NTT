/*
 * i2c.h
 *
 *  Created on: May 15, 2026
 *      Author: ASUS
 */

#ifndef INC_I2C_H_
#define INC_I2C_H_

#include "main.h"

#define I2C2_OK           0x00   // Thành công
#define I2C2_ERR_BUSY     0x01   // Bus bận
#define I2C2_ERR_TIMEOUT  0x02   // Hết thời gian chờ
#define I2C2_ERR_NACK     0x03   // Thiết bị không phản hồi

#define I2C_FLAG_TIMEOUT_MS   5U
#define I2C_BUSY_TIMEOUT_MS  50U

void I2C2_Init(void);
uint8_t I2C2_Mem_Write(uint8_t DevAddr, uint8_t MemAddr, uint8_t *pData, uint16_t Size);
uint8_t I2C2_Mem_Read (uint8_t DevAddr, uint8_t MemAddr, uint8_t *pData, uint16_t Size);

#endif /* INC_I2C_H_ */
