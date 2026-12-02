#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "stm32f10x.h"                  // Device header


#include "app_atk_mw8266d_uart.h"              // Device header
#include "app_usart.h"
#include "app_atk_mw8266d.h"

 char        DucReceive2Buff[]={"0"};
 uint8_t     DucUart2State=0;
 uint8_t     DucUart2Count=0;	
 char        Rx2Data[]={"0"};
 uint8_t     USART2_RxFlag=0;
 uint16_t    USART2_RxData=0;

static struct
{
    uint8_t buf[ATK_MW8266D_UART_RX_BUF_SIZE];              /* 帧接收缓冲 */
    struct
    {
        uint16_t len    : 20;                               /* 帧接收长度，sta[14:0] */
        uint16_t finsh  : 1;                                /* 帧接收完成标志，sta[15] */
    } sta;                                                  /* 帧状态信息 */
} g_uart_rx_frame = {0};                                    /* ATK-MW8266D UART接收帧缓冲信息结构体 */
static uint8_t g_uart_tx_buf[ATK_MW8266D_UART_TX_BUF_SIZE]; /* ATK-MW8266D UART发送缓冲 */

/**
 * @brief       ATK-MW8266D UART printf
 * @param       fmt: 待打印的数据
 * @retval      无
 */
void atk_mw8266d_uart_printf(char *fmt, ...)
{
	 	char String[200];				//定义字符数组
	  uint16_t len;
		va_list arg;					//定义可变参数列表数据类型的变量arg
		va_start(arg, fmt);			//从format开始，接收参数列表到arg变量
		vsprintf(String, fmt, arg);	//使用vsprintf打印格式化字符串和参数列表到字符数组中
		va_end(arg);					//结束变量arg
	  len = strlen((const char *)String);
		USART2_SendString(String);		//串口发送字符数组（字符串）
	
	
//    va_list ap;
//    uint16_t len;
//    
//    va_start(ap, fmt);
//    vsprintf((char *)g_uart_tx_buf, fmt, ap);
//    va_end(ap);
//    
//    len = strlen((const char *)g_uart_tx_buf);
//	
//    HAL_UART_Transmit(&g_uart_handle, g_uart_tx_buf, len, HAL_MAX_DELAY);
	
	
}

/**
 * @brief       ATK-MW8266D UART重新开始接收数据
 * @param       无
 * @retval      无
 */
void atk_mw8266d_uart_rx_restart(void)
{
    g_uart_rx_frame.sta.len     = 0;
    g_uart_rx_frame.sta.finsh   = 0;
	  DucUart2Count=0;	
    USART2_RxFlag=0;
}

/**
 * @brief       获取ATK-MW8266D UART接收到的一帧数据
 * @param       无
 * @retval      NULL: 未接收到一帧数据
 *              其他: 接收到的一帧数据
 */
uint8_t *atk_mw8266d_uart_rx_get_frame(void)
{
    if (g_uart_rx_frame.sta.finsh == 1)
    {
        g_uart_rx_frame.buf[g_uart_rx_frame.sta.len] = '\0';  //接收结束符，即表示字符串接收完成
        return g_uart_rx_frame.buf;                           //返回接收字符串数组
    }
    else
    {
        return NULL;
    }
		
////		 if (USART2_RxFlag == 1)
////    {
////        ret_buff[DucUart2Count] = '\0';  //接收结束符，即表示字符串接收完成
////        return(uint8_t *) ret_buff;                           //返回接收字符串数组
////    }
////    else
////    {
////        return NULL;
////    }
}

/**
 * @brief       获取ATK-MW8266D UART接收到的一帧数据的长度
 * @param       无
 * @retval      0   : 未接收到一帧数据
 *              其他: 接收到的一帧数据的长度
 */
uint16_t atk_mw8266d_uart_rx_get_frame_len(void)
{
    if (g_uart_rx_frame.sta.finsh == 1)
    {
        return g_uart_rx_frame.sta.len;
    }
    else
    {
        return 0;
    }
}

/**
 * @brief       ATK-MW8266D UART初始化
 * @param       baudrate: UART通讯波特率
 * @retval      无
 */

						//定义结构体变量

