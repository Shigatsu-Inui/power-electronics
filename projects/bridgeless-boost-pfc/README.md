# 无桥 Boost PFC

本项目包含无桥 Boost 功率因数校正（PFC）的 Simulink 仿真模型和 STM32G474 控制固件。

[下载完整工程 ZIP](./bridgeless-boost-pfc.zip)

| 解压后的位置 | 内容 |
| --- | --- |
| `MOD/` | 4 个 MATLAB R2024b 保存的 Simulink 模型 |
| `PFC/PWM/PWM.ioc` | STM32CubeMX 工程配置，目标器件为 STM32G474RBTx |
| `PFC/PWM/MDK-ARM/PWM.uvprojx` | Keil MDK 工程，目标为 `PWM` |
| `PFC/PWM/Core/` | 采样、PWM 和控制算法等固件源文件 |
| `PFC/PWM/Drivers/` | CMSIS 和 STM32G4 HAL 依赖，附原许可文件 |

已核对 Keil 工程引用的文件和包含目录。固件编译和仿真运行尚未验证。
