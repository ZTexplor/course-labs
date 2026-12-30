# course-labs

课内实验归档仓库：把课程中的单片机与嵌入式实验整理为可打开、可构建、可复现的 Keil / GCC 工程。当前收录 8051（C51）与 STM32F103 两组实验，共 12 组实验内容（没有实验四的代码）。

## 目录索引

| 目录 | 内容 | 技术栈 | 说明 |
|---|---|---|---|
| [mcu-stm32-experiments](mcu-stm32-experiments/README.md) | 8051 基础实验（定时器、LED、双机串口、电机、LCD1602）与 STM32F103 实验（GPIO、数码管、外部中断、USART、DS18B20、红外 NEC） | Keil C51、Keil MDK 5（ARMCC V5.06）、GNU Arm Embedded（独立红外工程） | 每个实验目录一份 README |

## 归档范围

- **51 单片机（8 个工程）**：实验一 Timer0 中断计数、实验二 LED 流水灯、实验三串口通信的 3 个角色工程、实验五直流电机与步进电机、实验六 LCD1602 显示。
- **STM32F103（6 个 Keil 工程 + 1 个独立 GCC 工程）**：实验七 GPIO 流水灯、实验八数码管显示学号占位、实验九外部中断按键、实验十 USART 发送占位、实验十一 DS18B20 测温与 LCD1602 阈值显示、实验十二红外解码串口输出、以及寄存器级红外 NEC 独立工程。

## 构建与验证状态

- 各 Keil 工程来自本地已完成编译的课程实验；迁移前本地 Keil 构建日志最近一次均为 **0 Errors**（实验 5-2 有 1 个 Warning；实验八早期 `smg32` 日志的报错已被后续 `project` 的 0 Errors 日志取代）。
- 仓库按 `.gitignore` 排除了 `Objects/`、`Listings/`、`*.hex`、`*.axf` 等全部编译产物，只保留源码、工程文件与 Keil 必需的启动/外设库文件。
- 归档环境未安装 Keil 与 ARM GCC，未在仓库内重新编译；各实验 README 标注了可核对的源工程日志状态与运行方法。
- 独立红外工程 `stm32-ir-nec-standalone` 保留了主机端解码模拟测试（`tools/nec_sim.py`，本次通过）与 Intel HEX 校验脚本（`tools/check_hex.py`，对迁移前生成的 HEX 校验通过）；修改占位输出后的固件未重新编译与上板。

## 目录骨架

```text
course-labs/
├─ README.md
├─ .gitignore
└─ mcu-stm32-experiments/
   ├─ README.md
   ├─ c51-01-timer0-counter/
   ├─ c51-02-led-running-light/
   ├─ c51-03-uart-multi-board/
   │  ├─ tx-counter/
   │  ├─ echo-interrupt/
   │  └─ receiver-b/
   ├─ c51-05-motor/
   │  ├─ dc-motor/
   │  └─ stepper-motor/
   ├─ c51-06-lcd1602/
   ├─ stm32-07-gpio-running-led/
   ├─ stm32-08-seven-segment-id/
   ├─ stm32-09-external-interrupt/
   ├─ stm32-10-usart-id-output/
   ├─ stm32-11-ds18b20-lcd/
   ├─ stm32-12-ir-nec/
   └─ stm32-ir-nec-standalone/
```

## 命名与脱敏

- 实验目录、工程文件名与自行编写的源文件统一使用英文小写连字符（kebab-case）；ST 标准外设库、启动文件与课程提供的驱动文件名保持原样（如 `stm32f10x_gpio.c`、`USART_Init_Config.c`），避免破坏工程引用。
- 学号、课堂编号等个人标识统一替换为全零占位（`student_id` 数组、`0000000000`、串口与 LCD 输出的 `000`），复现时改回自己的编号即可。
- 不包含课程报告、课件、教材等版权原件，也不包含孤立、无法编译的草稿文件。
