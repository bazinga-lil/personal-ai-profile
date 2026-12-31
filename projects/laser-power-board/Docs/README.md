# 文档索引｜激光器供电板

> 本目录存放「通用三脚低功率激光器驱动板」的设计方案、驱动源码与原理图资料（2026-12-28 设计，2026-12-29 嘉立创EDA 导出）。

## 目录结构

```text
Docs/
├─ README.md                   本索引
├─ 分析报告/
│  ├─ LASER_POWER_V1.2.0_P2_DAC_2RANGE电路可行性分析与优化方案_20261231.md
│  └─ LASER_POWER_V1.3.0_P1_电路可行性分析与优化方案_20261231.md
├─ 设计方案/
│  ├─ STM32G473RCT6_G431C8U6_通用三脚激光器驱动电路设计方案.md
│  └─ LASER_POWER_V1.2.0_P2_ADC回读电路搭建说明_20261231.md
├─ 教学手册/
│  └─ 激光器驱动板电路教学手册_20261229.md
├─ 源码/
│  ├─ laser_drv.h
│  └─ laser_drv.c
└─ 原理图/
   ├─ STM32G473_G431_Laser_Driver_完整电路原理图_7页A3.pdf
   ├─ Sch_P1_Power_Tree.png ～ Sch_P7_CH340C_IO.png
   ├─ G431_Laser_Driver_Schematic_Blocks.png
   ├─ G431_3pin_Aviation_Socket_Wiring.png
   ├─ 嘉立创EDA_7页原理图_20261229/
   │  ├─ LaserDriver_BOM.xlsx
   │  └─ SCH_LaserDriver_1-P1_2026-12-29.png ～ SCH_LaserDriver_7-P7_2026-12-29.png
   └─ P2_ADC回读电路_20261231/
      ├─ SCH_Schematic1_2-P2_DAC_2RANGE_2026-12-31.png
      └─ P2_ADC回读_全览.png 等 5 张裁剪图
```

## 文档索引

| 文档 | 分类 | 内容 |
| --- | --- | --- |
| `分析报告/LASER_POWER_V1.2.0_P2_DAC_2RANGE电路可行性分析与优化方案_20261231.md` | 分析报告 | 嘉立创EDA 工程 `LASER_POWER_V1.2.0` 的 P2 页可行性分析（按网表逐脚核对、不评型号）：现图 PWM 只进模拟开关选择脚、斩波后被 τ=8.25 ms 的 RC 积分成直流 → 做不了高频调制（判定不可行 + 改法：开关移到 RC 之后、恒流环换高速运放 + 330 pF 补偿）；其余必改项：U4 5V 供电下 3.3V Select 不达 VIH=0.7VCC、符号脚名与手册相反、量程切换无时序/软件限幅、DAC 满幅与 5V 运放共模、β 误差、5V 裕量与 Q101 发热 |
| `分析报告/LASER_POWER_V1.3.0_P1_电路可行性分析与优化方案_20261231.md` | 分析报告 | 嘉立创EDA 工程 `LASER_POWER_v1.3.0` 的 P1 页可行性分析（只评功能、不评型号；需求：恒流 5–100 mA、PWM 调频、ADC 回读电流/供电电压、ADC 参考 3.3V、新增 PD 反馈回读）：恒流环骨架成立但 100 mA 在 2.5V/3.3V DAC 满幅下分别到不了/顶满零余量；PWM 仍是开关在 RC 前的旧拓扑（不可行）+ U4 5V 供电 3.3V Select 不达标；ADC 电流链传递 25 mV/mA（100 mA→2.5 V）但 R119/R120 分压 0.25 mA 与新增 PD 的 I_PD 串进 R111、未标定误差 10 mA 级、100 kHz 调制下 15.9 kHz 滤波留 0.25 V 纹波；电压回读已明确为供电电压（阳极/母线对地，非 Vf），ADC 参考 3.3V 下两路 2.5V 均有 0.8V 余量；2026-12-31 追加 PD 回读已落图（U102.3→R123→R122 1kΩ∥C108→X105 ×1.51→R126/C109→`ADC3`，0–2 mA→3.02V，§2.5，含串扰扣除/高摆幅/精度说明） |
| `设计方案/STM32G473RCT6_G431C8U6_通用三脚激光器驱动电路设计方案.md` | 设计方案 | 24V 输入；STM32G473RCT6 首选、兼容 G431C8U6；CC 恒流 + DAC 可调限压母线 V_COM + ADC 回读（PD 自动量程 / NTC 保护）；CW / PWM；软件限流 + 硬件过流锁存 + 机械使能 Fail-Safe；三芯航空插座与管壳绝缘 |
| `设计方案/LASER_POWER_V1.2.0_P2_ADC回读电路搭建说明_20261231.md` | 设计方案 | 嘉立创EDA 工程 `LASER_POWER_V1.2.0` P2 页新增 ADC 回读（只搭电路、不评型号）：U102 Common 端串 R111 1Ω 高端采样 → X102 差分(×1) → X103 同相(×25) → 100Ω+100nF → `ADC1`（V=25·I_LD，100mA→2.5V）；Common 经 R119/R120 10k/10k 分压 + X104 跟随 → 100Ω+100nF → `ADC2`（V=V_COM/2）；运放用图纸已有 LM358N(Sim) 符号；含新增器件清单与导出网表核对结果 |
| `教学手册/激光器驱动板电路教学手册_20261229.md` | 教学手册 | 面向有电路基础但不懂模拟电路的读者，逐页逐块讲解 7 页原理图：§1 模拟电路最小知识包、§2 整机地图、§3–§9 P1–P7 逐块原理/公式/易错点、§10 设计思想、§11 速查表、§12 20 道自测题 |
| `源码/laser_drv.h`、`源码/laser_drv.c` | 源码 | C 语言 + STM32 HAL 驱动源码（双 MCU 兼容，自包含初始化，零中断占用） |
| `原理图/STM32G473_G431_Laser_Driver_完整电路原理图_7页A3.pdf` + `Sch_P1`～`Sch_P7` PNG | 原理图 | 7 页 A3 横版完整电路原理图（矢量 PDF + 每页 4200×2970 PNG）：P1 电源树 / P2 V_COM 与 V_ISET / P3 恒流核心与航空插座 / P4 过流比较与锁存 / P5 ADC・PD 量程・NTC / P6 MCU 最小系统 / P7 CH340C 与拨码・OLED・EC11 |
| `原理图/G431_Laser_Driver_Schematic_Blocks.png`、`G431_3pin_Aviation_Socket_Wiring.png` | 原理图 | 系统原理与双 MCU 互连高清框图（4020×3315）、三芯航空插头接线 / 屏蔽层 / 管壳绝缘 / TO 插座映射高清图（4020×2670） |
| `原理图/嘉立创EDA_7页原理图_20261229/` | 原理图 | 嘉立创EDA 专业版 7 页原理图工程导出：`LaserDriver_BOM.xlsx`（带立创商城料号）+ `SCH_LaserDriver_1-P1`～`7-P7` PNG（1676×1191） |
| `原理图/P2_ADC回读电路_20261231/` | 原理图 | 工程 `LASER_POWER_V1.2.0` P2 页（`P2_DAC_2RANGE.esch2`）新增 ADC 回读电路后的整页导图 + 5 张局部裁剪图（全览 / R111+X102 / X103+ADC1 / 分压+X104 / ADC2 端口） |
