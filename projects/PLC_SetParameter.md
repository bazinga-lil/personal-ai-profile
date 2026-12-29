---
type: project
title: 汇川 PLC 轴参数设置上位机（PLC_SetParameter）
description: 面向不懂 PLC 的现场人员、只读写截图 10 个值的 C# WinForms 上位机（Modbus TCP 连汇川 Easy521）；方案 v1.5（含本机 IP 同网段设置：一键把电脑有线网卡设到 192.168.10.x、备份可恢复、6 类 56 条异常矩阵；已对照 PLC 工程 Cx_Fiting_DH1200总工程 核对地址与参数绑定），UI 视觉原稿已完成待确认（1514×860，沿用 LG 规范，10 张视觉稿），工程模板已建、未写业务代码，涉及该项目时读
status: active
updated: 2026-12-29
---

# 汇川 PLC 轴参数设置上位机（PLC_SetParameter）

## 概览

- **项目说明**：替代通用寄存器表工具《PLC 参数设置工具 - Modbus TCP》，只保留截图里的 10 个值（连接状态 / 使能准备好 / 原点初始化状态 / 设备名称（只读）/ 版本号（只读）/ 零点位置偏移（mm）/ 设置设备名称 / 设置版本号 / 加速度 / 减速度），给不懂寄存器的人用；打开就连、改新值、点保存修改、写后回读。后续要加功能再说。
- **我的角色**：需求 + 方案
- **技术栈**：C# / .NET 10（net10.0-windows）/ WinForms；UI 沿用 LG 项目 `StudioTheme` 令牌、窗口外壳与组件组织（AntdUI 2.4.19 + Skin 分层，按 LG `CODE_STYLE.md` v2.7 第 9 章）；自研 Modbus TCP 客户端（FC03 读 / FC16 写）；本机网络配置 PowerShell NetTCPIP（回退 netsh，需管理员权限）
- **仓库 / 目录**：`D:\Mine_File\Work\WIndowsForm\PLC_SetParameter`（`PLC_SetParameter.slnx` + VS 空模板 `Master_Form` 已建，未写业务代码）
- **方案文档**：[汇川PLC轴参数设置上位机设计方案_20261229.md](PLC_SetParameter/Docs/汇川PLC轴参数设置上位机设计方案_20261229.md)（v1.5）
- **UI 视觉原稿**：[UI 设计规范 README](PLC_SetParameter/Docs/UI设计规范/README.md)（HTML 源稿 10 态 + 10 张 1514×860 视觉稿 + 《轴参数设置窗体 UI 设计规范》，含本机网络设置 5 态）

## 当前状态

- 2026-12-29 方案 v1.5：新增「本机 IP 同网段设置」+ 全量异常矩阵（以太网网线直连，现场电脑 IP 随机连不上 → 上位机要能把电脑 IP 设到 192.168.10.? 同网段，把所有可能出现的问题预先想到）：
  - 一键把本机物理有线网卡 IPv4 设到 192.168.10.x（默认 192.168.10.100 / 24，取自 PLC 工程 config.ini 的 PC 网卡；设置前 ARP 探测自动避让占用地址，设置后 DAD 查冲突并自动回退原配置）；PowerShell NetTCPIP 首选 + netsh 回退，manifest `requireAdministrator`（§3.8）；
  - 改前把原配置（DHCP / 静态地址 / 掩码 / 网关 / DNS / 网卡 GUID / MAC）备份到 `%LocalAppData%\PLC_SetParameter\network-backup.json`，可一键「恢复原网络设置」，跨重启保留；**只改选定的物理有线网卡**，不改 PLC 的 IP、Wi-Fi、虚拟网卡、DNS、防火墙；写参数与改网络互斥；设完以读回 IP + TCP 502 测通为准（不拿 Ping / 退出码当判据）；
  - §3.8.7 按 6 类列 **56 条**异常（网卡 / 链路 12、地址 / 网段 12、权限 / 执行 10、时序 / 业务 9、恢复 / 持久化 7、安全 / 体验 6），§3.8.8 给 18 条测试用例 W1–W18；§8.2 新增联调 Q9（现场电脑管理员权限 / 网卡形态）；
  - UI：HTML 源稿扩展 `ipmismatch` + `net-setup / net-applying / net-success / net-failed`（共 10 态），新增 5 张 2× 视觉稿（共 10 张），UI 设计规范 / README 新增「本机网络设置」章节；方案增 §1.4 范围、§3.8 设计与异常矩阵、§4.6 模态，§3.3 / §3.7 / §4 / §6.4 / §7 / §8 / §9 / §10 同步；
  - 仍未写业务代码。
