# 轴参数设置窗体 UI 设计规范｜PLC_SetParameter

> 版本 **v5.0**（2026-12-29，对照 LG 上位机整套重做）。适用对象：汇川 Easy521「PLC参数设置」上位机（WinForms，1514×860 设计坐标，35 态）。
> 视觉源稿：`../HTML源稿/轴参数设置界面_视觉稿.html`；视觉稿：`../视觉稿/轴参数设置_LG重设计_20261229/`（35 张 2×）。

# 设计判断

## 目标与定位

- 面向不懂 PLC 的现场人员：打开就连、改新值、点保存修改、写后回读；只操作方案 v1.6 确认的 10 项。
- 视觉定位：**LG 上位机同源的深色仪器控制台**——不是通用企业后台，而是带左轨导航、遥测页头、编号卡片、双语微标、凹槽读数与仪表式提示窗的工业仪器界面。
- 用户 2026-12-29 否决 v4.0（扁平卡片 + 纯文字菜单栏）：「对照着 LG 上位机来做，我要的不是这种上位机，这 TMD 哪里算高级感 科技感，重新全部，我说的是全部，去网上看看」。v5.0 整套重做，同时保留三条硬约束：**连接设置与本机网络设置分开；设置入口在菜单栏「设置(S)」不在标题栏；主界面内可见运行日志，不能只有「打开日志目录」**。

## 网上调研与取舍（去其糟粕取其精华）

- **LG 基准（主）**：完整读取 `projects/lg-production-system/Docs/UI设计规范/HTML源稿/{master.css,master.html,warn.css}` 与 `视觉稿/{主窗体/主界面_运行态,参数设置/参数设置_已连接态,提示窗/提示窗_警告态}.png`——左轨 84 / 页头 / 编号卡片 / 双语微标 / 凹槽读数 / 4px 色带 + 刻度环 + 刻度标尺的提示窗，整套沿用。
- **v5.0 新增调研**：QianToolsUI IndustrialDark（深蓝黑底 + 钢蓝强调）、Robotics Fleet Dashboard（近黑底 + 单一高强调色）、Curio FUI（虚空黑 + 青色发光细线 / 环形仪表 / 网格 / 等宽小读数）、Phosphor Console（双语配对 / 分段仪表 / 诊断终端）、CSDN《WPF 科技感上位机》、创优设《深色科技组件》。
- **沿用 v1–v3 轮来源**：WinCC Unified HMI Template Suite、NI Typical Screen Layout、GX Works2、TIA 博途、Windows UX Menus & Toolbars、ABB 800xA、Transnet HMI Style Guide、Softwell、ISA-101、WinCC Alarm View、CODESYS CEL、Schneider Machine Expert Log、KDE HIG、Microsoft app settings、plcprogramming.io、Curry Controls、hmilibrary、Opto22。
- **取**：近黑蓝底 + 单一冷青强调、左轨导航、遥测页头（eyebrow / 大标题 / 版本徽标 / 青规线 / 状态胶囊 / hchip / 时钟）、34px 菜单栏、三栏编号卡片、凹槽读数、状态 chip、常驻日志卡 + 独立日志窗口、色带刻度环提示窗、kbd 键位与 ACK 码。
- **舍**：扁平企业后台风、纯文字菜单栏、无左轨无微标的通用卡片、玻璃拟态、霓虹渐变、标题栏塞齿轮 / 设置按钮、只给「打开日志目录」不给界面日志、装饰性英文承载唯一信息。

# 视觉系统

## 色彩（LG StudioTheme 令牌）

| 令牌 | 值 | 用途 |
|---|---|---|
| `--bg0` / `--bg1` | `#090E14` / `#05080C` | 应用底 / 最深底 |
| `--surface-top` / `--surface-bottom` | `#0E1720` / `#0C141C` | 卡片与弹窗表面渐变 |
| `--border` / `--hairline` / `--hairline-soft` | `#1E2E38` / `#1A2732` / `#141F28` | 卡片描边 / 分隔线 / 细分隔 |
| `--text` / `--text2` / `--text3` | `#E8F0F6` / `#8999A7` / `#6E8592` | 主文字 / 次文字 / 弱文字 |
| `--text4` / `--text-muted` | `#4F6270` / `#586674` | 微标 / 占位 |
| `--accent` / `--accent-pale` | `#3AE0CF` / `#C9FCF4` | 冷青强调 / 强调浅字 |
| `--chan-b` | `#7FB4FF` | 副通道蓝 |
| `--success` / `--warning` / `--danger` | `#4ADE80` / `#F5B54C` / `#F87171` | 正常 / 待处理·注意 / 错误·阻断 |

