# c51-03 · 双机串口发送端：计数值发送与回显（实验三）

## 简介

8051 串口工作方式 1，Timer1 方式 2 作波特率发生器（`TH1 = TL1 = 0xF4`）。主循环把 `counter` 写入 `SBUF` 发送，等待发送完成后再等待接收回显；若收到的字节等于刚发送的 `counter`，则把该数字的七段码输出到 P2，并将计数器按 0–9 递增。

## 环境与依赖

- Keil C51（uVision），目标器件 AT89C51
- 仅使用 `reg51.h`

## 硬件与现象

- P2 接七段码数码管显示当前数字
- 串口发送端与对端接收板（见 `../receiver-b`）通信并校验回显

## 目录结构

```text
tx-counter/
├─ project.uvproj        Keil C51 工程（输出名 uart-tx-counter）
├─ uart-tx-counter.c     发送、回显校验与显示
└─ STARTUP.A51           C51 启动文件
```

## 运行方式

1. 用 Keil uVision 打开本目录下的 `project.uvproj`；
2. 确认已安装对应器件支持包，编译工程生成 HEX；
3. 用烧录器或仿真器写入芯片后复位观察现象。

## 归档状态与脱敏

- 源目录的本地 Keil 构建日志最近一次为 **0 Errors**；仓库不包含 `Objects/`、`Listings/`、HEX/AXF 等编译产物，归档环境未安装 Keil，未重新编译。
- 无个人身份信息；文件名与工程内引用已英文化。