- 2026-12-29 UI 视觉原稿已完成待用户确认（方案 v1.4 主界面 5 态，v1.5 已扩 5 态共 10 张）：
  - 按用户规矩：全部 C# WinForms 上位机沿用 LG 规范 + 先上网调研（去其糟粕取其精华）+ 先出 UI 视觉原稿再写代码；
  - HTML 源稿 `Docs/UI设计规范/HTML源稿/轴参数设置界面_视觉稿.html`（`?state=ready|dirty|confirm|success|offline|ipmismatch|net-setup|net-applying|net-success|net-failed`），Edge 无头 2× 渲染 10 张视觉稿归档 `视觉稿/轴参数设置_20261229/`；
  - 设计基准 1514×860：左侧 380px 设备状态卡（3 状态位只看轴 1）+ 操作说明卡，右侧 1066px 运动参数卡（3 行）+ 设备信息卡（2 行），底栏状态 + [放弃修改] [保存修改]；确认框为居中模态（参数 / 当前值 / 写入值）；
  - 沿用 LG StudioTheme 令牌与组件语言，全界面信息字号 ≥ 12px、不放装饰性英文；未连接全部「未读取」、连接状态「未连接」；不显示寄存器 / 位 / 类型 / 字序，不含密码与轴切换入口；
  - 调研来源与取舍写入 HTML 源稿说明区、UI 设计规范文档与 `UI设计规范/README.md`；未写业务代码。
- 2026-12-29 设计方案 v1.3（对照 PLC 工程 `D:\Mine_File\Work\激光拟合\PLC\备份\PLC最新版\Cx_Fiting_DH1200总工程` 核对；剩 1 项待确认 Q5 + 2 项联调核对）：
  - 范围锁定截图 10 项，后续添加再说；
  - 3 个状态位只看轴 1（R200），不做轴 1–5 切换；
  - 写 `SaveDeviceNameString`（R5100）/ `SaveVersionNumber`（R5200）后：保存值回读一致判成功；显示值 R230 / R238 按用户确认应立刻刷新，未同步时提示「重启 PLC 后生效」，不误判写入失败（PLC 工程为 `MOVP R5100 R230` / `MOVP R5200 R238`，触发时机联调核对）；
  - **不动密码**：不读不写密码变量（D500 / B600 / B601 / W 区密码变量均不使用）；PLC 工程 `SBR_AxisSet.LD` 的密码段只操作 `AxisSetValue`（W6000 起 5 个寄存器）及 D600 副本，不涉及本期 5 个 R 区保存变量；
  - PLC 型号 Easy521；默认 IP 改为 **192.168.10.10** / 502 / 站号 1（取自 PLC 工程 `config.ini`，PC 网卡 192.168.10.100，可在连接设置改）；
  - 加速度 / 减速度 = `SaveAcc` R5300 / `SaveDece` R5400（REAL、初始 500.0000、保持，无独立「当前值」变量，读写同地址）；`SBR_AXIS_1_HANDE.LD` 的 `Multi_AxisControl.多轴控制_LD` 调用只给轴 1 传 `SaveAcc` / `SaveDece` / `AxisHomeOffsetPos`，轴 2–5 未引用；
  - PLC 工程 `轴数据变量表.gvt` 与新版 CSV 地址 / 类型 / 初值核对一致（R200 / R230 / R238 / R5000 / R5100 / R5200 / R5300 / R5400、STRING<16>/<8>）。
- 仍待确认（方案 §8.2）：Q5 —— 5 个可写项的允许范围与格式（零点偏移 ±？加速度 / 减速度上下限？字符串字符集与最大长度？）—— 按方案 §6.1 默认值先做；联调核对 Q7（`MOVP` 拷贝触发时机 / R230 / R238 是否写后立刷）、Q8（现场 PLC 实际 IP）、Q9（现场电脑是否允许管理员运行 / 有线网卡形态）。

## 下一步