状态语义：冷青 = 正常/选中/聚焦；绿 = 成功·已同步；琥珀 = 待写入 / 待重启生效 / 注意；红 = 失败 / 阻断；灰 = 未读取 / 离线（坏数据绝不冒充实时值）。

## 字体与字号

- `--ui: "HarmonyOS Sans SC","Microsoft YaHei UI"`；`--num: "Bahnschrift"`；`--mono: "Cascadia Mono","Consolas"`。
- **字号规则（v5.0 修订）**：含中文文本 ≥ 12px；纯英文 / 等宽装饰微标（eyebrow、卡片编号、`PARAM 01 – 03`、快捷键提示、ACK 码、页脚微标）≥ 8.5px，不承载唯一信息。标题 24px / 弹窗标题 22px / 强调数字 20px / 正文 12–14px / 日志时间 10.5px 等宽。

# 布局与组件

## 框架（1514×860）

1. **左轨 84px**（`left 0, top 0, 84×860`，z 30）：品牌标 36px（24,14）→ `NAV · 05` → 5 个 72×60 导航项（图标 + 12px 标签）：轴参数（选中，左 2px 青条 + 渐变底）/ 运行日志 / 操作说明 / 重新读取 / 日志目录 → 底部 `rail-foot` 分隔线 → `SYS · OK`（9px 等宽）→ `v1.0.0`。
2. **页头 68px**（x 84 起）：左 eyebrow 等宽 `INOVANCE EASY521 · AXIS 01 · PLC PARAMETER CONSOLE` → 24px「PLC参数设置」+ `v1.0.0` 徽标 + 44×2 青规线；右侧：绿胶囊「已连接 · 10 / 10」、hchip「读取 38 ms」「轮询 500 ms」、时钟 `12-29 17:10:22`、窗口钮 `─ ✕`。**无任何设置按钮**。
3. **菜单栏 34px**：文件(F) / 设置(S) / 视图(V) / 帮助(H)；右端 `F5 REFRESH · CTRL+S SAVE`。设置(S) 下拉 344 宽：`SETTINGS 03` → 连接设置…（PLC 链路 · 诊断）/ 本机网络设置…（本机 IP · 网卡）/ 打开日志目录（资源管理器）。视图(V) 下拉：运行日志 ✓已显示 / 操作说明 ✓已显示 / 查看全部日志…。
4. **工作区三栏**（x 84 起，y 110 起）：
   - A 列 312 宽：`01 设备状态`（372 高，三块：连接状态 LINK / 使能准备好 READY / 原点初始化状态 HOME，刻度环 + 状态词 + 右侧状态点，底行 `READ 10 / 10 · 4 REQ` / `38 ms`）+ `02 操作说明`（246 高，3 步编号 + 琥珀警示条「轴 1 运行中禁止写入，保存前自动检查」）。
   - B 列 524 宽：`03 运动参数`（426 高，3 行：零点位置偏移 / 加速度 / 减速度）+ `04 设备信息`（192 高，2 行：设备名称 / 版本号）。
   - C 列 518 宽：`05 运行日志`（398 高，5 类 chip：全部 / 通讯 / 读写 / 警告 / 错误 + 查看全部 › + 打开日志目录，10 行，底行「本次运行 128 条 · 最新 10 条」+「自动刷新」）+ `06 连接与校验`（220 高，本机 LOCAL → PLC 胶囊 + 读取耗时 RTT / 轮询周期 POLL / 已读项 READ / 失败项 FAIL）。
5. **操作栏 1382×54**（top 758）：状态点 + 主文案（14px）+ 副文案（12px）+ 右按钮 [放弃修改] [保存修改]（主按钮冷青描边填充，随状态变文案：重新连接 / 保存修改（N 项）/ 已保存等）。
6. **页脚微标**：左「提示：只输入需要改的项，未修改的项不会下发；保存前自动检查轴 1 是否停止。」右 `PLC PARAMETER CONSOLE / MODBUS TCP · AXIS 01 · v1.0.0`。

## 编号卡片

