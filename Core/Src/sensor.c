#include "sensor.h"

static volatile uint16_t right_start = 0;
static volatile uint16_t front_start = 0;
static volatile uint16_t left_start  = 0;

static volatile uint16_t right_width = 0;
static volatile uint16_t front_width = 0;
static volatile uint16_t left_width  = 0;

static volatile uint8_t right_state = 0;
static volatile uint8_t front_state = 0;
static volatile uint8_t left_state  = 0;

void TIM4_IRQHandler(void)
{
    /* ---- CH1: Echo_Right ---- */
    if (TIM4->SR & (1 << 1))
    {
        TIM4->SR &= ~(1 << 1);         // clear CC1IF

        if (right_state == 0)
        {
            right_start = TIM4->CCR1;
            TIM4->CCER |=  (1 << 1);   // chuyển sang falling edge
            right_state  = 1;
        }
        else
        {
            uint16_t w = TIM4->CCR1 - right_start;
            if (w >= 150 && w <= 23200)
                right_width = w;
            TIM4->CCER  &= ~(1 << 1);  // về rising edge cho lần sau
            right_state  = 0;
            TIM4->DIER  &= ~(1 << 1);  // FIX: tắt CC1IE — đo xong, không cần nữa
        }
    }

    /* ---- CH2: Echo_Front ---- */
    if (TIM4->SR & (1 << 2))
    {
        TIM4->SR &= ~(1 << 2);         // clear CC2IF

        if (front_state == 0)
        {
            front_start = TIM4->CCR2;
            TIM4->CCER |=  (1 << 5);   // falling edge
            front_state  = 1;
        }
        else
        {
            uint16_t w = TIM4->CCR2 - front_start;
            if (w >= 150 && w <= 23200)
                front_width = w;
            TIM4->CCER  &= ~(1 << 5);  // rising edge
            front_state  = 0;
            TIM4->DIER  &= ~(1 << 2);  // FIX: tắt CC2IE
        }
    }

    /* ---- CH3: Echo_Left ---- */
    if (TIM4->SR & (1 << 3))
    {
        TIM4->SR &= ~(1 << 3);         // clear CC3IF

        if (left_state == 0)
        {
            left_start = TIM4->CCR3;
            TIM4->CCER |=  (1 << 9);   // falling edge
            left_state  = 1;
        }
        else
        {
            uint16_t w = TIM4->CCR3 - left_start;
            if (w >= 150 && w <= 23200)
                left_width = w;
            TIM4->CCER  &= ~(1 << 9);  // rising edge
            left_state  = 0;
            TIM4->DIER  &= ~(1 << 3);  // FIX: tắt CC3IE
        }
    }
}

void Sensor_TrigAll(void)
{
    /* Reset state máy cho cả 3 kênh */
    right_state = 0;
    front_state = 0;
    left_state  = 0;

    /* Clear pending capture flags trước khi bật interrupt */
    TIM4->SR &= ~((1 << 1) | (1 << 2) | (1 << 3));

    /* Bật CC1IE, CC2IE, CC3IE — chỉ active từ đây đến khi ISR tắt */
    TIM4->DIER |= (1 << 1) | (1 << 2) | (1 << 3);

    /* Kéo cả 3 Trig HIGH */
    GPIOA->BSRR = (1 << 12);
    GPIOB->BSRR = (1 <<  9) | (1 << 13);

    delay_us(10);  // FIX: 10µs đúng spec HC-SR04

    // Kéo cả 3 Trig LOW
    GPIOA->BRR = (1 << 12);
    GPIOB->BRR = (1 <<  9) | (1 << 13);
}

void Sensor_GetAll(uint16_t *d_front, uint16_t *d_right, uint16_t *d_left)
{
    *d_right = (uint16_t)(right_width / 58);
    *d_front = (uint16_t)(front_width / 58);
    *d_left  = (uint16_t)(left_width  / 58);
}


uint16_t Right_GetDistance(void) { return (uint16_t)(right_width / 58); }
uint16_t Front_GetDistance(void) { return (uint16_t)(front_width / 58); }
uint16_t Left_GetDistance (void) { return (uint16_t)(left_width  / 58); }
