#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "DHT11.h"


void DHT11_Init(void)
{		
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(DHT11_Out_RCC, ENABLE);//DHT11_Out_RCC=RCC_APB2Periph_GPIOA
  	GPIO_InitStructure.GPIO_Pin = DHT11_Out_Pin;//DHT11_Out_Pin=GPIO_Pin_0 	
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   
  	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
  	GPIO_Init(DHT11, &GPIO_InitStructure);//DHT11=GPIOA		  

	GPIO_SetBits(DHT11, DHT11_Out_Pin);//初始高电平	 
}

static void DHT11_Mode_IPU(void)
{
 	  GPIO_InitTypeDef GPIO_InitStructure;
	  GPIO_InitStructure.GPIO_Pin = DHT11_Out_Pin;
	  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU ; 
	  GPIO_Init(DHT11, &GPIO_InitStructure);	 
}

static void DHT11_Mode_Out_PP(void)
{
 	GPIO_InitTypeDef GPIO_InitStructure;
 	GPIO_InitStructure.GPIO_Pin = DHT11_Out_Pin;	
  	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   
  	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  	GPIO_Init(DHT11, &GPIO_InitStructure);	 	 
}

static uint8_t Read_Byte(void)//读取数据
{
	uint8_t i, temp=0;
	for (i=0; i<8; i++)  //循环8次  
	{	 
		while (DHT11_DATA_IN() == Bit_RESET);//当PA0为低电平时
		Delay_us(40);    	  
		if (DHT11_DATA_IN() == Bit_SET)//当PA0为高电平时
		{
			while(DHT11_DATA_IN() == Bit_SET);
			temp |= (uint8_t)(0x01 << (7 - i));//每次左增一位
		}
		else
		{			   
			temp &= (uint8_t) ~ (0x01<<(7-i)); //每次左增一位
		}
	}
	return temp;//返回值0
}

uint8_t Read_DHT11(DHT11_Data_TypeDef *DHT11_Data)
{  
	DHT11_Mode_Out_PP();//调用结构体变量
	DHT11_DATA_OUT(LOW);//低电平
	Delay_ms(18);
	DHT11_DATA_OUT(HIGH); //高电平
	Delay_us(30);  
	DHT11_Mode_IPU();//调用结构体变量

	if(DHT11_DATA_IN() == Bit_RESET) // GPIO_ReadInputDataBit(DHT11, DHT11_Out_Pin)读取输入状态时PA0的电平状态;翻译:PA0为低电平的时候 
	{
		while(DHT11_DATA_IN() == Bit_RESET);//当PA0为低电平时
		while(DHT11_DATA_IN() == Bit_SET);//当PA0为高电平时
		DHT11_Data -> humi_int = Read_Byte();//读取湿度整数部分
		DHT11_Data -> humi_deci = Read_Byte();//读取湿度小数部分
		DHT11_Data -> temp_int = Read_Byte();//读取温度整数部分
		DHT11_Data -> temp_deci = Read_Byte();//读取温度整数部分
		DHT11_Data -> check_sum= Read_Byte();//检查总的数据
		DHT11_Mode_Out_PP();
		DHT11_DATA_OUT(HIGH);

		if (DHT11_Data -> check_sum == DHT11_Data -> humi_int + DHT11_Data -> humi_deci + DHT11_Data -> temp_int + DHT11_Data -> temp_deci)//操作寄存器
			return SUCCESS;
		else 
			return ERROR;
	}
	else
	{		
		return ERROR;
	}   
}

	 