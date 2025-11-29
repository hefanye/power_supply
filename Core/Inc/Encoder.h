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

void Encounter_Init();  //编码器初始化
void Encoder_Handle();  //控制逻辑


#endif /* INC_ENCODER_H_ */
