/**
 ****************************************************************************************************
 * @file        demo.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2022-06-21
 * @brief       ATK-MW8266D模块TCP透传实验
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 MiniSTM32 V4开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 ****************************************************************************************************
 */
 
#include  "app_demo.h"

#include  "app_public.h"
#include  "app_atk_mw8266d_uart.h" 
#include  "app_oled_i2c.h"
#include  <stdio.h>
#include  "string.h"
#include  "app_atk_mw8266d.h"
#include  "app_led.h"
#include  "app_servo.h" 

uint8_t Ret_Ack=5;
//uint8_t ret=0;

 void demo_show_ip(char *buf)
{
	  OLED_ShowString(1, 1, "IP:");
	  OLED_ShowString(1, 4, buf);
	
    printf("IP: %s\r\n", buf);
	  
//    lcd_show_string(60, 151, 128, 16, 16, buf, BLUE);
}

/**
 * @brief       按键0功能，功能测试
 * @param       is_unvarnished: 0，未进入透传
 *                              1，已进入透传
 * @retval      无
 */
 void demo_key0_fun(uint8_t is_unvarnished)
{
    uint8_t ret;
    
    if (is_unvarnished == 0)
    {
        /* 进行AT指令测试 */
        ret = atk_mw8266d_at_test();
        if (ret == 0)
        {
            printf("AT test success!\r\n");
					  OLED_ShowString(2, 1, "                ");
					  OLED_ShowString(2, 1, "AT test success!");
        }
        else
        {
            printf("AT test failed!\r\n");
					
					  OLED_ShowString(2, 1, "                ");
					  OLED_ShowString(2, 1, "AT test failed!");					
        }
    }
    else
    {
        /* 通过透传，发送信息至TCP Server */
        atk_mw8266d_uart_printf("This ATK-MW8266D TCP Connect Test.\r\n");
    }
}

/**
 * @brief       按键1功能，切换透传模式
 * @param       is_unvarnished: 0，未进入透传
 *                              1，已进入透传
 * @retval      无
 */
 void demo_key1_fun(uint8_t *is_unvarnished)
{
    uint8_t ret;
    
    if (*is_unvarnished == 0)
    {
        /* 进入透传 */
        ret = atk_mw8266d_enter_unvarnished();
        if (ret == 0)
        {
            *is_unvarnished = 1;
            printf("Enter unvarnished!\r\n");
					  OLED_ShowString(2, 1, "                ");
					  OLED_ShowString(2, 1, "Enter fished!");
        }
        else
        {
            printf("Enter unvarnished failed!\r\n");
						OLED_ShowString(2, 1, "                ");
					  OLED_ShowString(2, 1, "Enter failed!");
        }
    }
    else
    {
        /* 退出透传 */
        atk_mw8266d_exit_unvarnished();
        *is_unvarnished = 0;
        printf("Exit unvarnished!\r\n");
			  OLED_ShowString(2, 1, "                ");
			  OLED_ShowString(2, 1, "Exit fished!");
			
    }
}

/**
 * @brief       进入透传时，将接收自TCP Server的数据发送到串口调试助手
 * @param       is_unvarnished: 0，未进入透传
 *                              1，已进入透传
 * @retval      无
 */
 void demo_upload_data(uint8_t is_unvarnished)
{
    uint8_t *buf;
    
    if (is_unvarnished == 1)
    {
        /* 接收来自ATK-MW8266D UART的一帧数据 */
        buf = atk_mw8266d_uart_rx_get_frame();
        if (buf != NULL)
        {
            printf("%s", buf);
            /* 重开开始接收来自ATK-MW8266D UART的数据 */
            atk_mw8266d_uart_rx_restart();
        }
    }
}

/**
 * @brief       例程演示入口函数
 * @param       无
 * @retval      无
 */
