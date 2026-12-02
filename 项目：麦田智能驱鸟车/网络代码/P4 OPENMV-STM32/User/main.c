// STM32 PA9--P5 OPENMV
// STM32 PA10-P4 OPENMV 
// STM32 GND-GND OPENMV
// OLED SCL-PB8
// OLED SDA-PB9

#include "stm32f10x.h"
#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "led.h"
#include "oled.h"
#include "openmv.h"
#include "timer.h" 
#include "pwm.h"
#include "pid.h"
 
extern int openmv[7];//stm32接收数据数组
extern int16_t data1;
extern int16_t data2;
extern int16_t data3;
extern int16_t data4;
int16_t data;
int pid_xerror,pid_yerror,xpwm,ypwm;

int main(void)
{ 
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置系统中断优先级分组2
	delay_init();      //初始化延时函数
	uart_init(115200);		//初始化串口波特率为115200
	PWM_Init();
	LED_Init();					  //初始化LED
 	OLED_Init();           //初始化LCD FSMC接口	
	OLED_ShowString(1,1,"CX:");	
	OLED_ShowString(2,1,"CY:");
	OLED_ShowString(3,1,"XPWM:");
	OLED_ShowString(4,1,"YPWM:");
  while(1) 
	{	
		//Openmv_Receive_Data(data);
		//Openmv_Data();
	    if (data2 >0&&data3 >0)
		{	pid_xerror=data2-80;
			pid_yerror=60-data3;
			xpwm=pwm_xpid(pid_xerror);
			ypwm=pwm_ypid(pid_yerror);
			xPWM_SetCompare2(1500-xpwm);
			yPWM_SetCompare1(1500-ypwm);
			OLED_ShowSignedNum(3, 7, xpwm , 4);
			OLED_ShowSignedNum(4, 7, ypwm , 4);
			
		}
		else 
        {
			xPWM_SetCompare2(1500-xpwm);
			yPWM_SetCompare1(1500-ypwm);
			xpwm=0;
			ypwm=0;
	
        }	
     	OLED_ShowNum(1, 5, data2, 3);
	 	OLED_ShowNum(2, 5, data3, 3);
		delay_ms(150);
	} 
}