void atk_mw8266d_uart_init(uint32_t baudrate)
{

	  /*开启时钟*/
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);	//开启USART2的时钟
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	  //开启GPIOA的时钟
		
		/*GPIO初始化*/
		GPIO_InitTypeDef GPIO_InitStructure;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	  GPIO_Init(GPIOA, &GPIO_InitStructure);					         //将PA2:TX引脚初始化为复用推挽输出
		
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	  GPIO_Init(GPIOA, &GPIO_InitStructure);					          //将PA3:RX引脚初始化为上拉输入	  
	
	
		USART_InitTypeDef USART_InitStructure;					        //定义结构体变量
		USART_InitStructure.USART_BaudRate = baudrate;				   //波特率
		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;	//硬件流控制，不需要
		USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;	//模式，发送模式和接收模式均选择
		USART_InitStructure.USART_Parity = USART_Parity_No;		//奇偶校验，不需要
		USART_InitStructure.USART_StopBits = USART_StopBits_1;	//停止位，选择1位
		USART_InitStructure.USART_WordLength = USART_WordLength_8b;		//字长，选择8位
		USART_Init(USART2, &USART_InitStructure);				//将结构体变量交给USART_Init，配置USART2	
	  
		
				/*中断输出配置*/
		USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);			//开启串口接收数据的中断
		USART_ITConfig(USART2, USART_IT_IDLE, ENABLE);      //开启串口总线空闲中断
		USART_ITConfig(USART2, USART_IT_ORE, ENABLE);       //开启串口溢出中断
		
		/*NVIC中断分组*/
		NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);			//配置NVIC为分组2
		
		/*NVIC配置*/
		NVIC_InitTypeDef NVIC_InitStructure;					//定义结构体变量
		NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;		//选择配置NVIC的USART2线
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//指定NVIC线路使能
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;		//指定NVIC线路的抢占优先级为1
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;		//指定NVIC线路的响应优先级为1
		NVIC_Init(&NVIC_InitStructure);							//将结构体变量交给NVIC_Init，配置NVIC外设
		
		/*USART使能*/
		USART_Cmd(USART2, ENABLE);								//使能USART2，串口开始运行
	
	
//	  USART_InitTypeDef USART_InitStructure;
//    g_uart_handle.Instance          = ATK_MW8266D_UART_INTERFACE;   /* ATK-MW8266D UART */
//    g_uart_handle.Init.BaudRate     = baudrate;                     /* 波特率 */
//    g_uart_handle.Init.WordLength   = UART_WORDLENGTH_8B;           /* 数据位 */
//    g_uart_handle.Init.StopBits     = UART_STOPBITS_1;              /* 停止位 */
//    g_uart_handle.Init.Parity       = UART_PARITY_NONE;             /* 校验位 */
//    g_uart_handle.Init.Mode         = UART_MODE_TX_RX;              /* 收发模式 */
//    g_uart_handle.Init.HwFlowCtl    = UART_HWCONTROL_NONE;          /* 无硬件流控 */
//    g_uart_handle.Init.OverSampling = UART_OVERSAMPLING_16;         /* 过采样 */
//    USART_Init(USART1, &USART_InitStructure);	                      /* 使能ATK-MW8266D UART
//                                                                     * HAL_UART_Init()会调用函数HAL_UART_MspInit()
//                                                                     * 该函数定义在文件usart.c中/
                                                                   
}

//HAL_UART_Init(&g_uart_handle);
///**
// * @brief       ATK-MW8266D UART中断回调函数
// * @param       无
// * @retval      无
// */
void ATK_MW8266D_UART_IRQHandler(void)
{
    uint8_t tmp,dat;
    
    if (USART_GetITStatus(USART2, USART_IT_ORE) == SET)        /* UART接收过载错误中断 */
    {
        USART_ClearITPendingBit(USART2, USART_IT_ORE);         /* 清除接收过载错误中断标志 */
//        (void)USART2->SR;                                      /* 先读SR寄存器，再读DR寄存器 */
//        (void)USART2->DR;
			  USART_ReceiveData(USART2);
    }
    
    if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET)       /* UART接收中断 */
    {		  
        tmp = USART_ReceiveData(USART2);                       /* UART接收数据 */
        
        if (g_uart_rx_frame.sta.len < (ATK_MW8266D_UART_RX_BUF_SIZE - 1))   /* 判断UART接收缓冲是否溢出
                                                                             * 留出一位给结束符'\0' */
                                                                            
        {
            g_uart_rx_frame.buf[g_uart_rx_frame.sta.len] = tmp;             /* 将接收到的数据写入缓冲 */
					  ret_buff[g_uart_rx_frame.sta.len]= tmp; 
            g_uart_rx_frame.sta.len++;                                      /* 更新接收到的数据长度 */
					  DucUart2Count++;
        }
        else                                                                /* UART接收缓冲溢出 */
        {
            g_uart_rx_frame.sta.len = 0;                                    /* 覆盖之前收到的数据 */
            g_uart_rx_frame.buf[g_uart_rx_frame.sta.len] = tmp;             /* 将接收到的数据写入缓冲 */
            g_uart_rx_frame.sta.len++;                                      /* 更新接收到的数据长度 */
        }
				USART_ClearITPendingBit(USART2, USART_IT_RXNE);		                  //清除USART1的RXNE标志位
    }
		
		else if (USART_GetITStatus(USART2, USART_IT_IDLE) != RESET)                  /* UART总线空闲中断 */
		{
			g_uart_rx_frame.sta.finsh = 1;                                        /* 标记帧接收完成 */
			USART2_RxFlag=1;

			USART_ClearITPendingBit(USART2, USART_IT_IDLE);                        /* 清除UART总线空闲中断 */			
      USART_ClearFlag(USART2,USART_FLAG_IDLE);
      USART_ReceiveData(USART2);
		}	                    
}


