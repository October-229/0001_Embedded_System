#ifndef __APP_CO2_H
#define	__APP_CO2_H
 
#include "stm32f10x.h"
#include <stdio.h>
 
void USART3_Config(void);
int fputc(int ch, FILE *f);
void USART3_printf(USART_TypeDef* USARTx, uint8_t *Data,...);

extern CO2_value;
 
#endif /* __USART1_H */