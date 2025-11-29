#include <Encoder.h>
#include"POWER_Param.h"
#include"tim.h"


//初始化编码器
void Encounter_Init(){
	HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
	__HAL_TIM_SET_COUNTER(&htim4,0);
}

//获取编码器的值
static int32_t Get_Counter(){
	int32_t count=(int32_t)__HAL_TIM_GET_COUNTER(&htim4);
	__HAL_TIM_SET_COUNTER(&htim4,0);
	return count;
}

//控制逻辑
void Encoder_Handle(){
	int32_t curr_count=Get_Counter();

	if(curr_count==0){
		return;
	}

	if(work_mode==MODE_CV){
		target_volt+=curr_count*VOLT_STEP;

		if(target_volt>MAX_OUT_VOLT){
			target_volt=MAX_OUT_VOLT;
		}
		if(target_volt<MIN_OUT_VOLT){
			target_volt=MIN_OUT_VOLT;
		}
	}
	else{
		target_curr+=curr_count*CURR_STEP;

		if(target_curr>MAX_OUT_CURR){
			target_curr=MAX_OUT_CURR;
		}
		if(target_curr<MIN_OUT_CURR){
			target_curr=MIN_OUT_CURR;
		}
	}
}