- 表面 `linear-gradient(180deg,#0E1720,#0C141C)`，1px `#1E2E38` 描边，r12；顶部 `card-edge` 细高光线；卡片头 56：3×22 青色竖条 + 13px 中文标题 + 8.5px 等宽英文副标（`DEVICE STATUS · AXIS 01` / `MOTION PARAMETERS · AXIS 01` / `DEVICE IDENTITY · READBACK` / `RUN LOG · LIVE TAIL` / `LINK & READBACK · MODBUS TCP`）+ 右侧编号 `01`–`06` 与范围（`03 ITEMS` / `PARAM 01 – 03` / `LIVE TAIL`）。

## 参数行

- 网格 `24 | 1fr | 100 | 12 | 112 | 92`，gap 7，内边距 10。编号方片 01–05（20×20 等宽）→ 中文名 14px / 副标 12px 三级 → 当前值凹槽 100 高 36（Bahnschrift 20 + 单位 `mm`）→ `→` → 新值输入 112 高 36（Bahnschrift 20，单位按项）→ 状态 chip 92（已同步 / 待写入 / 已生效 / 待重启生效 / 写入失败 / 未读取）。行状态：正常 / 待写入（琥珀左条 + 琥珀框）/ 成功（绿）/ 待重启（琥珀边条）/ 失败（红条 + 红框，副标改原因「回读 500.000」）/ 未读取（整行灰化「未读取」「— mm」）。

## 运行日志卡（主界面常驻）

- 5 类 chip（全部 / 通讯 / 读写 / 警告 / 错误）+ 右「查看全部 ›」「打开日志目录」；10 行：时间（10.5px 等宽三级）| 类别标签（12px 方角小签）| 消息（12px）。底行「本次运行 128 条 · 最新 10 条」+「● 自动刷新」。

## 运行日志窗口（960×660）

- 沿用提示窗 shell（左 rail `TELEMETRY / RUN LOG / 日志 / LIVE · TAIL`）；body：22px「运行日志」+ 等宽副标 `RUN LOG · SESSION 128 · AUTO SCROLL ON` + ×；刻度标尺；7 个带数量 chip（全部 128 / 界面 24 / 通讯 32 / 读取 48 / 写入 22 / 警告 2 / 错误 0）+ 右「⏸ 暂停滚动」「清空显示」；15 行表（时间 / 类别 / 内容）；状态行「显示最近 128 条 · 日志文件按天写入本机，保留 30 天」+「● 自动滚动：开」；底栏「打开日志目录」+ [关闭]。

## 提示窗统一 shell

- 外框 r14，1px `#1E2E38`，四角 14px 括号角标，色调由 tone（accent / warning / danger / success）驱动。
- 左 rail 92：4px 色带（带 24px 刻线）+ 右缘 5px 刻度带 + 64×64 状态环（外环 + 内环 + 12 格刻线 + 四角括号 + 符号：! × i）+ kicker（ALERT / NOTICE / NETWORK / ENGINEER / TELEMETRY）+ code（WARNING / BLOCKED / RESTORE / SETUP / LINK / RUN LOG）+ 中文名 + 底部 ACK 码（`● ACK REQUIRED` / APPLY / ENGINEER，8.5px 等宽）。
- 右 body：22px 标题 + 9px 等宽副标 + 右上 ×；刻度标尺（前 40px 色调 + 细线 + 16 / 80px 刻度）；内容区；`来源 SOURCE | 时间·影响 TIME | 级别 LEVEL` 三列元数据；kbd 键位（ENTER 确认 / ESC 取消等）；右下调色按钮（主按钮为 tone 描边 + 深底）。
- 尺寸：确认写入 680×420；运行中拒绝写入 640×370；恢复原网络确认 660×450；本机网络设置 820×620；连接设置 700×540（诊断展开 700×800）；运行日志 960×660。

## 连接设置（700×540 / 800）

- 左 rail `ENGINEER / LINK / 工程师 / ENGINEER`；标题「连接设置」+ `PLC CONNECTION · TIMING · DIAGNOSTICS`；区块 `PLC 连接 PLC LINK`，右注「保存后按新地址重新连接」；6 字段两列：主机 IP HOST / 端口 PORT / 从站 STATION / 轮询周期 POLL(ms) / 超时 TIMEOUT(ms) / 字符串字节序 BYTE ORDER（分段：低字节在前 / 高字节在前）；指路条「本机 IP 与网卡不在这里修改，请到「设置 → 本机网络设置」单独设置」；折叠 `诊断 DIAGNOSTICS 参数地址对照 · 寄存器映射`（展开为单表 10 行：参数 / 地址 / 读写 / 关系）；底栏 [测试连接] +「● 连接正常 · 42 ms」+「查看运行日志」+ [取消] [保存设置]。

## 本机网络设置（820×620）

