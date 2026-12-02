#include "stm32f10x.h"                  // Device header
#include "app_soil_humidity.h"
#include "app_public.h"
 
 /*******************************************************************************  
*
* 函 数 名:void humidity_Init(void)————PB1
* 功能描述:ADC土壤湿度初始化函数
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
void humidity_Init(void)
{
    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC2, ENABLE);		// 开启ADC1时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);		// 开启GPIOB时钟
    
    // GPIO初始化结构体
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;				// 配置为模拟输入模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;					// 指定引脚为GPIO_Pin_0
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;			// 设置IO口速度为50MHz
    GPIO_Init(GPIOB, &GPIO_InitStructure);						// 初始化GPIOB
    
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);												// 设置ADC时钟分频为PCLK2/6
    ADC_RegularChannelConfig(ADC2, ADC_Channel_9, 1, ADC_SampleTime_239Cycles5);	// ADC通道配置
	
    // ADC初始化结构体
    ADC_InitTypeDef ADC_InitStructure;
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	// 设置转换触发模式为不使用外部触发
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;				// 设置数据对齐方式为右对齐
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;					// 设置工作模式为独立模式
    ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;					// 开启连续转换模式
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;						// 关闭扫描模式
    ADC_InitStructure.ADC_NbrOfChannel = 1;								// 设置转换的通道数目为1
    ADC_Init(ADC2, &ADC_InitStructure);									// 初始化ADC1
	
    
    ADC_Cmd(ADC2, ENABLE);									// 开启ADC电源
    
    ADC_ResetCalibration(ADC1);								// 复位校准
    while (ADC_GetResetCalibrationStatus(ADC2));			// 等待ADC复位校准完成
    
    ADC_StartCalibration(ADC2);								// 开始校准
    while (ADC_GetCalibrationStatus(ADC2));					// 等待ADC校准完成
	
    ADC_SoftwareStartConvCmd(ADC2, ENABLE);					// 启动软件转换
    while (ADC_GetFlagStatus(ADC2, ADC_FLAG_EOC) == RESET);	// 等待转换完成
}
 
// 获取ADC值函数
uint16_t humidity_GetValue(void)
{
    return ADC_GetConversionValue(ADC2); // 返回转换结果
}
 
 /*******************************************************************************  
*
* 函 数 名:uint16_t GetHumidity(int times)
* 功能描述:获取湿度值函数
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
uint16_t GetHumidity(int times)
{
    uint32_t H_all = 0;
    float H_arg = 0;
    uint8_t t;
 
    // 进行多次ADC转换并累加
    for (t = 0; t < times; t++) {
        H_all += humidity_GetValue();
        Delay_ms(1); // 延时1毫秒
    }
    // 计算平均值
    H_arg = (H_all / times);
    // 根据转换公式计算湿度值
    uint16_t data = (4095 - H_arg) / 3292 * 100;
    // 确保湿度值在合理范围内（0~100）
    data = data > 100 ? 100 : (data < 0 ? 0 : data);
    return data;
}
