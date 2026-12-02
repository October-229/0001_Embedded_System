#ifndef  __APP_PUBLIC_H
#define  __APP_PUBLIC_H
#include "stm32f10x.h"                  // Device header

#define u8 uint8_t
#define u16 uint16_t
#define u32 uint32_t

extern uint8_t test_num;

void delay_s(uint16_t xs);
void delay_ms(uint16_t xms);
void delay_us(uint16_t xus);

#endif
