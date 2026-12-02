#include "app_key.h"


/*******************************************************************************  
*
* 函 数 名:void Key1_Init(void)
* 功能描述:初始化KEY1（PA0，下拉输入）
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
void Key1_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct;
    RCC_APB2PeriphClockCmd(KEY1_RCC, ENABLE);
    GPIO_InitStruct.GPIO_Pin = KEY1_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPD;  // 下拉输入（按下时为高电平）
    GPIO_Init(KEY1_PORT, &GPIO_InitStruct);
}

/*******************************************************************************  
*
* 函 数 名:uint8_t Key1_Scan(void)
* 功能描述:按键扫描（带消抖，返回1表示按下）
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
uint8_t Key1_Scan(void) {
    static uint8_t key_state = 1;  // 按键状态（1=松开，0=按下）
    if (key_state && (GPIO_ReadInputDataBit(KEY1_PORT, KEY1_PIN) == 1)) {
        Delay_ms(20);  // 消抖延时
        if (GPIO_ReadInputDataBit(KEY1_PORT, KEY1_PIN) == 1) {
            key_state = 0;  // 标记为按下
            return 1;       // 返回按下状态
        }
    } else if (GPIO_ReadInputDataBit(KEY1_PORT, KEY1_PIN) == 0) {
        key_state = 1;  // 标记为松开
    }
    return 0;  // 未按下
}
