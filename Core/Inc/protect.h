/*
 * PROTECT.h
 *
 *  Created on: Nov 24, 2025
 *      Author: 贩夜
 */
#ifndef INC_PROTECT_H_
#define INC_PROTECT_H_
#include"POWER_Param.h"
#include"pwm.h"
#include"pid.h"
#include"main.h"

typedef enum{
    protect_none,           //无保护
    protect_over_volt,      //过压保护
    protect_over_curr       //过流保护
}ProtectionTypeDef;

extern ProtectionTypeDef protect_state;

void Protection_Check(float actual_volt,float actual_curr);
void Protection_Handle(void);


#endif /* INC_PROTECT_H_ */

