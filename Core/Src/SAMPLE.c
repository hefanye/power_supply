#include"SAMPLE.h"
#include"POWER_Param.h"
#include <stdint.h>
extern ADC_HandleTypeDef hadc1;


uint16_t adc_date[SAMPLE_NUM]={0};            //原始数据

void ADC_START_Init(){
	HAL_ADCEx_Calibration_Start(&hadc1);
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adc_date, sizeof(adc_date)/sizeof(uint16_t));
}
//中值滤波（去脉冲）
#define median_windows  5
static uint16_t volt_median_buf[median_windows]={0};    //电压中间值
static uint16_t curr_median_buf[median_windows]={0};    //电流的中间值

static uint16_t Median_Filter(uint16_t*buf,uint16_t new_val){
	//新值替换旧值
	for(uint8_t i=median_windows-1;i>0;i--){
		buf[i]=buf[i-1];
	}
	buf[0]=new_val;   //第一个数据永远是最新数据

	//冒泡排序：从小排到大
	for(uint8_t i=0;i<median_windows-1;i++){
		for(uint8_t j=i+1;j<median_windows;j++){
			if(buf[i]>buf[j]){
				uint16_t temp=buf[i];
				buf[i]=buf[j];
				buf[j]=temp;
			}
		}
	}
	return buf[median_windows/2];
}

//滑动平均滤波（平滑高频）
#define average_windows  16
static uint16_t volt_ave_buf[average_windows]={0};    //
static uint16_t curr_ave_buf[average_windows]={0};
static uint8_t ave_idx=0;

static uint16_t Average_Filter(uint16_t*buf,uint8_t*idx,uint16_t new_val){
	uint32_t sum=0;
	//将数据不断存入窗口
	buf[*idx]=new_val;
	(*idx)++;
	if((*idx)>=average_windows){
		*idx=0;
	}

	//进行平均

	for(uint8_t i=0;i<average_windows;i++){
		sum=sum+buf[i];
	}
	uint16_t ave_date=sum/average_windows;
	return ave_date;

}

//数据处理
void ADC_SAMPLE_Process(){
	uint16_t volt_raw=adc_date[0];
	uint16_t curr_raw=adc_date[1];

	//计算实际电压
	uint16_t volt_median=Median_Filter(volt_median_buf, volt_raw);
	uint16_t volt_average=Average_Filter(volt_ave_buf, &ave_idx, volt_median);
	float adc_volt_val=(float)volt_average*ADC_REF_VOLT/ADC_RESOLUTION;
	actual_volt=adc_volt_val*VOLT_SAM_RATIO;

	//计算实际电流
	uint16_t curr_median=Median_Filter(curr_median_buf, curr_raw);
	uint16_t curr_average=Average_Filter(curr_ave_buf,&ave_idx, curr_median);
	float adc_curr_val=(float)curr_average*ADC_REF_VOLT/ADC_RESOLUTION;
	actual_curr=adc_curr_val/(CURR_SAM_R*CURR_AMP);

	//计算电源效率
	float input_power=24.0f*actual_curr;
	float output_power=actual_volt*actual_curr;

	if(input_power>0.0f){
		power_efficiency=(output_power/input_power)*100.0f;
	}
	else{
		power_efficiency=0.0f;
	}
}
