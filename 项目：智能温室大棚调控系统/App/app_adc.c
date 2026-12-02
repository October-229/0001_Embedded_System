#include "stm32f10x.h"
#include "app_adc.h"

/*******************************************************************************  
*
* 函 数 名:void ADC_COnfig(void)
* 功能描述:PA6--ADC1_IN6初始化
* 函数说明: 
* 调用函数: 
* 全局变量: 
* 输    入: 无
* 返    回: 
* 设 计 者：石页页              日期：25-08-28
* 修 改 者：                         日期：
* 版    本：
*
********************************************************************************/
void ADC_COnfig(void)
{
	ADC_InitTypeDef  ADC_InitStruct;
	GPIO_InitTypeDef GPIO_InitStruct={0};
	RCC_APB2PeriphClockCmd(ADC_RCC|ADC_GPIO_RCC,ENABLE);
	
	//PB1配置为模拟输入
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AIN;
	GPIO_InitStruct.GPIO_Pin=ADC_GPIO_PIN;

	GPIO_Init(ADC_GPIO_PORT,&GPIO_InitStruct);
	
	/* 配置初始化结构体，详情见头文件 */
	ADC_InitStruct.ADC_ContinuousConvMode = ADCx_ContinuousConvMode  ;
	ADC_InitStruct.ADC_DataAlign = ADCx_DataAlign ;
	ADC_InitStruct.ADC_ExternalTrigConv = ADCx_ExternalTrigConv ;
	ADC_InitStruct.ADC_Mode = ADCx_Mode ;
	ADC_InitStruct.ADC_NbrOfChannel = ADCx_NbrOfChannel ;
	ADC_InitStruct.ADC_ScanConvMode = ADCx_ScanConvMode ;
	
	ADC_Init(ADC1, &ADC_InitStruct);
	
	/* 配置ADC时钟为8分频，即9M */
	RCC_ADCCLKConfig(RCC_PCLK2_Div8);
	/* 配置ADC通道转换顺序和时间 */
	ADC_RegularChannelConfig(ADCx, ADC_Channel_6, 1, ADC_SampleTime );

	/* 配置为转换结束后产生中断 在中断中读取信息 */
	ADC_ITConfig(ADCx, ADC_IT_EOC,ENABLE);
	/* 开启ADC，进行转换 */
	ADC_Cmd(ADCx, ENABLE );
	/* 重置ADC校准 */
	ADC_ResetCalibration(ADCx);
	/* 等待初始化完成 */
	while(ADC_GetResetCalibrationStatus( ADCx))
		/* 开始校准 */
	ADC_StartCalibration(ADCx);
	/* 等待校准完成 */
	while (ADC_GetCalibrationStatus(ADCx));
	
	//	//设置中断优先级
	NVIC_SetPriority(ADC1_2_IRQn,2);//00 10  抢占为1，响应为2
	//中断管理使能
	NVIC_EnableIRQ(ADC1_2_IRQn);
	
	/* 软件触发ADC转换 */
	ADC_SoftwareStartConvCmd(ADCx, ENABLE);
	
}

/*******************************************************************************  
*
* 函 数 名:void ADC1_2_IRQHandler(void)
* 功能描述: ADC中断
* 函数说明: 
* 调用函数: 
* 全局变量: 
* 输    入: 无
* 返    回: 
* 设 计 者：石页页              日期：25-08-28
* 修 改 者：                         日期：
* 版    本：
*
********************************************************************************/
uint16_t resurt = 0;
void ADC1_2_IRQHandler(void)
{
    /* 判断产生中断请求 */
	if(ADC_GetITStatus(ADCx, ADC_IT_EOC) == SET)
	{
		resurt=ADC_GetConversionValue(ADCx);
			/* 清除中断标志 */
		ADC_ClearITPendingBit(ADCx, ADC_IT_EOC);
	}

}


