#include <string.h>
#include <stdio.h>

#include "stm32f10x.h"                  // Device header

#include 	"app_atk_mw8266d.h"
#include 	"app_atk_mw8266d_uart.h" 
#include  "app_public.h"
#include  "apP_demo.h"

#include 	"app_oled_i2c.h"
#include  "app_led.h"

char ret_buff[128]={"0"};

 uint8_t ap_tcp_server_flag=0;
 uint8_t ap_tcp_client_flag=0;

 uint8_t sta_tcp_server_flag=0;
 uint8_t sta_tcp_client_flag=0;

 uint8_t ap_sta_tcp_server_flag=0;
 uint8_t ap_sta_tcp_client_flag=0;
 
/**
 * @brief       ATK-MW8266D发送AT指令
 * @param       cmd    : 待发送的AT指令
 *              ack    : 等待的响应
 *              timeout: 等待超时时间
 * @retval      ATK_MW8266D_EOK     : 函数执行成功
 *              ATK_MW8266D_ETIMEOUT: 等待期望应答超时，函数执行失败
 */
uint8_t atk_mw8266d_send_at_cmd(char *cmd, char *ack, uint32_t timeout)
{
    uint8_t *ret = NULL;
    
    atk_mw8266d_uart_rx_restart();
    atk_mw8266d_uart_printf("%s\r\n", cmd);
    
    if ((ack == NULL) || (timeout == 0))
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        while (timeout > 0)  //每隔1ms查询一下接收的返回数据中是否有相应的相应指令
        {
            ret = atk_mw8266d_uart_rx_get_frame();
            if (ret != NULL)
            {
                if (strstr((const char *)ret, ack) != NULL)  //查询返回数据中是否有目标相应指令“ACK”
                {
                    return ATK_MW8266D_EOK;
                }
                else
                {
                    atk_mw8266d_uart_rx_restart();         //重新接收
                }
            }
            timeout--;
            Delay_ms(1);
        }
        
        return ATK_MW8266D_ETIMEOUT;
    }
}

/**
 * @brief       ATK-MW8266D初始化
 * @param       baudrate: ATK-MW8266D UART通讯波特率
 * @retval      ATK_MW8266D_EOK  : ATK-MW8266D初始化成功，函数执行成功
 *              ATK_MW8266D_ERROR: ATK-MW8266D初始化失败，函数执行失败
 */
uint8_t atk_mw8266d_init(uint32_t baudrate)
{
//    atk_mw8266d_hw_init();                          /* ATK-MW8266D硬件初始化 */
//    atk_mw8266d_hw_reset();                         /* ATK-MW8266D硬件复位 */
	  atk_mw8266d_sw_reset();                         /* ATK-MW8266D软件复位 */
    atk_mw8266d_uart_init(baudrate);                /* ATK-MW8266D UART初始化 */
    if (atk_mw8266d_at_test() != ATK_MW8266D_EOK)   /* ATK-MW8266D AT指令测试 */
    {
        return ATK_MW8266D_ERROR;
    }
    
    return ATK_MW8266D_EOK;
}

/**
 * @brief       ATK-MW8266D恢复出厂设置
 * @param       无
 * @retval      ATK_MW8266D_EOK  : 恢复出场设置成功
 *              ATK_MW8266D_ERROR: 恢复出场设置失败
 */
uint8_t atk_mw8266d_restore(void)
{
    uint8_t ret;
    
    ret = atk_mw8266d_send_at_cmd("AT+RESTORE", "ready", 3000);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}

/**
 * @brief       ATK-MW8266D AT指令测试
 * @param       无
 * @retval      ATK_MW8266D_EOK  : AT指令测试成功
 *              ATK_MW8266D_ERROR: AT指令测试失败
 */
uint8_t atk_mw8266d_at_test(void)
{
    uint8_t ret;
    uint8_t i;
    
    for (i=0; i<10; i++)
    {
        ret = atk_mw8266d_send_at_cmd("AT", "OK", 500); //500
//			  Ret_Ack=i;
        if (ret == ATK_MW8266D_EOK)
        {
            return ATK_MW8266D_EOK;
        }
    }
    
    return ATK_MW8266D_ERROR;
}

