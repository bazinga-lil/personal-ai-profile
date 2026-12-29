---
type: project
title: 汇川 PLC 轴参数设置上位机（PLC_SetParameter）
description: 面向不懂 PLC 的现场人员、只读写《PLC 参数设置工具》截图 10 个值的 C# WinForms 上位机（Modbus TCP 连汇川 H5U/Easy）；方案 v1.1，工程模板已建、未写业务代码，涉及该项目时读
status: active
updated: 2026-12-29
---

# 汇川 PLC 轴参数设置上位机（PLC_SetParameter）

## 概览

- **项目说明**：替代通用寄存器表工具《PLC 参数设置工具 - Modbus TCP》，只保留截图里的 10 个值（3 个轴状态位 + 设备名称 / 版本号只读 + 零点位置偏移 / 设备名称 / 版本号 / 加速度 / 减速度可写），给不懂寄存器的人用；打开就连、改新值、点保存修改、写后回读。
- **我的角色**：需求 + 方案
- **技术栈**：C# / .NET 10（net10.0-windows）/ WinForms 自绘（GDI+，无第三方 UI 库）；自研 Modbus TCP 客户端（FC03 / FC16）
- **仓库 / 目录**：`D:\Mine_File\Work\WIndowsForm\PLC_SetParameter`（`PLC_SetParameter.slnx` + VS 空模板 `Master_Form` 已建，未写业务代码）
- **方案文档**：[汇川PLC轴参数设置上位机设计方案_20261229.md](PLC_SetParameter/Docs/汇川PLC轴参数设置上位机设计方案_20261229.md)（v1.1）

## 当前状态

- 2026-12-29 设计方案 v1.1：按新版《轴数据变量表.csv》确认 `SaveAcc` R5300 / `SaveDece` R5400（REAL、初始 500.0000、保持）为加速度 / 减速度，无独立「当前值」变量（读写同地址）；原 Q1 关闭。仍待确认 5 项（方案 §8.2）：
  1. 3 个状态位是否只看轴 1？5 轴状态字 R200+6i 是否要轴切换？
  2. 写 SaveDeviceNameString（R5100）/ SaveVersionNumber（R5200）后 PLC 何时刷新 DeviceNameString（R230）/ VersionNumber（R238）？写 SaveAcc / SaveDece 后是否立即用于运动控制？
  3. 密码（AxisSetPassword W5000 / InPassword D500 / ReadPasswordCorrect B600 / WritePassword B601）是否保护这 5 个写入项？
  4. 5 个可写项的允许范围与格式？
  5. PLC 型号（H5U / Easy）、默认 IP（截图 192.168.10.15）、站号 1 确认？

## 下一步

- 用户确认方案后再写代码：Core / Services（自研 `ModbusTcpTransport` + `PlcParameterService`）→ `Tools/PlcSimulator` + `Tools/SelfTest` → 自绘主界面实机截图验收 → 连真 PLC 联调验收

## 偏好与约束

- 只做图片里的 10 个值，不做通用寄存器表 / 增删行 / 导入导出 / 可编辑寄存器配置 JSON。
- 主界面不出现寄存器、地址、位、类型、字序；IP / 端口 / 站号 / 字符串字节序 / 日志收进连接设置。
- 写操作必须写后回读、超时重试 1 次、空数据防护、写入前确认（当前值 → 写入值）、写前读联锁（任一轴 bit2 运行中硬拦）。
- UI 改动必须实机编译启动截图核对（档案硬性要求 1）。

## 经验与踩坑

- 截图旧工具地址 = 12288 + R 编号：R200=12488、R230=12518、R238=12526、R5000=17288、R5100=17388、R5200=17488、R5300=17588、R5400=17688；与 H5U Modbus 定义一致（R0–R32767 ↔ 0x3000–0xAFFF，D0–D7999 ↔ 0x0000–0x1F3F）。
- H5U / Easy Modbus 从站只开放 M / B / S / X / Y 与 D / R；W 元件不支持通信访问 → 变量表里 W5000（AxisSetPassword）、W500.0（PasswordCorrect）、W6000–W6004（AxisSetValue）用 Modbus TCP 读写不了；可通信的相关变量：D500 InPassword、B600 ReadPasswordCorrect、B601 WritePassword、D600–D604 ReadAxisSetValue（只读副本）。要改轴设置得把 PLC 变量改到 R / D（推荐）或走 12939 原生监控协议。
- 新版变量表：加速度 / 减速度只有保存值 `SaveAcc` R5300 / `SaveDece` R5400（保持，初始 500.0000），无独立「当前值」；设备名称 / 版本号分两套：R230 / R238 不保持（显示），R5100 / R5200 保持（保存）。
- 编码：REAL 低字在前（CDAB，与旧工具一致）；STRING 默认低字节在前（汇川插件默认 L），连接设置预留高字节在前开关。
- 截图主机 IP `192.168.10.15a` 非法，新工具做 IPv4 严格校验。

## 已否决方案（不要再提）

- 照搬通用寄存器表（增删行、区域 / 地址 / 类型 / 字序选择、导入导出）：面向不懂的人，复杂且能被改坏。
- 用可编辑 registers.json 定义参数：同上，参数表写死在代码里。
- 用 Modbus TCP 读写 W 区变量：H5U W 元件不支持通信访问。

## 参考资料

- 新版《轴数据变量表.csv》（2026-12-29，当前依据）；旧《轴数据变量表_new.csv》（历史）
- 原工具截图《PLC 参数设置工具 - Modbus TCP》（2026-12-29）
- 方案文档 §10：H5U Modbus 协议说明 / Neuron Inovance Modbus TCP / 威纶通 H5U (Ethernet) 连接指南

## 反馈记录

- 2026-12-29：用户要求「类似截图上位机但更方便不懂的人操作，不需要全部数据，只要图片上的几个值，C# WinForms，给设计方案」→ 出方案 v1.0 并归档。
- 2026-12-29：上传新版《轴数据变量表.csv》并建协作项目 `PLC_SetParameter`（空模板）；要求「先不写代码，只修改方案」，并把档案里的项目目录 / 项目档案改名为 `PLC_SetParameter` → 方案升 v1.1（确认加速度 / 减速度 R5300 / R5400 与保持属性，读取 / 轮询 / 联锁更新，工程与配置命名对齐 PLC_SetParameter）。
