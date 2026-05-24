/*
 * i2c.c
 *
 *  Created on: May 15, 2026
 *      Author: ASUS
 */
#include "i2c.h"
#include "systick.h"

#include <stdint.h>

/**
 * @brief  Waiting for a flag in SR1 to be set, with a timeout
 * @return I2C2_OK or I2C2_ERR_TIMEOUT
 */
static uint8_t I2C2_WaitFlag(uint32_t flag, uint32_t timeout_ms)
{
    uint32_t t_start = tick_ms;
    while (!(I2C2->SR1 & flag))
    {
        if ((tick_ms - t_start) >= timeout_ms)
            return I2C2_ERR_TIMEOUT;
    }
    return I2C2_OK;
}

// Create the START condition, wait for SB to set
static uint8_t I2C2_GenerateStart(void)
{
    I2C2->CR1 |= (1 << 10); // ACK enable
    I2C2->CR1 |= (1 <<  8); // Create START
    return I2C2_WaitFlag(1 << 0, I2C_FLAG_TIMEOUT_MS); // SR1: Bit 0 SB: Start bit (Master mode): Start condition generated
}

/**
 * @brief Send device address, wait ADDR set, clear flag ADDR
 * @param addr 8-bit (included bit R/W)
 */
static uint8_t I2C2_SendAddress(uint8_t addr)
{
    I2C2->DR = addr;
    uint8_t ret = I2C2_WaitFlag(1 << 1, I2C_FLAG_TIMEOUT_MS); // Bit 1 ADDR: Address sent: Received address matched
    // Clear flag ADDR by reading SR1 followed by SR2
    (void)I2C2->SR1;
    (void)I2C2->SR2;
    return ret;
}

// Write one byte to the data register,
// then wait until TXE flag is set
static uint8_t I2C2_WriteByte(uint8_t data)
{
    uint8_t ret = I2C2_WaitFlag(1 << 7, I2C_FLAG_TIMEOUT_MS); // SR1: Bit 7 TxE: Data register empty
    if (ret != I2C2_OK) return ret;
    I2C2->DR = data; // DR[7:0] 8-bit data register
    return I2C2_OK;
}

/**
 * @brief Wait until BTF flag is set.
 *        Used before STOP or Repeated START.
 */
static uint8_t I2C2_WaitBTF(void)
{
    return I2C2_WaitFlag(1 << 2, I2C_FLAG_TIMEOUT_MS * 2); // SR1: Bit 2 BTF: Byte transfer finished: Data byte transfer succeeded
}

void I2C2_Init(void)
{
    RCC->APB2ENR |= (1 <<  3); // I/O port B clock enable
    RCC->APB1ENR |= (1 << 22); // I2C2 clock enable

    // CNF: 11 Alternate function output Open-Drain - MODE: 11 Output mode, max speed 50MHz
    // Configure GPIO: PB10 (SCL), PB11 (SDA)
    GPIOB->CRH &= ~((15 << (10 - 8) * 4) | (15 << (11 - 8) * 4)); // Reset
    GPIOB->CRH |=  ((15 << (10 - 8) * 4) | (15 << (11 - 8) * 4)); // CNF = 11, MODE = 11

    // Bit 15 SWRST: Software reset
    I2C2->CR1 |=   (1 << 15); // I2C Peripheral under reset state
    I2C2->CR1 &=  ~(1 << 15); // I2C Peripheral not under reset

    // Note: TRISE[5:0] must be configured only when the I2C is disabled (PE = 0)
    I2C2->CR1 &= ~(1 << 0); // Peripheral disable

    /* Configure register I2C2
     *  PCLK1 = 8MHz => CR2.FREQ = 8
     *  Standard Mode 100kHz: CCR = PCLK1 / (2 x f_SCL) = 8MHz / (2 x 100KHz) = 40
     *  TRISE (Standard Mode):
     *    TRISE = (t_rise_max / t_PCLK1) + 1
     *          = (1000ns / (1/8MHz)) + 1 = 8 + 1 = 9
     */
    I2C2->CR2   = 8;  // Peripheral clock frequency
    I2C2->CCR   = 40; // 100kHz standard mode
    I2C2->TRISE = 9;  // Maximum rise time

    I2C2->CR1 |= (1 << 0); // Peripheral enable
}

