/*
 * Encoder.h
 *
 *  Created on: Nov 14, 2025
 *      Author: 贩夜
 */

#ifndef INC_ENCODER_H_
#define INC_ENCODER_H_
#include "main.h"
#include<stdint.h>

#define VOLT_STEP  0.1f     //步进：0.1V
#define CURR_STEP  0.05f    //步进：50MA

void Encoder_Init();  //编码器初始化
void Encoder_Handle(int16_t step);  //控制逻辑
void Encoder_Task();  //编码器任务调度


#endif /* INC_ENCODER_H_ */
