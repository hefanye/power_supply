/*
 * Key.h
 *
 *  Created on: Nov 14, 2025
 *      Author: 贩夜
 */

#ifndef INC_KEY_H_
#define INC_KEY_H_
#include "stm32f1xx_hal.h"
#include<stdint.h>

//按键状态
typedef enum{
    key_idle=0,          //按键空闲
    key_pressed=1,       //按键按下
    key_debounce=2,      //按键消抖
}Key_StateTypeDef;




void Key_Scan();   //软件消抖
void MODE_Switch();    //工作模式切换
void Key_Task();  //按键任务调度



#endif /* INC_KEY_H_ */
