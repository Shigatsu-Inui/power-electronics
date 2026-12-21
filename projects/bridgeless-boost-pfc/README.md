# 无桥 Boost PFC

本项目包含无桥 Boost 功率因数校正（PFC）的 Simulink 仿真模型和 STM32G474 控制固件。

| 内容 | 入口 |
| --- | --- |
| Simulink 仿真模型 | [`MOD/`](MOD/)，包含 PI–PI、PI–PR 等模型，保存版本为 MATLAB R2024b |
| STM32CubeMX 配置 | [`PWM.ioc`](PFC/PWM/PWM.ioc)，器件为 STM32G474RBTx，工程配置使用 STM32CubeG4 V1.6.1 |
| Keil MDK 工程 | [`PWM.uvprojx`](PFC/PWM/MDK-ARM/PWM.uvprojx)，打开后选择 `PWM` 目标，工程声明的器件包为 `Keil.STM32G4xx_DFP` 1.2.0 |
| 固件源文件 | [`Core/`](PFC/PWM/Core/)，包含采样、PWM 和控制算法 |
| 固件依赖 | [`Drivers/`](PFC/PWM/Drivers/)，包含 CMSIS 和 STM32G4 HAL，附原许可文件 |

本次整理核对了 Keil 工程引用的文件及包含目录。固件编译和仿真运行尚未验证。
