#include"oled_display.h"
#include "POWER_Param.h"
#include "oled.h"
#include "protect.h"
#include"stdio.h"
#include"string.h"

char message[50]="";

//OLED显示初始化
void OLED_DISPLAY_Init(){
    HAL_Delay(20);
    OLED_Init();
}

//OLED显示工作参数
void OLED_DISPLAY_Update(){ 
    OLED_NewFrame();

    //1.显示工作模式
    if(work_mode==MODE_CV){
        OLED_PrintString(0,0, "MODE:CV",&font16x16,OLED_COLOR_NORMAL);
       OLED_ShowFrame();

    }
    else{
        // OLED_PrintString(0,0, "MODE:CC",&font16x16,OLED_COLOR_NORMAL);
        OLED_NewFrame();
    }

    //2.显示保护状态
    if(protect_state==protect_over_volt){
        OLED_PrintString(0,16, "OVER VOLT",&font16x16,OLED_COLOR_NORMAL);
    }
    else if(protect_state==protect_over_curr){
        OLED_PrintString(0,16, "OVER CURR",&font16x16,OLED_COLOR_NORMAL);
    }
    else{
         //3.显示目标电压和电流
    if(work_mode==MODE_CV){
        //sprintf(message,"V:%.2fV",target_volt);
        //OLED_PrintString(0,16, message,&font16x16,OLED_COLOR_NORMAL);
        OLED_PrintString(0,16, "5.0f",&font16x16,OLED_COLOR_NORMAL);
    }
    else{
        //sprintf(message,"I:%.2fA",target_curr);
        OLED_PrintString(0,16, message,&font16x16,OLED_COLOR_NORMAL);
    }

    //4.显示实际电压和电流
    sprintf(message,"V:%.2fV",actual_volt);
    OLED_PrintString(0,32, message,&font16x16,OLED_COLOR_NORMAL);
    sprintf(message,"I:%.2fA",actual_curr);
    OLED_PrintString(0,48, message,&font16x16,OLED_COLOR_NORMAL);

    //5.显示功率效率
    sprintf(message,"P:%.2f%%",power_efficiency);
    OLED_PrintString(0,64, message,&font16x16,OLED_COLOR_NORMAL);
    }

    OLED_ShowFrame();
}