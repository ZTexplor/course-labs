# c51-03 · 串口中断单字节回显（实验三）

## 简介

串口方式 1、Timer1 方式 2（`TH1 = TL1 = 0xFD`），开启总中断 `EA` 与串口中断 `ES`。串口中断服务程序在 `RI` 置位后清零并读 `SBUF`，把同一字节写回 `SBUF` 发送，实现阻塞等待发送完成的中断回显。文件末尾保留了注释掉的轮询版本作为写法对照。

## 环境与依赖

- Keil C51（uVision），目标器件 AT89C51
- 仅使用 `reg51.h`

## 硬件与现象

- 串口助手发送任意单字节，板卡原样回显该字节

## 目录结构

```text
echo-interrupt/
├─ project.uvproj            Keil C51 工程（输出名 uart-echo-interrupt）
├─ uart-echo-interrupt.c     串口初始化与中断回显
└─ STARTUP.A51               C51 启动文件
```

## 运行方式

1. 用 Keil uVision 打开本目录下的 `project.uvproj`；
2. 确认已安装对应器件支持包，编译工程生成 HEX；
3. 用烧录器或仿真器写入芯片后复位观察现象。

## 归档状态与脱敏

- 源目录的本地 Keil 构建日志最近一次为 **0 Errors**；仓库不包含 `Objects/`、`Listings/`、HEX/AXF 等编译产物，归档环境未安装 Keil，未重新编译。
- 无个人身份信息；文件名与工程内引用已英文化。
