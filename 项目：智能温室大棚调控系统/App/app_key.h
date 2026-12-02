#ifndef __APP_KEY_H
#define __APP_KEY_H

#include "stm32f10x.h"
// 按键引脚定义（PA0）
#define KEY1_PORT       GPIOA
#define KEY1_PIN        GPIO_Pin_1
#define KEY1_RCC        RCC_APB2Periph_GPIOA

void Key1_Init(void);            // 按键初始化
uint8_t Key1_Scan(void);         // 按键扫描（带消抖）


#endif 