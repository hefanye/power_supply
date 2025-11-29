/*
 * PID.h
 *
 *  Created on: Nov 16, 2025
 *      Author: 贩夜
 */

#ifndef INC_PID_H_
#define INC_PID_H_
#include <stdint.h>
#include "POWER_Param.h"

typedef struct{
    float kp;
    float ki;
    float kd;
    float target;
    float actual;
    float err;
    float err_last;
    float err_sum;
    float output;
    float output_max;
    float output_min;
}PID_HandleTypedef;

/* 全局 PID 实例（在 main.c 中定义） */
extern PID_HandleTypedef pid_volt;
extern PID_HandleTypedef pid_curr;

void PID_Init(PID_HandleTypedef*pid,float kp,float ki,float kd,float out_max,float out_min);
float PID_Calculate(PID_HandleTypedef*pid,float target,float actual);
void PID_Reset(PID_HandleTypedef*pid);


#endif /* INC_PID_H_ */