/**
 * @brief       设置ATK-MW8266D工作模式
 * @param       mode: 1，Station模式
 *                    2，AP模式
 *                    3，AP+Station模式
 * @retval      ATK_MW8266D_EOK   : 工作模式设置成功
 *              ATK_MW8266D_ERROR : 工作模式设置失败
 *              ATK_MW8266D_EINVAL: mode参数错误，工作模式设置失败
 */
uint8_t atk_mw8266d_set_mode(uint8_t mode)
{
    uint8_t ret;
    
    switch (mode)
    {
        case 1:
        {
            ret = atk_mw8266d_send_at_cmd("AT+CWMODE=1", "OK", 500);    /* Station模式 */
            break;
        }
        case 2:
        {
            ret = atk_mw8266d_send_at_cmd("AT+CWMODE=2", "OK", 500);    /* AP模式 */
            break;
        }
        case 3:
        {
            ret = atk_mw8266d_send_at_cmd("AT+CWMODE=3", "OK", 500);    /* AP+Station模式 */
            break;
        }
        default:
        {
            return ATK_MW8266D_EINVAL;
        }
    }
    
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}


/**
 * @brief       设置ATK-MW8266D连接模式模式
 * @param       mode: 0，单连接模式
 *                    1，多连接模式
 * @retval      ATK_MW8266D_EOK   : 工作模式设置成功
 *              ATK_MW8266D_ERROR : 工作模式设置失败
 *              ATK_MW8266D_EINVAL: mode参数错误，工作模式设置失败
 */
uint8_t atk_mw8266d_set_connect_mode(uint8_t mode)
{
    uint8_t ret;
    
    switch (mode)
    {
        case 0:
        {
            ret = atk_mw8266d_send_at_cmd("AT+CIPMUX=0", "OK", 500);    /* 单连接模式 */
            break;
        }
        case 1:
        {
            ret = atk_mw8266d_send_at_cmd("AT+CIPMUX=1", "OK", 500);    /* 多连接模式 */
            break;
        }
        default:
        {
            return ATK_MW8266D_EINVAL;                                 /* 参数错误 */ 
        }
    }
    
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}

/**
 * @brief       ATK-MW8266D软件复位
 * @param       无
 * @retval      ATK_MW8266D_EOK  : 软件复位成功
 *              ATK_MW8266D_ERROR: 软件复位失败
 */
uint8_t atk_mw8266d_sw_reset(void)
{
    uint8_t ret;
    
    ret = atk_mw8266d_send_at_cmd("AT+RST", "OK", 500);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}

/**
 * @brief       ATK-MW8266D设置回显模式
 * @param       cfg: 0，关闭回显
 *                   1，打开回显
 * @retval      ATK_MW8266D_EOK  : 设置回显模式成功
 *              ATK_MW8266D_ERROR: 设置回显模式失败
 */
uint8_t atk_mw8266d_ate_config(uint8_t cfg)
{
    uint8_t ret;
    
    switch (cfg)
    {
        case 0:
        {
            ret = atk_mw8266d_send_at_cmd("ATE0", "OK", 500);   /* 关闭回显 */
            break;
        }
        case 1:
        {
            ret = atk_mw8266d_send_at_cmd("ATE1", "OK", 500);   /* 打开回显 */
            break;
        }
        default:
        {
            return ATK_MW8266D_EINVAL;
        }
    }
    
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}

/**
 * @brief       ATK-MW8266D连接WIFI
 * @param       ssid: WIFI名称
 *              pwd : WIFI密码
 * @retval      ATK_MW8266D_EOK  : WIFI连接成功
 *              ATK_MW8266D_ERROR: WIFI连接失败
 */
uint8_t atk_mw8266d_join_ap(char *ssid, char *pwd)
{
    uint8_t ret;
    char cmd[64];
    
    sprintf(cmd, "AT+CWJAP=\"%s\",\"%s\"", ssid, pwd);
    ret = atk_mw8266d_send_at_cmd(cmd, "WIFI GOT IP", 10000);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}

/**
 * @brief       ATK-MW8266D创建WIFI热点AP
 * @param       ssid: WIFI名称
 *              pwd : WIFI密码
 * @retval      ATK_MW8266D_EOK  : WIFI创建成功
 *              ATK_MW8266D_ERROR: WIFI创建失败
 */

