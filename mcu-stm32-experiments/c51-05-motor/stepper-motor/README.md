# c51-05 · 八拍步进电机反向序列（实验五）

## 简介

用八拍通电相序表 `0x09, 0x08, 0x0C, 0x04, 0x06, 0x02, 0x03, 0x01` 输出到 P2 驱动步进电机。主循环调用 `restepper()`，按下标 7 到 0 逆序输出，使电机按一个方向连续旋转；每拍软件延时。

## 环境与依赖

- Keil C51（uVision），目标器件 AT89C51
- 仅使用 `reg51.h`

## 硬件与现象

- P2 低 4 位接步进电机相驱动
- 上电后步进电机按八拍逆序连续转动

## 目录结构

```text
stepper-motor/
├─ project.uvproj        Keil C51 工程（输出名 stepper-motor）
├─ stepper-motor.c       八拍相序与反转循环
└─ STARTUP.A51           C51 启动文件
```

## 归档说明

- 源工程本地构建日志为 0 Errors、1 Warning。

## 运行方式

1. 用 Keil uVision 打开本目录下的 `project.uvproj`；
2. 确认已安装对应器件支持包，编译工程生成 HEX；
3. 用烧录器或仿真器写入芯片后复位观察现象。

## 归档状态与脱敏

- 源目录的本地 Keil 构建日志最近一次为 **0 Errors（1 Warning）**；仓库不包含 `Objects/`、`Listings/`、HEX/AXF 等编译产物，归档环境未安装 Keil，未重新编译。
- 无个人身份信息；文件名与工程内引用已英文化。
