# stm32-12 · PA8 红外解码与 USART1 键值输出（实验十二）

## 简介

PA8 接红外接收头输出（上拉输入，EXTI8 下降沿中断），`hwjs.c` 用软件计数脉冲宽度解码 32 位 NEC 帧。主程序初始化 SysTick、PB0 LED 与 USART1（9600 bit/s、8N1，PA9 TX / PA10 RX）：

- 上电先发送 `ID:<STUDENT_ID>`；
- 每收到一个新的红外键值，PB0 翻转一次，并通过 USART1 输出 `ID:<STUDENT_ID> KEY:<8 位十六进制>`；
- 归档时 `STUDENT_ID` 改为 10 个 0 占位。

## 环境与依赖

- Keil MDK 5，ARMCC V5.06 update 5，STM32F103C8，STM32F10x 标准外设库
- System：`SysTick`、`Delay`、`led`、`hwjs`

## 硬件与现象

- 红外接收头 OUT 接 PA8，USART1 接 USB-TTL（波特率 9600 8N1），PB0 接 LED
- 串口输出 `ID:0000000000`，按键后输出 `KEY:` 加键值

## 目录结构

```text
stm32-12-ir-nec/
├─ project.uvprojx   Keil MDK 工程
├─ User/             main.c、标准库配置与中断文件
├─ System/           SysTick、Delay、led、hwjs
├─ Start/            启动文件与系统初始化
└─ Library/          STM32F10x 标准外设库
```

## 归档说明

- 源 `User/stm32f103_min.h` 是其他工程遗留且不在工程文件清单中，未收录。

## 运行方式

1. 用 Keil uVision 打开本目录下的 `project.uvprojx`；
2. 确认已安装对应器件支持包，编译工程生成 HEX；
3. 用烧录器或仿真器写入芯片后复位观察现象。

## 归档状态与脱敏

- 源目录的本地 Keil 构建日志最近一次为 **0 Errors**；仓库不包含 `Objects/`、`Listings/`、HEX/AXF 等编译产物，归档环境未安装 Keil，未重新编译。
- `STUDENT_ID` 宏的值改为 `"0000000000"`。
