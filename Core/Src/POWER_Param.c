#include"POWER_Param.h"

MODE_Typedef work_mode=MODE_CV;    //默认工作模式：恒压
float target_volt=5.0f;            //默认目标电压（V）
float target_curr=0.5f;            //默认目标电流（A）
float actual_volt=0.0f;            //真实电压初始化
float actual_curr=0.0f;            //真实电流初始化
float power_efficiency=0.0f;       //电源效率初始化