- 左 rail `NETWORK / SETUP / 网络配置 / APPLY`（tone 按状态切换）；标题「本机网络设置」+ `LOCAL NETWORK · IPv4 · WIRED ADAPTER`；两张读数卡：本机 IP（当前）LOCAL（自动获取 (DHCP) · 不在 PLC 网段，徽标「不在 PLC 网段」琥珀）+ PLC 地址 PLC（连接目标，目标网段 192.168.10.x · 子网掩码 255.255.255.0）；有线网卡 ADAPTER 下拉（推荐「无网关」）；本机 IP 地址 TP ADDRESS（只改最后一段）+ 右「自动选择空闲地址」；地址 / 掩码两列（192.168.10.100 / 255.255.255.0）；提示行「建议使用 100–199；设置前会先探测该地址是否被占用，冲突时自动换下一个。只改这块有线网卡，不影响 Wi-Fi。」；琥珀告警条「应用时会断开该网卡的现有网络约 3–5 秒…完成后可点「恢复原网络设置」一键还原」；状态行（如「当前本机 192.168.1.36 与 PLC 192.168.10.10 不在同一网段，无法连接 PLC。」）；底栏「打开网络连接」「恢复原网络设置」+ [取消] [设为同网段并连接]。

# 交互与状态（35 态总表）

## 主界面与弹窗（18 态）

| 状态 | 触发 | 视觉变化 | 操作栏主 / 副文案 |
|---|---|---|---|
| `ready` | 已连接且无改动 | 三块冷青、参数全部「已同步」、日志 10 行、[保存修改] 置灰 | 全部参数与 PLC 一致 / 10 项已读取 · 上次读取 10:24:31 |
| `notready` | 已连接，R200.0 使能准备好 = 0 | 「使能准备好」块转中性灰 +「未就绪」；操作栏状态点琥珀；日志含警告 | 已连接，轴 1 尚未就绪 / 使能未准备好 · 10 项已读取 HH:mm:ss |
| `dirty` | 任一可写项与当前值不同 | 修改行琥珀左条 + 琥珀框 + chip「待写入」；主按钮「保存修改（1 项）」；操作栏琥珀 | 1 项已修改，尚未写入 / 加速度 500.000 → 800.000 |
| `confirm` | 点「保存修改」且通过写前检查 | 背景压暗模糊，弹 680×420 确认写入提示窗（参数 / 当前值 / 写入值） | 保持 `dirty` 文案 |
| `success` | 写入后回读一致 | 当前值刷为新值、chip「已生效」绿；操作栏绿；日志追加写入 / 回读 / 成功 | 写入成功，已回读核对一致 / … |
| `unsynced` | 保存值回读一致，显示值 R230/R238 仍为旧值 | 行琥珀边条 + 输入框琥珀描边，当前显示保持旧值，副标「保存区已写入」，chip「待重启生效」 | 已写入保存区，重启 PLC 后生效 / 设备名称 已写入 DH1200-2 · 显示仍为 DH1200 |
| `failed` | 写入被拒绝 / 超时 / 回读不一致 | 行红条 + 红框 + 副标「回读 500.000」，chip「写入失败」，保留新值可重试；日志含错误 | 写入失败：加速度回读不一致 / 写入 800.000 · PLC 回读 500.000 · 新值已保留，可重试 |
| `running` | 写前读 R200 发现 bit2 = 1 | 保持 `dirty` 画面，弹 640×370「暂时不能写入」（ALERT / BLOCKED / 阻断） | 保持 `dirty` 文案 |
| `offline` | 同网段但 TCP 502 连接超时 | 状态块灰化「未连接」、参数「未读取」、[重新连接]；日志含超时与建议 | 无法连接 192.168.10.10:502 / 请检查 PLC 是否上电、网线、PLC 的 IP 是否正确 |
| `ipmismatch` | 连接超时且本机有线网卡与 PLC 不同网段 | 同 `offline`；操作栏主按钮 [设置本机 IP] | 本机 IP 不在 PLC 网段 / 本机 192.168.1.36 · PLC 192.168.10.10（需 192.168.10.x） |
| `apipa` | 169.254.x.x 或无有效 IPv4 | 同 `ipmismatch`，本机读数为「未获取到有效 IP」 | 本机 IP 不在 PLC 网段 / 本机未获取到有效 IP · PLC 192.168.10.10（需 192.168.10.x） |
| `nonic` | 物理有线网卡列表为空（N01） | 同 `offline`；主按钮 [重新检测] | 未检测到有线网卡 / 请用网线连接电脑与 PLC，或插入 USB 转网口后点「重新检测」 |
| `unplugged` | 全部有线网卡非 Up（N02） | 同 `offline`；主按钮 [重新检测] | 网线未插好或 PLC 未上电 / 以太网 未连接 · 插好网线后再点「重新检测」 |
| `nic-disabled` | 全部有线网卡 Disabled（N03） | 同 `offline`；主按钮 [打开网络连接] | 有线网卡已禁用 / 请在网络连接中启用有线网卡，或点「打开网络连接」手动启用 |
| `conflict` | DAD 检测本机地址与网络内设备冲突（N17） | 同 `offline`；主按钮 [设置本机 IP] | 本机地址 192.168.10.100 与网络内设备冲突 / 请重新设置本机 IP（建议 192.168.10.101–199） |
| `readfail` | 读取重试后仍失败（N41） | 同 `offline`；状态点红；日志含读取失败 | 读取失败：<项名> / PLC 无响应 · 请点「重新连接」再试 |
| `resumed` | 启动发现 `network-backup.json` 且当前 IP = appliedIp（N53） | 在 `ready` 基础上副文案追加说明；按钮区新增 [恢复原网络设置] | 全部参数与 PLC 一致 / 上次为连接 PLC 修改过本机 IP（192.168.10.100）· 可恢复原网络设置 |
| `restore` | 点 [恢复原网络设置] | 弹 660×450「恢复原网络设置？」（NOTICE / RESTORE / 网络还原，三行：网卡 / 原配置 / 当前） | 保持触发前文案 |