uint8_t atk_mw8266d_create_ap(char *ssid, char *pwd, char *chl, char *ecn )
{
    uint8_t ret;
    char cmd[100];
    
    sprintf(cmd, "AT+CWSAP=\"%s\",\"%s\",%s,%s", ssid, pwd,chl,ecn);
    ret = atk_mw8266d_send_at_cmd(cmd, "OK", 10000);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}


/**
 * @brief       ATK-MW8266D获取IP地址
 * @param       buf: IP地址，需要16字节内存空间
 * @retval      ATK_MW8266D_EOK  : 获取IP地址成功
 *              ATK_MW8266D_ERROR: 获取IP地址失败
 */
uint8_t atk_mw8266d_get_ip(char *buf)
{
    uint8_t ret;
    char *p_start;
    char *p_end;
    
    ret = atk_mw8266d_send_at_cmd("AT+CIFSR", "OK", 500);
    if (ret != ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_ERROR;
    }
    
    p_start = strstr((const char *)atk_mw8266d_uart_rx_get_frame(), "\"");
    p_end = strstr(p_start + 1, "\"");
    *p_end = '\0';
    sprintf(buf, "%s", p_start + 1);
    
    return ATK_MW8266D_EOK;
}

/**
 * @brief       ATK-MW8266D连接TCP服务器
 * @param       server_ip  : TCP服务器IP地址
 *              server_port: TCP服务器端口号
 * @retval      ATK_MW8266D_EOK  : 连接TCP服务器成功
 *              ATK_MW8266D_ERROR: 连接TCP服务器失败
 */
uint8_t atk_mw8266d_connect_tcp_server(char *server_ip, char *server_port)
{
    uint8_t ret;
    char cmd[64];
    
    sprintf(cmd, "AT+CIPSTART=\"TCP\",\"%s\",%s", server_ip, server_port);
    ret = atk_mw8266d_send_at_cmd(cmd, "CONNECT", 5000);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}



uint8_t atk_mw8266d_create_tcp_server(char *server_mode, char *server_port)
{
    uint8_t ret;
    char cmd[100];
    
    sprintf(cmd, "AT+CIPSERVER=\%s,%s", server_mode, server_port);
    ret = atk_mw8266d_send_at_cmd(cmd, "OK", 5000);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}

/**
 * @brief       ATK-MW8266D进入透传
 * @param       无
 * @retval      ATK_MW8266D_EOK  : 进入透传成功
 *              ATK_MW8266D_ERROR: 进入透传失败
 */
uint8_t atk_mw8266d_enter_unvarnished(void)
{
    uint8_t ret;
    
    ret  = atk_mw8266d_send_at_cmd("AT+CIPMODE=1", "OK", 500);
    ret += atk_mw8266d_send_at_cmd("AT+CIPSEND", ">", 500);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}

/**
 * @brief       ATK-MW8266D退出透传
 * @param       无
 * @retval      无
 */
void atk_mw8266d_exit_unvarnished(void)
{
    atk_mw8266d_uart_printf("+++");
}

/**
 * @brief       ATK-MW8266D连接原子云服务器
 * @param       id : 原子云设备编号
 *              pwd: 原子云设备密码
 * @retval      ATK_MW8266D_EOK  : 连接原子云服务器成功
 *              ATK_MW8266D_ERROR: 连接原子云服务器失败
 */
uint8_t atk_mw8266d_connect_atkcld(char *id, char *pwd)
{
    uint8_t ret;
    char cmd[64];
    
    sprintf(cmd, "AT+ATKCLDSTA=\"%s\",\"%s\"", id, pwd);
    ret = atk_mw8266d_send_at_cmd(cmd, "CLOUD CONNECTED", 10000);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}

/**
 * @brief       ATK-MW8266D断开原子云服务器连接
 * @param       无
 * @retval      ATK_MW8266D_EOK  : 断开原子云服务器连接成功
 *              ATK_MW8266D_ERROR: 断开原子云服务器连接失败
 */
uint8_t atk_mw8266d_disconnect_atkcld(void)
{
    uint8_t ret;
    
    ret = atk_mw8266d_send_at_cmd("AT+ATKCLDCLS", "CLOUD DISCONNECT", 500);
    if (ret == ATK_MW8266D_EOK)
    {
        return ATK_MW8266D_EOK;
    }
    else
    {
        return ATK_MW8266D_ERROR;
    }
}



