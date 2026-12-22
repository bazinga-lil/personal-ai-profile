---
type: project
title: LMS 上位机（LMS 纠偏上位机）
description: LMS 纠偏上位机的日常维护、功能更新与数据问题修复档案（含仓库、技术栈与提交状态）；涉及该项目时读
status: maintaining
updated: 2026-12-22
---

# LMS 上位机（LMS 纠偏上位机）

## 概览

- **项目说明**：LMS 纠偏上位机，用于激光纠偏拟合的数据采集与管理（工程名 `LMS_Production_System`，README 称「激光测微仪生产系统」：电机控制页面、数据库修改页面、设备历史更新记录查询、设备状态监控 / 报警 / 日志）；由我负责日常维护和功能更新
- **我的角色**：日常维护、功能更新、调试环境搭建与数据问题修复
- **技术栈**：Qt 6.11.1 / C++17 / CMake（Ninja 预设）/ VS Code 调试；SQLite + MySQL 驱动（libmysql / qsqlmysql）；QCustomPlot 波形、QXlsx 报表；DrvLogQ 日志、DrvCrashMonitor 崩溃监测；源码目录 `code/{app,cfg,dbg,drv,lib,ui}`
- **仓库**：`D:\Mine_File\Work\QT_Project\LMS_Production_System`（origin: gitcode.com/senpumCMOS/LMS_Production_System；工作分支 `faeture/LZL-重构UI`；最新提交 `e9ea24c` 2026-12-11 固化 CMake 预设并补齐 MySQL 依赖的 OpenSSL 运行库）

## 当前状态

- 已搭建 Qt 6.11.1 与 VS Code 调试环境；v1.0.0 首发 2026-05-15（update_history）
- 排查同一产品重复拟合生成多条数据库档案的问题，增加拟合波形重复写入判断，保证拟合记录不重复

## 下一步

- 工程内 `待修改.md` 同口径待办：单条曲线拟合保存前先按序列号 / 硬件 ID 查找，存在则追加数据；拟合完成后型号保存与免断电显示检查（电机控制页已完成）
- 2027：数据库一致性优化与拟合数据追溯，配合生产系统的数据导出需求

## 偏好与约束

- UI 逻辑与功能代码分离；高端工业仪器科技感；改动后必须实际运行核对界面；数据写入做幂等判断

## 已否决方案（不要再提）

（暂无）

## 参考资料

- 2026 年度述职报告（第 3 条成绩）；2026 全年工作日报（邮件）
- 工程内 `README.md`、`update_history.md`、`待修改.md`、`doc/架构与安全评估报告.md`、`doc/页面.drawio`、`doc/帮助文档/开发者文档/设置系统/设置系统说明.md`

## 反馈记录

- 同一产品重复拟合生成多条数据库档案 → 增加拟合波形重复写入判断；保存前按序列号 / 硬件 ID 查重、存在则追加，不新建重复记录