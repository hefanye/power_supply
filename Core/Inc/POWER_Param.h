/*
 * POWER_Param.h
 *
 *  Created on: Nov 14, 2025
 *      Author: 贩夜
 */

#ifndef INC_POWER_PARAM_H_
#define INC_POWER_PARAM_H_
#include<stdint.h>

//电源工作模式
typedef enum{
	MODE_CV=0,
	MODE_CC,
	MODE_MAX
}MODE_Typedef;

//硬件参数
#define ADC_REF_VOLT  3.3f           //ADC采样参考电压（V）
#define ADC_RESOLUTION  4096.0f      //12位ADC分辨率
#define VOLT_SAM_RATIO  4.0f         //电压采样分压比
#define CURR_SAM_R  0.01f             //电流采样分流电阻
#define CURR_AMP  100.0f              //电流放大倍数

//输出限制参数
#define MAX_OUT_VOLT  12.0f     //最高输出电压（V）
#define MIN_OUT_VOLT  3.0f      //最小输出电压(V）
#define MAX_OUT_CURR  2.0f      //最大输出电流（A）
#define MIN_OUT_CURR  0.0f      //最小输出电流(A）
#define VORE_OUT_VOLT 12.5f     //过压保护阈值（V）
#define VORE_OUT_CURR 2.5f      //过流保护阈值（A）

//全局变量
extern MODE_Typedef work_mode;   //默认工作模式
extern float target_volt;        //目标电压（V）
extern float target_curr;        //目标电流（A）
extern float actual_volt;        //真实电压（V)
extern float actual_curr;        //真实电流（A）
extern float power_efficiency;   //电源效率（%）




#endif /* INC_POWER_PARAM_H_ */
