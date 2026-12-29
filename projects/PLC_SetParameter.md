---
type: project
title: 汇川 PLC 轴参数设置上位机（PLC_SetParameter）
description: 面向不懂 PLC 的现场人员、只读写截图 10 个值的 C# WinForms 上位机（Modbus TCP 连汇川 Easy521）；方案 v1.6（UI 视觉原稿 31 态、本机 IP 同网段设置 + 6 类 56 条异常矩阵）；已落地业务代码并按「一页一 Form」多窗体重构（2026-12-29 完成弹窗设计器标准化与代码审查修复：写入异常恢复轮询、异步断开、清理死代码、Tools 纳入 slnx，构建 0 警 0 错、SelfTest 82 项通过、实机启动核对，工作区 clean，待真机联调）；应用图标 v1.0 已确认并接入工程（`bc8395d`：exe `<ApplicationIcon>` + 窗体按 DPI 嵌入 ICO 大/小图标，实机任务栏核对），涉及该项目时读
status: active
updated: 2026-12-29
---

# 汇川 PLC 轴参数设置上位机（PLC_SetParameter）

## 概览

- **项目说明**：替代通用寄存器表工具《PLC 参数设置工具 - Modbus TCP》，只保留截图里的 10 个值（连接状态 / 使能准备好 / 原点初始化状态 / 设备名称（只读）/ 版本号（只读）/ 零点位置偏移（mm）/ 设置设备名称 / 设置版本号 / 加速度 / 减速度），给不懂寄存器的人用；打开就连、改新值、点保存修改、写后回读。后续要加功能再说。
- **我的角色**：需求 + 方案
- **技术栈**：C# / .NET 10（net10.0-windows）/ WinForms；UI 沿用 LG 项目 `StudioTheme` 令牌、窗口外壳与组件组织（AntdUI 2.4.19 + Skin 分层，按 LG `CODE_STYLE.md` v2.7 第 9 章）；自研 Modbus TCP 客户端（FC03 读 / FC16 写）；本机网络配置 PowerShell NetTCPIP（回退 netsh，需管理员权限）
- **仓库 / 目录**：`D:\Mine_File\Work\WIndowsForm\PLC_SetParameter`（`PLC_SetParameter.slnx` 含主工程 + `Tools/PlcSimulator` + `Tools/SelfTest`；2026-12-29 已本地 `git init`，已提交 9 次、最新 `bf0e98d`；业务代码已落地并按「一页一 Form」重构为多窗体，窗体类按「功能_Form」命名）
- **目录结构**（2026-12-29 按 LG 分类整理）：`PLC_SetParameter/{Forms（7 个窗体：主窗体 `AxisParameter_Form` + 6 个弹窗 Form（`ConnectionSettings_Form` / `LocalNetworkSettings_Form` / `RestoreNetworkSettings_Form` / `ConfirmWrite_Form` / `RunningReject_Form` / `Message_Form`），各带 `.Designer.cs` / `.resx`）, Controls/Common（公共自绘控件）, Controls/Dialogs（弹窗基类 `ModalViewBase`、公共块控件 `ModalHeaderView` / `ModalFooterView` / `AdapterDropDownView` 与 6 个弹窗的正文块控件）, Models（`ConnectionEditValues` / `WriteChangeItem` / `LocalNetworkPhase`）, Core（参数目录 / 编解码 / 校验）, Services, UI/{Theme,Shell,Drawing,Skins}}`、`Program.cs`、`PLC_SetParameter.ico`（应用图标：兼作 `<ApplicationIcon>` 与嵌入资源）、`app.manifest`、`Tools/{PlcSimulator,SelfTest}`；只动物理位置、不改命名空间（仍为根 `PLC_SetParameter`），`Forms/*.resx` 在 `.csproj` 里显式写 `LogicalName`（`PLC_SetParameter.Xxx_Form.resources`）并同步 `Compile Update` / `DependentUpon` 路径
- **方案文档**：[汇川PLC轴参数设置上位机设计方案_20261229.md](PLC_SetParameter/Docs/设计方案/汇川PLC轴参数设置上位机设计方案_20261229.md)（v1.6）
- **UI 视觉原稿**：[UI 设计规范 README](PLC_SetParameter/Docs/UI设计规范/README.md)（HTML 源稿 31 态 + `视觉稿/轴参数设置_重设计_20261229/` 31 张 2× 视觉稿 + 《轴参数设置窗体 UI 设计规范》v2.0；首版 10 张留作历史对照）；[应用图标视觉源稿](PLC_SetParameter/Docs/UI设计规范/HTML源稿/应用图标_视觉源稿.html) v1.0（已确认并接入工程）+ `视觉稿/应用图标_20261229/`（`PLC_SetParameter.ico` 10 帧 + 10 张 PNG + SVG源稿 + 预览板）

