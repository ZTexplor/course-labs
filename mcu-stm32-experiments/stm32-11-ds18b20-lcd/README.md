# stm32-11 · DS18B20 测温与 LCD1602 阈值显示（实验十一）

## 简介

单文件实现 DS18B20 单总线测温、LCD1602 字符显示、三按键阈值设置与高低越限 LED 指示：

- DS18B20 DQ 接 PA0；LCD1602 控制线 RS=PA8、RW=PA9、EN=PA10，数据线 PB8–PB15；
- KEY1=PB2（模式切换：正常→调高阈值→调低阈值）、KEY2=PB0（+）、KEY3=PB1（-）；
- 默认高阈值 50 ℃、低阈值 40 ℃，可调范围 -55～99 ℃；
- 温度 ≥ 高阈值时置 `HIGH` 并点亮 PB3 报警 LED；温度 ≤ 低阈值时置 `LOW` 并点亮 PB4 报警 LED；
- 第一行显示 `Temp:` 及读数（末尾附加固定的 `" 000"` 编号占位），第二行显示 `H` / `L` 阈值与状态。传感器故障时第一行显示 `NO DS` 或 `ERR`。

## 环境与依赖

- Keil MDK 5，ARMCC V5.06 update 5，STM32F103C8，STM32F10x 标准外设库
- `User/main.c` 内联全部驱动，工程仅编译 `User/` 下文件 + 标准库/启动文件

## 目录结构

```text
stm32-11-ds18b20-lcd/
├─ project.uvprojx   Keil MDK 工程
├─ User/             main.c、标准库配置与中断文件
├─ Start/            启动文件与系统初始化
└─ Library/          STM32F10x 标准外设库
```

## 归档说明

- 源目录的 `System/` 是一组未加入工程清单、未被编译的驱动副本，内容已内联在 `main.c`，故未收录，避免重复代码。
- `LCD_ShowString` 的固定编号输出已改为 `" 000"`；原 `Delay.h` 中带具体指向的注释已泛化为「课程模板」。

## 运行方式

1. 用 Keil uVision 打开本目录下的 `project.uvprojx`；
2. 确认已安装对应器件支持包，编译工程生成 HEX；
3. 用烧录器或仿真器写入芯片后复位观察现象。

## 归档状态与脱敏

- 源目录的本地 Keil 构建日志最近一次为 **0 Errors**；仓库不包含 `Objects/`、`Listings/`、HEX/AXF 等编译产物，归档环境未安装 Keil，未重新编译。
- LCD 第一行尾部的原编号已改为 `000`；未收录未使用的 `System/` 副本。
