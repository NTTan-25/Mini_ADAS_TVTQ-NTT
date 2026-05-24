#include "pid.h"

static float PID_Constrain(float val, float min_val, float max_val)
{
    if      (val < min_val) return min_val;
    else if (val > max_val) return max_val;
    return val;
}

void PID_Init(PID_t *pid,
              float kp, float ki, float kd,
              float integralLimit, float outputLimit)
{
    pid->kp             = kp;
    pid->ki             = ki;
    pid->kd             = kd;
    pid->integralLimit  = integralLimit;
    pid->outputLimit    = outputLimit;
    PID_Reset(pid);
}

void PID_Reset(PID_t *pid)
{
    pid->integral  = 0.0f;
    pid->prevError = 0.0f;
}

void PID_SetGains(PID_t *pid, float kp, float ki, float kd)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
}

float PID_Compute(PID_t *pid, float error)
{
    pid->integral += error;
    pid->integral  = PID_Constrain(pid->integral,
                                   -pid->integralLimit,
                                    pid->integralLimit);

    float derivative = error - pid->prevError;
    pid->prevError   = error;

    float output = (pid->kp * error)
                 + (pid->ki * pid->integral)
                 + (pid->kd * derivative);

    return PID_Constrain(output, -pid->outputLimit, pid->outputLimit);
}

/* ----------------------------------------------------------
 * Gọi mỗi chu kỳ (không có while), ví dụ mỗi 10ms trong main
 *
 * angle > 0 (lệch phải): output < 0 -> trái tăng, phải giảm
 * angle < 0 (lệch trái): output > 0 -> phải tăng, trái giảm
 * ---------------------------------------------------------- */
void PID_GoStraight(PID_t *pid, Speed_t base_speed)
{
    float output = PID_Compute(pid, MPU6050_GetAngle());

    int16_t pwm_left  = (int16_t)base_speed + (int16_t)output;
    int16_t pwm_right = (int16_t)base_speed - (int16_t)output;

    pwm_left  = (int16_t)PID_Constrain((float)pwm_left,  0, PWM_PERIOD - 1);
    pwm_right = (int16_t)PID_Constrain((float)pwm_right, 0, PWM_PERIOD - 1);

    MotorL_Forward((uint16_t)pwm_left);
    MotorR_Forward((uint16_t)pwm_right);
}

void PID_Stop(void)
{
    MotorR_Brake();
    MotorL_Brake();
    delay_ms(50);
    MotorR_Stop();
    MotorL_Stop();
}