## 当前状态

- 2026-12-29 标题与版本显示（用户要求；本地提交 `bf0e98d`）：页头大标题由「轴参数设置」改为「PLC参数设置」，标题右侧紧邻显示小号版本文字 `v1.0.0`（`HeaderView` 用 `Assembly.GetName().Version` 前三位拼出，与 csproj `<Version>1.0.0</Version>` 同源；12px 三级文字、与标题底部对齐）；主窗体 Designer `Text` 与 `ThemedWindow` 默认 `Text` 同步改为「PLC参数设置」。验证：`dotnet build PLC_SetParameter.slnx` 0 警告 0 错误、SelfTest 82 项全过、实机启动 PrintWindow 截图核对页头显示「PLC参数设置 v1.0.0」与副标题、链路条 / 连接胶囊布局无遮挡。
- 2026-12-29 应用图标确认并接入工程（用户「确认」；本地提交 `bc8395d`，工作区 clean）：`PLC_SetParameter.ico`（10 帧 16–256，sha256 同档案资源）放入工程根目录，csproj 设 `<ApplicationIcon>` 并以 `EmbeddedResource`（LogicalName `PLC_SetParameter.AppIcon.ico`）嵌入；新增 `UI/Shell/AppIcon.cs`——按 `DeviceDpi` 取 16×dpi/96（小图标）与 32×dpi/96（大图标）尺寸帧，`Form.Icon` + `WM_SETICON` 分别写入窗口大/小图标，尺寸缓存防 HICON 回收，设计期跳过；`ThemedWindow`、`ModalViewBase` 在 `OnHandleCreated` / `OnDpiChanged` 调 `AppIcon.Apply(this)`。验证：`dotnet build PLC_SetParameter.slnx` 0 警告 0 错误、SelfTest 82 项通过；exe `PrivateExtractIcons` 10/10 档（16–256）可读；150% DPI 实机启动，主窗体 `WM_GETICON` 小 24×24 / 大 48×48、任务栏实拍显示新图标（运行下划线），主窗体与弹窗（`LocalNetworkSettings_Form`）运行正常无异常；验收截图 2 张 + 说明归档 `Docs/验收截图/应用图标接入_20261229/`。
- 2026-12-29 窗体类命名改为「功能_Form」（用户要求中间加下划线；本地提交 `9f10993`）：7 个窗体类及 `.Designer.cs` / `.resx` 文件同步改名——主窗体 `AxisParameter_Form`，弹窗 `ConnectionSettings_Form` / `LocalNetworkSettings_Form` / `RestoreNetworkSettings_Form` / `ConfirmWrite_Form` / `RunningReject_Form` / `Message_Form`；`this.Name`、`@file`、`.csproj` 的 `Compile Update` / `DependentUpon` / `LogicalName` 同步；非 Form 的 `AxisParameterFormSkin` 与私有字段 / 方法名保持不动。验证：`dotnet build PLC_SetParameter.slnx` 0 警告 0 错误、SelfTest 82 项全过、实机启动主窗口截图核对正常。
- 2026-12-29 应用图标视觉稿 v1.0（用户「画icon」；当日已确认并接入，见上条）：按「先调研再出稿、确认后接工程」产出 `Docs/UI设计规范/HTML源稿/应用图标_视觉源稿.html`（单文件自包含、内联 3 档 SVG：主图 / 全尺寸对照 / 场景模拟 / 规格与导出 / 调研与取舍），归档 `视觉稿/应用图标_20261229/`：`PLC_SetParameter.ico`（10 帧 16 / 20 / 24 / 32 / 40 / 48 / 64 / 96 / 128 / 256；≤64 为 32 位 BMP DIB、≥96 为 PNG，Win32 `PrivateExtractIcons` 10/10 可读、`System.Drawing.Icon` 可加载）、单尺寸 PNG 10 张、`SVG源稿/` 完整版 / 中尺寸版 / 小尺寸版、`应用图标_预览板.png`（1600×2484，Edge 无头 1×）。设计：页头 36px 品牌标放大重构为 256 主图（底板 240×240 r55 深色渐变 + 冷青刻度环 r56×12 + 四向准星刻度 + 8 个 30° 副刻度 + 内环 + 45° 指针 + 中心点），三档绘制（≥48 完整版 / 24–40 中尺寸版 / 16–20 小尺寸版）；调研来源 Microsoft Learn 图标设计与构造指南、Win32 UX Guide、仪表 / 精测 App 图标案例。

