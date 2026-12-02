/**
 ****************************************************************************************************
 * @file        demo.h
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

#ifndef __DEMO_H
#define __DEMO_H

#include "stm32f10x.h"                  // Device header

//#define DEMO_WIFI_SSID          "CMCC-mHCG"
//#define DEMO_WIFI_PWD           "3gpnha75"
//#define DEMO_TCP_SERVER_IP      "192.168.1.2" 
//#define DEMO_TCP_SERVER_PORT    "8080"

//#define AP_WIFI_SSID            "ESP8266"
//#define AP_WIFI_PWD             "12345678"
//#define AP_WIFI_CHL             "11"
//#define AP_WIFI_ECN             "3"

//#define AP_SERVER_MODE          "1"
//#define AP_SERVER_PORT          "8086"
//#define AP_TCP_SERVER_IP        "192.168.4.2" 
//#define AP_TCP_SERVER_PORT      "8088"

//#define STA_WIFI_SSID           "CMCC-mHCG"
//#define STA_WIFI_PWD            "3gpnha75"
//#define STA_TCP_SERVER_IP       "192.168.1.2" 
//#define STA_TCP_SERVER_PORT     "8080"
//#define STA_SERVER_MODE         "1"
//#define STA_SERVER_PORT         "8086"


#define DEMO_WIFI_SSID          "HMA-AL00"
#define DEMO_WIFI_PWD           "wdj12306"
#define DEMO_TCP_SERVER_IP      "192.168.1.2" 
#define DEMO_TCP_SERVER_PORT    "8080"

#define AP_WIFI_SSID            "ESP8266"
#define AP_WIFI_PWD             "12345678"
#define AP_WIFI_CHL             "11"
#define AP_WIFI_ECN             "3"

#define AP_SERVER_MODE          "1"
#define AP_SERVER_PORT          "8086"
#define AP_TCP_SERVER_IP        "192.168.4.2" 
#define AP_TCP_SERVER_PORT      "8088"

#define STA_WIFI_SSID           "HMA-AL00"
#define STA_WIFI_PWD            "wdj12306"
#define STA_TCP_SERVER_IP       "192.168.1.2" 
#define STA_TCP_SERVER_PORT     "8080"
#define STA_SERVER_MODE         "1"
#define STA_SERVER_PORT         "8086"



void demo_run(void);
void demo_show_ip(char *buf);
void demo_key0_fun(uint8_t is_unvarnished);
void demo_key1_fun(uint8_t *is_unvarnished);
void demo_upload_data(uint8_t is_unvarnished);

extern uint8_t Ret_Ack;
//extern uint8_t ret;

#endif
