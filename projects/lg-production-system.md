---
type: project
title: LG 上位机（LG_Production_System）
description: 激光纠偏产品用户上位机（LG_Production_System，SENPUM CMOS 激光测微仪）的项目档案（结构、规范、门禁、状态与踩坑）；涉及 LG_Production_System 时读
status: active
updated: 2026-12-29
---

# LG 上位机（LG_Production_System）

## 概览

- **项目说明**：激光纠偏产品的用户上位机（SENPUM CMOS 系列激光测微仪，当前 v1.3.2）：感测头 A/B 双通道串口采集、偏移值 / CMOS 波形显示、16 项参数读写、IAP 固件升级、波特率复位、三套深色 + 一套白天浅色主题（深空青 / 午夜蓝 / 晨光白 / 石墨高对比）即时切换并自动保存。
- **我的角色**：开发、UI 重构与功能迭代
- **技术栈**：C# / .NET 10（net10.0-windows）/ WinForms + AntdUI 2.4.19；界面基于自绘控件 + Skin 皮肤层；解决方案 `LG_Production_System.slnx`
- **仓库**：`D:\Mine_File\Work\WIndowsForm\LG_Production_System`（origin: gitcode.com/senpumCMOS/LG_Production_System，分支 master）
- **目录结构**：`LG_Production_System/{Forms, Controls/{Common,Master,Waveform,Settings,Upgrade,Reset,Warn,Theme}, Core, UI/{Theme,Shell,Layout,Drawing,Skins}, Icon, Properties}`；`Tools/ui-audit.ps1`（UI 规范静态门禁 20 项）；`Docs/{UI设计规范,协议文档}` 与 `CODE_STYLE.md`（v2.7）已于 2026-12-22 迁入档案 `projects/lg-production-system/`
- **项目资料库**：`projects/lg-production-system/`（2026-12-22 从项目仓库迁入）——[CODE_STYLE.md](lg-production-system/CODE_STYLE.md)（代码规范 v2.7）、[UI 设计规范](lg-production-system/Docs/UI设计规范/README.md)（7 份窗体规范 + 优化方案 + 111 张视觉稿 + 22 个 HTML/CSS 源稿）、[协议文档](lg-production-system/Docs/协议文档/IAP升级协议实测结论.md)、[资料索引](lg-production-system/README.md)

## 当前状态

- **工作区未提交（2026-12-28）**：150% DPI 下 VS 设计器与运行期布局修复——`.csproj` 新增 `ForceDesignerDpiUnaware=true`（仅作用于设计器）；`SkinLayoutEngine.cs` 设计期守卫、`SnapshotDpiScale` 归一化与 `Shown` 首次 `SetHostOuterBounds` 校准；`ThemedWindow.cs` 与 8 个 Skin 设计期守卫；`ThemePreviewCard.PreviewFont` 与 `WarnSlaveFormSkin` 尺寸修正；叠加 12-26 未提交自绘 DPI 修复。严格编译 0 错 0 警；`ui-audit.ps1` 19/20（第 2 项 887 处无令牌注释 `Color.FromArgb` 与 HEAD 逐文件计数完全相等，为 HEAD 既有基线）；全部 `*.Designer.cs` / `*.resx` 相对 HEAD 0 diff。实机验证：VS 在 150%（`WindowDpi=144`）下打开全部 8 窗体 `[设计]` 视图文字/比例全部正常、8 窗体 `Save()` 后 Designer/resx 0 diff（副屏 100% 抽查亦正常）；运行期 `SystemAware` 150% 8 窗体 `0 issues` 截图目视通过（验证报告与 17 张截图归档 `projects/lg-production-system/Docs/验证记录/`）。未 commit、未 push
- **工作区未提交（2026-12-26）**：150% DPI（144 DPI）自绘文字特别大、压字、削顶修复，21 个源文件（`UiTypography.cs`、Oscilloscope 5 控件、DataWave 4 控件、Warn 4 控件、Up 7 控件；未动用户自己的 `Up_SlaveForm.Designer.cs`）；编译 0 错 0 警、`ui-audit.ps1` 19/20（第 2 项 1037 处 Designer 令牌注释为改前既有 FAIL，无新增）、真实 150% 内屏 5 窗体 + 真实 `LG_Production_System.exe` 0 异常并目视通过；未 commit、待发布
- **v1.3.2（2026-12-25 发布）**：提交 `66aa9de`，已 push master + tag `v1.3.2`；按 `FolderProfile` 重发单文件 `Publish\LG_Production_System.exe`（133,662,949 字节，win-x86 自包含）；启动发布 exe 实机截图复核主窗侧栏页脚「版本 1.3.2」
  - 偏移值波形 Y 轴居中量程：`Oscilloscope` 按可见通道窗口极值中点为量程中心（上下各留 15% 余量、最小跨度 0.20 mm、半跨度 1-2-4 序列、中心按刻度步长 1/10 取整），零位线仅在量程内绘制；同步《偏移值波形窗体 UI 设计规范》V1.1
  - Esc 关闭当前窗体：`ThemedWindow.ProcessCmdKey` 统一拦截 Esc 走 `Close()`，`Master_Form` 覆写 `CloseOnEscape=false` 防误退；6 子窗体 + Warn 模态窗均验证
  - 验收：编译 0 错 0 警、`ui-audit.ps1` 20/20 PASS、真实 exe 点导航开偏移值波形后 Esc 关闭且主窗体存活、harness 四组数据截图与全窗体 Esc 验证
- **v1.3.1（2026-12-25 发布）**：提交 `3333b89`，已 push master + tag `v1.3.1`；按 `FolderProfile` 发布单文件 `Publish\LG_Production_System.exe`（133,662,949 字节 ≈ 133.7 MB，win-x86 自包含）；启动发布 exe 实机复核晨光白主窗（侧栏页脚「版本 1.3.1」）、固件升级窗与 Warn 注意态（无黑边、浅冷灰蓝配色）
  - 12-24 UI 迭代：参数设置删除「透明体示教方向」（0x4008），17→16 项，检测卡 7 行×72px、测量卡 9 行；CMOS 波形读数 / 页脚去 LSB；二值化百分比进度条改为 10–90 可拖动滑轨（400ms 防抖写设备，拖动中不提交）；寄存回读叠加改按当前可见窗口绘制，随滚轮缩放 / 平移同步
  - 12-24 主题改造：侧栏在「波特率复位」与「日志」之间新增「主题配色」入口（`SideNav` + `Master_Form.HandleMenuClick`）；`ThemeCatalog` 删除 `amber` 琥珀暖光、新增白天浅色 `daylight` 晨光白（`ThemePalette.IsLight` 按背景亮度判定）；新增 `ThemeSettingsStore`（切主题写 `%LocalAppData%\LG_Production_System\theme.ini`，启动恢复）；`ThemeManager` 同步 AntdUI `TMode.Light/Dark`，`Program` 先初始化主题再按明暗设 `SystemColorMode`；新增晨光白品牌标 / 导航图标并删除旧 amber 资源
  - 12-24 主题验收修复：浅色下主题窗 / 子窗标题白字、主窗「执行归零」黑底、连接开关轨道不可见、偏移时间窗分段橙棕轨道、CMOS 速度 / 存储分段及分段项前景色、固件升级应用 / 驱动分段与链路状态字；晨光白实机核对 7 窗体、点击主题卡片 `default ↔ daylight` 自动写盘并重启恢复
  - 12-25 晨光白提示窗与冷启动窗体底色：`ThemedWindow` 新增 `protected virtual Color WindowBackColor`（`OnLoad` 与 `HandleThemeChanged` 刷新，修 Designer 占位色覆盖导致的浅色冷启动子窗四周黑边），`Warn_SlaveForm` / `Reset_SlaveForm` 覆写 `BackgroundTop`；晨光白 `WarnSurfaceTop/Bottom`、`WarnRailTop/Bottom` 改浅冷灰蓝（`#FFFFFF / #F0F6FC / #EAF1F9 / #DAE6F3`），新增 `ThemeDerived.EdgeHighlight`（浅色取 `TextTertiary`）替换 Warn 自绘里浅色下近白的 `TextBright` 高光与刻度；晨光白 6 子窗 + Warn、默认 / 石墨 Warn 回归复核
  - 12-22 遗留一并发布：参数设置全量程按原始值显示、CMOS 实时轮廓 Y 轴固定 0~4095（Designer + 注释）、`DataWaveform` 暂停态缩放重画修复
  - 验收：编译 0 错 0 警、`ui-audit.ps1` 20/20 PASS、发布 exe 实机截图核对