- 2026-12-29 按「项目分析」问题清单修复代码审查项（本地提交 `39d6fe0` 弹窗基类设计期守卫 / `1eca882` 修复审查问题，工作区 clean）：① 写入异常路径恢复轮询——`PollerValue.Resume()` 从 `ExecuteSaveAsync` 末尾移入 `ExecuteSaveAfterModalAsync` 的 `finally`，失败后 `RefreshInputsFromUi()` 复位界面；② 消除 UI 线程同步等待——新增 `StatusPoller.StopAsync()`（`Task.WhenAny` 1.5s 上限）与 `PlcParameterService.DisconnectAsync()`（`OperationSync.WaitAsync`），`StartConnectFlowAsync` / `RunNetworkApplyAsync` / `ExecuteRestoreNetworkAsync` 改 `await`；③ 清理死代码与硬编码——删 `StatusBlockAddress` / `StatusBlockCount` / `WritableCount`，新增 `ParameterCatalog.Display` 与 `ValueCount`（3 状态位 + 2 只读显示 + 5 可写 = 10），「读取 10 项」文案改为由 `ValueCount` 派生，`PlcReadSnapshot.GetDisplayText` 未知键改抛 `ArgumentOutOfRangeException`；④ `PLC_SetParameter.slnx` 纳入 `Tools/PlcSimulator` 与 `Tools/SelfTest`；⑤ 删除未跟踪的空 `Forms/MessageForm.resx` 模板（入回收站）。验证：`dotnet build PLC_SetParameter.slnx` 0 警告 0 错误、`Tools/SelfTest` 82 项全过（新增 `ValueCount == 10` 断言）、150% DPI 实机启动连 PlcSimulator（临时配置 127.0.0.1:502，验证后已还原 config.json）截图核对主界面已连接状态与 10 项读数正常、关闭无异常。
- 2026-12-29 弹窗设计器标准化重构（用户问「为什么其他窗体的设计器跟主窗体的设计器不一样」并确认「需要」；项目仓库改动未提交）：根因旧 6 弹窗为 `XxxForm : XxxView : ButtonModalView : ModalViewBase`，控件全在 View 基类构造里运行期 new 并自绘，`.Designer.cs` 零 `Controls.Add`，VS 设计器只实例化基类所以不可选不可编辑。重构：`ModalViewBase` 只留窗口壳（`OnPaint` 只画 `DrawModal`、`OnLoad` 缓存子控件设计边界后按 `DeviceDpi/96` 缩放并调虚钩子 `OnDesignScaleApplied`）；新增统一块控件 `ModalHeaderView` / `ModalFooterView` 与各弹窗正文块（`MessageBodyView` / `RunningRejectBodyView` / `ConfirmWriteBodyView` / `RestoreNetworkBodyView` / `ConnectionFormView` / `LocalNetworkCardView` / `DiagnosticsBarView` / `DiagnosticsPanelView` / `ConnectionFooterLeftView` / `NetworkTileView` / `AdapterSelectorView` / `SubnetNoticeView` / `LocalIpFormView` / `LocalNetworkResultView` / `NetworkFooterLinksView`）；6 个 Form 改为 `: ModalViewBase`，各自 `.Designer.cs` 声明块控件并 `Controls.Add`，逻辑留在 Form.cs，公共事件/方法/属性不变；删除 `ButtonModalView` 与 6 个旧 `XxxView`；`StudioButton` 补 `OnTextChanged → Invalidate`；所有弹窗 Footer 块统一高 62（top = DesignHeight−62），修掉透明块兄弟重叠擦除按钮。验收：`dotnet build` 0 警告 0 错误、`Tools\SelfTest` 81 项全过；150% DPI 实机启动逐张核对 6 弹窗 17 态 + 宿主流程 4 张；6 张 96 DPI 设计器预览由 Designer.cs 生成设计面代理渲染完整（未打开 VS GUI）；截图 27 张归档 `PLC_SetParameter/Docs/验收截图/弹窗设计器重构_20261229/`。
- 2026-12-29 目录清理与分类（提交 `256b34a`，工作区 clean）：7 个 Form 从工程根 / `Controls/Dialogs` 移入 `Forms/`，3 个弹窗数据模型从 `Controls/Dialogs` 移入 `Models/`，`Controls/Dialogs` 只留弹窗基类与 `XxxView`；`.csproj` 同步 `Compile Update` 路径与 `Forms/*.resx` 的 `LogicalName`；`bin` / `obj`（主工程与两个 Tools）/ `.vs` / `PLC_SetParameter.csproj.user` 清入回收站（VS 打开方案后不再残留旧 `Form1–3` 标签）；`dotnet build` 0 警告 0 错误（主工程 + PlcSimulator + SelfTest），实机启动主窗体正常，VS 2026 重新打开方案后 `AxisParameterForm` / `ConnectionSettingsForm` 设计器正常显示全部控件、解决方案树按 `Forms` / `Controls` / `Core` / `Models` / `Services` / `UI` 分类。
- 2026-12-29 多窗体重构 + VS 设计器修复（已完成并实机验收，本地 git 提交 `371a8c6` / `9b09d01`）：
  - 窗体：主窗体 `Master_Form` → `AxisParameterForm`（`AxisParameterForm.Designer.cs` / `.resx`）；6 个弹窗从 `ModalHostView` 叠层控件改为独立 Form：`ConnectionSettingsForm` / `LocalNetworkSettingsForm` / `RestoreNetworkSettingsForm` / `ConfirmWriteForm` / `RunningRejectForm` / `MessageForm`；`ModalHostView` 删除，由 `UI/Shell/ModalFormHost.cs` 统一 `Show(owner)` / 关闭 / 居中；`ModalViewBase` 由 Control 改为 Form（按 DPI 应用 DesignWidth×DesignHeight、OnLoad 居中、ProcessCmdKey 处理 Esc）；`MasterFormSkin` → `AxisParameterFormSkin`；`NetworkDialogPhase` → `LocalNetworkPhase`。
  - 设计器「空白」根因：`AxisParameterForm.Designer.cs` 里 `CanvasHost.Controls.Add` 先加 `Backdrop`（`Controls.Add` 顺序＝Z 序，先加在最上层），背景层盖住全部控件；运行期 `OnLoad` 的 `Backdrop.SendToBack()` 兜住了。修法：Designer.cs 把 Backdrop 放到最后加、TabIndex = 7。
  - 弹窗设计器：设计期实例化基类（抽象基类会报错），内容全在派生类 `OnPaintModal` 里看不到 → 拆 `XxxView : ButtonModalView`（具体类，含全部绘制 / 事件 / 参数化构造 + 无参默认构造）+ `XxxForm : XxxView`（只调 `InitializeComponent`，窗体属性在 `.Designer.cs`）；`ConnectionEditValues` / `WriteChangeItem` / `LocalNetworkPhase` 另拆文件（被设计的窗体类必须是文件里第一个类）；SubType / DependentUpon 元数据写进 `.csproj`、清空 `.csproj.user`。
  - 验收：`dotnet build` 0 警告 0 错误（含 `Tools/SelfTest`）；实机启动、点页头齿轮打开「连接设置」Form → 点「本机网络设置…」切到「本机网络设置」Form → Esc 关闭，截图核对；VS 设计器打开 `AxisParameterForm` / `ConnectionSettingsForm` / `LocalNetworkSettingsForm` / `ConfirmWriteForm` 均可见控件与真实内容一致。
  - 遗留：窗体仍不可拖拽缩放（`ThemedWindow` 的 `IMessageFilter` 收不到同步 `WM_NCHITTEST`，无边框窗体需在 `WndProc` 处理 `WM_NCHITTEST` 返回 HT 边缘码 + `WM_SYSCOMMAND` 缩放）。