/**
 * @brief       ATK-MW8266D设置为AP模式服务器
 * @param       AP_WIFI_SSID : WIFI热点名称："ESP8266"
 *              AP_WIFI_PWD: WIFI热点密码："12345678"
 *              AP_WIFI_CHL:通道号11
 *              AP_WIFI_ECN:加密方式3
 *              AP_SERVER_MODE:"1"
 *              AP_SERVER_PORT:"8086"
 *              AP_SERVER_PORT:"192.168.4.1"
 * @retval      ATK_MW8266D_EOK  : 设置AP模式服务器成功
 *              ATK_MW8266D_ERROR: 设置AP模式服务器失败
 */
void atk_mw8266d_set_ap_tcp_server(void)
{
		uint8_t ret=0;
		char ip_buf[16];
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
		printf("Seting to ap_tcp_server...\r\n");
		OLED_ShowString(2, 1, "                ");
		OLED_ShowString(2, 1, "Seting to AP...");
		
		atk_mw8266d_sw_reset();                                                          //软件复位
		Delay_ms(100); 
		ret+=atk_mw8266d_at_test();                                                      //AT测试连接
		Delay_ms(100);
		ret+=atk_mw8266d_set_mode(2);                                                    //AT+CWMODE=2  //设置模块为AP模式：
		Delay_ms(100);
		ret+=atk_mw8266d_create_ap(AP_WIFI_SSID, AP_WIFI_PWD,AP_WIFI_CHL,AP_WIFI_ECN );  //AT+CWSAP="ESP8266","12345678",11,3  //设置AP参数，热点名称为“ESP8266”;密码为“12345678”，通道号11，加密方式3
		Delay_ms(100);
//		ret+=atk_mw8266d_sw_reset();                                                     //软件复位
//		Delay_ms(100);
		ret+=atk_mw8266d_set_connect_mode(1);                                            //AT+CIPMUX=1  //1:启动多链接 ;0:单连接   
		Delay_ms(100);	
		ret+=atk_mw8266d_create_tcp_server(AP_SERVER_MODE, AP_SERVER_PORT);              //AT+CIPSERVER=1,8086  //配置为TCP服务器，端口号8086 192.168.4.1:8086	   
	  ret += atk_mw8266d_get_ip(ip_buf);                          /* 获取IP地址 */
		Delay_ms(100);
		if (ret != 0)
    {
        printf("Error to set ap_tcp_server!\r\n");
			  OLED_ShowString(2, 1, "                ");
			  OLED_ShowString(2, 1, "Err to set ap!");
        while (1)
        {
            LED1_Turn();
            Delay_ms(200);
        }
    }
		else
		{
				demo_show_ip(ip_buf);
			  printf("Success to set ap_tcp_server!!\r\n");
				OLED_ShowString(2, 1, "                ");
				OLED_ShowString(2, 1, "waiting client!");
			  ap_tcp_server_flag=1;
		}
		atk_mw8266d_uart_rx_restart();
}


