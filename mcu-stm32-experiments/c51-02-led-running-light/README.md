# c51-02 · P2 口 LED 流水灯（实验二）

## 简介

用 8 位共阳低电平表 `0xFE, 0xFD, ..., 0x7F` 循环写 P2，每次延时约 50000 次空循环，实现单灯巡回流水。

## 环境与依赖

- Keil C51（uVision），目标器件 AT89C51
- 仅使用 `reg52.h`

## 硬件与现象

- P2.0–P2.7 接 8 个 LED（低电平点亮）
- 上电后 8 个 LED 依次循环点亮

## 目录结构

```text
c51-02-led-running-light/
├─ project.uvproj        Keil C51 工程（输出名 running-light）
├─ running-light.c       流水灯主程序
└─ STARTUP.A51           C51 启动文件
```

## 归档说明

- 源目录同时存在未加入工程的单灯草稿 `电亮一个LED灯.c`（含 `sbit led = P^0;`，无法通过编译），且不在 Keil 文件清单中，因此未收录。

## 运行方式

1. 用 Keil uVision 打开本目录下的 `project.uvproj`；
2. 确认已安装对应器件支持包，编译工程生成 HEX；
3. 用烧录器或仿真器写入芯片后复位观察现象。

## 归档状态与脱敏

- 源目录的本地 Keil 构建日志最近一次为 **0 Errors**；仓库不包含 `Objects/`、`Listings/`、HEX/AXF 等编译产物，归档环境未安装 Keil，未重新编译。
- 无个人身份信息；源文件名与工程内文件引用已英文化。
