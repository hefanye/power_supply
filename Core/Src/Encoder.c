#include <Encoder.h>
#include <stdint.h>
#include"POWER_Param.h"
#include"tim.h"
#include"stdlib.h"

#define TIM_COUNTER_MAX 65535U       //16位无符号计数器最大值
#define TIM_COUNTER_HALF 32768U      //中间值：判断溢出的阈值
#define filter_step 1                //防抖，>=1才有效

static uint16_t last_counter=0;   //保存上次计数器的值

//初始化编码器
void Encoder_Init(){
	HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
	__HAL_TIM_SET_COUNTER(&htim4,0);
	last_counter=0;
}

//获取步长
static int32_t Get_Step(){
	uint16_t curr_counter=(uint16_t)__HAL_TIM_GET_COUNTER(&htim4);
	uint16_t unsigned_diff=0;      //无符号差值（0～65535）
	int16_t step=0;                //// 最终有符号步长（-32768~32767）

	//第一步：计算无符号差值
	unsigned_diff=curr_counter-last_counter;

	//第二步：判断是否溢出，修正为有符号步长
	if(unsigned_diff<TIM_COUNTER_HALF){
		step=(int16_t)unsigned_diff;
	}
	else{
		//溢出：修正为负步长
		step=(int16_t)(unsigned_diff-TIM_COUNTER_MAX-1);
	}

	//第三步：防抖加步长限制（防止突变）
	if(abs(step)>=10){
		step=(step>0)?10:-10;
	}
	if(abs(step)<filter_step){
		step=0;
	}

	//第四步：更新上一次的计数值
	last_counter=curr_counter;
	return step;
}

//控制逻辑
void Encoder_Handle(int16_t step){
	if(work_mode==MODE_CV){
		target_volt+=step*VOLT_STEP;

		if(target_volt>MAX_OUT_VOLT){
			target_volt=MAX_OUT_VOLT;
		}
		if(target_volt<MIN_OUT_VOLT){
			target_volt=MIN_OUT_VOLT;
		}
	}
	else{
		target_curr+=step*CURR_STEP;

		if(target_curr>MAX_OUT_CURR){
			target_curr=MAX_OUT_CURR;
		}
		if(target_curr<MIN_OUT_CURR){
			target_curr=MIN_OUT_CURR;
		}
	}
}

//编码器任务调度
void Encoder_Task(){
	static uint32_t last_task_tick=0;
	if(HAL_GetTick()-last_task_tick>=10){ 
		int16_t step=Get_Step();
		if(step!=0){
			Encoder_Handle(step);
		}
		last_task_tick=HAL_GetTick();
	}
}
