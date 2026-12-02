#include "app_usart.h"
#include "stm32f10x.h"
#include <stdio.h>

// 串口接收缓冲区和相关变量
uint8_t USART1_ReceiveBuffer[USART1_RECEIVE_LEN];
uint16_t USART1_ReceiveLen = 0;
uint8_t USART1_ReceiveFlag = 0;

/*******************************************************************************  
*
* 函 数 名:void USART1_Init(uint32_t bound)
* 功能描述: 初始化USART1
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
void USART1_Init(uint32_t bound)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 使能USART1和GPIOA时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);

    // 配置USART1_TX (PA9)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 配置USART1_RX (PA10)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 配置NVIC中断
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // 配置USART1
    USART_InitStructure.USART_BaudRate = bound;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART1, &USART_InitStructure);

    // 使能USART1接收中断
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
    // 使能USART1
    USART_Cmd(USART1, ENABLE);
    // 清除发送完成标志
    USART_ClearFlag(USART1, USART_FLAG_TC);
		
		printf("STM32 UART LED Control Ready\r\n");
    printf("Supported commands:\r\n");
    printf("  LED1_ON - Turn on LED1\r\n");
    printf("  LED1_OFF - Turn off LED1\r\n");
    printf("  LED2_ON - Turn on LED2\r\n");
    printf("  LED2_OFF - Turn off LED2\r\n");
		
		
}

/*******************************************************************************  
*
* 函 数 名:void USART1_IRQHandler(void)
* 功能描述:USART1中断服务函数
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
void USART1_IRQHandler(void)
{
    uint8_t res;

    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        res = USART_ReceiveData(USART1);
        
        // 当接收到回车或换行符时，认为一条指令结束
        if (res == '\r' || res == '\n')
        {
            if (USART1_ReceiveLen > 0)
            {
                USART1_ReceiveFlag = 1;
            }
        }
        else
        {
            // 将接收的数据存入缓冲区
            if (USART1_ReceiveLen < USART1_RECEIVE_LEN - 1)
            {
                USART1_ReceiveBuffer[USART1_ReceiveLen++] = res;
                USART1_ReceiveBuffer[USART1_ReceiveLen] = '\0';
            }
        }
    }
}

/*******************************************************************************  
*
* 函 数 名:int fputc(int ch, FILE *f)
* 功能描述:重定向printf函数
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
int fputc(int ch, FILE *f)
{
    // 发送一个字节数据到USART1
    USART_SendData(USART1, (uint8_t)ch);
    
    // 等待发送完成
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    
    return (ch);
}

