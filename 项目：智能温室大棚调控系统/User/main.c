/**************************************************************
*项目名称:《智能温室大棚调控系统》
*供能说明:	通过采集大棚环境参数（温湿度，CO2浓度、光照度、土壤湿度等参数），
					实现自动控制温度、光照度及土壤湿度
					并将数据上传至云平台，实现远程实时监控。
*核心器件:	STM32F103C8T6和ESP8266
*作		者:石页页
*版 本 号:V1.00
*日		期:25-08-28
*
*修改日期:
*修改内容:
*作		者:
*版 	本:
********************************************************************************/

/***************模块化编程步骤****************************************************
*1.创建“app_xx.h”和“app_xx.c”文件，保存在App文件下
*2.在“app”文件中进行“宏定义”、“变量声明”和“函数声明”等操作
*3.在“app_xx.c”文件中,添加自身的头文件#include“app_xx.h”，进行“变量赋值”和“函数定义”
*4.函数调用，在相应的函数中添加#include“app_xx.h”头文件，进行变量调用和函数调用
*
********************************************************************************/

#include "app_public.h"
#include "app_led.h"
#include "app_oled_i2c.h"
#include "app_dht11.h"
#include "app_adc.h"
#include "app_public.h"
#include "app_usart.h"
#include "app_co2.h"
#include "app_soil_humidity.h"
#include "app_pwm.h"
#include "app_servo.h"
#include "app_atk_mw8266d.h"
#include "app_atk_mw8266d_uart.h"
#include "app_demo.h"
#include "app_mqtt.h"
#include "app_relay.h"
#include "app_buzzer.h"
#include "app_key.h"
#include <stdio.h>
#include "string.h"

u16 S=0;

int main(void)
{
		
		App_Led_Init();								//开启LED灯初始化
		//Pwm_Config(72,1500);					//呼吸灯的时钟配置
		OLED_Init();									//OLED屏幕初始化
		dht11_init();									//DHT11传感器引脚配置
		USART1_Init(115200);						//串口1初始化
		USART3_Config();							//串口3初始化
		Key1_Init();									//按键初始化
		humidity_Init();							//土壤湿度传感器引脚初始化
		ADC_COnfig();									//PA6_ADC初始化
		Relay_Init();
		Buzzer_Init();
		Servo_Init();

		atk_mw8266d_uart_init(115200);
		Mqtt_Init();
		
		Oled_Start();
		
		uint16_t 	rt=0;
		uint16_t  co2=0;
		uint8_t 	buff[4];
		uint8_t		light_time=0,Co2_time=0,LED_Time=0;
		float 		Temp_Value=0,Humi_Value=0;
		Oled_Start();
		uint8_t m=0;
    while (1)
    {
//获得土壤湿度
				S=GetHumidity(100);
				OLED_ShowNum(4, 3,S, 2);                       
				
				if(S>10)
					{
						Servo_SetAngle(0);
						atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,Servo,0,0); 
						}
				else
						{
						Servo_SetAngle(90);
						atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,Servo,1,0); 
						}
				
			
//获得二氧化碳浓度
				CO2GetData(CO2_value);
				OLED_ShowNum(3, 3,CO2_value,4); 		
				if(CO2_value>650){
				Relay_ON();
				Buzzer_Turn01();
				}
				else
				Relay_OFF();

//光照值显示
				OLED_ShowNum(3, 11, resurt, 4);                                //光照传感器
				
							if(light_time>10)
			{
				light_time = 0;
				OLED_ShowNum(3,11,resurt,4);
       atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,LIGHT,resurt,0);
					if(resurt>750)	{
			LED1_ON();
      atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,LED,1,0);					
			}		
			if(resurt<=750)	{
				LED1_OFF();
				atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,LED,0,0);
				
			}	
			}

//获得温湿度并显示上传			
		rt=dht11_read(DHT11_Buff);                                        //读取温湿度传感器数据
		OLED_ShowNum(2, 3, DHT11_Buff[2], 2);                             //温度整数部分
		OLED_ShowNum(2, 6, DHT11_Buff[3], 1);                             //温度小数数部分
		Temp_Value=(((float)DHT11_Buff[2]*10+(float)DHT11_Buff[3])/10.0); //将温度值转换成浮点小数
		Humi_Value=(((float)DHT11_Buff[0]*10+(float)DHT11_Buff[1])/10.0);   //将湿度值转换成浮点小数
		OLED_ShowNum(2, 11, DHT11_Buff[0], 2);                              //湿度整数部分
		OLED_ShowNum(2, 14, DHT11_Buff[1], 1);                              //湿度小数数部分
		
		if(Temp_Value<28)	{
		     Relay_ON();
           atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,Hot,1,0);					
			}		
			  if(Temp_Value>=28)	{
				   Relay_OFF();
				atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,Hot,0,0);
				
		}
		
//上传云平台
				atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,SOIL,S,0); 
				atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,CO2,CO2_value,0);			
				atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,LIGHT,resurt,0);  		//上传光照传感器数据到阿里云 	
				atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,TEMP,Temp_Value,1);  //上传温度数据到阿里云 
				atk_mw8266d_send_data_aliyun(MQTT_PUBTOPIC,HUMI,Humi_Value,1);  //上传湿度数据到阿里云	
		}
			
}
/*

*/