void atk_mw8266d_set_ap_tcp_client(void)
{
		uint8_t ret=0;
		char ip_buf[16];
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
		printf("Seting to ap_tcp_client...\r\n");
		OLED_ShowString(2, 1, "                ");
		OLED_ShowString(2, 1, "Seting to AP...");

    atk_mw8266d_sw_reset();                                                          //软件复位
		Delay_ms(100); 
		ret+=atk_mw8266d_at_test();                                                      //AT测试连接
		Delay_ms(100);
		ret+=atk_mw8266d_set_mode(2);                                                    //AT+CWMODE=2  //设置模块为AP模式：
		Delay_ms(100);
		ret+=atk_mw8266d_create_ap(AP_WIFI_SSID, AP_WIFI_PWD,AP_WIFI_CHL,AP_WIFI_ECN );  //AT+CWSAP="ESP8266","12345678",11,3  //设置AP参数，热点名称为“ESP8266”;密码为“12345678”，通道号11，加密方式3
		Delay_ms(100);
//		ret+=atk_mw8266d_sw_reset();                                                     //软件复位
//		Delay_ms(100);
		ret+=atk_mw8266d_set_connect_mode(0);                                            //AT+CIPMUX=1  //1:启动多链接 ;0:单连接   
		Delay_ms(100);	
	  ret += atk_mw8266d_get_ip(ip_buf);                                               /* 获取IP地址 */
		Delay_ms(100);
		
		if (ret != 0)
    {
        printf("Error to set ap_tcp_client!\r\n");
			  OLED_ShowString(2, 1, "                ");
			  OLED_ShowString(2, 1, "Err to set ap!");
        while (1)
        {
            LED1_Turn();
            Delay_ms(200);
        }
    }
		else
		{
				demo_show_ip(ip_buf);
			  printf("Success to set ap_tcp_client!\r\n");
				OLED_ShowString(2, 1, "                ");
				OLED_ShowString(2, 1, "waiting tcpser!");
			  ap_tcp_server_flag=1;
		}	
		ret = atk_mw8266d_connect_tcp_server(AP_TCP_SERVER_IP, AP_TCP_SERVER_PORT);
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
			  ap_tcp_client_flag=1;
		}
		atk_mw8266d_uart_rx_restart();
}

void atk_mw8266d_set_sta_tcp_client(void)
{
    uint8_t ret;
    char ip_buf[16];

    ret = atk_mw8266d_init(115200);                     /* 初始化ATK-MW8266D */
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
//    ret += atk_mw8266d_ate_config(1);                         /* 关闭回显功能 */
//		Delay_ms(100);
    ret += atk_mw8266d_join_ap(STA_WIFI_SSID, STA_WIFI_PWD);    /* 连接WIFI */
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
    ret = atk_mw8266d_connect_tcp_server(STA_TCP_SERVER_IP, STA_TCP_SERVER_PORT);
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
			  sta_tcp_client_flag=1;
		}
   
    atk_mw8266d_uart_rx_restart();	    /* 重新开始接收新的一帧数据 */
}	

void atk_mw8266d_set_sta_tcp_server(void)
{
		uint8_t ret=0;
		char ip_buf[16];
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
		printf("Seting to sta_tcp_server...\r\n");
		OLED_ShowString(2, 1, "                ");
		OLED_ShowString(2, 1, "Seting to STA...");
		
		atk_mw8266d_sw_reset();                                                          //软件复位
		Delay_ms(100); 
		ret+=atk_mw8266d_at_test();                                                      //AT测试连接
		Delay_ms(100);
		ret+=atk_mw8266d_set_mode(1);                                                    //AT+CWMODE=1  //设置模块为SAT模式：
		Delay_ms(100);
    ret += atk_mw8266d_join_ap(STA_WIFI_SSID, STA_WIFI_PWD);                         /* 连接WIFI */
		Delay_ms(100);	
//		ret+=atk_mw8266d_sw_reset();                                                     //软件复位
//		Delay_ms(100);
		ret+=atk_mw8266d_set_connect_mode(1);                                            //AT+CIPMUX=1  //1:启动多链接 ;0:单连接   
		Delay_ms(100);	
		ret+=atk_mw8266d_create_tcp_server(STA_SERVER_MODE, STA_SERVER_PORT);              //AT+CIPSERVER=1,8086  //配置为TCP服务器，端口号8086 192.168.4.1:8086	   
	  ret += atk_mw8266d_get_ip(ip_buf);                          /* 获取IP地址 */
		Delay_ms(100);
		if (ret != 0)
    {
        printf("Error to set ap_tcp_server!\r\n");
			  OLED_ShowString(2, 1, "                ");
			  OLED_ShowString(2, 1, "Err to set ap!");
        while (1)
        {
            LED1_Turn();
            Delay_ms(200);
        }
    }
		else
		{
				demo_show_ip(ip_buf);
			  printf("Success to set ap_tcp_server!!\r\n");
				OLED_ShowString(2, 1, "                ");
				OLED_ShowString(2, 1, "waiting client!");
			  sta_tcp_server_flag=1;
		}
		atk_mw8266d_uart_rx_restart();	
}

void atk_mw8266d_set_ap_sta_tcp_client(void);
void atk_mw8266d_set_ap_sta_tcp_server(void);
