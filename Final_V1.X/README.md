# ECG_FW_test — 328PB 测试固件

只为打通"板子 → Web"链路：Timer1 硬件触发 ADC0 以 250 S/s 采样，按 [协议 v3](../docs/protocol.md)
单向发给电脑（UART 只开发送器，不接收任何东西）。不含 R 峰检测、TMP119、LCD、按钮（Juan/Eric 的部分）。
固件版本在 `config.h`（`EVE_FW_MAJOR` / `EVE_FW_MINOR`，当前 0.3），每秒随 STATUS 帧发出。

| 文件 | 作用 |
|---|---|
| `config.h` | F_CPU、波特率（38400）、固件版本、调试引脚 |
| `sampler.c` | Timer1 CTC 250 Hz → 比较匹配 B 自动触发 ADC0 → 环形缓冲（带采样序号）；PB5 每样本翻转 |
| `uart.c` | USART0（异步 = UART）只发送：中断 + 256 字节环形缓冲，永不阻塞 |
| `protocol.c` | CRC-16/CCITT-FALSE、COBS 编码、组帧发送 |
| `main.c` | 主循环：每 10 个点组一帧 SAMPLES，每秒一帧 STATUS |
| `test/host_test.c` | 在 Mac 上跑 `protocol.c`，对照协议文档里的测试向量 |

## 编译（终端）

```bash
make          # → build/eve_fw.hex
make test     # 在 Mac 上验证协议实现与前端逐字节一致
```

用的是 MPLAB 自带的 XC8 avr-gcc 和 ATmega_DFP 设备包（路径在 `Makefile` 顶部，换版本改 `XC8` / `DFP`）。
免费版 XC8 不支持 `-Os`，所以用 `-O1`：约 1.9 KB Flash / 0.7 KB RAM。

## 烧录（MPLAB X，任选一种）

**A. 新建工程（和课上一样）**
1. File → New Project → Standalone Project → Device `ATmega328PB` → Tool 选板子（Xplained Mini / mEDBG）→ Compiler `XC8`
2. 把本目录的 `*.c` 加进 Source Files、`*.h` 加进 Header Files（不要加 `test/`）
3. Make and Program Device

**B. 直接烧现成的 hex**
File → Import → Hex/ELF (Prebuilt) File → 选 `build/eve_fw.hex`，Device `ATmega328PB`，
Tool 选板子 → 生成的工程上点 Make and Program Device。

## 接线

| 信号 | 引脚 | 说明 |
|---|---|---|
| 信号发生器输出 | **PC0 / ADC0**（A0 排针） | 先串 1 kΩ；信号 1.0–2.0 V（Offset 1.5 V, 1 Vpp, HiZ） |
| 信号发生器地 | **GND** | 与板子、示波器共地 |
| 调试（可选） | **PB5** | 示波器看到 125 Hz 方波 = 250 S/s（SRS-01 证据）；板载 LED 会半亮 |
| 电脑 | 板载 USB | 供电 + 虚拟串口（38400 8N1） |

## 预期现象

- 网页「设备」卡片点连接：波形区出现心电图（ADC 值约 205–409）；展开「诊断」，链路状态采样率 ≈ 250 S/s，
  坏帧 / 丢失 / 帧序号断档都应为 0；「固件 · 协议」一栏显示 `0.3 · v3`，控制台有一行 `← Device: firmware 0.3 · protocol v3`。
  改了 `EVE_FW_MINOR` 再烧，这里的版本号跟着变，可用来确认板子上跑的是自己刚编译的代码。
- 如果显示 `v1` 或 `v2` 并提示重新烧录，说明板子上还是旧固件。