- 等用户确认 UI 视觉稿（含本机网络设置 5 态）；确认后按方案 v1.5 写代码：按 LG 规范落地 WinForms 界面与 LG 分层（Designer → Controls → UI/XxxSkin）→ Core / Services（自研 `ModbusTcpTransport` + `PlcParameterService` + `LocalNetworkService` / `NetworkConfigurator` / `ProcessRunner`，manifest `requireAdministrator`）→ `Tools/PlcSimulator` + `Tools/SelfTest` → 编译启动真实 exe 截图验收 → 连 Easy521 真 PLC 联调 + 专用测试机实测本机网络设置（§3.8.8 W1–W18）→ 验收

## 偏好与约束

- 只做图片里的 10 个值，不做通用寄存器表 / 增删行 / 导入导出 / 可编辑寄存器配置 JSON；不做轴切换、不动密码、不做轴设置，后续要加再说。
- 主界面不出现寄存器、地址、位、类型、字序；IP / 端口 / 站号 / 字符串字节序 / 日志收进连接设置。
- 上位机 UI 设计与 C# 代码规范按 [03-preferences.md](../03-preferences.md)「上位机 UI」：沿用 LG 项目 `CODE_STYLE.md`（v2.7）与 LG UI 设计规范；先上网调研、再出 UI 视觉原稿（HTML 源稿）确认，之后才写代码。
- 写操作必须写后回读、超时重试 1 次、空数据防护、写入前确认（当前值 → 写入值）、写前读联锁（轴 1 bit2 运行中硬拦、bit15=0 软确认）。
- 本机网络设置（v1.5）只改选定物理有线网卡的 IPv4（/24）+ 掩码，不设网关、不改 DNS / 防火墙 / Wi-Fi / 虚拟网卡；不动 PLC 的 IP；改前必须备份、可一键恢复；写参数与改网络互斥。
- UI 改动必须实机编译启动截图核对（档案硬性要求 1）。

## 经验与踩坑

- 截图旧工具地址 = 12288 + R 编号：R200=12488、R230=12518、R238=12526、R5000=17288、R5100=17388、R5200=17488、R5300=17588、R5400=17688；与 H5U / Easy Modbus 定义一致（R0–R32767 ↔ 0x3000–0xAFFF，D0–D7999 ↔ 0x0000–0x1F3F）。
- H5U / Easy Modbus 从站只开放 M / B / S / X / Y 与 D / R；W 元件不支持通信访问 → 变量表里 W5000（AxisSetPassword）、W500.0（PasswordCorrect）、W6000–W6004（AxisSetValue）用 Modbus TCP 读写不了；可通信的相关变量 D500 InPassword、B600 / B601、D600–D604 ReadAxisSetValue 本期也不用（不动密码、不做轴设置）。
- 新版变量表：加速度 / 减速度只有保存值 `SaveAcc` R5300 / `SaveDece` R5400（保持，初始 500.0000），无独立「当前值」；设备名称 / 版本号分两套：R230 / R238 不保持（显示），R5100 / R5200 保持（保存），写 Save 后 PLC 立刻刷新 R230 / R238。
- PLC 工程 `Cx_Fiting_DH1200总工程`（AutoShop 6.26.0）：`.gvt` 二进制变量表含地址 / 类型 / 初值（如 `SaveAcc` → `R 5 3 0 0`、初值 500.0000；`SaveDeviceNameString` R5100 STRING<16>；`SaveVersionNumber` R5200 STRING<8>）；`SBR_AxisSet.LD` 注释「设备名称拷贝 / 设备版本号拷贝」对应 `MOVP R5100 R230` / `MOVP R5200 R238`（脉冲执行，同段见 `M8002` / `M8000`，触发时机联调核对）；密码段只操作 W 区 `AxisSetValue`（W6000 起 5 个寄存器）与 D600 副本，不涉及本期 5 个 R 区保存变量；`config.ini` 记录 PLC IP 192.168.10.10、PC 网卡 192.168.10.100。
- 读 PLC 工程方法：LD 文件按 UTF-8 可读（中文网络注释完整）；工程自带 `轴数据变量表.csv` 只有值没有地址，地址看 `.gvt` 二进制或桌面新版 CSV。
- 编码：REAL 低字在前（CDAB，与旧工具一致）；STRING 默认低字节在前（汇川插件默认 L），连接设置预留高字节在前开关。
- 截图主机 IP `192.168.10.15a` 非法，新工具做 IPv4 严格校验。

## 已否决方案（不要再提）