/**
  * 函    数：串口发送一个字节
  * 参    数：Byte 要发送的一个字节
  * 返 回 值：无
  */
void USART2_SendByte(uint8_t Byte)
{
	USART_SendData(USART2, Byte);		//将字节数据写入数据寄存器，写入后USART自动生成时序波形
	while (USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);	//等待发送完成
	/*下次写入数据寄存器会自动清除发送完成标志位，故此循环后，无需清除标志位*/
}

/**
  * 函    数：串口发送一个数组
  * 参    数：Array 要发送数组的首地址
  * 参    数：Length 要发送数组的长度
  * 返 回 值：无
  */
void USART2_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)		//遍历数组
	{
		USART2_SendByte(Array[i]);		//依次调用USART2_SendByte发送每个字节数据
	}
}

/**
  * 函    数：串口发送一个字符串
  * 参    数：String 要发送字符串的首地址
  * 返 回 值：无
  */
void USART2_SendString(char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i ++)//遍历字符数组（字符串），遇到字符串结束标志位后停止
	{
		USART2_SendByte(String[i]);		//依次调用USART2_SendByte发送每个字节数据
	}
}

/**
  * 函    数：次方函数（内部使用）
  * 返 回 值：返回值等于X的Y次方
  */
uint32_t USART2_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;	//设置结果初值为1
	while (Y --)			//执行Y次
	{
		Result *= X;		//将X累乘到结果
	}
	return Result;
}

/**
  * 函    数：串口发送数字
  * 参    数：Number 要发送的数字，范围：0~4294967295
  * 参    数：Length 要发送数字的长度，范围：0~10
  * 返 回 值：无
  */
void USART2_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)		//根据数字长度遍历数字的每一位
	{
		USART2_SendByte(Number / USART2_Pow(10, Length - i - 1) % 10 + '0');	//依次调用USART1_SendByte发送每位数字
	}
}

/**
  * 函    数：使用printf需要重定向的底层函数
  * 参    数：保持原始格式即可，无需变动
  * 返 回 值：保持原始格式即可，无需变动
  */
//int fputc(int ch, FILE *f)
//{
//	USART2_SendByte(ch);			//将printf的底层重定向到自己的发送字节函数
//	return ch;
//}

/**
  * 函    数：自己封装的prinf函数
  * 参    数：format 格式化字符串
  * 参    数：... 可变的参数列表
  * 返 回 值：无
  */
void USART2_Printf(char *format, ...)
{
	char String[100];				//定义字符数组
	va_list arg;					//定义可变参数列表数据类型的变量arg
	va_start(arg, format);			//从format开始，接收参数列表到arg变量
	vsprintf(String, format, arg);	//使用vsprintf打印格式化字符串和参数列表到字符数组中
	va_end(arg);					//结束变量arg
	USART2_SendString(String);		//串口发送字符数组（字符串）
}

/**
  * 函    数：获取串口接收标志位
  * 参    数：无
  * 返 回 值：串口接收标志位，范围：0~1，接收到数据后，标志位置1，读取后标志位自动清零
  */
uint8_t USART2_GetRxFlag(void)
{
	if (USART2_RxFlag == 1)			//如果标志位为1
	{
		USART2_RxFlag = 0;
		return 1;					//则返回1，并自动清零标志位
	}
	return 0;						//如果标志位为0，则返回0
}

/**
  * 函    数：获取串口接收的数据
  * 参    数：无
  * 返 回 值：接收的数据，范围：0~255
  */
uint8_t USART2_GetRxData(void)
{
	return USART2_RxData;			//返回接收的数据变量
}
