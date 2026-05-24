/*
 * velocity.c
 *
 *  Created on: May 18, 2026
 *      Author: ASUS
 */
#include "velocity.h"
#include "systick.h"

#include <stdint.h>
#include <math.h>

#include "motors.h"

#define LPF_ALPHA   0.7f

static Velocity_t vel_right = {0};
static Velocity_t vel_left  = {0};

static uint32_t last_tick = 0;

static void calc_velocity(Velocity_t *vel, int16_t pulse, float dt)
{
	if (dt <= 0.0f || dt > 0.5f) return;   // tránh chia 0

    float revs   = (float)pulse / (PPR_X4 * GEAR_RATIO);
    float new_rpm = (revs / dt) * 60.0f;

    vel->rpm     = LPF_ALPHA * new_rpm + (1.0f - LPF_ALPHA) * vel->rpm;
    vel->rad_s   = vel->rpm * (2.0f * (float)M_PI / 60.0f);
    vel->m_s     = vel->rad_s * WHEEL_RADIUS;
    vel->raw_pulse = pulse;
}

void Velocity_Init(void)
{
    Encoder_Right_Reset();
    Encoder_Left_Reset();
    vel_right = (Velocity_t){0};
    vel_left  = (Velocity_t){0};
    last_tick = tick_ms;
}

void Velocity_Update(void)
{
    uint32_t now = tick_ms;                        // đọc thời điểm hiện tại
    float dt = (now - last_tick) / 1000.0f;        // đổi ms → giây
    last_tick = now;                               // cập nhật

    int16_t pulse_r = Encoder_Right_Read();
    int16_t pulse_l = Encoder_Left_Read();
    Encoder_Right_Reset();
    Encoder_Left_Reset();

    calc_velocity(&vel_right, pulse_r, dt);
    calc_velocity(&vel_left,  pulse_l, dt);
}

Velocity_t Velocity_GetRight(void)
{
	return vel_right;
}

Velocity_t Velocity_GetLeft(void)
{
	return vel_left;
}

float Velocity_GetAverage_ms(void)
{
    return (vel_right.m_s + vel_left.m_s) / 2.0f;
}

/* -------------------------------------------------------
 * Tính khoảng cách an toàn theo vận tốc hiện tại:
 *
 *   d_safe = v * t_reaction + v² / (2 * a)
 *
 * Hằng số (chỉnh theo xe thực tế):
 *   T_REACTION = 0.1s  — thời gian phản ứng của hệ thống
 *   A_BRAKE    = 1.5   — gia tốc phanh (m/s²)
 * ------------------------------------------------------- */
#define T_REACTION  0.1f    // s
#define A_BRAKE     0.25f   // m/s²

uint16_t Velocity_SafeDistance(void)
{
	float v_ms;
	v_ms = Velocity_GetAverage_ms();
    int dis_safe = (fabs(v_ms)* T_REACTION + (v_ms * v_ms) / (2.0f * A_BRAKE)) * 100; //cm
    if (dis_safe <= 15)
    {
    	return 15;
    }
    return dis_safe;
}
