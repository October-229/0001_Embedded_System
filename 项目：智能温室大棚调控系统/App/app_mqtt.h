
#ifndef __MQTT_H
#define __MQTT_H

#include "stm32f10x.h"                      // Device header

#define STABLE_TIMES  10                    //等待系统上电后的稳定10 
//#define MQTT_WIFI_SSID          "HMA-AL00"
//#define MQTT_WIFI_PWD           "wdj12306"


//#define MQTT_CLIENTID           "k0zkdgJ2EP9.WDJ002|securemode=2\\,signmethod=hmacsha256\\,timestamp=1720338582492|"      
//#define MQTT_USARNAME           "WDJ002&k0zkdgJ2EP9"
//#define MQTT_PASSWD             "7f2506508a659943c2db977b5dbca0365eff622bf860b53bd8784dc3a6145527"
//#define MQTT_SERVERIP            "k0zkdgJ2EP9.iot-as-mqtt.cn-shanghai.aliyuncs.com"
//#define MQTT_PORT                1883
//#define MQTT_SUBTOPIC           "/sys/k0zkdgJ2EP9/WDJ002/thing/service/property/set"
//#define MQTT_PUBTOPIC           "/sys/k0zkdgJ2EP9/WDJ002/thing/event/property/post"
//#define ALIYUN_IP                "ntp1.aliyun.com"  

//#define MQTT_WIFI_SSID          "OPPO Reno12"
//#define MQTT_WIFI_PWD           "12345678"

//#define MQTT_CLIENTID           "k1l7vyQyQCc.ZKL001|securemode=2\\,signmethod=hmacsha256\\,timestamp=1723461222576|"       
//#define MQTT_USARNAME           "ZKL001&k1l7vyQyQCc"
//#define MQTT_PASSWD             "03475a28797ed57673d9986684204f6a51978f7bf892049be1ff886ba5c64049"
//#define MQTT_SERVERIP            "k1l7vyQyQCc.iot-as-mqtt.cn-shanghai.aliyuncs.com"
//#define MQTT_PORT                1883
//#define MQTT_SUBTOPIC           "/sys/k1l7vyQyQCc/ZKL001/thing/service/property/set"
//#define MQTT_PUBTOPIC           "/sys/k1l7vyQyQCc/ZKL001/thing/event/property/post"
//#define ALIYUN_IP                "ntp1.aliyun.com"  

//#define TEMP                    "temperature"
//#define HUMI                    "Humidity"
//#define RELAY                   "NO"
//#define MOTION                  "MotionAlarmState"
//#define SMOKE                   "SmokeSensorState"
//#define FLAME                   "Flame_State"
//#define LIGHT                   "mlux"

#define MQTT_WIFI_SSID          "shiye"
#define MQTT_WIFI_PWD           "zs041001"

#define MQTT_CLIENTID           "k1oo850UWFi.zhaoshuo44|securemode=2\\,signmethod=hmacsha256\\,timestamp=1756777414711|"       
#define MQTT_USARNAME           "zhaoshuo44&k1oo850UWFi"
#define MQTT_PASSWD             "23cc2e3cd86171e16a9e723d67e010cf757fe271fb28896b2b6ebce482d5a504"
#define MQTT_SERVERIP           "zhaoshuo44.iot-as-mqtt.cn-shanghai.aliyuncs.com"
#define MQTT_PORT                1883
#define MQTT_SUBTOPIC           "/sys/k1oo850UWFi/zhaoshuo44/thing/service/property/set"
#define MQTT_PUBTOPIC           "/sys/k1oo850UWFi/zhaoshuo44/thing/event/property/post"
#define ALIYUN_IP               "ntp1.aliyun.com"  

#define TEMP                    "temperature"		//温度
#define HUMI                    "Humidity"			//湿度
#define CO2                     "co2"						//二氧化碳
#define LIGHT                   "LightLux"			//光强
#define SOIL                    "soilHumidity"	//土壤湿度

#define Hot                    	"Hot"						//加热片
#define PUMP                    "Buzzer"				//蜂鸣器
#define Servo                   "Servo"					//舵机
#define FAN                     "Fan"						//风扇开关
#define LED                     "LEDSwitch"			//灯开关


void Mqtt_Init(void);
uint8_t atk_mw8266d_connect_aliyun(char *aliyun_ip);                                        /* ATK-MW8266D连接连接阿里云域名 */
uint8_t atk_mw8266d_aliyun_usercfg(char *username, char *passwd);                           /* ATK-MW8266D阿里云用户配置 */
uint8_t atk_mw8266d_aliyun_cliendid(char *cliendid);                                        /* ATK-MW8266D阿里云用户ID配置 */
uint8_t atk_mw8266d_connect_aliyun_server(char *server_ip);                                 /* ATK-MW8266D连接阿里云服务器 */
uint8_t atk_mw8266d_aliyun_setsub(char *subtopic);                                          /* ATK-MW8266D阿里云订阅属性设置 */
uint8_t atk_mw8266d_send_data_aliyun(char *pubtopic,char *fuc,float data,uint8_t flag);     /* ATK-MW8266D阿里云上传数据 */

//void LED_Init(void);


#endif
