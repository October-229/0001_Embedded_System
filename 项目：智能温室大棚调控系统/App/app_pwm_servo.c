#include "stm32f10x.h"                  // Device header
 #include "app_pwm.h"
 
/*******************************************************************************  
*
* 函 数 名:void PWM_Init(void)
* 功能描述: PWM初始化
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
void PWM_Init(void)
{	TIM_OCInitTypeDef TIM_OCInitStruct;	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	GPIO_InitTypeDef GPIO_InitStruct;
	/*
		开启时钟
	*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);						//开启TIM2时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);					//开启GPIOA时钟
	/*
		配置端口
	*/
	
	GPIO_InitStruct.GPIO_Pin 	= GPIO_Pin_1;				 				//选择PA0    //重映射到GPIO_Pin_15
	GPIO_InitStruct.GPIO_Mode 	= GPIO_Mode_AF_PP;							//复用推挽输出，将引脚的控制权交给片上外设
	GPIO_InitStruct.GPIO_Speed 	= GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	/*
		选择TIM时钟
	*/
	TIM_InternalClockConfig(TIM2);
	/*
	
		配置时基单元
	*/
								
	TIM_TimeBaseInitStruct.TIM_ClockDivision     = TIM_CKD_DIV1;			//设置时钟分频模式为不分
	TIM_TimeBaseInitStruct.TIM_CounterMode       = TIM_CounterMode_Up;		//计数方式设置为向上计数模式
	/*
		输出的PWM波形的频率为1kHz,分辨率为1%
		PWM频率：	Freq = CK_PSC / (PSC + 1) / (ARR + 1)
		PWM占空比：	Duty = CCR / (ARR + 1)
		PWM分辨率：	Reso = 1 / (ARR + 1)
	*/
	TIM_TimeBaseInitStruct.TIM_Period            = 20000-1;					//ARR,自动加载重装寄存器，要写入自动重装值
	TIM_TimeBaseInitStruct.TIM_Prescaler         = 72-1;					//PSC,预分频器的分频值
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;						//重复计数，只有高级定时器才会使用，通用定时器用不到
	
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);							//初始化时基单元
	
	/*
	*/
									//定义一个TIM_OCInitTypeDef类型的结构体用以输出比较单元初始化
	TIM_OCStructInit(&TIM_OCInitStruct);									//给每个结构体成员赋初始值，防止因未使用到的结构体成员未初始化而导致程序出现错误
	TIM_OCInitStruct.TIM_OCMode 		= TIM_OCMode_PWM1;					//选择PWM模式1
	TIM_OCInitStruct.TIM_OCPolarity 	= TIM_OCPolarity_High;				//OC1有效电平为高电平
	TIM_OCInitStruct.TIM_OutputState 	= TIM_OutputState_Enable;			//输出比较使能
	/*
		输出PWM的波形占空比
		PWM占空比：	Duty = CCR / (ARR + 1)
	*/
	TIM_OCInitStruct.TIM_Pulse 			= 0;								//CCR,捕获/比较器,本工程中有封装的函数用于改变占空比，此处先设置为0
	TIM_OC2Init(TIM2,&TIM_OCInitStruct);
	
	TIM_Cmd(TIM2,ENABLE);													//启动TIM2
}
 

/*******************************************************************************  
*
* 函 数 名:void PWM_SetCompare2(uint16_t Compare)
* 功能描述: PWM设置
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
void PWM_SetCompare2(uint16_t Compare)
{
	TIM_SetCompare2(TIM2,Compare);
}