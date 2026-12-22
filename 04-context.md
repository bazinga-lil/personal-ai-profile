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
| [LG 上位机（LG_Production_System）](projects/lg-production-system.md) | 迭代中 | SENPUM CMOS 激光测微仪产线与调试上位机；v1.3.0 已发布（2026-12-22） |

### 其他在办工作（暂无独立档案）

- 产线测试工装：EA03 主板，EB02 发射板 / 发射电源板，EB03 发射板 / 接收主板 / JS 板 / JS POWER 板测试架；2027 推动模块化
- LDS 上位机（LDS_Production_System，激光测距传感器生产系统）：Qt 6 / C++17 / CMake，v1.3.0；配套激光测距拟合平台（曲线拟合校准、精度测试、SQLite → MySQL 入库、Excel / PDF 报告导出）
- 电压电流采样板：自研电路 + 485 指令触发采集，采集间隔 500 μs → 10 μs，改版 PCB 已打板
- 粗糙度测试设备（2026-12 启动）：临时控制箱、300×400×200 mm 基业箱方案与正投影工程图、PLC 本地脉冲轴步进控制

## 近期重点

- 2026 年度述职报告已成稿（成稿 v2），本档案按其内容补齐
- LG_Production_System v1.3.0 已发布（提交 `3e43651`，已 push master + tag `v1.3.0`；Release 单文件 `Publish\LG_Production_System.exe` 115.5 MB）：品牌徽标重绘、0x4026 全量程原始值 / 0x4011·0x4012 边缘值补码、Reset 窗体 HUD 重做、Designer 控件补齐与令牌注释补回；编译 0 错 0 警、`ui-audit.ps1` 20/20 PASS、96 DPI 实机六窗体 × 原生/最小窗 12 张 + Publish exe 12 张核对通过
- LG_Production_System 待办：四主题全矩阵与 150% DPI 截图；Theme / Warn 无真实入口仅走查
- 2027 Q1：测距 / 纠偏拟合平台标准模板初版（控制箱、线束、BOM、PLC/PID 参数模板、干涉仪校准规范）；LG 上位机发布检查单与关键流程测试用例；粗糙度测试设备整机调试投用

## 长期目标

- 近期（1–3 个月）：见上「近期重点」的 2027 Q1 三项；全年持续扩展 LG、EA、EB 等主力纠偏型号的对光参数适配，维护 LG 与 LMS 上位机
- 长期（1–3 年）：在多轴运动控制、总线通信与 PID / 前馈整定、光学检测与光斑检测算法、模拟电路与电源完整性、QT / C++ 与数据库工程化方向深入，争取独立承担完整装备项目的系统设计