## 本机网络设置（10 态）与连接设置（3 态）

`net-setup`（默认）/ `net-multi`（多网卡下拉：无网关推荐 / 有默认网关）/ `net-error`（地址校验：最后一段与 PLC 相同）/ `net-warning`（同网段其他网卡）/ `net-nonadmin`（需要管理员权限：表单淡化 + [以管理员身份重启]）/ `net-applying`（表单锁定、关闭隐藏、转圈「正在应用…」）/ `net-success`（已与 PLC 同网段 + [完成]）/ `net-failed`（失败原因 + [重试]）/ `net-unreachable`（本机已设 .100 但 TCP 502 不通）/ `net-conflict`（冲突回退，输入自动换 .101）；`conn` / `conn-error`（主机 IP 非法就地红字）/ `conn-diag`（诊断展开 700×800 单表 10 行）。

## 运行日志窗口（2 态）与菜单（2 态）

| 状态 | 触发 | 表现 |
|---|---|---|
| `logview` | 日志卡「查看全部 ›」/ 视图 → 查看全部日志… | 960×660「运行日志」窗口，全部 128，15 行，自动滚动：开 |
| `logview-filter` | 点「警告 2」chip | 只留 2 条警告；状态行「筛选：警告 · 共 2 条（日志文件按天写入本机，保留 30 天）」 |
| `menu-set` | 菜单栏「设置(S)」 | 连接设置… / 本机网络设置… / 打开日志目录 |
| `menu-view` | 菜单栏「视图(V)」 | 运行日志 ✓已显示 / 操作说明 ✓已显示 / 查看全部日志… |

## 交互规则（沿用方案 v1.5 / v1.6）

- 写前检查：保存先读 R200；bit2 运行中弹「暂时不能写入」；bit15=0 二次确认；通过后才弹确认表。
- 只写改动项；写后回读（REAL 回读一致判成功；设备名称 / 版本号同时回读 R5100/R5200 与 R230/R238，保存值一致显示未刷新 → `unsynced`）；放弃修改复位；R200 每 500ms 轮询。
- 菜单命令与左轨项走同一主命令路由；离线时「重新读取 / 保存修改」置灰；「打开日志目录」只调资源管理器打开 `%LocalAppData%\PLC_SetParameter\logs`。
- 主界面不显示寄存器地址、位号、数据类型、字节序、原始报文、密码入口（只在连接设置诊断区出现）。

# WinForms 落地映射