- 2026-12-29：已按方案 v1.6 落地 WinForms 工程代码（`PLC_SetParameter/Master_Form` 单窗体 + StudioTheme 自绘控件；连接设置 / 本机网络设置 / 恢复确认 / 确认写入 / 运行拒绝 / 消息提示为 `ModalHostView` 叠层控件，不是独立 Form；含 Modbus TCP、本地网络设置、工具箱与自测）；实机可运行。用户指出「窗体不能缩放、VS 设计器空白」并要求按新规矩重构：**不同页面放到不同 Form、以功能 + Form 重命名、设计器要能看见控件、本地创建 git**（已于同日完成，见上条）。
- 2026-12-29 方案 v1.6：UI 视觉原稿按方案 v1.5 全部界面章节**整体重设计**（非增量补状态），仍属视觉稿阶段、未写业务代码：
  - 二轮调研（高性能 HMI 配色、精密仪器控制台、工程化 UI 令牌），取舍写入 HTML 源稿头部注释、UI 设计规范 v2.0 与 README；沿用 LG StudioTheme 令牌与 64px 页头 / 底栏、左 380 + 右 1066 布局。
  - HTML 源稿重写为状态驱动单文件（1514×860，`?state=` 或键盘 ← / → 切换 **31 态**，页内自检溢出 / 裁切 / 字号 <12 / 弹窗越界 / 页脚遮挡）；Edge 无头 2× 渲染 31 张 3028×1720 视觉稿，自动审计 31/31 PASS。
  - 设计手法：页头新增「本机 IP → PLC 地址」链路条（同网段 / 不在网段 / 离线三态）、刻度环状态块、Bahnschrift 凹槽读数右对齐成列、图标 + 中文状态胶囊；未读取整体灰化不冒充有效值，操作中 / 成功 / 失败均有明确回执。
  - 状态补齐：主界面与弹窗 18 态（新增 `notready / unsynced / failed / running`，`offline` 改「无法连接 192.168.10.10:502」，补 `nonic / unplugged / nic-disabled / apipa / conflict / readfail / resumed / restore`）、本机网络设置 **780×600** 10 态（补 `net-multi / net-error / net-warning / net-nonadmin / net-unreachable / net-conflict`）、连接设置 **880×520 / 诊断展开 760** 3 态、恢复原网络确认 560×416、运行中拒绝 520×286。
  - 文档同步：方案 §4.1–§4.6 按新坐标 / 文案重写（780×600 网络模态、连接设置、恢复确认、31 态表），UI 设计规范升 v2.0，UI 规范 README 重写索引；首版 `视觉稿/轴参数设置_20261229/` 10 张保留对照。
  - 仍未写业务代码，待用户确认视觉稿；待确认 Q5 + 联调核对 Q7 / Q8 / Q9。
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

