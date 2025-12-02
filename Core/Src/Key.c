#include"Key.h"
#include"POWER_Param.h"
#include"gpio.h"
#include "stm32f1xx_hal_gpio.h"

Key_StateTypeDef key_state=key_idle; //按键状态
uint8_t key_trigger=0; //0为不切换，1为切换
uint32_t key_tick=0;  //时间戳

//软件消抖
void Key_Scan(){
	GPIO_PinState curr_level=HAL_GPIO_ReadPin(Key_mode_GPIO_Port,Key_mode_Pin);
	
	switch(key_state){
		case key_idle:
		    //空闲状态下按下按键，进入消抖状态
			if(curr_level==GPIO_PIN_RESET){ //检测到按键按下
				key_state=key_debounce;
				key_tick=HAL_GetTick();
			}
			break;
		case key_debounce:
		    //消抖状态：等待指定时间后确认按键状态
			if((HAL_GetTick()-key_tick)>=20){ //消抖时间20ms
				if(curr_level==GPIO_PIN_RESET){ //确认按键仍然按下
					key_state=key_pressed;
					key_trigger=1; //设置切换标志
				}
				else{ //按键弹起，回到空闲状态
					key_state=key_idle;
				}
			}
			break;
		case key_pressed:
		     //按键按下状态下检测到按键松开，回到空闲状态
			if(curr_level==GPIO_PIN_SET){ //检测到按键弹起
				key_state=key_idle;
				key_tick=HAL_GetTick();
			}
			break;
		default:
			key_state=key_idle;
			break;
	}
}



//工作模式切换
void MODE_Switch(){
	
	if(key_trigger==1){
		work_mode=(work_mode+1)%MODE_MAX;
		if(work_mode==MODE_CV){
			//切换到恒压模式，设置默认目标电压
			target_volt=5.0f;
		}
		else{
			target_curr=0.5f;
		}
		key_trigger=0;
	}
	
}

//中断函数
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	if(GPIO_Pin==Key_mode_Pin){
		//Key_Scan();
	}
}

void Key_Task(){
	static uint32_t last_task_tick=0;
	if((HAL_GetTick()-last_task_tick)>=10){ //每10ms扫描一次按键
		Key_Scan();
		MODE_Switch();
		last_task_tick=HAL_GetTick();
	}
}