void demo_run(void)
{
    uint8_t ret;
    char ip_buf[16];
    uint8_t key;
    uint8_t is_unvarnished = 0;
    
    /* 初始化ATK-MW8266D */
    ret = atk_mw8266d_init(115200);
    if (ret != 0)
    {
        printf("ATK-MW8266D init failed!\r\n");
			  OLED_ShowString(2, 1, "                ");
			  OLED_ShowString(2, 1, "init failed!");
        while (1)
        {
            LED1_Turn();
            Delay_ms(200);
        }
    }
    
    printf("Joining to AP...\r\n");
		OLED_ShowString(2, 1, "                ");
		OLED_ShowString(2, 1, "Joining to AP...");
		
//    ret  = atk_mw8266d_restore();                             /* 恢复出厂设置 */
//		ret += atk_mw8266d_sw_reset(); 
    ret += atk_mw8266d_at_test();                               /* AT测试 */
		Delay_ms(100);
    ret += atk_mw8266d_set_mode(1);                             /* Station模式 */
		Delay_ms(100);
    ret += atk_mw8266d_sw_reset();                              /* 软件复位 */
		Delay_ms(100);
//    ret += atk_mw8266d_ate_config(1);                           /* 关闭回显功能 */
//		Delay_ms(100);
    ret += atk_mw8266d_join_ap(DEMO_WIFI_SSID, DEMO_WIFI_PWD);  /* 连接WIFI */
		Delay_ms(100);
    ret += atk_mw8266d_get_ip(ip_buf);                          /* 获取IP地址 */
		Delay_ms(100);
    if (ret != 0)
    {
        printf("Error to join ap!\r\n");
			  OLED_ShowString(2, 1, "                ");
			  OLED_ShowString(2, 1, "Err to join ap!");
        while (1)
        {
            LED1_Turn();
            Delay_ms(200);
        }
    }
		else
		{
				demo_show_ip(ip_buf);
			  printf("Success to join ap!\r\n");
				OLED_ShowString(2, 1, "                ");
				OLED_ShowString(2, 1, "connecting tcp!");
		}
    /* 连接TCP服务器 */
    ret = atk_mw8266d_connect_tcp_server(DEMO_TCP_SERVER_IP, DEMO_TCP_SERVER_PORT);
    if (ret != 0)
    {
        printf("Error to connect tcp server!\r\n");
			  OLED_ShowString(2, 1, "                ");
			  OLED_ShowString(2, 1, "Err to tcp ser!");
        while (1)
        {
            LED1_Turn();
            Delay_ms(200);
        }
    }
    else
		{
			  printf("Success to connect tcp server!\r\n");
			  OLED_ShowString(2, 1, "                ");
			  OLED_ShowString(2, 1, "suc to tcp ser!");
			  atk_mw8266d_send_at_cmd("AT+CIPMODE=1", "OK", 500);
			  Delay_ms(100);
			  atk_mw8266d_send_at_cmd("AT+CIPSEND", "OK", 500);
			  Delay_ms(100);
		}
    /* 重新开始接收新的一帧数据 */
    atk_mw8266d_uart_rx_restart();
    
    while (1)
    {
			    uint8_t *ret = NULL;
			    ret =  atk_mw8266d_uart_rx_get_frame();
			    if (strstr((const char *)ret, "LED1_ON") != NULL)
					{
						LED1_ON();	
						printf("LED1_ON_OK!\r\n");
//						  atk_mw8266d_send_at_cmd("AT+CIPSEND", "OK", 500);
//						  USART2_SendString("LED1_ON_OK\r\n");
						  atk_mw8266d_uart_printf("%s\r\n", "LED1_ON_OK");
							OLED_ShowString(2, 1, "                ");
							OLED_ShowString(2, 1, "LED1_ON_OK");
						  ret=0;
						  atk_mw8266d_uart_rx_restart();  						  
					}
					else if (strstr((const char *)ret, "LED1_OFF") != NULL)
					{
							LED1_OFF();	
						  printf("LED1_OFF_OK!\r\n");
//						  atk_mw8266d_send_at_cmd("AT+CIPSEND", "OK", 500);
//						  USART2_SendString("LED1_ON_OK\r\n");
						  atk_mw8266d_uart_printf("%s\r\n", "LED1_OFF_OK");
							OLED_ShowString(2, 1, "                ");
							OLED_ShowString(2, 1, "LED1_OFF_OK");
						  ret=0;
						  atk_mw8266d_uart_rx_restart();  						  
					}
//			  Key_GetNum();
//        key = key_scan(0);

        
//        switch (KeyNum)
//        {
//            case 1:
//            {
//                /* 功能测试 */
//                demo_key0_fun(is_unvarnished);
//                break;
//            }
//            case 2:
//            {
//                /* 透传模式切换 */
//                demo_key1_fun(&is_unvarnished);
//                break;
//            }
//            default:
//            {
//                break;
//            }
//        }
        
        /* 发送透传接收自TCP Server的数据到串口调试助手 */
        demo_upload_data(is_unvarnished);
        
        Delay_ms(10);
    }
}