- 照搬通用寄存器表（增删行、区域 / 地址 / 类型 / 字序选择、导入导出）：面向不懂的人，复杂且能被改坏。
- 用可编辑 registers.json 定义参数：同上，参数表写死在代码里。
- 用 Modbus TCP 读写 W 区变量：H5U W 元件不支持通信访问。
- 本期做密码解锁 / 密码写入：用户明确「不动密码，删除密码写入」，后续再说。

## 参考资料

- 新版《轴数据变量表.csv》（2026-12-29，当前依据）；旧《轴数据变量表_new.csv》（历史）
- 原工具截图《PLC 参数设置工具 - Modbus TCP》与用户 10 项清单截图（2026-12-29）
- 方案文档 §10：H5U Modbus 协议说明 / Neuron Inovance Modbus TCP / 威纶通 H5U (Ethernet) 连接指南
- PLC 工程：`D:\Mine_File\Work\激光拟合\PLC\备份\PLC最新版\Cx_Fiting_DH1200总工程`（AutoShop 6.26.0，只读核对）

## 反馈记录

- 2026-12-29：用户要求「类似截图上位机但更方便不懂的人操作，不需要全部数据，只要图片上的几个值，C# WinForms，给设计方案」→ 出方案 v1.0 并归档。
- 2026-12-29：上传新版《轴数据变量表.csv》并建协作项目 `PLC_SetParameter`（空模板）；要求「先不写代码，只修改方案」，并把档案里的项目目录 / 项目档案改名为 `PLC_SetParameter` → 方案升 v1.1（确认加速度 / 减速度 R5300 / R5400 与保持属性，读取 / 轮询 / 联锁更新，工程与配置命名对齐 PLC_SetParameter）。
- 2026-12-29：用户确认「三个状态位只看轴 1；写 SaveDeviceNameString / SaveVersionNumber 后 PLC 立刻刷新 R230 / R238；PLC 型号 Easy521；只有截图 10 项，后续添加再说；不动密码、删除密码写入」→ 方案升 v1.2（去掉轴切换与密码流程，写后保存值与显示值都回读校验；待确认仅剩 Q5 校验范围）。
- 2026-12-29：用户给出 PLC 工程路径 `D:\Mine_File\Work\激光拟合\PLC\备份\PLC最新版\Cx_Fiting_DH1200总工程` → 核对 `.gvt` / `SBR_AxisSet.LD` / `SBR_AXIS_1_HANDE.LD` / `config.ini` 后方案升 v1.3（地址一致；轴 1 FB 参数绑定 SaveAcc / SaveDece / AxisHomeOffsetPos；`MOVP R5100 R230` / `MOVP R5200 R238` 触发时机列为联调核对，显示未同步按「重启生效」兜底；默认 IP 改 192.168.10.10；密码段不涉及本期 5 项）。
- 2026-12-29：用户确立通用规矩「所有 C# Windows 上位机 UI 与代码规范一律沿用 LG 项目；所有上位机设计必须先出 UI 视觉原稿（先上网调研高科技 / 高级感，去其糟粕取其精华），确认后再写代码」→ 写入 03 偏好与长期记忆；回复「继续」后产出本项目 UI 视觉原稿：调研 10 个来源、出 1514×860 HTML 源稿与 5 张 2× 视觉稿、写 UI 设计规范文档并归档 `Docs/UI设计规范/`；方案升 v1.4（§3.1 技术选型与 §4 界面设计同步 LG 规范与视觉稿）；仍不写业务代码。
- 2026-12-29：用户补充「因为是以太网通信，网线连接，IP 地址要与 192.168.10.10 能通信，但是现在都是随机地址，上位机要可以设置当前电脑的 IP 地址在同一 192.168.10.？；完善设计方案，要把所有能出现的问题预先想到」→ 方案升 v1.5：新增 §1.4 范围、§3.8 本机 IP 同网段设置（网段 / 地址计算与 ARP 冲突探测、物理有线网卡枚举、备份 / 应用 / 恢复流程、权限与 PowerShell→netsh 回退、主界面联动、6 类 56 条异常矩阵、W1–W18 测试用例）、§4.6 模态；HTML 源稿扩 `ipmismatch` + `net-*` 四态并新出 5 张 2× 视觉稿；UI 设计规范 / README 同步；§8.2 新增联调 Q9；未写业务代码。
