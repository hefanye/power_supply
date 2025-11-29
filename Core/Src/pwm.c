#include"pwm.h"
#include "stm32f1xx_hal_tim.h"
#include "stm32f1xx_hal_tim_ex.h"
#include "tim.h"

//使能pwm
void PWM_Enable(){
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);          //启动主pwm通道
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);       //启动互补pwm通道
    __HAL_TIM_MOE_ENABLE(&htim1);                                    //使能主输出
}

//禁用pwm
void PWM_Disable(){
    __HAL_TIM_MOE_DISABLE(&htim1);                                   //禁止主输出
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_1);        //停止互补pwm通道
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);          //停止主pwm通道
                                    
}

//设置pwm占空比
void PWM_SetDuty(uint16_t duty){
    if(duty>ARR_VALUE) duty=ARR_VALUE;
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, duty);
}