#ifndef INC_PID_H_
#define INC_PID_H_

#include "main.h"
#include "motors.h"
#include "mpu6050.h"
#include "systick.h"
#include <stdint.h>

#define PID_STRAIGHT_KP          15.0f
#define PID_STRAIGHT_KI          0.05f
#define PID_STRAIGHT_KD          10.5f
#define PID_STRAIGHT_INT_LIMIT   30.0f
#define PID_STRAIGHT_OUT_LIMIT   200.0f

typedef struct
{
    float kp;
    float ki;
    float kd;
    float integral;
    float prevError;
    float integralLimit;
    float outputLimit;
} PID_t;

typedef enum
{
    SPEED_SLOW   = 500,
    SPEED_MEDIUM = 625,
    SPEED_FAST   = 750,
} Speed_t;

void  PID_Init      (PID_t *pid, float kp, float ki, float kd,
                                 float integralLimit, float outputLimit);
void  PID_Reset     (PID_t *pid);
void  PID_SetGains  (PID_t *pid, float kp, float ki, float kd);
float PID_Compute   (PID_t *pid, float error);

void  PID_GoStraight(PID_t *pid, Speed_t base_speed); // Gọi mỗi chu kỳ
void  PID_Stop      (void);

#endif /* INC_PID_H_ */
