#include "app_relay.h"                  // Device header

/*******************************************************************************  
*
* 函 数 名:void Relay_Init(void)
* 功能描述: 继电器端口初始化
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
void Relay_Init(void)
{
  GPIO_InitTypeDef  GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
}

/*******************************************************************************  
*
* 函 数 名:void Relay_ON(void)
* 功能描述: 继电器状态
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
void Relay_ON(void)
{

	GPIO_SetBits(GPIOC, GPIO_Pin_13);

}
void Relay_OFF(void)
{
	GPIO_ResetBits(GPIOC, GPIO_Pin_13);
}
