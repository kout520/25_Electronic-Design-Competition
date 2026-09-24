# 25_Electronic-Design-Competition · 云台追踪打靶系统
> **2025 全国大学生电子设计竞赛** 云台追踪项目 —— **STM32F103 云台追踪主控 + K230 视觉识别** 协同打靶，AI 目标检测、姿态反馈、激光打靶一体化！
[![STM32](https://img.shields.io/badge/MCU-STM32F103%20HAL-blue.svg)](https://www.st.com/)
[![K230](https://img.shields.io/badge/Chip-K230%20RISC--V-orange.svg)](https://developer.canaan-creative.com/k230/)
[![MIT](https://img.shields.io/badge/License-MIT-green.svg)](https://opensource.org/licenses/MIT)
[![ElecComp](https://img.shields.io/badge/ElecComp-2025-red.svg)]()

---
## 📖 项目简介
本项目是 **2025 年全国大学生电子设计竞赛** 的云台追踪打靶方案，采用 **双端协同架构**：

- **云台追踪主控**（`AAA_competion_while/`）：基于 **STM32F103ZET6 + HAL 库**（STM32CubeMX 工程），读取 **MPU6050** 姿态角（pitch / yaw），通过 OLED 实时显示，按键可在线调节云台参数，并经 USART 以 `@(x,y)` 帧格式向视觉端上报姿态与控制指令，配合独立看门狗保障运行稳定。
- **K230 视觉识别**（`k230视觉/`）：基于 **嘉楠 K230**（RISC-V AI 视觉芯片 + KPU + nncase）的 **AI 目标检测 + 激光打靶**，识别目标后计算偏移并通过串口与云台主控协同，实现目标居中锁定与激光击毁。

整体形成 **视觉识别目标 → 云台追踪对准 → 激光打靶** 的完整闭环，代码基于 STM32 HAL / K230 CanMV（MicroPython），结构清晰、直接可跑，可作为电赛云台类题目的开发模板。✨

---
## ✨ 核心特性
- 🎯 **视觉-主控协同打靶**：K230 识别目标并计算偏移，STM32 读取姿态反馈云台追踪，串口 `@(x,y)` 协议双端互通
- 🧭 **MPU6050 姿态反馈**：云台实时读取 pitch / yaw 角度，TIM5 定时采样上报
- 🖥️ **OLED 实时显示**：I2C OLED 显示 yaw / pitch 角度与云台参数，中文菜单指示
- 🎛️ **按键在线调参**：4 键（上 / Go / 左 / 右）切换参数项并微调（默认 785 / 536），控制指令即时发送
- 🐕 **独立看门狗**：IWDG 保障长时间运行不卡死
- 🤖 **K230 AI 检测**：YOLO（AnchorBaseDet）目标检测 + 激光发射 / 绿灯 / 蜂鸣器，命中计数击毁
- 🧩 **模块化预留**：JY901S 九轴姿态、电机（`JLNU_motor`）与任务（`task`）模块已预留

---
## 🧩 已集成模块清单
### ⚙️ 云台追踪主控（STM32F103ZET6 · HAL）
| 模块名称 | 功能说明 | 接口 |
| :--- | :--- | :--- |
| mpu6050 | MPU6050 六轴姿态读取（pitch / yaw） | I2C |
| JY901S | 九轴姿态传感器驱动（备用 / 注释） | I2C |
| JLNU_OLED | I2C OLED 显示（角度 / 参数 / 中文菜单） | I2C |
| key_scan（fun.c） | 4 按键扫描与指令触发（上 / Go / 左 / 右） | GPIO |
| fun1.c | 参数调节与 OLED 界面逻辑（`a1=785` / `b=536`） | —— |
| JLNU_motor / task | 电机与任务框架（预留空壳） | —— |

### 🎯 K230 视觉识别（嘉楠 K230 · CanMV）
| 文件 | 功能说明 |
| :--- | :--- |
| 电赛识别.py | AI 目标检测 + 追踪 + 激光打靶（状态机、偏移发送、命中判定） |

---
## 🚀 快速上手
### 1. 环境要求
- **云台主控**：STM32F103ZET6，STM32CubeMX + Keil MDK（HAL 库）
- **视觉端**：嘉楠 K230 开发板，CanMV（MicroPython）运行时 + nncase 编译的 `.kmodel`
- **调试器**：ST-Link / J-Link（STM32）、串口终端（115200 bps）

### 2. 部署步骤
1.  克隆本仓库到本地：
    ```bash
    git clone https://github.com/kout520/25_Electronic-Design-Competition.git
    ```
2.  **云台主控**：用 STM32CubeMX 打开 `AAA_competion_while/AAA_competion_while.ioc`，或直接用 Keil 打开 `AAA_competion_while/MDK-ARM/` 工程，编译烧录到 STM32F103ZET6
3.  **K230 视觉**：将 `k230视觉/电赛识别.py` 部署到 K230（CanMV IDE 运行或作为 `main.py` 放入 SD 卡），确认 UART 接线与波特率一致
4.  上电联调：K230 识别目标 → 串口下发偏移 → 云台主控读取姿态并追踪 → 目标居中 → 激光打靶

### 3. 串口协议（`@(x,y)` 帧）
- 云台主控定时上报姿态：`@(pitch,yaw)\r\n`
- 按键触发指令：`@(555,1)` / `@(666,1)` / `@(777,1)` / `@(888,1)` / `@(999,1)`（控制 / 参数微调）
- K230 下发目标偏移：`@(偏移x,偏移y)\r\n`
> 两端 UART 波特率需保持一致（115200），`@(x,y)` 帧为双端公共协议。

---
## 📂 项目结构
```
25_Electronic-Design-Competition/
├── AAA_competion_while/            # 云台追踪主控（STM32F103ZET6，CubeMX）
│   ├── AAA_competion_while.ioc     # STM32CubeMX 工程配置
│   ├── Core/                       # 主程序（main.c）、中断、系统配置
│   │   └── Src/                    # main / i2c / usart / tim / iwdg / gpio
│   ├── Drivers/                    # STM32 HAL 驱动
│   ├── app/                        # 业务模块（mpu6050 / JY901S / JLNU_OLED）
│   ├── code/                       # 按键 / 参数 / OLED 逻辑（fun / fun1）
│   └── MDK-ARM/                    # Keil MDK 工程
├── k230视觉/                       # K230 视觉识别
│   └── 电赛识别.py                 # AI 目标检测 + 激光打靶
├── .gitignore                      # Git 忽略文件
├── LICENSE                         # MIT 开源协议
└── README.md                       # 项目说明文档
```

---
## 📄 开源协议
本项目采用 **MIT License** 开源协议，详细协议请查看 [LICENSE](./LICENSE) 文件。

---
## 🎉 致谢
感谢 STMicroelectronics 与嘉楠科技提供的优秀开发平台，祝各位在 2025 电子设计竞赛中取得优异成绩！
---