- 连 Easy521 真 PLC 联调（核对 Q7 `MOVP` 拷贝触发时机 / R230 / R238 写后立刷、Q8 现场 PLC 实际 IP）→ 专用测试机实测本机网络设置（方案 §3.8.8 W1–W18）→ 现场确认 Q5 允许范围与格式、Q9 权限 / 网卡形态 → 验收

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
- 2026-12-29：用户指出「窗体不能缩放、VS 设计器没有显示」，要求「把不同的页面放到不同的 Form 上、以功能重命名、设计器要能看见控件、在本地创建 git」并强调以后每个要求都要主动写入档案 → 通用规矩写入 03「一页一 Form」；本项目按新规矩重构为多窗体（待办）。
- 2026-12-29：上述重构完成 → 主窗体 `AxisParameterForm` + 6 个弹窗独立 Form、`ModalFormHost` 统一模态，设计器根因与基类 View 拆分方案写入 05-knowledge/03「VS 设计器控件看不见」；实机运行 + VS 设计器四窗体截图核对，git 本地 2 次提交；用户确认「不改了吧」。
- 2026-12-29：用户补充「因为是以太网通信，网线连接，IP 地址要与 192.168.10.10 能通信，但是现在都是随机地址，上位机要可以设置当前电脑的 IP 地址在同一 192.168.10.？；完善设计方案，要把所有能出现的问题预先想到」→ 方案升 v1.5：新增 §1.4 范围、§3.8 本机 IP 同网段设置（网段 / 地址计算与 ARP 冲突探测、物理有线网卡枚举、备份 / 应用 / 恢复流程、权限与 PowerShell→netsh 回退、主界面联动、6 类 56 条异常矩阵、W1–W18 测试用例）、§4.6 模态；HTML 源稿扩 `ipmismatch` + `net-*` 四态并新出 5 张 2× 视觉稿；UI 设计规范 / README 同步；§8.2 新增联调 Q9；未写业务代码。
- 2026-12-29：用户要求「根据设计方案重新设计视觉原稿」→ 方案升 v1.6、档案 v3.68：二轮调研后重写 HTML 源稿（1514×860，31 态，链路条 / 刻度环 / 凹槽读数 / 状态胶囊 / 底栏恢复入口），渲染 31 张 2× 视觉稿归档 `视觉稿/轴参数设置_重设计_20261229/`，UI 设计规范升 v2.0、UI 规范 README 重写；方案 §4.1–§4.6 重写（网络模态 780×600、连接设置 880×520 / 760、恢复确认 560×416、运行中拒绝 520×286）；未写业务代码。
- 2026-12-29：用户先「项目分析」、再「按问题与建议开始修复」→ 修复 2 个中等问题与 3 个低优先级项（见当前状态首条），补 SelfTest 断言至 82 项、150% DPI 实机启动核对，项目仓库提交 `39d6fe0` / `1eca882` 且工作区 clean；同步本档案「下一步」与 04 概览的过期状态。
- 2026-12-29：用户「画icon」→ 出应用图标视觉稿 v1.0（页头品牌标放大重构的刻度盘 + 指针主图，深色圆角底板 + 冷青刻度环；三档绘制；ICO 10 帧 16–256 + 10 张 PNG + 3 份 SVG + 预览板，归档 `Docs/UI设计规范/`）。
- 2026-12-29：用户「确认」应用图标视觉稿 → 接入工程（本地提交 `bc8395d`，工作区 clean）：`PLC_SetParameter.ico` 入项目根目录并设 `<ApplicationIcon>` + 嵌入资源 `PLC_SetParameter.AppIcon.ico`；新增 `UI/Shell/AppIcon.cs` 按 DPI 选帧经 `WM_SETICON` 设窗口大/小图标，`ThemedWindow` / `ModalViewBase` 在 `OnHandleCreated` / `OnDpiChanged` 调用；`dotnet build` 0 警 0 错、SelfTest 82 项通过，150% DPI 实机核对 `WM_GETICON` 24×24 / 48×48 与任务栏实拍图标、弹窗运行正常，exe 10 档图标全可读。
- 2026-12-29：用户纠正窗体命名规矩——「功能 + _Form」中间要有下划线 → 03 偏好改为「功能_Form」；PLC_SetParameter 7 个窗体同步改名（提交 9f10993）并实机验收。
- 2026-12-29：用户要求「上位机标题写 PLC参数设置，显示版本 v1.0.0」→ 页头标题改为「PLC参数设置」并在标题右侧显示 v1.0.0（取程序集版本），主窗体 / 窗口默认标题同步，实机验收（提交 f0e98d）。
