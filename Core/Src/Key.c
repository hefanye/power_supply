#include"Key.h"
#include"POWER_Param.h"
#include"gpio.h"


uint8_t key_state=0;  //0表示按键未按下，1表示按下
uint8_t key_trigger=0; //0为不切换，1为切换
uint32_t key_tick=0;  //时间戳

//软件消抖
void Key_Scan(){
	uint32_t current_tick=HAL_GetTick();

	if((current_tick-key_tick)>10){
		if(HAL_GPIO_ReadPin(Key_mode_GPIO_Port,Key_mode_Pin)==GPIO_PIN_RESET){
			key_state=1;
		}
		else{
			if(key_state==1){
				key_trigger=1;
				key_state=0;
			}
		}
	}
	key_tick=current_tick;

}



//工作模式切换
void MODE_Switch(){
	if(key_trigger==1){
		if(work_mode==MODE_CV){
			target_volt=5.0f;
		}
		else{
			target_curr=0.5f;
		}
		work_mode=(work_mode+1)%MODE_MAX;
		key_trigger=0;
	}
	
}

//中断函数
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	if(GPIO_Pin==Key_mode_Pin){
		Key_Scan();
		MODE_Switch();
	}
}