- 规范依据：`projects/lg-production-system/CODE_STYLE.md` v2.7（第 9 章 UI / StudioTheme 分层：Designer → Controls → UI/XxxSkin）；不改文件头 `@version`、不加 `@par 日志` 块。
- **主窗体**：`ThemedWindow` 内左侧 `NavRailView`（84px，5 项 + 底标）＋ 右侧 `TelemetryHeaderView`（68px）→ `MenuBarView`（`MenuStrip` 自绘 34px）→ 三栏 `CardPanel`（`01 AxisStatusCard` + `02 GuideCard` / `03 MotionParamCard` + `04 DeviceInfoCard` / `05 RunLogCard` + `06 LinkReadbackCard`）→ `ActionBarView`（54px）→ `FooterHintView`。不同页面各自独立 `Form`，按「功能_Form」命名。
- 控件：`CardPanel`（编号卡头 + 边缘高光）、`ParamRowView`（编号方片 / 凹槽 / 输入 / chip，状态枚举 `Normal / Dirty / Success / Unsynced / Failed / Offline`）、`StatusTileView`（刻度环）、`LogCardView`（日志 10 行 + chip）、`ActionBarView`（主 / 副文案 + 两按钮）。
- 菜单：设置(S) 两项分别打开 `ConnectionSettings_Form`（连接设置）与 `LocalNetworkSettings_Form`（本机网络设置）；视图(V) 控制日志卡 / 操作说明卡可见性与 `RunLog_Form`；快捷键 `F5` 重新读取、`Ctrl+S` 保存。左轨「轴参数 / 运行日志 / 操作说明 / 重新读取 / 日志目录」与菜单同路由。
- 弹窗：`ModalViewBase` 统一提示窗 shell（左 rail 92 + 刻度环 + 色带 + 刻度标尺 + 三列元数据 + kbd + 按钮）；`ConfirmWrite_Form` 680×420、`RunningReject_Form` 640×370、`RestoreNetworkSettings_Form` 660×450、`LocalNetworkSettings_Form` 820×620、`ConnectionSettings_Form` 700×540 / 800、`RunLog_Form` 960×660。
- 日志：`LogCardView` 与 `RunLog_Form` 绑定内存日志集合（`LogEntry { Time, Category, Message, Level }` 环形缓冲），与 `FileLog` 同源；类别令牌：界面 / 通讯 / 读取 / 写入 / 警告 / 错误。
- 主窗体状态枚举沿用 v2.0（`Ready … Resumed`）；`LocalNetworkSettings_Form` 状态枚举 `NetDialogState = Setup / Multi / ValidationError / SameSubnetWarning / NonAdmin / Applying / Success / Failed / Unreachable / ConflictRollback`；UI 不拼命令行，只调 `LocalNetworkService` / `NetworkConfigurator`；`Applying` 锁定表单并屏蔽关闭。
- 字体回退：`HarmonyOS Sans SC` → `Microsoft YaHei UI`；数字统一 `Bahnschrift`（小数点对齐）；微标 `Cascadia Mono` / `Consolas`。
- 所有坐标按 1514×860 设计坐标，`AutoScaleMode.Dpi`；通信、轮询、写后回读与本机网络逻辑按《汇川PLC轴参数设置上位机设计方案_20261229.md》v1.6。

# 文件索引

- HTML 视觉源稿：`HTML源稿/轴参数设置界面_视觉稿.html`（单文件；`?state=` 或 ← / → 切换 35 态；含 `#__audit` 自检：含中文文本 ≥12px、非 CJK ≥8.5px、无溢出裁切、卡片内元素不出卡、弹窗内不越界、页脚不遮挡、菜单下拉不越界）
- 视觉稿截图：`视觉稿/轴参数设置_LG重设计_20261229/` 共 35 张，2× 像素（3028×1720），文件名与 `?state=` 对应见 README 索引表
- 历史视觉稿：`视觉稿/轴参数设置_重设计_20261229/`（v2.0，31 张）、`视觉稿/轴参数设置_20261229/`（首版，10 张）；v3.0 / v4.0 已被否决并清理
- 本规范：`规范文档/轴参数设置窗体 UI 设计规范｜PLC_SetParameter.md`

# 待确认

1. **Q5**：可写项量程、设备名称 / 版本号字符集与长度、输入格式默认值。
2. **Q7**：`MOVP R5100 R230` / `MOVP R5200 R238` 触发时机——若写后不立即刷新，按 `unsynced` 呈现。
3. **Q8**：现场 PLC 实际 IP 是否 `192.168.10.10`（视觉稿按 `config.ini` 默认值展示）。
4. **Q9**：现场电脑是否允许以管理员身份运行；现场有线网卡形态。
5. **v5.0 视觉稿是否确认**：确认后按本规范把左轨 + 页头 + 菜单栏 + 三栏卡片 + 运行日志卡 / 窗口 + 仪表式提示窗落到 WinForms 代码（实机编译启动截图验收）。