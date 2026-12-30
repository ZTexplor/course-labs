# stm32-ir-nec-standalone · 寄存器级 STM32F103 红外 NEC 解码

不依赖 Keil 与 ST 外设库的独立实现：直接用寄存器配置 STM32F103，HS0038 红外接收头接 **PA8**，EXTI8 下降沿 + TIM2 1 µs 时基解码 NEC 协议；每收到一帧有效新按键，**PB0 上的 LED 翻转**，同时通过 **USART1** 输出编号占位 `000` 与 32 位遥控码。

## 硬件连接

| 信号 | STM32F103 引脚 | 说明 |
|---|---|---|
| HS0038 OUT | PA8 | 红外接收头输出，空闲高，收到 38 kHz 载波时为低（内部上拉） |
| LED1 | PB0 | 新键值确认后翻转 |
| USART1_TX | PA9 | 接 USB-TTL 模块 RXD |
| USART1_RX | PA10 | 本实验只用发送 |
| GND | GND | STM32、HS0038、USB-TTL 共地 |
| VCC | 3.3 V | HS0038 供电 |

> 接线前核对模块丝印：常见 HS0038 正面凸起朝向自己时，引脚顺序为 OUT、GND、VDD。

## 串口设置

- 波特率 **9600**，8 位数据，1 位停止位，无校验，无流控
- 上电输出：

```text
STM32F103 NEC IR
UART1 9600 8N1
000
Press a key...
```

- 解码到新按键后输出：

```text
000
IR=0xBA45FF00 A=00 C=45
```

其中 `A` 为地址码，`C` 为控制码；不同遥控器/按键的数值不同。编号占位 `000` 在上电和每次成功解码新按键时固定输出。

## 编译（无需 Keil）

需要 `arm-none-eabi-gcc`（GNU Arm Embedded Toolchain，含 `objcopy`、`size`）。在本目录执行：

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
```

工具链不在 PATH 时可指定：

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1 -ToolchainBin "D:\arm-gcc\bin"
```

也可用 `make`。构建输出 `stm32_ir_nec.hex`、`stm32_ir_nec.bin`、`build/stm32_ir_nec.elf` 与 `.map`（均在 `.gitignore` 中排除，仓库不提交）。

烧录：ST-Link + STM32CubeProgrammer 选择生成的 HEX；或 BOOT0 接 1 进入串口 ISP 下载后接回 0 复位。

## 关键实现

- **时钟**：8 MHz 外部晶振 × 9 = 72 MHz；检测不到晶振时回退内部 8 MHz，并按实际主频计算串口与延时。
- **红外解码**：EXTI8 下降沿中断，TIM2 以 1 µs 计数。NEC 下降沿间隔阈值：引导码约 13.5 ms、数据 0 约 1.125 ms、数据 1 约 2.25 ms、重复码约 11.25 ms；重复码不重复触发 LED。
- **校验**：地址码/地址反码、控制码/控制反码分别异或为 `0xFF` 才有效。
- **串口**：USART1 轮询发送，9600 8N1。

## 目录结构

```text
stm32-ir-nec-standalone/
├─ src/main.c                  时钟、USART、TIM2、EXTI、NEC 解码主程序
├─ inc/stm32f103_min.h         最小寄存器定义
├─ startup/startup_stm32f103.s 启动文件与中断向量表
├─ linker/stm32f103c8.ld       链接脚本（64 KB Flash / 20 KB RAM）
├─ tools/nec_sim.py            主机端 NEC 间隔解码模拟测试
├─ tools/check_hex.py          Intel HEX 校验（校验和、地址范围、向量表）
├─ build.ps1                   Windows 一键构建脚本
├─ Makefile                    GNU Make 构建
└─ README.md
```

## 验证与状态

- `tools/nec_sim.py`：主机端用合成 NEC 帧验证间隔解码逻辑，迁移时运行通过（`NEC interval decoder simulation passed: 0xcb34ed12`）。
- `tools/check_hex.py`：对源目录先前构建的 HEX 运行通过（1480 字节，`0x08000000..0x080005C7`，校验和与向量表正常）；该 HEX 是编译产物，未纳入仓库。
- **未完成项**：本次归档把串口输出中的原编号改为中性占位 `000`（`src/main.c` 与 README 同步）；归档环境没有 `arm-none-eabi-gcc`，改动后的源码未重新编译，也未上板复测。在具备工具链的机器上先执行构建脚本，再用 `python tools\check_hex.py stm32_ir_nec.hex` 即可复核。

## 常见问题

- **串口无输出**：确认 PA9 接 USB-TTL 的 RXD、已共地、波特率 9600 8N1、BOOT0=0 且复位。
- **乱码**：波特率不对，或板载晶振不是 8 MHz；若是 12 MHz 晶振需把 `clock_init()` 中 PLL 倍频改为 ×6。
- **按键无反应**：确认 OUT 接 PA8、供电 3.3 V、共地；用手机摄像头检查遥控器发射管是否发光；遥控器需为 NEC 协议。
