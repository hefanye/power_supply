#include"pid.h"

//PID初始化
void PID_Init(PID_HandleTypedef*pid,float kp,float ki,float kd,float out_max,float out_min){
    pid->kp=kp;
    pid->ki=ki;
    pid->kd=kd;
    pid->output_max=out_max;
    pid->output_min=out_min;
    pid->target=0.0f;
    pid->actual=0.0f;
    pid->err=0.0f;
    pid->err_last=0.0f;
    pid->err_sum=0.0f;
    pid->output=0.0f;

}

//PID计算
float PID_Calculate(PID_HandleTypedef*pid,float target,float actual){
    //更新目标值和实际值
    pid->target=target;
    pid->actual=actual;

    //1.计算当前误差
    pid->err=pid->target-pid->actual;
    
    //2.积分项（积分限幅）
    float integral_limit=(pid->output_max - pid->output_min)/(pid->ki+1e-6f); //防止ki为0导致除0错误;
    if(pid->err_sum>integral_limit){
        pid->err_sum=integral_limit;
    }else if(pid->err_sum<-integral_limit){
        pid->err_sum=-integral_limit;
    }else{
        pid->err_sum+=pid->err;
    }

    //3.微分项
    float diff=pid->err-pid->err_last;
    
    //4.计算输出
    pid->output=pid->kp*pid->err + pid->ki*pid->err_sum + pid->kd*diff;

    //输出限幅处理
    if(pid->output>pid->output_max){
        pid->output=pid->output_max;
    }else if(pid->output<pid->output_min){
        pid->output=pid->output_min;
    }

    pid->err_last=pid->err;

    return pid->output;
}


//PID重置(故障时使用)
void PID_Reset(PID_HandleTypedef*pid){
    pid->err=0.0f;
    pid->err_last=0.0f;
    pid->err_sum=0.0f;
    pid->output=0.0f;
}