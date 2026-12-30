# stm32-08 · 数码管循环显示学号后三位（实验八）

## 简介

PB8–PB15 推挽输出八段数码管段码。程序定义长度为 10 的学号数字数组，主循环取下标 7、8、9 三个数字查表并左移 8 位写到 GPIOB，每个数字保持 200 ms，循环显示后三位。归档时数组已改为 `student_id[10]` 全 0 占位，复现显示 `000`。

## 环境与依赖

- Keil MDK 5，ARMCC V5.06 update 5，STM32F103C8，STM32F10x 标准外设库
- System：`Delay`、`led`、`smg`

## 硬件与现象

- 数码管段码接 PB8–PB15（共阳段码表 `0xc0, 0xf9, ...`）
- 上电后依次循环显示三位数字；默认占位为 `000`

## 目录结构

```text
stm32-08-seven-segment-id/
├─ project.uvprojx   Keil MDK 工程
├─ User/             main.c、标准库配置与中断文件
├─ System/           Delay、led、smg
├─ Start/            启动文件与系统初始化
└─ Library/          STM32F10x 标准外设库
```

## 运行方式

1. 用 Keil uVision 打开本目录下的 `project.uvprojx`；
2. 确认已安装对应器件支持包，编译工程生成 HEX；
3. 用烧录器或仿真器写入芯片后复位观察现象。

## 归档状态与脱敏

- 源目录的本地 Keil 构建日志最近一次为 **0 Errors**；仓库不包含 `Objects/`、`Listings/`、HEX/AXF 等编译产物，归档环境未安装 Keil，未重新编译。
- 原学号数组改为 `student_id[10]` 全 0；显示逻辑不变。
