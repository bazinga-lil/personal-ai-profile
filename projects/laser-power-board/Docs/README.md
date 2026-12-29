# 文档索引｜激光器供电板

> 本目录存放「通用三脚低功率激光器驱动板」的设计方案、驱动源码与原理图资料（2026-12-28 设计，2026-12-29 嘉立创EDA 导出）。

## 目录结构

```text
Docs/
├─ README.md                   本索引
├─ 设计方案/
│  └─ STM32G473RCT6_G431C8U6_通用三脚激光器驱动电路设计方案.md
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
   └─ 嘉立创EDA_7页原理图_20261229/
      ├─ LaserDriver_BOM.xlsx
      └─ SCH_LaserDriver_1-P1_2026-12-29.png ～ SCH_LaserDriver_7-P7_2026-12-29.png
```

## 文档索引

| 文档 | 分类 | 内容 |
| --- | --- | --- |
| `设计方案/STM32G473RCT6_G431C8U6_通用三脚激光器驱动电路设计方案.md` | 设计方案 | 24V 输入；STM32G473RCT6 首选、兼容 G431C8U6；CC 恒流 + DAC 可调限压母线 V_COM + ADC 回读（PD 自动量程 / NTC 保护）；CW / PWM；软件限流 + 硬件过流锁存 + 机械使能 Fail-Safe；三芯航空插座与管壳绝缘 |
| `教学手册/激光器驱动板电路教学手册_20261229.md` | 教学手册 | 面向有电路基础但不懂模拟电路的读者，逐页逐块讲解 7 页原理图：§1 模拟电路最小知识包、§2 整机地图、§3–§9 P1–P7 逐块原理/公式/易错点、§10 设计思想、§11 速查表、§12 20 道自测题 |
| `源码/laser_drv.h`、`源码/laser_drv.c` | 源码 | C 语言 + STM32 HAL 驱动源码（双 MCU 兼容，自包含初始化，零中断占用） |
| `原理图/STM32G473_G431_Laser_Driver_完整电路原理图_7页A3.pdf` + `Sch_P1`～`Sch_P7` PNG | 原理图 | 7 页 A3 横版完整电路原理图（矢量 PDF + 每页 4200×2970 PNG）：P1 电源树 / P2 V_COM 与 V_ISET / P3 恒流核心与航空插座 / P4 过流比较与锁存 / P5 ADC・PD 量程・NTC / P6 MCU 最小系统 / P7 CH340C 与拨码・OLED・EC11 |
| `原理图/G431_Laser_Driver_Schematic_Blocks.png`、`G431_3pin_Aviation_Socket_Wiring.png` | 原理图 | 系统原理与双 MCU 互连高清框图（4020×3315）、三芯航空插头接线 / 屏蔽层 / 管壳绝缘 / TO 插座映射高清图（4020×2670） |
| `原理图/嘉立创EDA_7页原理图_20261229/` | 原理图 | 嘉立创EDA 专业版 7 页原理图工程导出：`LaserDriver_BOM.xlsx`（带立创商城料号）+ `SCH_LaserDriver_1-P1`～`7-P7` PNG（1676×1191） |
