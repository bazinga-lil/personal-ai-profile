---
type: context
title: 当前状态
description: 正在做的项目、近期重点与长期目标；需要结合近况给建议时读
updated: 2026-12-22
---

# 04 · 当前状态

> 这是最容易变的一层，建议每月或项目变动时更新。

## 在做的项目

| 项目 | 状态 | 一句话说明 |
| --- | --- | --- |
| [激光测距拟合平台](projects/laser-ranging-platform.md) | 进行中 | CA06 长 / 短距离等测距拟合平台及模组调节治具；多台在产线交付；2027 做标准化模板 |
| [激光纠偏拟合平台](projects/laser-deviation-fitting-platform.md) | 进行中 | 多台纠偏拟合平台 + 纠偏对光检测模块（基于激光测微仪方案移植适配） |
| [LMS 纠偏上位机](projects/lms-host-app.md) | 维护中 | Qt / C++ 纠偏上位机；完成拟合档案重复写入修复 |
| [激光器供电板](projects/laser-power-board.md) | 自研中 | 多版迭代，输出电流 20–60 mA 可调，供电盒外壳与接口改版 |
| [LG 上位机（LG_Production_System）](projects/lg-production-system.md) | 迭代中 | SENPUM CMOS 激光测微仪产线与调试上位机；文字显示美化 v1.1 + 显示打磨 v1.1.1 已落地 |

### 其他在办工作（暂无独立档案）

- 产线测试工装：EA03 主板，EB02 发射板 / 发射电源板，EB03 发射板 / 接收主板 / JS 板 / JS POWER 板测试架；2027 推动模块化
- LDS 上位机（LDS_Production_System，激光测距传感器生产系统）：Qt 6 / C++17 / CMake，v1.3.0；配套激光测距拟合平台（曲线拟合校准、精度测试、SQLite → MySQL 入库、Excel / PDF 报告导出）
- 电压电流采样板：自研电路 + 485 指令触发采集，采集间隔 500 μs → 10 μs，改版 PCB 已打板
- 粗糙度测试设备（2026-12 启动）：临时控制箱、300×400×200 mm 基业箱方案与正投影工程图、PLC 本地脉冲轴步进控制

## 近期重点

- 2026 年度述职报告已成稿（成稿 v2），本档案按其内容补齐
- LG_Production_System 文字显示美化 v1.1 已实施并提交（`219a446`、`ec9f60c`）：编译 0 错 0 警、`ui-audit.ps1` 20/20 PASS、125% DPI 实机截图 6 窗体 × 原生/最小窗口共 12 张核对通过；同批完成目录重组
- LG_Production_System 显示打磨 v1.1.1 已提交并 push（`37ef84c`）：保留设计器删除、修复 3 项门禁回退、侧栏最小窗截断与 Reset 注脚，五窗体改语义副标题；100% DPI 实机截图 21 张归档（默认/最小/放大 + Theme/Warn）
- LG_Production_System 待办：master 领先 origin 14 个提交（未 push）；S10 拆分提交与 `v1.1-text` 标签；100% / 150% DPI 与四主题全矩阵截图
- LG_Production_System 事故（2026-12-21）：VS 设计器保存回写 `Forms/*.Designer.cs` 导致 `CS0103` 编译失败，已恢复到 `ec9f60c` 并复验通过；自绘窗体勿在 VS 设计器里保存；同日重写 `Set_SlaveForm.Designer.cs` 为标准设计器格式（原 `InitializeComponent` 只调 helper 方法导致设计器空白），169 控件、编译 0 错 0 警、`ui-audit.ps1` 20/20、实机截图与基线一致；VS DTE 逐窗体截图核查其余 7 个设计器：6 个完整可见，`Theme_SlaveForm` 四张预览卡设计期不可见已修复（`ThemeKey` 色板回退 + `IsCurrent` 可序列化），设计器与运行时复验正常；随后修正 `Reset_SlaveForm` 设计器不完整：皮肤运行时 new 的 14 个内容控件（页头标注/状态胶囊、卡片编号/副标题/顶边线、复位靶环、步骤轨、页脚条、HUD 背景）全部搬入 Designer.cs，皮肤改用 `FindRequired` 取引用，build 0/0、ui-audit 20/20、VS 设计器完整可见、四主题/失败态实机截图正常
- LG_Production_System 缺陷修复（2026-12-22）：偏移值波形无连接「待采样」时点击 / 双击 / 拖拽空波形区会短暂切到 FREE / LIVE 再被 50 ms 刷新打回造成闪烁，状态条残留「视图锁定」；已在 `Oscilloscope` 鼠标事件加无数据门禁、窗体事件加 Idle 兜底、`UpdateTelemetry()` 移到 `SetState` 之后；编译 0 错 0 警，实机点击 / 双击 / 拖拽前后 `PrintWindow` 截图 SHA256 与基线一致
- 2027 Q1：测距 / 纠偏拟合平台标准模板初版（控制箱、线束、BOM、PLC/PID 参数模板、干涉仪校准规范）；LG 上位机发布检查单与关键流程测试用例；粗糙度测试设备整机调试投用

## 长期目标

- 近期（1–3 个月）：见上「近期重点」的 2027 Q1 三项；全年持续扩展 LG、EA、EB 等主力纠偏型号的对光参数适配，维护 LG 与 LMS 上位机
- 长期（1–3 年）：在多轴运动控制、总线通信与 PID / 前馈整定、光学检测与光斑检测算法、模拟电路与电源完整性、QT / C++ 与数据库工程化方向深入，争取独立承担完整装备项目的系统设计