- **v1.3.0（2026-12-22 发布）**：提交 `3e43651`，已 push master + tag `v1.3.0`；Release 单文件 `Publish\LG_Production_System.exe`（115.5 MB）
  - 品牌徽标重绘：四主题 128 PNG + `lg.ico`，新增 `Tools/gen-brand-icons.ps1` 与四主题预览图
  - 协议：0x4026 全量程改为直接返回原始值（不再 ÷100）；0x4011 / 0x4012 边缘值支持 -100~-1 / 1~100 补码与范围校验
  - Reset 波特率复位窗体 HUD 重做；Oscilloscope 待机态收敛交互并修复遥测刷新顺序；Master 移除帧龄展示、侧栏页脚版本 1.3.0
  - Designer 控件补齐、`DesignerSurfaceBinder` 同步 Up 分段项与 `LabelFooterHint`、补回 1288 处颜色令牌注释、Master 周期单位字号吸附 11F、感测头 A/B 单位标签加宽至 26px
  - 验收：编译 0 错 0 警、`ui-audit.ps1` 20/20 PASS、96 DPI 实机六窗体 × 原生/最小窗 12 张 + Publish exe 12 张核对通过
- 此前：2026-12-21 完成 v1.1 文字显示美化（`219a446`、`ec9f60c`）与 v1.1.1 显示打磨（`37ef84c`）
- 设计器完善与缺陷修复（2026-12-21–22）：`Set_SlaveForm` 重写为标准 Designer（169 控件）；`Theme_SlaveForm` 预览卡加 `ThemeKey` 设计期回退色板；`Reset_SlaveForm` 14 个运行期控件搬入 Designer（45 控件，`FindRequired` 取引用）；`SetSlaveFormSkin` 全量程按设备原始值显示；`Oscilloscope` 待采样态加无数据门禁修点击闪烁

## 下一步 / 遗留

- 四主题全矩阵未逐张截图（本轮已核对晨光白主窗 + 6 子窗与 Warn 注意态、深色 Warn 回归）；150% DPI 本轮已核对默认深色主题主窗 + 偏移值波形 / CMOS 波形 / 参数设置 / 固件升级 / Warn 5 窗体（原生 + 最小窗口），其余三主题 150% 未逐张截图；Warn 其余三种级别（异常 / 成功 / 通知）未逐态实机触发；缺字体回退未在无字体机器实测
- `Publish/` 为 gitignore 的本地发布产物目录；根目录旧临时 `shot.png` 已不在
- `S10` 拆分提交与 `v1.1-text` 标签未做

## 偏好与约束

- 文字排版遵循 [05-knowledge/02-上位机UI设计.md](../05-knowledge/02-上位机UI设计.md)「上位机 UI 文字与排版规范」：字号只走五级文字档 + 五档数字档（禁止 <9pt 与阶梯外中间字号）；缩放只缩不放 + 档位吸附（minScale 0.85，`MinimumSize` 兜底）；含中文一律 UI 字体
- 对比度红线：正文 ≥ 15:1、辅助 ≥ 11:1、占位 ≥ 7:1；50% 亮度下正文 ≥ 4.5:1、辅助 ≥ 3:1；禁止 alpha 文字
- UI 代码分层：Designer 静态外观 → Controls 自绘 → UI/Skins 运行时样式

## 验收命令

