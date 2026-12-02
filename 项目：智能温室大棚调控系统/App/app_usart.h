#ifndef __USART_H
#define __USART_H

#include "stm32f10x.h"
#include "app_led.h"

// 定义串口接收缓冲区大小
#define USART1_RECEIVE_LEN  128

// 声明串口接收相关变量
extern uint8_t USART1_ReceiveBuffer[USART1_RECEIVE_LEN];
extern uint16_t USART1_ReceiveLen;
extern uint8_t USART1_ReceiveFlag;

// 函数声明
void USART1_Init(uint32_t bound);


#endif
    