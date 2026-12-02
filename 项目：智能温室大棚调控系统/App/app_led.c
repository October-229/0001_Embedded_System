#include "app_led.h"

/*******************************************************************************  
*
* 函 数 名:void App_Led_Init(void)
* 功能描述: LED端口初始化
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
void App_Led_Init(void)
{  	
		GPIO_InitTypeDef GPIO_InitStructure;                         
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);        
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);      
		GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);     
		GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;              
		GPIO_InitStructure.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1;          
		GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;	            
		GPIO_Init(GPIOB,&GPIO_InitStructure);                        
	                                                          
	  GPIO_SetBits(GPIOB, GPIO_Pin_0|GPIO_Pin_1);		
}

/*******************************************************************************  
*
* 函 数 名:void Usart_Led(void)
* 功能描述: 串口调控led灯亮灭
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
void LED1_Turn(void)
{
	if(GPIO_ReadOutputDataBit(GPIOB,GPIO_Pin_0))
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_0);
	}
	else
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_0);
	}
}



/*******************************************************************************  
*
* 函 数 名:void Usart_Led(void)
* 功能描述: 串口调控led灯亮灭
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
void Usart_Led()
{
 // 检查是否接收到完整指令
        if (USART1_ReceiveFlag == 1)
        {
            // 比较接收到的指令并执行相应操作
            if (strcmp((char*)USART1_ReceiveBuffer, "LED1_ON") == 0)
            {
                LED1_ON();
                printf("OK\r\n"); // 发送响应
            }
            else if (strcmp((char*)USART1_ReceiveBuffer, "LED1_OFF") == 0)
            {
                LED1_OFF();
                printf("OK\r\n"); // 发送响应
            }
            else if (strcmp((char*)USART1_ReceiveBuffer, "LED2_ON") == 0)
            {
                LED2_ON();
                printf("OK\r\n"); // 发送响应
            }
            else if (strcmp((char*)USART1_ReceiveBuffer, "LED2_OFF") == 0)
            {
                LED2_OFF();
                printf("OK\r\n"); // 发送响应
            }
            else
            {
                // 未知指令
                printf("Unknown command\r\n");
            }
            
            // 清除接收标志和缓冲区，准备下一次接收
            USART1_ReceiveFlag = 0;
            USART1_ReceiveLen = 0;
            memset(USART1_ReceiveBuffer, 0, sizeof(USART1_ReceiveBuffer));
        }
}