uint8_t I2C2_Mem_Write(uint8_t DevAddr, uint8_t MemAddr, uint8_t *pData, uint16_t Size)
{
    uint8_t ret;

    /* Chờ bus rảnh */
    uint32_t timeout = tick_ms;
    while (I2C2->SR2 & (1 << 1))
    {
        if ((tick_ms - timeout) >= I2C_BUSY_TIMEOUT_MS)
            return I2C2_ERR_BUSY;
    }

    /* Bước 1: Tạo điều kiện START */
    ret = I2C2_GenerateStart();
    if (ret != I2C2_OK) return ret;

    /* Bước 2: Gửi địa chỉ thiết bị + bit WRITE (bit0 = 0) */
    ret = I2C2_SendAddress(DevAddr & 0xFE);
    if (ret != I2C2_OK)
    {
    	I2C2->CR1 |= (1 << 9);
    	return ret;
    }

    /* Bước 3: Gửi địa chỉ thanh ghi (MemAddr) */
    ret = I2C2_WriteByte(MemAddr);
    if (ret != I2C2_OK)
    {
    	I2C2->CR1 |= (1 << 9);
    	return ret;
    }

    /* Bước 4: Gửi từng byte dữ liệu */
    for (uint16_t i = 0; i < Size; i++)
    {
        ret = I2C2_WriteByte(pData[i]);
        if (ret != I2C2_OK)
        {
        	I2C2->CR1 |= (1 << 9);
        	return ret;
        }
    }

    /* Bước 5: Chờ BTF (đảm bảo byte cuối đã ra dây) rồi STOP */
    ret = I2C2_WaitBTF();
    I2C2->CR1 |= (1 << 9);
    return ret;
}

uint8_t I2C2_Mem_Read(uint8_t DevAddr, uint8_t MemAddr, uint8_t *pData, uint16_t Size)
{
    uint8_t ret;

    /* Chờ bus rảnh */
    uint32_t timeout = tick_ms;
    while (I2C2->SR2 & (1 << 1))
    {
        if ((tick_ms - timeout) >= I2C_BUSY_TIMEOUT_MS)
            return I2C2_ERR_BUSY;
    }

    /* === PHASE 1: Ghi địa chỉ thanh ghi cần đọc === */

    /* Bước 1: START */
    ret = I2C2_GenerateStart();
    if (ret != I2C2_OK) return ret;

    /* Bước 2: Địa chỉ thiết bị + WRITE */
    ret = I2C2_SendAddress(DevAddr & 0xFE);
    if (ret != I2C2_OK)
    {
    	I2C2->CR1 |= (1 << 9);
    	return ret;
    }

    /* Bước 3: Gửi địa chỉ thanh ghi */
    ret = I2C2_WriteByte(MemAddr);
    if (ret != I2C2_OK)
    {
    	I2C2->CR1 |= (1 << 9);
    	return ret;
    }

    /* Bước 4: Chờ BTF trước khi Repeated START */
    ret = I2C2_WaitBTF();
    if (ret != I2C2_OK)
    {
    	I2C2->CR1 |= (1 << 9);
    	return ret;
    }

    /* === PHASE 2: Repeated START rồi đọc dữ liệu === */

    /* Bước 5: Repeated START */
    ret = I2C2_GenerateStart();
    if (ret != I2C2_OK) return ret;

    /* Bước 6: Địa chỉ thiết bị + READ (bit0 = 1) */
    ret = I2C2_SendAddress(DevAddr | 0x01);
    if (ret != I2C2_OK)
    {
    	I2C2->CR1 |= (1 << 9);
    	return ret;
    }

    /* Bước 7: Đọc từng byte */
    if (Size == 1)
    {
        /* Trường hợp đặc biệt 1 byte:
         * Phải tắt ACK và đặt STOP TRƯỚC KHI xoá cờ ADDR,
         * ADDR đã được xoá trong I2C2_SendAddress() ở trên rồi.
         * Nhưng ở đây ta xoá ADDR SAU khi tắt ACK cho chắc.
         * */
        I2C2->CR1 &= ~(1 << 10); // Tắt ACK → NACK cho byte này
        I2C2->CR1 |=  (1 <<  9); // Đặt STOP sẵn

        ret = I2C2_WaitFlag(1 << 6, I2C_FLAG_TIMEOUT_MS);
        if (ret != I2C2_OK) return ret;
        pData[0] = (uint8_t)I2C2->DR;
    }
    else
    {
        /* Size >= 2: đọc N-1 byte với ACK, byte cuối với NACK + STOP */
        for (uint16_t i = 0; i < Size; i++)
        {
            if (i == Size - 1)
            {
                /* Byte cuối: tắt ACK rồi đặt STOP */
                I2C2->CR1 &= ~(1 << 10);
                I2C2->CR1 |=  (1 <<  9);
            }

            ret = I2C2_WaitFlag(1 << 6, I2C_FLAG_TIMEOUT_MS);
            if (ret != I2C2_OK) return ret;
            pData[i] = (uint8_t)I2C2->DR;
        }
    }

    return I2C2_OK;
}


