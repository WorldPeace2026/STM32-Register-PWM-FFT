# ⚡ STM32-Register-PWM-FFT — 纯寄存器级信号发生、输入捕获与 256 点实时 FFT 频谱仪

[![Language](https://img.shields.io/badge/Language-Embedded%20C99-00599C?style=flat-square&logo=c&logoColor=white)](https://github.com/WorldPeace2026/STM32-Register-PWM-FFT)
[![MCU](https://img.shields.io/badge/MCU-STM32F103C8%20(Cortex--M3)-03234B?style=flat-square&logo=stmicroelectronics)](https://github.com/WorldPeace2026/STM32-Register-PWM-FFT)
[![Firmware](https://img.shields.io/badge/Architecture-Bare--Metal%20Register%20Level%20(No%20HAL)-E05D44?style=flat-square)](https://github.com/WorldPeace2026/STM32-Register-PWM-FFT)
[![DSP](https://img.shields.io/badge/DSP-256--pt%20Radix--2%20FFT%20%2B%20VOFA%2B-2EA44F?style=flat-square)](https://github.com/WorldPeace2026/STM32-Register-PWM-FFT)

本项目基于 **STM32F103C8T6（ARM Cortex-M3，72 MHz）** 采用 **纯底层寄存器直接编程（不依赖 HAL 库或标准外设库 API）**，在单颗 MCU 上完整闭环了 **多阶占空比 PWM 信号发生 → 双通道硬件输入捕获测频/测占空比 → 定时器 TRGO 硬件触发 ADC+DMA 等间隔同步采样 → 片上 256 点基-2 蝶形 FFT 频谱解算 → 串口 VOFA+ 实时频谱波形可视化**。

---

## 🔄 信号链路架构图

```mermaid
flowchart LR
    CLK["8MHz HSE -> PLL x9<br/>SYSCLK = 72MHz"] --> TIM2["TIM2 CH1 (PA0)<br/>18Hz 7阶步进占空比 PWM"]
    TIM2 -. "环回接入 PA6/PA7" .-> TIM3["TIM3 CH1/CH2<br/>双沿输入捕获测频/测占空比"]
    TIM2 -. "环回接入 PA1" .-> ADC1["ADC1 IN1 + DMA1<br/>256点整块搬运"]
    TIM4["TIM4 TRGO 硬件触发<br/>fs ≈ 5142.86 Hz"] --> ADC1
    ADC1 --> FFT["纯 C 基-2 蝶形 FFT<br/>256点时域 -> 128频点幅值谱"]
    FFT --> UART["USART1 (115200 8N1)<br/>VOFA+ FireWater 实时频谱"]
```

---

## 🛠️ 硬件引脚与外设寄存器分配

| 功能模块 | 引脚 | 片上外设与寄存器机制 | 关键参数 |
| :--- | :--- | :--- | :--- |
| **系统时钟树** | `OSC_IN/OUT` | `RCC_CR` / `RCC_CFGR` / `FLASH_ACR` | `8 MHz HSE` × `PLL 9` = **`72 MHz`**（2 Wait States） |
| **PWM 信号源** | `PA0` | `TIM2_CH1` 输出比较 | 基频 `18 Hz`，占空比 `12.5% ~ 87.5%` 共 7 档每 `3 s` 自动切换 |
| **频率/占空比测量** | `PA6` / `PA7` | `TIM3_CH1`（上升沿复位）+ `CH2`（下降沿间接捕获 `TI1`） | 硬件 PWM 输入模式直接解算实时频率 `IC_GetFreq()` 与占空比 `IC_GetDuty()` |
| **等间隔触发采样** | `PA1` | `TIM4 TRGO` → `ADC1_IN1` → `DMA1_Channel1` | `PSC = 27, ARR = 499`（采样率约 `5142.86 Hz`），零 CPU 干预采集 `256` 点 |
| **实时频谱输出** | `PA9` / `PA10` | `USART1` 帧流发送 | `115200 8N1`，输出 `VOFA+ FireWater` 协议 `fft:<f0>,<f1>,...,<f127>\n` |

---

## 📐 采样率与 FFT 频谱分辨率

- **ADC 硬件触发采样频率**：
  `fs = 72,000,000 / ((27 + 1) * (499 + 1)) ≈ 5142.86 Hz`
- **FFT 点数与频率分辨率**：
  `N = 256` 点基-2 原位蝶形运算（位反转重排 + 旋转因子蝶形迭代），单边有效幅值谱 `128` 频点，频率分辨率 `Δf = fs / N ≈ 20.09 Hz`。

---

## 📂 工程目录结构

```text
├── CMSIS/                    # Cortex-M3 内核头文件
├── MDK-ARM/
│   ├── startup_stm32f10x_md.s # 启动汇编与中断向量表
│   └── PWM_FFT.uvprojx        # Keil MDK-ARM v5 工程文件
└── User/
    ├── stm32f103_regs.h       # 外设基地址与寄存器结构体位域映射定义
    ├── system.c / system.h    # 寄存器级时钟树初始化 (72 MHz PLL)
    ├── bsp_pwm.c / bsp_pwm.h  # TIM2 多阶步进占空比 PWM 驱动
    ├── bsp_ic.c / bsp_ic.h    # TIM3 双沿硬件输入捕获驱动
    ├── bsp_adc.c / bsp_adc.h  # TIM4 TRGO + ADC1 + DMA1 同步采样驱动
    ├── fft.c / fft.h          # 纯 C 语言 256 点基-2 FFT 与幅值谱解算
    ├── bsp_usart.c / .h       # USART1 寄存器驱动与 VOFA+ FireWater 封装
    └── main.c                 # 主状态调度与闭环测试入口
```

---

## 🚀 编译与硬件联调步骤

1. 使用 **Keil uVision 5**（已安装 `Keil::STM32F1xx_DFP` 器件支持包）打开 `MDK-ARM/PWM_FFT.uvprojx`。
2. 编译生成固件并通过 **ST-Link / J-Link** 烧录至 `STM32F103C8T6` 核心板。
3. **环回测试接线**：将 `PA0`（PWM 输出）同时连接至 `PA6`（输入捕获）与 `PA1`（ADC 采样输入），`PA9/PA10` 经 USB-TTL 连接上位机。
4. 打开 **VOFA+**，选择 **FireWater** 引擎、波特率 `115200`，即可实时观测随占空比阶梯变化的奇偶次谐波频谱分布。
