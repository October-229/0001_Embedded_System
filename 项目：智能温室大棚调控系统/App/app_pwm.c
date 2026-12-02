#include "stm32f10x.h"

/*******************************************************************************  
*
* 函 数 名:void Pwm_Config(u16 psc,u16 arr)
* 功能描述:PB1--TIM3_CH4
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
void Pwm_Config(u16 psc,u16 arr)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct={0};
	TIM_OCInitTypeDef TIM_OCInitStruct={0};
	GPIO_InitTypeDef GPIO_InitStruct={0};
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;//复用推挽输出
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_0;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;//向上计数
	TIM_TimeBaseInitStruct.TIM_Period=arr-1;
	TIM_TimeBaseInitStruct.TIM_Prescaler=psc-1;
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStruct);
	//更新中断
	TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE);
	TIM_OCInitStruct.TIM_OCMode=TIM_OCMode_PWM1;//PWM模式
	TIM_OCInitStruct.TIM_OCPolarity=TIM_OCPolarity_Low;//低电平有效
	TIM_OCInitStruct.TIM_OutputState=TIM_OutputState_Enable;//输出使能
	TIM_OCInitStruct.TIM_Pulse=2500;
	TIM_OC3Init(TIM3,&TIM_OCInitStruct);
	//TIM3->CCMR2|=1<<11;
	TIM_Cmd(TIM3,ENABLE);
	
	NVIC_SetPriority(TIM3_IRQn,4);//01:抢占位，00：响应位	
	NVIC_EnableIRQ(TIM3_IRQn);//中断管理使能
}
/*******************************************************************************  
*
* 函 数 名:void TIM3_IRQHandler(void)
* 功能描述:定时器中断服务函数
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
	uint16_t Tim_count = 0,light=1; 
void TIM3_IRQHandler(void)
{
	if(TIM3->SR&1<<0)
	{
		TIM3->SR&=~(1<<0);
		if(light==1)
		{	Tim_count++;
		if(Tim_count<1499){
			TIM_SetCompare3(TIM3,Tim_count);}}
     if(Tim_count>1499)
     {
     light=0;
    }
    if(light==0)
   {
   Tim_count--;
}		
	 if(Tim_count>0)
		 {
			TIM_SetCompare3(TIM3,Tim_count);
		 }
     if(Tim_count==0)
     {
     light=1;
     }
}
	}