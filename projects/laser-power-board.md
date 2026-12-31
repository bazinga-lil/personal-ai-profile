---
type: project
title: 激光器供电板
description: 激光器供电板自研项目的项目档案（板卡迭代、输出电流范围、供电盒 V14→V15 结构改模）；涉及该项目时读
status: active
updated: 2026-12-31
---

# 激光器供电板

## 概览

- **项目说明**：为激光器供电的自主设计板卡（配套纠偏对光检测模块 / 激光器供电盒），已完成多版迭代
- **我的角色**：自研（电路设计、板卡调试、供电盒外壳与接口设计）
- **技术栈**：硬件电路设计（电源 / 恒流驱动、输出电流可调）；结构件设计（供电盒外壳、DC 圆孔插座、弯针航空插座、自锁电源按键）；3D 打印外壳（拓竹打印，SolidWorks 导出 STEP，AP203；外壳只有底盒 + 盖板两件，可单独打印、单独替换）
- **目录**：`D:\Mine_File\Work\拓竹\激光器供电盒\`（`改模说明.md`、底盒 / 盖板 / 装配 STEP V14·V15、顶孔剖面图、刻字效果图）

## 当前状态

- 输出电流范围扩展到 20–60 mA 可调；完成供电盒外壳及 DC 插座、航空插座、自锁电源按键等接口改版
- 外壳 V15：盖板正面居中凹刻「激光器 / 供电盒」两行 + 品牌「senpum」（刻深 0.8，HarmonyOS Sans SC Bold 转曲线，板厚 2.0 刻后余 1.2）；底盒沿用 V14（顶部出线孔移到 (2.65, 18) 并补凸台 / 沉口 / 喇叭口，侧窗恢复封闭，PCB 实心定位柱 + 盖板压紧，窗区壁厚 3.0→2.0）
- 2026-12-28 完成「通用三脚低功率激光器驱动板」电路与固件完整方案（适配 GH06610A2KC / QL65F73A / HL6358MG-A，均为 AC 接壳 10mW/12mW Max 带监控 PD）：24V 输入，首选 STM32G473RCT6（兼容 G431C8U6 外围不变），CC 恒流（15.2µA 分辨率）+ DAC 可调限压母线 V_COM（3.2~4.5V）+ ADC 回读（含 PD 自动量程 G1/G5.02 与 NTC 45°C 保护），CW / PWM（1Hz~100kHz）切换，型号 Profile 联动软件限流（30/36/48mA）与硬件过流锁存（32.4/40/53.2mA，<0.5µs 拉栅）及机械使能 Fail-Safe；三芯航空插座 COM/LD_K/PD_A 与管壳-镜座绝缘结构方案已给出（全套文档、源码、图纸见 `projects/laser-power-board/Docs/`）
- 2026-12-29 在嘉立创EDA 专业版完成 7 页原理图工程（`D:\Mine_File\Work\LCEDA-Pro\projects\TESTB-LASER-POWER-V1.10\TESTB-LASER-POWER-V1.10.eprj3`，`sch\LaserDriver` P1–P7），导出 BOM 与 7 页原理图 PNG 归档 `projects/laser-power-board/Docs/原理图/嘉立创EDA_7页原理图_20261229/`
- 2026-12-29 完成 7 页原理图电路教学手册（按 `P1–P7.esch2` 网表逐页逐块讲解，含模拟电路最小知识包、公式、易错点与 20 道自测题）：归档 `projects/laser-power-board/Docs/教学手册/激光器驱动板电路教学手册_20261229.md`
- 2026-12-31 新工程 `D:\Mine_File\Work\LCEDA-Pro\projects\LASER_POWER_V1.2.0\LASER_POWER_V1.2.0.eprj3`（P1 草图 + `P2_DAC_2RANGE`）做完 P2 可行性分析（不评型号、只看功能；硬前提 PWM 要高频调制）：现图 PWM 只进模拟开关 Select，斩波后被 RC（τ=8.25 ms）积分成直流 → **高频调制不可行**（改法：开关移到 RC 之后 + 恒流运放换高速 + 330 pF 补偿）；必改项：U4 5V 供电下 3.3V Select 不满足 VIH=0.7VCC（应 3V3 供电）、符号脚名与手册相反（S=H 通 pin1 DAC 侧）、量程切换步序与软件限幅、DAC 满幅与 5V 运放共模上限 3.0V。存档：`projects/laser-power-board/Docs/分析报告/LASER_POWER_V1.2.0_P2_DAC_2RANGE电路可行性分析与优化方案_20261231.md`
- 2026-12-31 在 `P2_DAC_2RANGE.esch2` 搭好 ADC 回读电路（只搭电路、不评型号，ADC 端仅用网络标号 `ADC1`/`ADC2`，运放沿用图纸 `LM358N(Sim)` 符号）：U102 Common 端串 **R111 1Ω** 高端采样 → **X102** 差分(×1) → **X103** 同相(×25) → 100Ω+100nF → `ADC1`（V=25·I_LD，100mA→2.5V）；Common 经 **R119/R120 10k/10k** 分压 + **X104** 跟随 → 100Ω+100nF → `ADC2`（V=V_COM/2）；导出 Protel2 网表核对 11 个新网络与设计一致。说明：`projects/laser-power-board/Docs/设计方案/LASER_POWER_V1.2.0_P2_ADC回读电路搭建说明_20261231.md`；导图：`projects/laser-power-board/Docs/原理图/P2_ADC回读电路_20261231/`。P2 优化方案 §4.2 其余项未动
- 2026-12-31 新工程 `D:\Mine_File\Work\LCEDA-Pro\projects\LASER_POWER_v1.3.0\LASER_POWER_v1.3.0.eprj3`（仅 P1 一页 = V1.2.0 P2 原电路 + ADC 回读区）做完可行性分析（不评型号、只看功能；需求：5–100 mA 恒流、PWM 调频、ADC 回读电流/电压）：① 恒流环骨架成立，但 100 mA 在 DAC 满幅 2.5V 只到 75.8 mA、3.3V 刚好 100.0 mA 零余量且超 5V 运放全温共模 3.0V → 需重定分压比/`R_s`；② PWM 仍是「开关在 RC 前（τ=8.25 ms）+ U4 5V 供电下 3.3V Select 不达 VIH=3.5V」→ 高频调制不可行（要开关挪到 RC 后 + 3.3V 供电 + 高速恒流运放 + 330 pF 补偿）；③ ADC 电流链传递 25 mV/mA（100 mA→2.5 V）、X102 共模 2.5V 合法，但 R119/R120 分压 0.25 mA 串进 R111（5 mA 点约 +5%）、未标定失调合计约 14 mA 等效（1% 电阻失配可到几十 mA 级）、100 kHz 调制下 15.9 kHz 滤波留约 0.25 V 纹波 → 要先去负载 + 零校/满度标定 + 按调制频率改滤波；④ ADC 电压链只测阳极/2（0→100 mA 仅变 50 mV）不是激光管压降 Vf（缺阴极一路），若 ADC 参考 2.5V 则 ADC1 满流与 ADC2 空载都顶满。存档：`projects/laser-power-board/Docs/分析报告/LASER_POWER_V1.3.0_P1_电路可行性分析与优化方案_20261231.md`
- 2026-12-31 同工程 P1 追加改动（按用户最新口径 ADC 参考 3.3V、回读激光器供电电压和电流、再加一路 PD 反馈回读）：已直接写入 `P1.esch2` 源文件（网络端口 `ADC3`，只搭电路、不评型号）——`U102.3(PD_A) → R123 100Ω → 节点 PD_IN：R122 1kΩ ∥ C108 100nF 对地 → X105 同相 ×1.51（R124 5.1kΩ / R125 10kΩ，引脚同 LM358N Sim 符号）→ R126 100Ω → ADC3`，C109 100nF 对地，X105 pin3=+5V/pin4=GND；新增 8 个有 Designator 器件（R122–R126/C108/C109/X105）+ ADC3 端口 + 11 个 WIRE 组；源文件网表核对通过、`lceda-pro format validate` 与基线一致（SCH_PAGE 无 error）。报告已更新：§0 口径（3.3V 参考下 ADC1/ADC2 均 0.8V 余量；电压对象=供电电压，不要求 Vf）、新增 §2.5 PD 回读（`V_ADC3=1.51 V/mA×I_PD`，0.05/0.2/0.5/1/2 mA→75.5/302/755/1510/3020 mV，满度≈2.19 mA，12bit/3.3V≈0.53 µA/LSB，PD 反偏≈2.9V@2mA，0–2 mA 单档覆盖三款管；注意 PD 电流也经 R111 需固件按 ADC3 扣除、2 mA 高摆幅余量与精度待选型确认）。未取得 EDA 官方导出图（CLI 导出超时），未新增文档

## 下一步

- 2027：激光器驱动板改版验证与资料归档（`LASER_POWER_v1.3.0` P1 按可行性分析整改：PWM 拓扑重排、100 mA 满度重算、ADC 去负载/标定；ADC 参考已确认 3.3V、电压回读=供电电压、新增 PD 回读 ADC3 已落图；余下先确认 DAC 满幅、PD 光电流范围/2mA 高摆幅余量，并在固件中按 ADC3 扣除 I_PD）

## 偏好与约束

- 结构设计需考虑 3D 打印可行性与 PCB 装配便利性
- 盖板外面朝下打印，用凹刻不用凸字（凸字会被热床压塌）；打印参数 0.2 层高 / 3 圈壁 / 15% 填充，字腔首层速度 ≤ 30 mm/s、象脚补偿别给太大；刻深不建议超过 1.0（板厚 2.0）

## 已否决方案（不要再提）

（暂无）

## 参考资料

- 2026 年度述职报告（第 5 条成绩）；2026 全年工作日报（邮件）
- `D:\Mine_File\Work\拓竹\激光器供电盒\改模说明.md`（原版 → V15 完整改模记录）
- 通用三脚驱动板完整设计方案与配套源码/高清图纸：`projects/laser-power-board/Docs/设计方案/STM32G473RCT6_G431C8U6_通用三脚激光器驱动电路设计方案.md`（配套源码在 `Docs/源码/`：`laser_drv.h`、`laser_drv.c`；两张工程互连/接线高清图在 `Docs/原理图/`）
- 7 页 A3 横版完整电路原理图（矢量 PDF + 每页 4200×2970 PNG）：`projects/laser-power-board/Docs/原理图/STM32G473_G431_Laser_Driver_完整电路原理图_7页A3.pdf`（P1 电源树 / P2 V_COM 与 V_ISET / P3 恒流核心与航空插座 / P4 过流比较与锁存 / P5 ADC・PD 量程・NTC / P6 MCU 最小系统 / P7 CH340C 与拨码・OLED・EC11），同目录 `Sch_P1_Power_Tree.png` ～ `Sch_P7_CH340C_IO.png`
- 嘉立创EDA 专业版 7 页原理图导出（2026-12-29）：`projects/laser-power-board/Docs/原理图/嘉立创EDA_7页原理图_20261229/`（`LaserDriver_BOM.xlsx` 带立创商城料号 + `SCH_LaserDriver_1-P1_2026-12-29.png` ～ `SCH_LaserDriver_7-P7_2026-12-29.png`，1676×1191）
- 7 页原理图电路教学手册（2026-12-29）：`projects/laser-power-board/Docs/教学手册/激光器驱动板电路教学手册_20261229.md`（面向有电路基础但不懂模拟电路的读者）
- LASER_POWER_V1.2.0 P2 可行性分析（2026-12-31）：`projects/laser-power-board/Docs/分析报告/LASER_POWER_V1.2.0_P2_DAC_2RANGE电路可行性分析与优化方案_20261231.md`（用户口径：不改型号、只看功能；PWM 要高频调制）
- LASER_POWER_V1.2.0 P2 ADC 回读电路搭建说明（2026-12-31）：`projects/laser-power-board/Docs/设计方案/LASER_POWER_V1.2.0_P2_ADC回读电路搭建说明_20261231.md`（电流 ADC1 / 电压 ADC2 两条通道、新增器件清单、网表核对）
- LASER_POWER_v1.3.0 P1 可行性分析与优化方案（2026-12-31，含同日追加 PD 回读）：`projects/laser-power-board/Docs/分析报告/LASER_POWER_V1.3.0_P1_电路可行性分析与优化方案_20261231.md`（需求 5–100 mA / PWM 调频 / ADC 回读电流与供电电压 / ADC 参考 3.3V / PD 反馈回读；不评型号，含满度重算、PWM 重排、ADC 负载误差/标定/滤波、PD 回读 §2.5、验收与待核实清单）

## 反馈记录

（暂无）