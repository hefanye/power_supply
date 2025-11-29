#include"protect.h"


ProtectionTypeDef protect_state=protect_none;

void Protection_Check(float actual_volt,float actual_curr){
    //过压检测（12.5V）
    if(actual_volt>=VORE_OUT_VOLT){
        protect_state=protect_over_volt;     
    }
    //过流检测（2.5A）
    else if(actual_curr>=VORE_OUT_CURR){
        protect_state=protect_over_curr;
    }
    else{
        protect_state=protect_none;
    }
}

//保护处理
void Protection_Handle(void){ 
    if(protect_state!=protect_none){
        //关闭PWM输出
        PWM_Disable();

        //重置PID控制器
        PID_Reset(&pid_volt);
        PID_Reset(&pid_curr);
    }
}