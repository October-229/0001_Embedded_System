# 智能温室大棚调控系统

> 基于 **STM32F103C8T6** 的温室环境监测与自动调控系统。采集温湿度、CO₂ 浓度、光照度、土壤湿度等参数，实现温度、光照、灌溉的自动控制，并通过 ESP8266 以 MQTT 协议上传至阿里云，支持远程实时监控。

![MCU](https://img.shields.io/badge/MCU-STM32F103C8T6-blue)
![Wireless](https://img.shields.io/badge/Wireless-ESP8266%20(ATK--MW8266D)-teal)
![Cloud](https://img.shields.io/badge/Cloud-阿里云%20MQTT-orange)
![IDE](https://img.shields.io/badge/IDE-Keil%20MDK-green)

## 功能概览

| 功能 | 传感器 / 执行器 | 控制逻辑 |
|---|---|---|
| 温度监测与加热 | DHT11 / 继电器 | 温度 < 28 ℃ 继电器吸合（加热），≥ 28 ℃ 断开 |
| 湿度监测 | DHT11 | 采集并上传云端 |
| 土壤湿度灌溉 | 土壤湿度传感器 / 舵机 | 湿度 > 10 舵机转到 0°（开阀），否则 90°（关阀） |
| CO₂ 浓度监测 | CO₂ 传感器 / 继电器 + 蜂鸣器 | CO₂ > 650 继电器动作并蜂鸣报警 |
| 光照监测与补光 | 光敏传感器 / LED | 光照 > 750 点亮 LED 补光 |
| 数据显示 | OLED（I²C，0.96"） | 实时显示各项环境参数 |
| 云端上传 | ESP8266 + MQTT | 上传温度、湿度、CO₂、光照、土壤湿度及执行器状态 |

## 系统组成

**硬件**

- 主控：STM32F103C8T6
- 无线模块：正点原子 ATK-MW8266D（ESP8266）
- 显示：0.96 寸 OLED，I²C 接口
- 传感器：DHT11（温湿度）、CO₂ 传感器、土壤湿度传感器、光敏电阻（ADC 采集光照）
- 执行器：继电器、舵机、LED、蜂鸣器
- 交互：独立按键

**软件结构**

```
项目：智能温室大棚调控系统/
├── App/            应用层：各传感器与功能模块（app_xxx.c / .h）
│   ├── app_dht11          温湿度
│   ├── app_co2            CO₂ 浓度
│   ├── app_soil_humidity  土壤湿度
│   ├── app_adc            光照（ADC）
│   ├── app_oled_i2c       OLED 显示
│   ├── app_relay          继电器
│   ├── app_servo          舵机
│   ├── app_led / app_buzzer / app_key
│   ├── app_usart          串口
│   ├── app_atk_mw8266d    ESP8266 驱动（AT 指令）
│   └── app_mqtt           MQTT 协议与云端上传
├── Driver/         STM32F10x 标准外设库
├── Startup/        启动文件、system_stm32f10x、CMSIS
├── User/           main.c、stm32f10x_it.c、Keil 工程文件
└── Readme/         项目资料
```

## 主要接口

| 外设 | 用途 | 说明 |
|---|---|---|
| USART1 | 调试串口 | 115200 bps |
| USART3 | ESP8266 通信 | 连接 ATK-MW8266D |
| ADC（PA6） | 光照采集 | 光敏电阻分压 |
| I²C | OLED 显示 | 软件模拟 I²C |
| PWM | 舵机控制 | 角度 0° / 90° |

> 具体引脚定义见各 `app_xxx.h` 头文件。

## 控制逻辑（主循环）

`main.c` 中采用轮询方式，每轮依次完成：

1. 读取土壤湿度 → 判断是否开阀（舵机）
2. 读取 CO₂ 浓度 → 超阈值则继电器动作 + 蜂鸣
3. 每约 10 个周期刷新一次光照值 → 判断是否补光（LED）
4. 读取 DHT11 温湿度 → 温度低于 28 ℃ 启动加热（继电器）
5. 将全部数据通过 MQTT 上传至阿里云

> 说明：当前实现中，温度控制与 CO₂ 控制共用同一路继电器，两者会相互影响。若需同时独立工作，应拆分到不同继电器通道。

## 编译与烧录

**方式一：Keil MDK**

1. 用 Keil 打开 `User/STM32project.uvprojx`
2. 编译（F7），下载（F8）

**方式二：VSCode + EIDE 插件**

1. 用 VSCode 打开本项目文件夹
2. 安装 EIDE 插件并配置 ARMCC 工具链路径
3. 直接编译、烧录

## 云端通信

- 平台：阿里云物联网平台（MQTT）
- 上传主题与数据格式定义见 `App/app_mqtt.h`、`app_atk_mw8266d.h`
- 上传字段：温度、湿度、CO₂、光照、土壤湿度、LED 状态、舵机状态、加热状态

## 版本

| 版本 | 日期 | 说明 |
|---|---|---|
| V1.00 | 2025-08-28 | 初版，完成采集、自动调控与云端上传 |

作者：石页页