1. `dotnet build LG_Production_System.slnx -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true`（0 错 0 警）
2. `pwsh Tools/ui-audit.ps1`（20 项全 PASS，退出码 0）
3. 启动真实 exe 逐窗体截图目视（96 DPI / 125% / 150% DPI，原生 + 最小窗口；抓图用 `PrintWindow(hWnd, hdc, 2)`，`CopyFromScreen` 需先临时置顶否则会截到上层窗口）
4. `dotnet publish LG_Production_System\LG_Production_System.csproj -p:PublishProfile=FolderProfile`（win-x86 自包含单文件，输出 `Publish\`；`Publish/` 已被 gitignore，不随提交）
5. 启动 `Publish\LG_Production_System.exe` 复核

## 经验与踩坑

### 文字显示改造（2026-12-21 实机验证）

- [ ] 字号统一到单一数据源 `UiTypography`（五级文字 + 五档数字），Designer / Skin / 自绘控件三处一起改，删掉所有 <9pt 原始字号
- [ ] 缩放改「档位吸附 + 只缩不放」，最小窗口由 `SkinLayoutEngine.ApplyMinimumWindowSize()` 写入 `Host.MinimumSize` 兜底
- [ ] 文字盒高统一 `MinTextHeight(pt) = 取偶(行高px + 4)`；关键文案放不下时加宽或按语义显式拆两行，不靠自动折行硬塞
- [ ] 自绘控件 `UiScale` 不能只在 `Skin.ApplyLayout()` 设一次——窗口缩放只走 `ScaleChildren`、不回调皮肤，必须在外层 `ArrangeRootControls` 回调里按当前比例同步，否则小窗口文字被裁
- [ ] 页眉时钟 / 胶囊等右侧元素按「页眉宽 − 窗口按钮预留宽」限位，空间不足整体左移，避免被窗口按钮区截断

### 设计器重写与显示打磨（2026-12-21 下午）

- [ ] VS 设计器删除控件并保存会整体重写 `.Designer.cs` / `.resx`：保留删除结果，只清理 Skin 构造、窗体注册表与 `DesignerSurfaceBinder` 中的引用；重写常连带 4 类回退——颜色令牌注释丢失、控件被改名（如 `segmentedItemVolatile` → `segmentedItem1`）、字体退回微软雅黑、控件尺寸被改（`LabelResetNote` 250×20 → 136×30），保存后先跑 `ui-audit.ps1` 再逐窗截图核对
- [ ] 批量补回 Designer 注释用 .NET `ReadAllText/WriteAllText` 保持 UTF-8 BOM + CRLF；若文件已是纯 LF 先统一成 CRLF，避免整文件换行 diff 噪音与 git LF→CRLF 警告
- [ ] 自绘侧栏导航在最小窗口被省略号截断（「CMOS 波形」「波特率复位」）：降一档字号（10 → 9pt Caption）**同时**收窄胶囊左右留白（6 → 2.5 px×scale）加宽胶囊；只放大文字 rect 不够（GDI+ MeasureString 9pt 约 67.3px 仍大于 64.4px 可用宽）
- [ ] 卡片副标题不要重复卡片标题：改成「内容 · 维度」式语义副标题（如「采集参数 · 读取与同步」「阶段 · 进度 · 校验」）；页头元信息同理，不重复页面标题
- [ ] 批测关闭子窗体：子窗成为前台时 `Process.MainWindowHandle` 会指向子窗，按句柄关窗须在启动时保存主窗 hwnd，或点自绘关闭钮；重新编译前先杀 `LG_Production_System.exe`（否则 MSB3027 文件占用）

### VS 设计器回写事故（2026-12-21）

- [ ] 现象：在 Visual Studio 里逐个打开 / 保存 `Forms/*.Designer.cs` 后，设计器按旧代码模型重写 `InitializeComponent`——丢掉 `LabelHeaderKicker` / `LabelFooterBrand` / `LabelResetProtocol` 等控件，主题色 / 字号 / 坐标整体回退（如字体回退为 微软雅黑 12F），编译报 `CS0103 当前上下文中不存在名称…`；`.resx` 同时被重写（丢 BOM、混入 Icon 资源）
- [ ] 定位：`git diff` 按属性语义对比（去注释、忽略顺序）确认是整体回退而非有意修改，不要逐行手工补回
- [ ] 修复：先 `git diff > 备份.patch` → `git checkout -- LG_Production_System/Forms` → 重新编译（0 错 0 警）→ `pwsh Tools/ui-audit.ps1`（20/20 PASS）→ 启动 exe 逐个点左侧导航截 6 窗体（Master / Oscilloscope / DataWave / Set / Up / Reset）核对 + 查 Application 日志 `.NET Runtime` 事件
- [ ] 预防：自绘 + 皮肤层的窗体不要在 VS 设计器里保存；VS 还开着设计器页时先关掉再恢复，避免 Ctrl+S 再次覆盖

### VS 设计器空白：InitializeComponent 只调 helper 方法（2026-12-21）

- [ ] 现象：VS 打开 `Set_SlaveForm.cs [设计]` 只有窗体底色 `#090E14` 和右上角关闭按钮，看不到任何子控件；运行 exe 的界面正常
- [ ] 根因：`InitializeComponent()` 只调 6 个私有 `BuildXxx()` 方法，控件在方法体里用 `CreateLabel(...)`、对象初始化器、`for` 循环和参数表创建；VS 设计器只回放可序列化语句（字段 + `new 控件()` + 逐条属性赋值 + `Controls.Add`），不执行 helper 方法体，所以控件树为空
- [ ] 修复：把 helper 全量展开为标准 Designer 代码（如用脚本从旧结构生成）：每个局部控件改为私有字段（唯一命名），`Controls.Add` 顺序直接表达 z-order（末尾 = 最底层 / index 0 = 最前，可去掉运行时 `SendToBack` / `BringToFront`）；控件 `Name` 保持皮肤 `FindRequired` / `Controls.Find` 的契约不变
- [ ] 回写坑 1：属性标 `[DesignerSerializationVisibility(Hidden)]`，设计器保存会丢掉该赋值（如 `ParamRowsMeasure.RowCount = 9`）→ 改用 `[DefaultValue(8)]` 让非默认值照常序列化
- [ ] 回写坑 2：VS 设计器保存会删掉所有 `// = StudioTheme.X` 令牌注释，`ui-audit.ps1` 第 2 项直接 FAIL → 从 git HEAD 提取「控件.属性|RGB → 令牌」映射批量补回注释（保留用户在设计器里做的位置 / 尺寸改动，不还原）
- [ ] 空白设计器页里不要拖控件或 Ctrl+S，否则会用残缺内容覆盖 `Designer.cs`；写回后提示用户在 VS 重新加载文件并关掉旧设计器页签重开
- [ ] 批量核查其他窗体能否在 VS 设计器里显示：用 COM 启动 VS（`New-Object -ComObject VisualStudio.DTE.18.0`）→ `Solution.Open` → `ItemOperations.OpenFile("xxx.cs", "{7651A704-06E5-11D1-8DBA-00C04FB6E849}")`（设计视图 GUID）逐个打开 → 用 `PrintWindow` 抓 VS 主窗截图目视；`ActiveWindow.Caption` 在 `SuppressUI` 下可能为空，以截图为准；`Solution.Close($false)` + `Quit()` 避免保存回写
- [ ] 标准 Designer.cs 的窗体也可能"部分不可见"：自绘控件 `OnPaint` 在色板 / 数据为空时直接 `return`，而皮肤只在运行时注入（构造 / Load 不跑）→ 设计器里空白（如 `Theme_SlaveForm` 的四张 `ThemePreviewCard`）。修法：给控件加可序列化的 `ThemeKey`（Designer.cs 里逐卡设 `"default"/"midnight"/"amber"/"graphite"`），`OnPaint` 缺色板时按 `ThemeKey` 从 `ThemeCatalog` 回退、再兜底默认主题；`IsCurrent` 去掉 `DesignerSerializationVisibility.Hidden` 改 `[DefaultValue(false)]` 才能在 Designer.cs 里设 `true`

### VS 设计器"部分不可见"：皮肤在运行时 new 控件（2026-12-21）

- [ ] 现象：`Reset_SlaveForm` 的 Designer.cs 是标准格式、VS 设计器能打开，但只显示 26 个基础控件——缺页头协议标注与"待复位"胶囊、卡片编号 01/02、卡片副标题、顶边冷光线/高光、复位靶环（3× 应答 待机）、3 段步骤轨、页脚条框与 HUD 背景
- [ ] 根因：皮肤 `ResetSlaveFormSkin.Apply()` 运行时 `new` 了 14 个控件并 `Controls.Add` / `BringToFront` + `ApplyDesignBounds` 调位置——设计器不执行皮肤代码，这些运行期创建的元素天然不可见（与 Theme 的 OnPaint 提前 return 是另一类）
- [ ] 排查：逐个 Skin 搜 `new AntdUI.` / `new XxxView` / `Controls.Add(` / `BringToFront`；只有 Reset 皮肤 new 内容控件，其他皮肤仅挂背景层；再对照运行时基线截图逐项找缺失，别只凭设计器截图"看着差不多"
- [ ] 修法：把这 14 个控件（含自绘 `ResetSequenceView` / `ResetStepRail` / `HudBackdropView`、被移入页脚条的 `LabelFooterHint`）全部搬进 Designer.cs 成私有字段并写死属性；`Controls.Add` 顺序 = 最终 z-order（先加的最前，背景层最后）；皮肤改为 `Layout.FindRequired<T>("控件名")` 取引用，删掉 `Apply()` 里的创建 / `AttachBackdrop` 代码；`Layout.SetBackdrop(backdrop)` 提前到皮肤构造函数
- [ ] 配套：Designer 新增 `Color.FromArgb` 行要补 `// = StudioTheme.*` / `// = ThemeDerived.*` 注释（门禁 2），并在 `DesignerSurfaceBinder` 表补对应 `(控件, 属性)→令牌` 条目（门禁 12，否则 FAIL）；主题刷新由 binder 统一重绑，`SetState` 仍负责状态色
- [ ] 门禁 18/19：皮肤原先按运行期算出的盒子不满足设计器最小盒高（13pt 编号盒 18 < 26、9pt 副标题盒 14 < 20）→ Designer 里把盒高提到下限、Y 相应上移保持文字中心不变；`LabelFooterHint` 从 (20,468,256,27) 改为页脚条内 (16,6,606,20)
- [ ] 复验：证明运行期没变，用同一 harness 同一环境分别跑「改前代码」与「改后代码」`PrintWindow` 截图做像素 diff；本窗体差异仅 5605 px 且集中在靶环/编号/副标题/步骤轨（原皮肤用 Panel.ClientSize 算比例导致 1–2px 偏差，新版按设计坐标缩放反而更准）；`ui-audit.ps1` 20/20、真实 VS 设计器截图完整、四主题与失败状态实机截图正常
- [ ] 注意：`Reset_SlaveForm` 运行期客户区是 930×530，不是 Designer 的 946×569（`SkinLayoutEngine` 按 0.9315 缩放 + x 居中偏移 24），核对控件坐标要乘缩放系数

### AntdUI ThemedWindow 的 FormBorderStyle：保持 Sizable，不要选 None（2026-12-22）

- [ ] 本项目窗体都继承 `ThemedWindow : AntdUI.Window : AntdUI.BaseForm`；`AntdUI.BaseForm` 用 `new` 遮蔽 `FormBorderStyle`（字段默认 Sizable），`AntdUI.Window.WndProc` 拦截 `WM_NCCALCSIZE`（非最大化 `m.Result=1` 直接返回）把非客户区裁掉 → **Sizable 时系统标题栏被折叠、视觉无边框**；DWM 1px 边框/圆角、最大化修正、边缘缩放也走这条路
- [ ] 选 `None` 会把 `WS_CAPTION/WS_THICKFRAME/WS_SYSMENU` 全删（实测 GWL_STYLE=0x16010000），绕过 AntdUI 折叠路径，DWM 边框/圆角/最大化修正失效；运行期实测 None 与 Sizable 都无系统标题栏（点页头/客户区/失焦/激活都不变）→ "None 点别处冒标题栏"只可能发生在 VS 设计器画布
- [ ] 结论：AntdUI 窗体在 Designer 里保持 `FormBorderStyle = Sizable`（或删掉该行让 ThemedWindow 构造设 None），别按普通 Form 经验选 None；VS 设计器保存自绘 Designer.cs 会丢控件（如 `LabelSensorAAge/B/C`）并剥掉令牌注释 → 再次验证「自绘+皮肤层窗体别在设计器里保存」

### 版本发布收口（2026-12-22）

- [ ] 发布顺序：编译（0 错 0 警）→ `ui-audit.ps1`（20/20 PASS）→ 真实 exe 实机截图（每窗体原生 + 最小窗口）→ `git add`（排除临时 `shot.png`）→ commit → `git tag vX.Y.Z` → `git push origin master` + `git push origin vX.Y.Z` → `dotnet publish LG_Production_System\LG_Production_System.csproj -p:PublishProfile=FolderProfile`（2026-12-25 v1.3.1 实际用此 win-x86 单文件配置；`Publish/` 不在版本库）→ 启动 `Publish\LG_Production_System.exe` 复跑截图核对（v1.3.1 复核了晨光白主窗 + Up + Warn）
- [ ] VS 再次重写 Designer 后会整批丢失颜色令牌注释（v1.3.0 为 1288 处）：按「同文件 HEAD 旧注释（控件.属性）+ 默认色板 RGB→令牌映射」批量补回；`DesignerSurfaceBinder` 同步改名后的控件（Up `segmentedItem3/4` → `segmentedItem1/2`），阶梯外字号吸附回合法档（Master 周期单位 `12F` → `11F`），再跑 `ui-audit.ps1` 确认 20/20
- [ ] 96 DPI 最小窗口（minScale 0.85）下 24px 宽的 `mm` 单位标签（9pt，`LabelSensorAUnit` / `LabelSensorBUnit`）会把 `m m` 折成两行；加宽到 26px（与 `LabelSensorCUnit` 一致）修复；最小窗口回归要同时覆盖 96 DPI 与 125% DPI

### 波形交互闪烁：待采样态缺数据门禁（2026-12-22）

- [ ] 现象：偏移值波形窗体在无连接「待采样」时，点击 / 拖拽 / 双击空波形区界面闪一下（灰 → 琥珀 FREE / 绿 LIVE → 灰），状态条还可能残留「视图锁定 / 历史浏览」
- [ ] 根因：`Oscilloscope` 鼠标事件只判「左键落在绘图区」，没有数据量 / 状态门禁 → `OnMouseDown` 关掉自动跟随并抛 `AutoScrollChanged` → 窗体 `SetState(Free)`；≤50 ms 后 `UiRefreshTimer` 发现串口未开，又 `ClearAllData() + SetState(Idle)` 打回，形成一帧闪烁
- [ ] 修复：自绘波形控件 `OnMouseDown` / `OnMouseWheel` / `OnMouseDoubleClick` 开头加 `if (TotalSampleCount <= 0) return;`；窗体 `HandleWaveformAutoScrollChanged` / `HandleWaveformLiveViewRequested` 兜底 `if (Skin.State == OscilloscopeUiState.Idle) return;`
- [ ] 附带缺陷：`ClearAllData()` 里 `UpdateTelemetry()` 在 `SetState` 之前调用，按旧状态把「视图锁定 / 历史浏览」写进 `HeaderMeta` / `StatusLeft` / `ChartFooterRight`，而 `SetState(Idle)` 不重写这三处 → 把 `UpdateTelemetry()` 移到调用方 `SetState` 之后
- [ ] 复验套路：开发态 exe 未注册 App（`gcu` 看不到窗口）时，用 PowerShell 真实鼠标 `SetCursorPos + mouse_event` 点左侧导航（`SideNav` 自绘项无子窗口文本，按源码命中矩形：首项 `x 6–86, y 96–156`）；空闲态点击 / 双击 / 拖拽前后用 `PrintWindow(hWnd, hdc, 2)` 截图比对 SHA256，完全一致即无闪烁，并确认 stdout 无「串口已关闭，回到待采样」日志

### 偏移值波形 Y 轴居中量程（2026-12-25）

- [ ] 用户反馈「偏移值波形 让波形一直保持居中显示」：`Oscilloscope` 原来按 `max(|值|)` 取对称量程 ±max（至少 ±0.8），偏移值非零时波形被顶到图顶 / 图底；改为按可见通道当前窗口极值取波形中点作为量程中心、上下各留 15% 余量，半跨度取 1-2-4 序列（0.1/0.2/0.4/1/2/4/10…，5 档刻度步长落在 1-2-5 序列），最小跨度 0.20 mm，中心按刻度步长 1/10 取整防 20 Hz 轴标签跳字；零位线只在 0 落在量程内时绘制；隐藏通道不参与量程统计
- [ ] 复验：`DataGridView_Calculate` 走真实原始值换算路径的反射 harness 注入 +5.012 / -3.20 / +12.35 / 近零四组数据 + 待采样态实机截图，Y 轴刻度与波形均居中；编译 0 错 0 警、`ui-audit.ps1` 20/20

### 子窗体 Esc 关闭统一收口在 ThemedWindow（2026-12-25）

- [ ] 用户在 `ThemedWindow.ProcessCmdKey` 统一拦截 `Keys.Escape` 走 `Close()`（与点关闭按钮等价，触发各窗体既有 FormClosing/FormClosed 清理）；新增虚属性 `CloseOnEscape` 默认 true，`Master_Form` 覆写 false——主窗体关闭等于 `Environment.Exit(0)` 退出整个程序，不能误触
- [ ] `Warn_SlaveForm` 原已用 `CancelButton = ConfirmButton` 支持 Esc；其余 6 个子窗体（偏移值波形 / CMOS 波形 / 参数设置 / 固件升级 / 波特率复位 / 主题配色）此前均无 Esc 处理。`Up_SlaveForm` 升级中关闭仍有既有二次确认（Esc 同样经过）
- [ ] 复验：真实 exe 用 Win32 鼠标点导航打开偏移值波形 → `SendKeys {ESC}` 关闭子窗体、主窗体存活且响应，主窗体再按 Esc 不退出；harness 向焦点控件 PostMessage `WM_KEYDOWN/VK_ESCAPE` 逐个验证 6 子窗体 + Warn 模态窗均关闭

### CMOS 实时轮廓 Y 轴固定 0~4095 + 暂停态缩放不重画（2026-12-22）

- [ ] 实时轮廓 Y 轴固定 0~4095（12 位全量程，刻度 0 / 1,024 / 2,048 / 3,072 / 4,095）：`DataWave_SlaveForm.Designer.cs` 设 `AutoYScale = false`、`YMin = 0`、`YMax = 4095`（原为 `AutoYScale = true`、-30~2830 自动扩展）；`DataWaveform.BuildAxisValues` 已有 0~4095 专用刻度；设计规范顶部加 2026-12-22 修订条
- [ ] 「运行时能缩放、暂停后不能缩放」根因：`DataWaveform` 整图缓存，`OnMouseWheel` / 拖动平移 / `OnDoubleClick` 改完可见窗口只调 `Invalidate()` 不清缓存，暂停（`IsWavePaused` / `SetFrozen(true)`）后没有新帧 `SetData` 顺带 `InvalidateChart()`，`OnPaint` 一直贴旧缓存，索引变了但画面不重画；修复：这三处改调 `InvalidateChart()`（悬停游标仍 `Invalidate()`）
- [ ] 复验：临时 harness 实例化真实 `DataWave_SlaveForm`，伪造 512 点 `SetData` + 反射调 `HandlePauseButtonClick`（`IsWavePaused = True`）后真实滚轮（光标移出控件排除悬停），对 `WaveformView` 截屏哈希：修复前 `viewWidth 512→410` 但哈希不变，修复后哈希改变；真实 exe 启动核对 Y 轴刻度 4,095 / 3,072 / 2,048 / 1,024 / 0

### CMOS 寄存波形跟随缩放与可拖动滑轨（2026-12-24）

- [ ] 现象：CMOS 波形窗滚轮缩放 / 拖动平移后，实时曲线放大而寄存回读曲线保持全量程——根因 `DataWaveform.DrawTraces` 实时曲线用 `BuildPoints(..., startIndex, endIndex, ...)`，寄存叠加固定 `BuildPoints(overlay, 0, overlay.Length, ...)`；统一改用 `startIndex..endIndex` 后叠加层与实时共用可见窗口
- [ ] 二值化 10–90 滑轨（`WaveRangeTrackView`）按下 / 拖动改值需 `Capture` 鼠标并触发 `ValueChanged`，写设备沿用 400ms 防抖；防抖计时到点时若 `IsDragging == true` 只重新计时不提交，避免长按拖动中途锁 UI 打断拖动；仅在在线且串口空闲时 `Interactive = true`
- [ ] 复验：实机 COM3@1250000 波形 2,048 点叠加后滚轮放大，紫色虚线随青色实时曲线同步变宽；滑块拖动 58%→74%→58% 均自动写入并回读同步

### 浅色主题「晨光白」与主题持久化（2026-12-24）

- [ ] 派生色按亮度分支：`ThemeDerived` 的深色压黑公式在浅色下会变近黑（`DangerButtonActive` / `WarningInsetBack` / `BlackVeil` / `HudBackground` / `MutedRailLine`）；`MasterFormSkin.SetZeroButtonState` 的 `Mix(WarningPale, Black, .89)` 浅色改用 `WarningInsetBack`，`InstrumentSegment` 橙棕轨道浅色改用 `SurfaceInset`
- [ ] AntdUI 原生控件显式 `TAMode.Dark` 会压过全局浅色：`PageHeader` 由 `UiTypography.ApplyPageHeaderCore` 按 `IsLight` 切 `ColorScheme`；`MasterFormSkin` / `DataWaveSlaveFormSkin` / `UpSlaveFormSkin` 对 `Switch`、`Segmented` 同步 `ColorScheme`；`SegmentedItem.ForeColor` 在设计器里写死了白 / 浅色字，Skin 切换主题时须逐项重设
- [ ] 主题保存：`ThemeSettingsStore` 写 `%LocalAppData%\LG_Production_System\theme.ini`（`theme=<key>`，临时文件 + `File.Move(..., true)` 原子替换）；`ThemeManager.ApplyTheme` 点卡片立即保存，同 key 也写盘；启动必须先 `ThemeManager.Initialize()` 再按 `IsLight` 调 `Application.SetColorMode(Classic/Dark)`；非法 / 已删 key 回退默认
- [ ] 实机核对要逐窗过：晨光白下主窗、主题配色、偏移值波形、CMOS 波形、参数设置、固件升级、波特率复位逐窗截图；标题白字、归零按钮黑底、连接开关白轨、分段项不可见都只在浅色下暴露，只查深色不会发现
- [ ] 混合 DPI 多屏验证（100% + 150%）：窗口跨屏或 `MoveWindow` 后皮肤会按新屏重算缩放，物理点击坐标随之变化；对本项目自绘 `SideNav` 用 `SendMessage(WM_MOUSEMOVE/WM_LBUTTONDOWN/WM_LBUTTONUP)` 发客户区坐标最稳，主题卡片等自绘子控件同理可绕开前台焦点与遮挡
- [ ] 晨光白冷启动子窗四周黑边（固件升级 / 波特率复位外沿约 24px）：`ThemedWindow` 构造里设的 `BackColor` 在派生类 `InitializeComponent` 时被 Designer 默认深色占位色覆盖，默认主题占位色与底色接近看不出来；浅色冷启动无主题切换事件，窗体底色一直是默认深色 `(5,8,12)`（HUD 背景只铺在缩放后的内容面板内，四周露出窗体底）。修法：`ThemedWindow` 加 `protected virtual Color WindowBackColor`（默认 `BackgroundBottom`，Warn / Reset 覆写 `BackgroundTop`），`OnLoad` 与 `HandleThemeChanged` 都写它；`ui-audit` 第 12 项「窗体自身属性由主题外壳刷新」依赖这条
- [ ] 晨光白 Warn 令牌不能沿用暖色：原 `WarnSurfaceTop/Bottom` (255,246,230 / 252,235,205)、`WarnRailTop/Bottom` (180,83,9 / 120,53,15) 在浅色下是深棕侧栏压深色文字（提示 / 注意 / 警告 / 需确认几乎不可读）；改浅冷灰蓝后侧栏 / 卡片 / 正文层次与深色主题一致。`WarnCardView / WarnRailView / WarnMessageView / WarnActionButton` 里 `WithAlpha(TextBright, 6~26)` 的高光与刻度浅色下近白不可见，统一改用新增 `ThemeDerived.Current.EdgeHighlight`（浅色取 `TextTertiary`）；`ChipBack / InsetDangerBack / AccentActionPressed / CMOS 冻结标签` 借用 Warn 令牌的派生色随之变浅，晨光白下参数设置 / CMOS 复核无回退

### 150% DPI 自绘文字放大、压字与裁切修复（2026-12-26）

- [ ] 现象（144 DPI 实机截图）：偏移值波形副标题压「最小—最大」、表头「序号」压 `A (mm)`、`mm` 压 `+0.800`、Y/X 轴刻度与「无信号」偏大；固件升级页「数据包」压 `0 / 0`、「校验 / 会话」叠字、日志首行削顶且时间列换行、链路状态文字压圆点、阶段轨编号挤圈、进度环/指标未随尺寸缩放；CMOS 波形 Y 轴刻度 `1,095` 被裁成 `,095`、读数标题与值相贴；Warn 字号被 `LayoutScale` 放大到 13pt 系
- [ ] 根因：① Oscilloscope / DataWave / Warn 自绘控件 `UiScale = DpiScale * Scale`（≈1.5）又把 pt 字号乘一次 `CurrentScale`，而 SystemAware 下 GDI+ Point 字体在 144 DPI 已自动 ×1.5，双重放大；`DataWaveSlaveFormSkin` 传给 `Waveform / Legend / Readout / BinarizationTrack.UiScale` 的是 `Scale` 而非物理缩放 `DpiScale * Scale`；② Up 页自绘控件保留固定 pt（144 DPI 自然放大 1.5×），但内部坐标 / 文字盒仍是写死的 96 DPI 像素槽位
- [ ] 修法：`UiTypography` 新增 `FontScaleForGeometry(control, geometryScale)` 返回 `geometryScale / (DeviceDpi / 96)`，Oscilloscope 5 控件 / DataWave 4 控件 / Warn 4 控件 `RebuildFonts` 改乘该系数，`UiScale` clamp 放宽为 `(0.4F, 3F)`；`DataWaveSlaveFormSkin` 改传 `engine.DpiScale * engine.Scale`；Up 7 控件保留基准 pt，内部坐标/文字盒按控件当前尺寸相对设计尺寸（`Width/280F` 等）缩放并用互不重叠的比例槽位，`TelemetryLogView` 行矩形按 `Height / 5F` 精确划分、时间/级别列用 `MeasureText` 实测宽度、正文 `DrawString` 整行高垂直居中；`Oscilloscope.cs` `DrawViewTag` 标签框按字高动态、X 轴 `s` 与 `5.0` 同基线；`OscilloscopeRecordView` 首列 30→38px 垂直居中；`OscilloscopeOverviewView` `DrawLabel` 夹紧到控件高度；`ProgressRing` 半径/线宽/文字框按 `size / 220F` 缩放
- [ ] 复验：本机内屏 `\\.\DISPLAY1` 原生 144 DPI（`GetDpiForWindow=144`，不改系统设置）；编译 0 错 0 警、`ui-audit.ps1` 19/20（第 2 项 1037 处 Designer 令牌注释与改前一致 FAIL，无新增）；5 窗体填非空业务数据（通道读数、68% 进度、5 条日志、已完成徽标、最小窗口）与真实 `LG_Production_System.exe` 实跑 0 异常，`PrintWindow` + 置顶后 `CopyFromScreen` 截图目视通过；参数设置页 150% 原正常未改无回归
- [ ] 通用经验（Point 字体双重放大系数、`TextFormatFlags` 无 `NoClip`、PowerShell 自身 DPI-unaware）见 [05-knowledge/03-上位机开发.md](../05-knowledge/03-上位机开发.md)「WinForms SystemAware 自绘控件：Point 字体与几何缩放防双重放大」

### 150% DPI 运行期缩放与 VS 设计器同步修复（2026-12-28）

- [ ] VS 设计器 150% 下 Master 重叠根因不是运行期代码，而是设计器 `SystemAware`（`-d -2`）下关闭根几何 AutoScale 保住 96 像素 `ClientSize=1514×860` / 导航宽 92，而画布 `Graphics.DpiY=144` 把 pt 字画成 1.5 倍大；`.csproj` 加 `<ForceDesignerDpiUnaware>true</ForceDesignerDpiUnaware>` 后 `DesignToolsServer` 改以 `-d -1` 启动，8 窗体设计器画面全部恢复与 100% 一致的排版（画布按 96 DPI 自洽渲染再缩放显示，宽窗如 1514 宽超出视口时有正常水平滚动条），且运行时 `HighDpiMode.SystemAware` 不变
- [ ] 设计期守卫让自绘 + Skin 窗体也能「设计器打开/保存零污染」：`SkinLayoutEngine.IsDesignTime` 用 `LicenseManager` + 进程名（`devenv` / `DesignToolsServer` / `WinFormsDesigner`）静态缓存；`ThemedWindow` 在 `OnHandleCreated`/`OnLoad`/`WndProc`/`OnFormClosed` 非设计期才挂 `Chrome`/主题，8 个 Skin 的 `Apply`/`ApplyLayout`/`RefreshTheme` 非设计期才执行 → 实测 8 窗体 `SavedBefore=True`、`Save()` 后 `Saved=True` 且 Designer/resx 0 diff（未改动的窗体保存时 VS 不会重写 Designer.cs）
- [ ] 运行期 150% 尺寸与坐标模型定型：① WinForms `AutoScaleDimensions` getter 返回的是当前缩放到的 DPI（144），不是 Designer 里写的 96，而 `child.Bounds` 在 `InitializeComponent` 已乘了 1.5；`SkinLayoutEngine` 直接存 `child.Bounds` 并记 `SnapshotDpiScale`，缩放系数用 `ScaleX * (ScaleByDpi ? DpiScale/SnapshotDpiScale : 1F)`，**不要额外再乘 `DpiScale`**（否则 2.25 倍）；② 无边框 + AntdUI `FormBorderStyle` 与 `OnLoad` 的 `RestoreDesignClientSize` 会在句柄创建/加载阶段把 `ClientSize` 算出 51px 偏差，放到首次 `Host.Shown` 里用 `SetWindowPos`（`SetHostOuterBounds`）一次性校准外框，150% 精确 `2271×1290`、100% 精确 `1514×860`
- [ ] 设计期 / 运行期各自踩到的字号坑：自绘卡片 `ThemePreviewCard.PreviewFont` 传 `baseFont.Size * scale`（几何物理缩放比）会再被 GDI+ 乘 1.5，改为 `baseFont.Size * (scale / (DeviceDpi/96F))`；`Warn` 默认 `ClientSize` 赋值会多吃 22×56 边框补偿出 54px 黑边，改 `SetHostOuterBounds` 精确设定后 `1080×720` 无黑边
- [ ] 门禁基线变化：`ui-audit.ps1` 第 2 项（无 `// = 令牌` 注释的 `Color.FromArgb`）在 HEAD（`a92cedf`）即为 887 处（`Master` 234、`DataWave` 194、`Set` 444、`Theme` 15，早期某次设计器保存擦除注释所致），本轮所有 `*.Designer.cs` 与 HEAD 零 diff、计数逐文件相等，故 19/20 为该既有基线 PASS；其余 19 项（含严格编译、Designer 不重绑、文字盒/间距/字体）全 PASS
- [ ] 验证记录与截图：`projects/lg-production-system/Docs/验证记录/2026-12-28_150DPI设计器与运行期适配验证.md`（附 `2026-12-28_150DPI适配截图/` 17 张）；通用跨项目设计器 DPI 经验见 [05-knowledge/03-上位机开发.md](../05-knowledge/03-上位机开发.md)「VS WinForms 设计器在 150% 下文字放大重叠与 Designer 零污染」
- [ ] 设计期窗口按钮预览（同日追加，仅改 `WindowChrome.cs` 与 `ThemedWindow.cs`）：设计器根实例是基类 `ThemedWindow`，不执行派生构造函数里的 `ShowMinimize=true`；改由基类 `IsDesignResizableTarget()`（按回放后的 `Resizable` 与 `IDesignerHost.RootComponentClassName` 排除固定页 `Theme_SlaveForm`）给未显式赋值的设计期开关默认值，经 `BeginInvoke(SyncDesignTimeChrome)` 调 `Chrome.AttachAnchor(FindHeaderAnchor(), true)` 挂无 Site 预览（不绑 Click/拖动、不建 ToolTip）；`OnLayout` 只 `RelayoutButtons()` 不同步增删
- [ ] 实测（VS 150% `WindowDpi=144`）：Master / Set 显示 `66×48`（物理像素）三键，`Theme`（仅 `Resizable=false` 在构造函数里）与 `Warn`（`Designer.cs` 回放 `Resizable=false`）只显示 1 个关闭键；运行期实测三键最小化/最大化还原及单键关闭全部正常；官方序列化器证实无 Site 按钮不进代码、而 `LabelClock` 左移 92 会把 `(1112,17)` 写入 `Designer.cs`，故设计期不改时钟位置（设计期时钟右半被最小化键略遮为已知取舍）；Designer/resx 与 8 窗体 `.cs` 保持 0 diff，验证报告见 `projects/lg-production-system/Docs/验证记录/2026-12-28_设计器窗体按钮预览与零序列化验证.md`

### 项目目录重组（分类）

- [ ] 只改物理位置，不改命名空间（类型仍为 `LG_Production_System`），避免全项目改引用
- [ ] 窗体 `.resx` 的 `LogicalName` 在 csproj 里显式保留，否则 Designer 资源失效
- [ ] 同步更新静态门禁 / 脚本里的路径查找（改为递归查找或目录映射），以及 README、CODE_STYLE 的目录结构
- [ ] 重组后照样跑编译 + ui-audit 门禁 + 启动实机截图核对

## 已否决方案（不要再提）

（暂无）

## 参考资料

- `projects/lg-production-system/CODE_STYLE.md`（代码规范 v2.7）、`projects/lg-production-system/Docs/UI设计规范/README.md`、`projects/lg-production-system/Docs/README.md`、`projects/lg-production-system/Docs/协议文档/IAP升级协议实测结论.md`
- `projects/lg-production-system/Docs/UI设计规范/规范文档/项目文字显示美化方案｜LG Production System.md`（v1.1，§10 实施与验证记录；§11 v1.1.1 显示打磨记录）
- `projects/lg-production-system/Docs/UI设计规范/规范文档/项目文字显示美化方案 可行性分析｜LG Production System.md`（§10 S1–S10 回写）
- `projects/lg-production-system/Docs/UI设计规范/视觉稿/文字显示验收/v1.1.1_显示打磨_100DPI/`
- 2026 年度述职报告（第 3 条成绩）

## 反馈记录

- 2026 年度述职口径：11 月基于 AntdUI 深色主题重构主窗体、参数设置、波形显示和报警弹窗，11 月 30 日发布 v1.2.2，12 月主窗体和 CMOS 波形界面通过验收
- 2026-12-21 最小窗口 125% DPI 实机回归发现并修复 4 类文字瑕疵——自绘控件 `UiScale` 不随窗口缩放同步、Set 底部注释折行被裁、Up 底部注脚 / 设备卡提示折行、Master 时钟胶囊被窗口按钮区截断；下午 100% DPI 打磨修复最小窗口侧栏截断与 Reset 注脚裁切，统一五窗体语义副标题
- 2026-12-22 v1.3.0 发布回归：96 DPI 最小窗口（minScale 0.85）下感测头 A/B 单位标签 24px 宽把 `mm` 折成两行，加宽至 26px 修复；VS 重写 Designer 后补回 1288 处令牌注释并同步 Up 分段项绑定、Master 周期单位 12F 吸附 11F
- 2026-12-21 VS 设计器逐窗体保存回写 `Forms/*.Designer.cs`（旧布局、丢 `LabelHeaderKicker` 等 3 个控件、`.resx` 被重写）导致 `CS0103` 编译失败——已 `git checkout -- LG_Production_System/Forms` 恢复到 `ec9f60c` 并复验（编译 0 错 0 警、`ui-audit.ps1` 20/20、实机 6 窗体截图正常）；自绘 + 皮肤层窗体勿在 VS 设计器里保存。同日再查 `Set_SlaveForm` 设计器空白：根因是 `InitializeComponent` 只调 helper 方法，设计器只回放可序列化语句、不执行方法体；已把 `Set_SlaveForm.Designer.cs` 重写为标准设计器代码并复验（编译 0 错 0 警、`ui-audit.ps1` 20/20、实机截图与基线一致）；`Oscilloscope_SlaveForm.Designer.cs` 设计器回写删掉的令牌注释已从 HEAD 映射补回（只保留其 `LabelHeaderMeta` 位置 / 尺寸改动）
- 2026-12-22 修复偏移值波形待采样点击闪烁（见本档案「经验与踩坑 · 波形交互闪烁：待采样态缺数据门禁」）；参数设置窗体全量程改为按设备原始值显示（0.001 mm 计数，不 ÷1000）：`SetSlaveFormSkin.SetFullRange` 读数 `FullRange.ToString("0")`、右侧标注「原始值」，`UpdateMetaLabels` 的「满量程」同步用原始值，并同步《参数设置窗体 UI 设计规范》两处；本机 COM3 无设备应答（0/17），用临时反射 harness 实例化 `Set_SlaveForm` 调 `Skin.SetConnected(17,17,12700 / 65535)` 截图核对（12700 / 65535 显示完整不溢出，未读取态仍为「— —」）；`ui-audit.ps1` 19/20（唯一 FAIL 为工作区既有 `Master_Form.Designer.cs` 未提交改动）
- 2026-12-22 CMOS 波形窗：实时轮廓 Y 轴固定 0~4095（关闭自动量程，原 -30~2830 自动扩展），代码 / 注释 / 《CMOS 波形窗体 UI 设计规范》同步；修复「运行时能缩放、暂停后不能缩放」——`DataWaveform` 整图缓存未在滚轮 / 拖动 / 双击后失效（只有新帧 `SetData` 顺带刷新），三处改调 `InvalidateChart()`，通用经验写入 05；无实机用反射 harness 走真实暂停回调 + 真实滚轮 + 画面哈希复验（修复前索引变画面不变、修复后画面变），真实 exe 启动核对刻度 4,095 / 3,072 / 2,048 / 1,024 / 0
- 2026-12-24 参数设置删除透明体示教方向（0x4008，17→16 项；检测卡 7 行 72px、测量卡 9 行重排，范围 01–07 / 08–16）；CMOS 波形读数 / 页脚去掉 LSB；二值化百分比进度条改可拖动滑轨（10–90，400ms 防抖写入，拖动中不提交）；寄存回读叠加按可见窗口绘制，随滚轮缩放 / 平移同步。实机 COM3@1250000 验证：16 项显示与读取、读数无 LSB、滑块 58→74→58 写入并恢复、2,048 点寄存波形叠加随 3 档滚轮放大；编译 0 错 0 警、`ui-audit.ps1` 20/20；已并入 v1.3.1 发布
- 2026-12-24 主题改造：侧栏新增「主题配色」入口，删除琥珀暖光、新增白天浅色「晨光白（daylight）」，点击主题卡片即自动保存至 `%LocalAppData%\LG_Production_System\theme.ini`、启动恢复；修复浅色下派生色与 AntdUI 原生控件（标题、开关、分段项、归零按钮）并删旧 amber 图标资源；晨光白实机核对 7 窗体、`default ↔ daylight` 热切换写盘与重启恢复，发布 `Publish\LG_Production_System.exe` 并复核；编译 0 错 0 警、`ui-audit.ps1` 20/20；工作区改动未提交
- 2026-12-25 用户反馈「白色主题下弹窗警告窗体颜色不对 / 白色主题为什么会有黑边」：定位为晨光白 Warn 令牌沿用暖琥珀深棕 + `ThemedWindow` 冷启动 `BackColor` 被 Designer 占位色覆盖；编译 0 错 0 警、`ui-audit.ps1` 20/20；已并入 v1.3.1 发布
- 2026-12-25 用户反馈「白色主题下弹窗警告窗体颜色不对 / 白色主题为什么会有黑边」：定位为晨光白 Warn 令牌沿用暖琥珀深棕 + `ThemedWindow` 冷启动 `BackColor` 被 Designer 占位色覆盖；修复后实机截图复核（晨光白 Warn 注意态 + 固件升级 / 波特率复位无黑边 + 深色 Warn 无回退），编译 0 错 0 警、`ui-audit.ps1` 20/20
- 2026-12-25 发布 v1.3.1：全部积压改动（12-22 遗留 + 12-24 UI 迭代 / 四主题改造 + 12-25 两项修复）并入单次提交 `3333b89`（78 文件），tag `v1.3.1` 已 push 至 gitcode（master 与 tag 同指 `3333b89`）；README 源文件数 84→85 同步；`FolderProfile` 重发 `Publish\LG_Production_System.exe`（133,662,949 字节）并实机截图复核主窗「版本 1.3.1」+ 固件升级 + Warn 注意态
- 2026-12-25 发布 v1.3.2：全部 6 文件改动（Oscilloscope Y 轴居中 + ThemedWindow/Master Esc 关闭 + SideNav 页脚版本 1.3.2 + csproj Version + README）并入提交 `66aa9de`，tag `v1.3.2` 已 push 至 gitcode；`FolderProfile` 重发 `Publish\LG_Production_System.exe`（133,662,949 字节）并启动发布 exe 实机截图复核侧栏页脚「版本 1.3.2」；编译 0 错 0 警、`ui-audit.ps1` 20/20
- 2026-12-25 用户反馈「偏移值波形 让波形一直保持居中显示」：`Oscilloscope` Y 轴量程改为以可见波形中点为轴心、上下各留 15% 余量（最小跨度 0.20 mm，半跨度 1-2-4 序列、中心按刻度步长 1/10 取整），零位线仅在量程内绘制；同步《偏移值波形窗体 UI 设计规范》V1.1 量程章节；编译 0 错 0 警、`ui-audit.ps1` 20/20，harness 走真实 `DataGridView_Calculate` 注入 +5.012 / -3.20 / +12.35 / 近零四组数据 + 待采样态实机截图核对；已并入 v1.3.2 发布（`66aa9de`）
- 2026-12-25 用户反馈「按下 esc 可以关闭当前显示的窗体」：`ThemedWindow` 统一拦截 Esc 走正常 `Close()`，`Master_Form` 覆写 `CloseOnEscape=false` 防误退；真实 exe 点导航开偏移值波形后 `SendKeys {ESC}` 关闭成功、主窗体按 Esc 不退出，harness 验证 6 子窗体 + Warn 模态窗均可 Esc 关闭；编译 0 错 0 警、`ui-audit.ps1` 20/20；已并入 v1.3.2 发布（`66aa9de`）
- 2026-12-26 用户反馈「LG 上位机在缩放 150% 的情况下文字会变得特别大 为什么」并授权「改吧」：修复 150% DPI 自绘文字双重放大与写死 px 槽位导致的重叠/裁切（21 个源文件，见本档案「经验与踩坑 · 150% DPI 自绘文字放大、压字与裁切修复」）；本机 144 DPI 内屏实跑 5 窗体 + 真实 `LG_Production_System.exe` 核对，编译 0 错 0 警、`ui-audit.ps1` 19/20（第 2 项 1037 处为既有 FAIL）；工作区未提交
- 2026-12-28 用户反馈「重新布局设计器，是在dpi150的情况下 也显示正常」（附 `Master_Form` 设计器削顶/省略号/重叠截图）：`.csproj` 加 `ForceDesignerDpiUnaware=true` 并配齐 `SkinLayoutEngine` / `ThemedWindow` / 8 个 Skin 设计期守卫与运行期缩放模型定型，修复 `ThemePreviewCard` 双重放大与 `Warn` 黑边；VS 150% 下 8 窗体 `[设计]` 实测截图全部正常且 `Save()` 后 `*.Designer.cs`/`*.resx` 0 diff，运行期 150% 8 窗体 `0 issues` 目视通过；编译 0 错 0 警、`ui-audit.ps1` 19/20（第 2 项 887 处与 HEAD 完全一致的既有基线）；项目代码工作区未提交（未 commit / push）
- 2026-12-28 用户追问「为什么窗体的最大化 最小化 关闭按键 在设计器里没有显示」「为什么不能保存进 Designer.cs」：已解释（无边框自绘按钮运行期动态挂载 + 设计期守卫跳过；进程外设计器根实例是基类 `ThemedWindow` 不跑派生构造函数；不入 Designer.cs 是因防运行期重复挂载、防写死 DPI/宽度相关坐标、类型与 Hidden 元数据约束），并在 `WindowChrome` / `ThemedWindow` 实现无 Site 设计期预览（详见上方「150% DPI 运行期缩放与 VS 设计器同步修复」小节追加经验与验证记录），实测设计期三键/单键与运行期点击功能正常、Designer/resx 与窗体 `.cs` 0 diff