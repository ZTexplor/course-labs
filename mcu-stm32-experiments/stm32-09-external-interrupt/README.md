# stm32-09 · PA3/PA4 外部中断切换学号显示（实验九）

## 简介

PA3、PA4 配置为上拉输入并开启下降沿外部中断 EXTI3/EXTI4（按键另一端接 GND）。中断服务程序只置位 `EXTI3_Flag` / `EXTI4_Flag`，主循环消抖后分别让显示下标 `smg_i` 加 1 或加 2（对 10 取模），将学号数组对应数字送到 PB8–PB15 数码管。

## 环境与依赖

- Keil MDK 5，ARMCC V5.06 update 5，STM32F103C8，STM32F10x 标准外设库
- System：`Delay`、`led`、`smg`、`exti_key`

## 硬件与现象

- 按键：PA3（每次下标 +1）、PA4（每次下标 +2），按下接地
- 显示：PB8–PB15 数码管

## 目录结构

```text
stm32-09-external-interrupt/
├─ project.uvprojx   Keil MDK 工程
├─ User/             main.c、标准库配置与中断文件
├─ System/           Delay、led、smg、exti_key
├─ Start/            启动文件与系统初始化
└─ Library/          STM32F10x 标准外设库
```

## 运行方式

1. 用 Keil uVision 打开本目录下的 `project.uvprojx`；
2. 确认已安装对应器件支持包，编译工程生成 HEX；
3. 用烧录器或仿真器写入芯片后复位观察现象。

## 归档状态与脱敏

- 源目录的本地 Keil 构建日志最近一次为 **0 Errors**；仓库不包含 `Objects/`、`Listings/`、HEX/AXF 等编译产物，归档环境未安装 Keil，未重新编译。
- 学号数组改为 `student_id[10]` 全 0；因所有元素为 0，按键切换下标时显示恒为 `000`。
