# 激光器供电板 · 项目资料库

> 项目状态、经验与反馈见 [../laser-power-board.md](../laser-power-board.md)。本资料库归档「通用三脚低功率激光器驱动板」的设计方案、驱动源码与原理图（2026-12-28 设计，2026-12-29 嘉立创EDA 导出）。

## 目录

| 资料 | 入口 | 说明 |
| --- | --- | --- |
| 设计方案 | [Docs/设计方案/STM32G473RCT6_G431C8U6_通用三脚激光器驱动电路设计方案.md](Docs/设计方案/STM32G473RCT6_G431C8U6_通用三脚激光器驱动电路设计方案.md) | 通用三脚低功率激光器驱动板完整电路设计方案（适配 GH06610A2KC / QL65F73A / HL6358MG-A） |
| V1.2.0 P2 电路可行性分析 | [Docs/分析报告/LASER_POWER_V1.2.0_P2_DAC_2RANGE电路可行性分析与优化方案_20261231.md](Docs/分析报告/LASER_POWER_V1.2.0_P2_DAC_2RANGE电路可行性分析与优化方案_20261231.md) | 基于 11:28 未加 ADC 快照；PWM 调制拓扑判定不可行及改法；含 2026-12-31 复核修订与基线时点注记 |
| V1.3.0 P1 电路可行性分析（含 PD 回读） | [Docs/分析报告/LASER_POWER_V1.3.0_P1_电路可行性分析与优化方案_20261231.md](Docs/分析报告/LASER_POWER_V1.3.0_P1_电路可行性分析与优化方案_20261231.md) | 5–100 mA 恒流 / PWM 调频 / ADC1·ADC2·ADC3 回读可行性；含 2026-12-31 节点 KCL 复核修订（误差链、滤波、峰值限幅公式安全修正、PD 反偏等） |
| P2 ADC 回读搭建说明 | [Docs/设计方案/LASER_POWER_V1.2.0_P2_ADC回读电路搭建说明_20261231.md](Docs/设计方案/LASER_POWER_V1.2.0_P2_ADC回读电路搭建说明_20261231.md) | R111/X102/X103 → ADC1、R119/R120/X104 → ADC2 搭建记录、器件清单与网表核对（截图在 `Docs/原理图/P2_ADC回读电路_20261231/`） |
| V1.3.0 P1 含 PD 反馈独立复核报告 | [Docs/分析报告/LASER_POWER_V1.3.0_原理图可行性分析_含PD反馈_20261231.md](Docs/分析报告/LASER_POWER_V1.3.0_原理图可行性分析_含PD反馈_20261231.md) | 基于当前 EDA 官方 Protel2 网表+SVG 与节点 KCL 仿真；证实 ADC1 的 X102 VOL 死区并给出验证过的偏置抬升+差分减法改法与低失调门槛 |
| 驱动源码 | [Docs/源码/](Docs/源码/) | `laser_drv.h` / `laser_drv.c`：STM32G473RCT6 与 G431C8U6 双兼容 C 驱动 |
| 原理图（7 页 A3） | [Docs/原理图/](Docs/原理图/) | `STM32G473_G431_Laser_Driver_完整电路原理图_7页A3.pdf` + `Sch_P1`～`Sch_P7` PNG + 2 张高清框图 |
| 嘉立创EDA 7 页原理图导出（2026-12-29） | [Docs/原理图/嘉立创EDA_7页原理图_20261229/](Docs/原理图/嘉立创EDA_7页原理图_20261229/) | `LaserDriver_BOM.xlsx` + `SCH_LaserDriver_1-P1`～`7-P7` PNG |
| 电路教学手册 | [Docs/教学手册/激光器驱动板电路教学手册_20261229.md](Docs/教学手册/激光器驱动板电路教学手册_20261229.md) | 面向有电路基础但不懂模拟电路的读者，逐页逐块讲解 7 页原理图的原理、公式、易错点与 20 道自测题 |
| 文档索引 | [Docs/README.md](Docs/README.md) | Docs 目录结构与全部文件 |

## 路径约定

- 设计文档内提到的文件名（如 `laser_drv.h`、`Sch_P1_Power_Tree.png`、`G431_Laser_Driver_Schematic_Blocks.png`）按本资料库下的 `Docs/源码/`、`Docs/原理图/` 查找
- 资料修改后同步更新 [Docs/README.md](Docs/README.md) 与本索引；项目状态、经验写回 [../laser-power-board.md](../laser-power-board.md)
