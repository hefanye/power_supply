/*
 * PWM.h
 *
 *  Created on: Nov 23, 2025
 *      Author: 贩夜
 */
#ifndef INC_PWM_H_
#define INC_PWM_H_
#include<stdint.h>
#include "stm32f1xx_hal.h"
#include"POWER_Param.h"

#define ARR_VALUE  999

void PWM_Enable();          //使能pwm
void PWM_Disable();         //禁用pwm
void PWM_SetDuty(uint16_t duty);   //设置pwm占空比



#endif /* INC_PWM_H_ */
