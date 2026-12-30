# stm32-07 · GPIOA 八路 LED 流水灯（实验七）

## 简介

将 GPIOA 全部引脚配置为 50 MHz 推挽输出，用 8 个值 `0x0001, 0x0002, ..., 0x0080` 取反后依次写入 `GPIOA`，每次 `Delay_ms(100)`，实现单灯流水。

## 环境与依赖

- Keil MDK 5，ARMCC V5.06 update 5，STM32F103C8，STM32F10x 标准外设库（工程已带 `Library/`、`Start/`）
- 仅使用标准外设库，无第三方依赖

## 硬件与现象

- 8 个 LED 依次接在 GPIOA（PA0–PA7 对应位），流水点亮
- 程序使用 `Delay_ms`（SysTick 延时）

## 目录结构

```text
stm32-07-gpio-running-led/
├─ project.uvprojx       Keil MDK 工程
├─ User/                 main.c 与标准库配置/中断文件
├─ System/               Delay、led 驱动
├─ Start/                启动文件与系统初始化
└─ Library/              STM32F10x 标准外设库
```

> `User/stm32f10x_it.c` 由 ST 模板提供，保持原文件名。

## 运行方式

1. 用 Keil uVision 打开本目录下的 `project.uvprojx`；
2. 确认已安装对应器件支持包，编译工程生成 HEX；
3. 用烧录器或仿真器写入芯片后复位观察现象。

## 归档状态与脱敏

- 源目录的本地 Keil 构建日志最近一次为 **0 Errors**；仓库不包含 `Objects/`、`Listings/`、HEX/AXF 等编译产物，归档环境未安装 Keil，未重新编译。
- 无个人身份信息；工程内两条指向 `..\实验八\System\smg.*` 的未使用外部引用已删除，其余引用均为本地文件。
