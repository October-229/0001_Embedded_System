#ifndef  __APP_LED_H
#define  __APP_LED_H
#include "app_public.h"                // Device header
#include "app_usart.h"
#define LED1_PORT  	GPIOB
#define LED1_PIN 		GPIO_Pin_0

#define LED2_PORT  	GPIOB
#define LED2_PIN 		GPIO_Pin_1

#define LED1_ON()  	GPIO_ResetBits(LED1_PORT, LED1_PIN);
#define LED1_OFF()  GPIO_SetBits(LED1_PORT, LED1_PIN);

#define LED2_ON()  	GPIO_ResetBits(LED2_PORT, LED2_PIN);
#define LED2_OFF()  GPIO_SetBits(LED2_PORT, LED2_PIN);

void App_Led_Init(void);
void LED1_Turn(void);
void Usart_Led(void);
#endif
