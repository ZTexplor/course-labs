# c51-03 · 双机串口接收端：回显并译码显示（实验三）

## 简介

接收板串口同样配置为方式 1、Timer1 方式 2（`TH1 = TL1 = 0xF4`）。轮询 `RI` 收到字节后清零标志，把字节原样回写给发送端，同时查七段码表输出到 P2，显示收到的数字。

## 环境与依赖

- Keil C51（uVision），目标器件 AT89C51
- 仅使用 `reg51.h`

## 硬件与现象

- P2 接七段码数码管
- 与 `../tx-counter` 发送端配对：接收数字、回显并在数码管显示

## 目录结构

```text
receiver-b/
├─ project.uvproj        Keil C51 工程（输出名 uart-receiver-b）
├─ uart-receiver-b.c     接收、回显与译码显示
└─ STARTUP.A51           C51 启动文件
```

## 运行方式

1. 用 Keil uVision 打开本目录下的 `project.uvproj`；
2. 确认已安装对应器件支持包，编译工程生成 HEX；
3. 用烧录器或仿真器写入芯片后复位观察现象。

## 归档状态与脱敏

- 源目录的本地 Keil 构建日志最近一次为 **0 Errors**；仓库不包含 `Objects/`、`Listings/`、HEX/AXF 等编译产物，归档环境未安装 Keil，未重新编译。
- 无个人身份信息；文件名与工程内引用已英文化。
