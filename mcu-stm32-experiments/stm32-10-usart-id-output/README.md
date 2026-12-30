# stm32-10 · USART1 循环发送编号占位（实验十）

## 简介

初始化 USART1（PA9 复用推挽 TX、PA10 浮空输入 RX），按 `USART_Init_Config.c` 的配置为 115200 bit/s、8 位数据、无校验、1 位停止位、无流控。主循环按每字符 500 ms 的间隔轮流发送 4 字节数组 `temp[4]`，原数组为学号后三位加空格，归档时改为 `{'0','0','0',' '}`。

## 环境与依赖

- Keil MDK 5，ARMCC V5.06 update 5，STM32F103C8，STM32F10x 标准外设库
- System：`Delay`、`led`、`smg`、`usart`、`USART_Init_Config`

## 硬件与现象

- 串口：PA9→USB-TTL RXD，共地；串口助手设 **115200 8N1**
- 上电后约每 0.5 s 收到一个字符，循环输出 `000 `（实际含一个空格）

## 目录结构

```text
stm32-10-usart-id-output/
├─ project.uvprojx   Keil MDK 工程
├─ User/             main.c、标准库配置与中断文件
├─ System/           Delay、led、smg、usart、USART_Init_Config
├─ Start/            启动文件与系统初始化
└─ Library/          STM32F10x 标准外设库
```

## 运行方式

1. 用 Keil uVision 打开本目录下的 `project.uvprojx`；
2. 确认已安装对应器件支持包，编译工程生成 HEX；
3. 用烧录器或仿真器写入芯片后复位观察现象。

## 归档状态与脱敏

- 源目录的本地 Keil 构建日志最近一次为 **0 Errors**；仓库不包含 `Objects/`、`Listings/`、HEX/AXF 等编译产物，归档环境未安装 Keil，未重新编译。
- `temp[4]` 由 `{'8','5','0',' '}` 改为 `{'0','0','0',' '}`；未使用的学号数组改为 `student_id` 全 0。
