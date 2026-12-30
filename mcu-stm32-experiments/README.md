# mcu-stm32-experiments · 单片机课程实验

课程内 8051 与 STM32F103 实验工程合集。每个目录可独立用 Keil 打开（`stm32-ir-nec-standalone` 为 Makefile / PowerShell 构建的 GCC 工程）。编号沿用课程实验序号，**没有实验四的代码**，不补位。

## 51 单片机（Keil C51 / AT89C51）

| 目录 | 实验 | 功能要点 | 构建状态 |
|---|---|---|---|
| [c51-01-timer0-counter](c51-01-timer0-counter/README.md) | 实验一 | Timer0 方式 2 中断，P0/P2 两位七段码 00–99 计数 | 源工程日志 0 Errors |
| [c51-02-led-running-light](c51-02-led-running-light/README.md) | 实验二 | P2 口 8 位 LED 流水灯 | 源工程日志 0 Errors |
| [c51-03-uart-multi-board/tx-counter](c51-03-uart-multi-board/tx-counter/README.md) | 实验三 | 双机串口发送端：发送计数值并接收回显，P2 数码管显示 | 源工程日志 0 Errors |
| [c51-03-uart-multi-board/echo-interrupt](c51-03-uart-multi-board/echo-interrupt/README.md) | 实验三 | 串口中断接收并回显单字节 | 源工程日志 0 Errors |
| [c51-03-uart-multi-board/receiver-b](c51-03-uart-multi-board/receiver-b/README.md) | 实验三 | 双机串口接收端：回显并译码显示到 P2 | 源工程日志 0 Errors |
| [c51-05-motor/dc-motor](c51-05-motor/dc-motor/README.md) | 实验五 | P2.0 脉冲驱动直流电机 | 源工程日志 0 Errors |
| [c51-05-motor/stepper-motor](c51-05-motor/stepper-motor/README.md) | 实验五 | P2 口八拍步进电机反转序列 | 源工程日志 0 Errors（1 Warning） |
| [c51-06-lcd1602](c51-06-lcd1602/README.md) | 实验六 | LCD1602 显示两行字符（学号用 `000` 占位） | 源工程日志 0 Errors |

## STM32F103（Keil MDK 5 / ARMCC V5.06 update 5，标准外设库）

| 目录 | 实验 | 功能要点 | 构建状态 |
|---|---|---|---|
| [stm32-07-gpio-running-led](stm32-07-gpio-running-led/README.md) | 实验七 | GPIOA 8 路 LED 流水灯 | 源工程日志 0 Errors |
| [stm32-08-seven-segment-id](stm32-08-seven-segment-id/README.md) | 实验八 | PB8–PB15 数码管依次显示学号后三位（占位 000） | 源工程日志 0 Errors |
| [stm32-09-external-interrupt](stm32-09-external-interrupt/README.md) | 实验九 | PA3/PA4 外部中断切换显示学号数组下标 | 源工程日志 0 Errors |
| [stm32-10-usart-id-output](stm32-10-usart-id-output/README.md) | 实验十 | USART1 循环发送编号占位字符串 | 源工程日志 0 Errors |
| [stm32-11-ds18b20-lcd](stm32-11-ds18b20-lcd/README.md) | 实验十一 | DS18B20 测温 + LCD1602 显示 + 三按键调阈值 + 越限 LED | 源工程日志 0 Errors |
| [stm32-12-ir-nec](stm32-12-ir-nec/README.md) | 实验十二 | PA8 红外中断解码 NEC，USART1 输出编号占位与键值，PB0 翻转 | 源工程日志 0 Errors |
| [stm32-ir-nec-standalone](stm32-ir-nec-standalone/README.md) | 课程红外实验的独立实现 | 寄存器级 STM32F103 + HS0038 NEC 解码，GCC 构建 | 主机端模拟测试通过；改动占位串后未重编 |

## 通用编译与烧录

- **Keil 工程**：安装 Keil C51 或 Keil MDK 5（含 ARMCC V5.06 与 STM32F1 器件包）后，直接打开对应目录下的 `project.uvproj` / `project.uvprojx`，编译生成 HEX/AXF 后烧录。`Objects/`、`Listings/` 会由 Keil 自动重建。
- **独立 GCC 工程**：需要 `arm-none-eabi-gcc`（GNU Arm Embedded Toolchain），在 `stm32-ir-nec-standalone` 目录运行 `powershell -ExecutionPolicy Bypass -File .\build.ps1` 或 `make`。

## 脱敏与目录整理

- 实验八/九/十的原学号数组改为 `student_id[10]` 且元素全为 0；实验十的 `temp[4]` 改为 `{'0','0','0',' '}`；实验十一的 LCD 第二行尾部显示改为 `" 000"`；实验十二的 `STUDENT_ID` 改为 `"0000000000"`；独立红外工程串口输出由原编号改为 `000`；实验六 LCD 字符串改为全零占位。
- 移除了 `ledjinbuqu.c` 孤立副本（拼写错误且不在工程清单）、根目录重复工程副本、空目录、旧 `uvopt/uvgui`、编译产物与测试残留；实验七工程文件里指向 `..\实验八\System\smg.*` 的两条未使用外部引用已移除，使工程自包含；实验十一项目只包含 `User/main.c`（驱动全部内联），未收录其未参与编译的 `System/` 副本；实验十二 `User/stm32f103_min.h` 为其他工程遗留且不在工程清单，未收录。
