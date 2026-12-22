# 项目UI代码优化方案｜LG Production System

> 适用范围：`LG_Production_System`（.NET 10 WinForms + AntdUI 2.4.19）
> 目标：在《主题与窗口外壳统一优化方案 v1.1》落地的代码基线上，系统性消除 UI 层的重复实现、散落的派生色与魔法数、每帧大对象分配、资源生命周期缺口与规范失效点。**不改界面视觉、不改交互语义、不改业务逻辑**
> 状态：v1.0 方案定稿（与《项目UI代码优化方案 可行性分析｜LG Production System》配套使用）
> 编制日期：2026-12-19
> 代码基线：`master@935e713`（2026-12-19 09:49）+ 工作区「主题与窗口外壳 v1.1」未提交改动（66 改 / 2 删 / 7 新增）

**编号约定**：优化项 `O1–O7`，每项按「现状（证据）→ 目标 → 方案 → 改动点 → 验收标准」组织；优先级 `P0`（缺陷闭环）> `P1`（性能与一致性）> `P2`（可维护性）。

---

## 0. 摘要

主题与窗口外壳统一之后，UI 层的主要矛盾已经从“色号乱写、窗体各画各的”转为“**统一层建好了但还没收口**”：

- 主题内核、`ThemedWindow` 外壳已经统一，运行时硬编码色号基本清零（Controls/UI/Forms 业务代码中仅剩 3 处合法动态色计算）；
- 但 9 个 Designer 仍有 869 处默认主题硬编码色，其中 **4 个窗体（Master / DataWave / Oscilloscope / Up）切主题时不会重绑 Designer 里的卡片、面板、数码管与画布底色**；Designer 里还残留 **60 处 `StudioTheme.*` 立即数调用**，直接违反 `CODE_STYLE.md` 9.1；
- 6 个 Skin 各复制一套缩放实现，参数互不一致；`Core/FormAutoScaler.cs` 只剩 Reset 一处在用；
- 颜色派生散落：**247 处 `Mix(...)` 混色、79 种权重字面量**；`StudioTheme` 74 个颜色属性只对应 51 个令牌（23 个别名）；
- 波形控件每次刷新整幅 `new Bitmap`：Oscilloscope 设计尺寸 1014×536 ≈ **2.07 MB/帧**（50 ms 一拍，理论上限 ≈ 41 MB/s），DataWaveform 1056×536 ≈ **2.16 MB/帧**；
- 字体与资源：Skin 中 42 处字体直接 `new`，8 个 Skin 中 3 个没有 `Dispose()`。

对应提出 7 个优化项：

| 编号 | 优化项 | 优先级 | 问题定性 | 预估工作量 | 主要收益 |
|---|---|---|---|---|---|
| O1 | 主题刷新闭环与 Designer 规范整改 | P0 | 换肤缺陷 + 规范违规 | 2.5–3.5 天 | 四套主题真正全局生效；设计器恢复可加载 |
| O2 | 波形控件整图缓存复用与零大对象重绘 | P1 | 热路径每帧 2 MB+ 分配 | 1.5–2 天 | 20 Hz 稳态位图/数组分配降为 0 |
| O3 | 派生色令牌化与 StudioTheme 别名收敛 | P1 | 247 处散落 Mix + 23 个别名 | 2–3 天 | 派生色一处定义、按色板只算一次；74→51 |
| O4 | 字体与皮肤资源生命周期统一 | P2 | 42 处字体直建、3/8 Skin 无 Dispose | 1–1.5 天 | GDI 句柄稳定；换肤/开关窗不堆字体 |
| O5 | 公共绘制助手统一（RoundedPathBuilder 等） | P2 | 16 文件手写圆角、6 份私有路径函数 | 0.5–1 天 | 少 200+ 行重复；圆角规格一致 |
| O6 | 布局缩放内核统一与 FormAutoScaler 退役 | P2 | 6 套复制缩放、5 组不同钳位 | 2.5–3.5 天 | 缩放收敛为一处参数化实现 |
| O7 | 规范门禁、死代码清理与文档同步 | P2 | 无自动门禁、README/CODE_STYLE 过期 | 1–1.5 天 | 防回退；仓库与文档恢复一致 |

合计 **11–16 人天**（单人，含人工回归），拆 5 个阶段实施，每阶段可独立编译、独立回退。

---

## 1. 范围与基线

### 1.1 范围

**纳入**（与 UI 直接相关的 69 个文件、30,858 行）：

- `UI/`：主题内核、8 个 Skin、窗口外壳、公共助手；
- `Controls/`：39 个自绘控件；
- `Forms/*.Designer.cs` 与根目录 `Theme_SlaveForm.Designer.cs`：设计期静态布局；
- `Core/FormAutoScaler.cs`：遗留缩放器（O6 处置）。

**不纳入**：`Forms/*.cs` 业务逻辑（8 个文件 7,665 行 + `Theme_SlaveForm.cs` 70 行）、`Core/` 其余 4 个文件（串口/计时/解压/控制台助手）、协议与数据采集链路。业务窗体只作为 Skin 接口的调用方出现，不允许在其中新增样式代码（延续 CODE_STYLE 9.1）。

### 1.2 基线度量（2026-12-19 工作区实测）

| 区域 | 文件数 | 行数 | 说明 |
|---|---:|---:|---|
| `UI/` | 20 | 8,836 | 主题内核 5 文件 1,815；Skin 8 文件 5,752；窗口外壳 3 文件 789；公共助手 4 文件 480 |
| `Controls/` | 39 | 14,620 | 其中 >600 行 3 个：Oscilloscope 1,693、DataWaveform 1,499、WarnMessageView 847 |
| `Forms/*.Designer.cs` + `Theme_SlaveForm.Designer.cs` | 9 | 7,056 | 8 个 Forms 目录 Designer 6,850 + 根目录 Theme Designer 206 |
| `Core/FormAutoScaler.cs` | 1 | 346 | 仅 Reset_SlaveForm 使用 |
| **UI 优化范围合计** | **69** | **30,858** | — |
| 对照：Forms 业务代码（不在范围） | 9 | 7,735 | 8 个 Forms 业务文件 7,665 + Theme_SlaveForm.cs 70 |

**构建基线**：`dotnet build LG_Production_System.slnx -nologo -p:GenerateDocumentationFile=true` → 通过，0 错误、0 警告。
**仓库状态**：`master` 上 75 项未提交改动（66 modified / 2 deleted / 7 untracked），即 v1.1 主题与外壳改造的落地结果（见可行性分析 §0 前置条件）。

### 1.3 v1.1 已达成、本方案直接复用的能力

| 能力 | 位置 | 本方案如何复用 |
|---|---|---|
| 统一窗体基类 | `UI/ThemedWindow.cs`（117 行） | O1 只需在 `HandleThemeChanged` 补一行窗体底色；其余窗体生命周期不再改 |
| 窗口外壳 | `UI/WindowChrome.cs`（630）、`WindowChromeMetrics.cs`（42）、`Controls/WindowButton.cs` | O6 缩放跳过 `WindowButton` 的既有约定沿用 |
| 主题内核 | `UI/ThemeCatalog.cs`（260，4 主题 × 51 令牌）、`ThemePalette.cs`（299，54 个 Color 字段）、`PaletteBuilder.cs`（68）、`ThemeManager.cs`（200）、`StudioTheme.cs`（988） | O1/O3/O4 全部在现有内核上做“收口”，不另起体系 |
| Skin 刷新契约 | 8 个 `UI/*Skin.cs` 均已有 `RefreshTheme()`，由 `ThemedWindow.RefreshThemeVisuals()` 调度 | O1 在既有 `RefreshTheme()` 内补绑，不改调度方式 |
| 运行时取色 | Controls/UI/Forms 业务代码中 `Color.FromArgb` 仅剩 3 处（`ChannelCardPanel.BlendColor/ScaleBrightness`、`ThemePreviewCard.WithAlpha`，均为动态计算）；`StudioTheme.Shade(` = 0 | O3 只处理“静态派生色”，不动这 3 处动态插值 |
| 公共助手 | `RoundedPathBuilder`（38）、`TrackedTextPainter`（90）、`UiTypography`（97）、`WarnToneSpec`（255） | O5 统一到 `RoundedPathBuilder`；O4 沿用 `UiTypography.WindowTitleFont` 的静态缓存先例 |

---

## 2. 优化原则

1. **SSOT**：一个视觉属性只有一个运行时来源；Designer 只做默认主题占位，运行时主题由 Skin 全量覆盖并接受审计。
2. **复用优先于重写**：已有且验证过的助手（`ThemedWindow`、`RoundedPathBuilder`、`PaletteBuilder`）直接推广，不新增同类实现。
3. **热路径零大对象分配**：20 Hz 及以上的绘制/刷新路径不得产生 MB 级或 LOH 级短命对象。
4. **行为等价、可机检**：除缺陷修复（O1）外，其余优化项必须做到视觉与交互逐项等价；每项都给出可 grep/脚本判定的验收指标。
5. **小步提交、可回退**：按项、按窗体分提交；每完成一个文件或一个窗体即 `dotnet build` 验证。
6. **零新依赖**：不引入新 NuGet 包、新 UI 框架、新测试框架；验证手段限于 `dotnet build`、PowerShell 审计脚本、手工对照与既有日志。

---

## 3. 分项方案

### O1 主题刷新闭环与 Designer 规范整改（P0）

#### 现状（证据）

**（1）4 个窗体的 Designer 静态色在热切换时不跟随**（其余窗体已在 `RefreshTheme()` 重绑）：

| 窗体 | Designer `Color.FromArgb` | Designer `StudioTheme.*` 代码 | Skin 颜色属性赋值处数 | 热切换是否全量重绑 |
|---|---:|---:|---:|---|
| `Master_Form` | 242 | 0 | 38 | **否**：Skin 只刷页头/状态胶囊/遥测/归零按钮；`PanelSensorA/B/C`、`PanelSamplingSettings`、`LedDisplayA/B/C`（`OnColor`/`OffColor`/`BackColor`）、`MainMenu` 等留在 Designer 默认色 |
| `DataWave_SlaveForm` | 205 | 0 | 51 | **否**：`PanelLinkCard`、`PanelRegisterCard`、`PanelChartCard`、`PanelImaging`、`PanelSignalCard`、`PanelStatusBar` 的 `Back`/`BackColor`/`BorderColor` 只写在 Designer（如 `PanelLinkCard.Back = Color.FromArgb(14, 23, 32)`），`DataWaveSlaveFormSkin` 全文只给这 6 张卡设了 `Radius`；`WaveformView.BackColor = (13, 21, 29)` 亦只在 Designer |
| `Oscilloscope_SlaveForm` | 129 | 9 | 47 | **否**：`OscilloscopeView.BackColor = (14, 23, 32)` 只在 Designer，而 `Oscilloscope.BuildChartCache()` 用 `graphics.Clear(BackColor)`；`ChartCard` 只改了 `BorderColor` |
| `Set_SlaveForm` | 40 | 51 | 111 | 是：`StyleHeader / StyleCards / StyleLinkCard / StyleVerifyCard / StyleParameterRows / StyleStatusBar` 全量重跑 |
| `Up_SlaveForm` | 165 | 0 | 25 | **否**：卡片/插槽/统计面板等显式色未重绑 |
| `Reset_SlaveForm` | 64 | 0 | 23 | 部分：容器/页脚/结果随 `SetState(当前阶段)` 重刷，静态卡片色需逐项核对 |
| `Warn_SlaveForm` | 6 | 0（+4 注释） | 2 | 是：自绘控件 `OnPaint` 拉令牌 + `HostForm.Invalidate(true)` |
| `Theme_SlaveForm` | 17 | 0 | 12 | 是：`RefreshTheme()` 全量重设 |
| `Console_SlaveForm` | 1 | 0 | — | 未使用（O7 处置） |
| **合计** | **869** | **60 处真实调用** | **309** | — |

**（2）Designer 规范违规**（`CODE_STYLE.md` 9.1 明确禁止）：

- `Set_SlaveForm.Designer.cs` 51 处：如 `Font = StudioTheme.UiFont(7.5F, FontStyle.Regular)`（116 行）、`AddHairline(this, 0, 63, 1514, StudioTheme.Hairline)`（130 行）——`InitializeComponent` 内直接调用 `StudioTheme.*` 与自定义方法，VS 设计器无法解析，保存时会被重写或直接拒绝加载；
- `Oscilloscope_SlaveForm.Designer.cs` 9 处：如 `this.ChannelViewA.BackColor = StudioTheme.ScopeCardTop;`（449 行）等；
- 869 处硬编码色中仅 5 处按 9.1 要求标注了 `// = StudioTheme.Xxx`（Oscilloscope 1、Warn 4）。

**（3）基类窗体底色不刷新**：`ThemedWindow` 构造函数中 `BackColor = StudioTheme.BackgroundBottom;`（42 行），`HandleThemeChanged()` 只做 `Chrome.RefreshFrame()` → `RefreshThemeVisuals()` → `Invalidate(true)`（105–115 行），未更新 `BackColor`。`ThemeSlaveFormSkin.RefreshTheme()` 自行设置了该值，其余窗体依赖 `Backdrop` 铺满，但任何未覆盖区域（如启动瞬间、最大化边缘）会露默认主题底色。

#### 目标

- 四套主题 × 8 窗体热切换后，可见像素全部由当前色板决定，无旧主题残留；
- 9 个 Designer 文件中 `StudioTheme.` 调用 = 0（`Console_SlaveForm` 随 O7 删除），VS 设计器可正常打开并保存全部在用窗体；
- Designer 中每处 `Color.FromArgb` 均带 `// = StudioTheme.Xxx` 行尾注释（与默认主题 `ThemeCatalog` 值一致）。

#### 方案

- **S1（定策略：Designer 占位 + Skin 全量重绑）**：保留 Designer 的默认主题占位色，不改 Designer 颜色结构；只做两类修改：
  - 把 60 处 `StudioTheme.*` 代码替换为**默认主题等值字面量**，并补 `// = StudioTheme.Xxx` 注释。例：
    - `Font = StudioTheme.UiFont(7.5F, FontStyle.Regular)` → `Font = new Font("HarmonyOS Sans SC", 7.5F, FontStyle.Regular, GraphicsUnit.Point, 134),   // = StudioTheme.UiFont(7.5F)`（缺该字体的机器仍由 Skin 里的 `StudioTheme.NormalizeFonts(HostForm)` 统一回退到微软雅黑，与现状一致）
    - `AddHairline(this, 0, 63, 1514, StudioTheme.Hairline)` → `AddHairline(this, 0, 63, 1514, Color.FromArgb(26, 39, 50));   // = StudioTheme.Hairline`
    - `ChannelViewA.BackColor = StudioTheme.ScopeCardTop` → `this.ChannelViewA.BackColor = Color.FromArgb(14, 23, 32);   // = StudioTheme.SurfaceRaised`
  - 对 869 处 `Color.FromArgb` 用一次性脚本按默认色板值反查生成行尾注释（同色多令牌时取 9.1 语义表/窗体归属的规范名），人工复核一遍。
- **S2（补刷新：4 个缺口窗体）**：在各自 `RefreshTheme()` 内按“Designer 着色控件清单”逐项重绑；建议每窗体在 Skin 里维护一个私有方法 `ApplyStaticSurfaceColors()`（只做静态底色/边框重绑），`Apply()` 与 `RefreshTheme()` 都调用：
  - `MasterFormSkin`：`PanelSensorA/B/C`、`PanelSamplingSettings` 的 `Back/BackColor/BorderColor/ShadowColor`；`LedDisplayA/B/C` 的 `OnColor`（= `StudioTheme.Accent`）、`OffColor`、`BackColor`（通道 B 取通道色令牌，与默认色板一致）；`MainMenu`、页脚条、页头。
  - `DataWaveSlaveFormSkin`：6 张卡片（Link/Register/Chart/Imaging/Signal/Status）的 `Back`、`BackColor`、`BorderColor`；`WaveformView.BackColor`；`ChartCard.BorderColor`（已有 `ApplyChartState`）；各静态 `AntdUI.Label` 的 `ForeColor`。
  - `OscilloscopeSlaveFormSkin`：`OscilloscopeView.BackColor`、`ChartCard` 三色、3 个通道卡与开关、`LegendView`/`RecordView`/`OverviewView` 的 `BackColor`；并确认 `SetPlotBorderColor` / `SetViewTagColors` 已在 `SetState` 重调（已有）。
  - `UpSlaveFormSkin`：11 个面板/插槽的 `Back/BackColor/BorderColor` 与静态标签 `ForeColor`。
  - `ResetSlaveFormSkin`：核对 25 个 Designer 着色控件，缺的补进 `RefreshTheme()`。
  - 在 `RefreshTheme()` 末尾统一 `HostForm.Invalidate(true)`（各 Skin 已有）。
- **S3（补基类）**：`ThemedWindow.HandleThemeChanged()` 中增加 `BackColor = StudioTheme.BackgroundBottom;`（置于 `RefreshThemeVisuals()` 之前；`ThemeSlaveFormSkin` 的 `RefreshTheme()` 仍会自行覆盖，无冲突）。`Chrome.RefreshFrame()` 已同步边框色，`OpaqueBack` 由 `WarnSlaveFormSkin` 自行处理，无需改。
- **S4（防回归）**：O7 的审计脚本增加“Designer 着色属性（控件名.属性）→ 对应 Skin 文件必含同名同属性赋值”的静态核对，输出未覆盖清单，目标 = 0（未使用控件除外）。

#### 改动点

- `Forms/Set_SlaveForm.Designer.cs`（51 处）、`Forms/Oscilloscope_SlaveForm.Designer.cs`（9 处）、`Forms/Warn_SlaveForm.Designer.cs`（注释核对）；
- 9 个 Designer 的 `// = StudioTheme.Xxx` 注释补全（脚本 + 复核）；
- `UI/MasterFormSkin.cs`、`DataWaveSlaveFormSkin.cs`、`OscilloscopeSlaveFormSkin.cs`、`UpSlaveFormSkin.cs`、`ResetSlaveFormSkin.cs`（补 `ApplyStaticSurfaceColors` 并在 `Apply/RefreshTheme` 调用）；
- `UI/ThemedWindow.cs`（1 行 + 注释）。

#### 验收标准

- [ ] 7 个在用的 `Forms/*.Designer.cs` 与 `Theme_SlaveForm.Designer.cs`（`Console_SlaveForm.Designer.cs` 随 O7 删除）中 `StudioTheme.` 出现次数 = 0（连同行尾注释仅允许 `// = StudioTheme.` 形式）；
- [ ] 每个 Designer `Color.FromArgb` 行带 `// = StudioTheme.` 注释，且色值与 `ThemeCatalog` 默认色板一致（审计脚本比对）；
- [ ] VS 设计器能打开并保存 `Set_SlaveForm`、`Oscilloscope_SlaveForm`、`Warn_SlaveForm`（无法开设计器时以 `InitializeComponent` 只含字面量/静态方法为准）；
- [ ] 审计脚本“Designer 着色属性未覆盖清单”= 0；
- [ ] 人工走查：四套主题逐窗体热切换，重点核对 DataWave 六张卡片/波形画布、Master 数码管与三张读数卡、Oscilloscope 画布底色、Up 面板、Reset 静态卡片；切回默认主题两轮无残留、无色相漂移。

---

### O2 波形控件整图缓存复用与零大对象重绘（P1）

#### 现状（证据）

**Oscilloscope（`Controls/Oscilloscope.cs`）**

- 每 50 ms：`Oscilloscope_SlaveForm.HandleUiRefreshTick()` → `DataGridView_Calculate()`（397 行）→ `OscilloscopeView.AddDataPoints(...)`（419 行）→ `InvalidateChart()`（556 行）；
- 重绘时 `EnsureChartCache()`（680 行）→ `BuildChartCache()`（697 行）：
  - 699 行 `new Bitmap(Width, Height, PixelFormat.Format32bppPArgb)`，旧位图 771 行 `Dispose`；
  - 716–718 行 `Channel1Data.GetRange(...)` ×3，`GetRange`（1677 行）每次 `new T[]`；
  - `OscilloscopeView.Size = new Size(1014, 536)`（`Oscilloscope_SlaveForm.Designer.cs`）→ 每帧位图 ≈ **2.07 MB**；20 Hz 理论上限 ≈ **41 MB/s** 短命大对象分配（进入 LOH）；
- 每 100 ms（`TelemetryRefreshDivider >= 2`，443–449 行）`UpdateOverview()` → `GetOverviewEnvelope()`（576 行）→ 589–594 行新分配 6 个 `double[320]`；
- 另有 `ClearData()`/`SetVisibleWindowSeconds` 等路径也会 `InvalidateChart()`，行为一致。

**DataWaveform（`Controls/DataWaveform.cs`）**

- 每个应答帧：`DataWave_SlaveForm.cs:768` `WaveformView.SetData(pixels, thresholds)` → `InvalidateChart()`（606 行）→ `BuildChartCache()`（776 行）→ 778 行 `new Bitmap(...)`，旧位图 848 行 `Dispose`；
- `WaveformView.Size = new Size(1056, 536)`（`DataWave_SlaveForm.Designer.cs`）→ 每帧 ≈ **2.16 MB**。

两个控件均已有 `Dispose(bool)` 释放 `ChartCacheBitmap`（Oscilloscope 1605 行、DataWaveform 1487 行），且 `BuildChartCache()` 首行即 `graphics.Clear(BackColor)` 全幅覆盖——**复用位图的前提已经具备**。

#### 目标

- 稳态刷新（尺寸/DPI 不变）下，`BuildChartCache()` 不分配位图与通道快照数组；
- 仅当控件尺寸变化时才重建位图并释放旧位图；
- 概览包络不再每 100 ms 新分配 6 个数组。

#### 方案

- **S1 位图复用（两控件同构）**：
  ```csharp
  if (ChartCacheBitmap == null
      || ChartCacheBitmap.Width != Width
      || ChartCacheBitmap.Height != Height)
  {
      ChartCacheBitmap?.Dispose();
      ChartCacheBitmap = new Bitmap(Width, Height, PixelFormat.Format32bppPArgb);
  }
  using (Graphics graphics = Graphics.FromImage(ChartCacheBitmap))
  {
      graphics.Clear(BackColor);
      // …原有绘制流程不变…
  }
  IsCacheValid = true;   // 删除末尾 swap + Dispose
  ```
  `EnsureChartCache()` 现有的无效判断与尺寸分支保持；尺寸变化时进入上面的重建分支即可。
- **S2 通道快照缓冲复用（Oscilloscope）**：新增成员 `double[] RenderBuffer1/2/3`；在 `DataLock` 内按 `WindowPointCountValue` 需要时扩容，然后 `Array.Copy` 或自写 `CopyRangeTo` 把窗口切片拷入缓冲（替代 `GetRange` 返回新数组）；`RenderChannel1/2/3` 指向这三个缓冲。`GetRange` 若无其他调用点则删除或保留给非热路径。
- **S3 概览缓冲复用（Oscilloscope）**：`OscilloscopeOverviewView` 持有 6 个 `double[320]`（复用字段）；`GetOverviewEnvelope` 改为写入调用方传入的数组（或改为返回 `OverviewEnvelope` 快照类的 `Fill(...)` 重载），`UpdateOverview()` 不再每次新建数组。`SetEnvelope` 的签名可保留（内部直接引用快照字段），避免 Skin 层大改。
- **S4 保持不变**：`UpdateOverview()` 100 ms 节流；`DataWaveform` 帧内 `WaveformDecompressor.DecompressBytes` 的 `int[]` 属于业务数据链路，不在本项范围；`DataGridView_Calculate` 的 DataTable 增删（每拍 1 行、上限 2000 行）维持现状。

#### 改动点

`Controls/Oscilloscope.cs`、`Controls/OscilloscopeOverviewView.cs`、`UI/OscilloscopeSlaveFormSkin.cs`（仅当调用签名调整）、`Controls/DataWaveform.cs`；如删除 `GetRange`，同步清理 `RingBuffer` 相关测试/调用（当前仅 Oscilloscope 内部使用）。

#### 验收标准

- [ ] 性能测量（临时诊断，验收后移除）：`GC.GetAllocatedBytesForCurrentThread()` 包住一次 `BuildChartCache()`，稳态（尺寸固定）下前后差值 **< 64 KB/帧**（20 次采样均值），优化前为 2.0–2.2 MB 级；
- [ ] 连续 20 Hz 运行 30 min：`GC.CollectionCount(2)` 无持续增长、`Process.PrivateMemorySize64` 平稳；
- [ ] 视觉矩阵逐状态对照：Oscilloscope 实时/暂停/清空/时间窗 2s·5s·10s/自动滚动开·关/双击恢复跟随/窗口缩放/跨屏 DPI；DataWaveform 实时/冻结/清空/回读叠加/自定义视图/窗口缩放——无残影、无漏清（`Clear(BackColor)` 整幅覆盖）；
- [ ] 尺寸缩小后再放大、最小化再还原，位图重建且旧位图已释放（`ChartCacheBitmap` 仅一个引用）。

---

### O3 派生色令牌化与 StudioTheme 别名收敛（P1）

#### 现状（证据）

- **混色散落**：`PaletteBuilder.Mix` 241 处（`UI/` 127 + `Controls/` 114）+ `ThemePalette.Mix` 6 处 = **247 处**；权重字面量 **79 种**（0.01–0.89，如 0.07 / 0.11 / 0.13 / 0.15 / 0.26 / 0.31 / 0.45 / 0.55 / 0.82 / 0.87 / 0.88 / 0.89 …）；`WithAlpha` 259 处。
- **同式重复**：如 `DataWaveSlaveFormSkin` 中 `SaveWaveformButton` / `SearchWaveformButton` / `ReadImagingButton` / `PauseButton` 每组三态各写 4–6 行 `Mix`；`SearchWaveformButton.BackActive` 与 `ReadImagingButton.BackActive` 同为 `Mix(StudioTheme.WarnRailTop, StudioTheme.ScopeChannelA, 0.11)`；`SetSlaveFormSkin`、`UpSlaveFormSkin` 另有各自一套按钮三态。
- **StudioTheme 别名**：74 个 `public static Color` 属性（`return ThemeManager.CurrentPalette.Xxx`）只对应 51 个不同令牌 → **23 个别名属性**：

  | 规范令牌 | 别名属性（同值） |
  |---|---|
  | `Surface` | `Surface`、`MasterSurfaceBottom`、`FirmwareCardBottom`、`CardBottom`、`ScopeCardBottom` |
  | `SurfaceRaised` | `SurfaceRaised`、`MasterSurfaceTop`、`FirmwareCardTop`、`CardTop`、`ScopeCardTop` |
  | `CardBorder` | `CardBorder`、`FirmwareBorder`、`ScopeBorder` |
  | `Hairline` | `Hairline`、`FirmwareDivider`、`ScopeHairline` |
  | `SurfaceInset` | `SurfaceInset`、`MasterInset`、`ScopeInset` |
  | `AccentPale` / `BackgroundBottom` / `BackgroundTop` / `ControlLine` / `CtaText` / `HairlineSoft` / `HeaderBack` / `TextMuted` / `TextTertiary` | 各 1 个别名：`FirmwareAccentPale`、`ScopeBackdrop`、`ScopeBase`、`MasterControlBorder`、`FirmwareButtonText`、`MasterHairlineSoft`、`ScopeHeader`、`MasterTextMuted`、`FirmwareTextTertiary` |

  代码中 `StudioTheme.<别名>` 引用 **55 处**（`ScopeCardTop` 24、`ScopeBorder` 7、`ScopeInset` 5、`MasterSurfaceTop` 4、`MasterHairlineSoft` 4、`MasterSurfaceBottom` 3、`FirmwareAccentPale` 2、`ScopeBase` 2、`MasterTextMuted` 2，其余 0–1 处）。
- 另有局部重复：`ThemePreviewCard.WithAlpha`（526 行）与 `StudioTheme.WithAlpha` 重复；`ThemePreviewCard` 与 `StudioTheme` 各自维护 alpha 叠加实现。

#### 目标

- 静态派生色有具名归属，同一 `(令牌A, 令牌B, 权重)` 组合只写一处；派生值随 `ThemePalette` 缓存，一套主题只算一次；
- `PaletteBuilder.Mix` 只用于动态插值/动画（如 `ChannelCardPanel.BlendColor`、渐变中间色）；
- `StudioTheme` 颜色属性 = 51 个语义令牌，别名清零。

#### 方案

- **S1 盘点和归并**：脚本按 `(A, B, weight)` 规范化统计 247 处 Mix 的重复组合，列出“出现 ≥2 次”和“语义可命名”的清单（预计 25–40 个派生令牌），命名遵循「组件 + 状态 + 部位」：
  - 按钮三态组：`ButtonPrimaryDefaults { Back, Hover, Active, Fore, ForeHover, ForeActive }`、`ButtonGhostDefaults`、`ButtonDangerDefaults`；
  - 胶囊状态：`BadgeSuccess { Back, Border, Fore }`、`BadgeWarning`、`BadgeDanger`、`BadgeIdle`；
  - 卡片/行：`CardHoverBorder`、`RowAlternateBack`、`RowLatestBack` 等。
- **S2 新增 `UI/ThemeDerived.cs`**（`internal static class ThemeDerived`）：
  - 内部 `sealed class DerivedColors` 持全部派生只读字段；
  - 以 `ConditionalWeakTable<ThemePalette, DerivedColors>` 缓存（键 = 色板实例，`ApplyTheme` 换色板即自动切换，旧色板回收时派生值随之回收）；**禁止** `static readonly` 单次计算；
  - 每个派生字段在构造函数内用与现状逐位相同的公式：`PaletteBuilder.Mix(A, B, w)`、`StudioTheme.WithAlpha(...)` 的等价实现（`DerivedColors` 内直接用 `Color` 计算，不依赖 `ThemeManager.CurrentPalette`，避免构造期递归）。
- **S3 逐 Skin 替换**：把静态派生调用替换为 `ThemeDerived.ButtonPrimaryDefaults.Back` 等；只被引用一次且无语义复用的 Mix 可留在调用点（计入阈值）。`OscilloscopeSlaveFormSkin`、`DataWaveSlaveFormSkin`、`SetSlaveFormSkin`、`MasterFormSkin` 优先。
- **S4 别名收敛**：删除 `StudioTheme` 23 个别名属性；55 处引用按上表改名（`MasterSurfaceTop`→`SurfaceRaised`、`ScopeCardTop`→`SurfaceRaised`、`ScopeBorder`→`CardBorder`、`ScopeBackdrop`→`BackgroundBottom` …）。注意 Oscilloscope 的 9 处 Designer 引用已在 O1 改为字面量，故 O3 依赖 O1 完成。
- **S5 文档**：`StudioTheme` 类头注释写明“51 个语义令牌是唯一取色入口；静态派生色进 `ThemeDerived`；`Mix` 只用于动态插值”。

#### 改动点

新增 `UI/ThemeDerived.cs`；修改 `UI/StudioTheme.cs`（删别名、加注释）、`UI/PaletteBuilder.cs`（注释）、各 `UI/*Skin.cs` 与 `Controls/*.cs` 的 `/Mix(` 调用点（主要为 DataWave/Oscilloscope/Set/Master/Up 的 Skin 与弹窗按钮类控件）。

#### 验收标准

- [ ] 迁移对照：四套主题 × 每个派生令牌，新实现 `ToArgb()` 与原 `Mix` 表达式计算结果 **逐位相等**（一次性对照脚本输出“全部相等”，结果附审计报告）；
- [ ] `grep "PaletteBuilder\.Mix(\|ThemePalette\.Mix("` 总量 ≤ 30，且剩余全部为动态插值/动画；
- [ ] `StudioTheme` 的 Color 属性数 = 51；23 个别名属性引用 = 0；
- [ ] 四主题下按钮三态、胶囊、卡片边框 hover、表格最新行高亮走查与现状无差异；
- [ ] `dotnet build -p:GenerateDocumentationFile=true` 0 警告。

---

### O4 字体与皮肤资源生命周期统一（P2）

#### 现状（证据）

- `StudioTheme.UiFont/NumericFont/MonoFont`（874–888 行）每次都 `new Font(family, size, style, unit)`，无缓存；Skin 中共 **42 处**调用（Set 28、Reset 6、Theme 5、Up 1、DataWave 1、Oscilloscope 1）；每次 `Apply()` 与 `RefreshTheme()` 重跑 `Style*` 又会新建一批 Font，被赋给控件的旧 Font 不会被自动 Dispose。
- `StudioTheme.NormalizeFont`/`NormalizeFonts`（892–918 行）在字体回退分支每次 `new Font("微软雅黑"…)`，`NormalizeFonts` 逐控件替换 `control.Font` 同样不释放旧对象。
- **Dispose 不齐**：8 个 Skin 中仅 5 个实现 `Dispose()`（Set、Up、Reset、Theme、Warn）；`MasterFormSkin`、`DataWaveSlaveFormSkin`、`OscilloscopeSlaveFormSkin` 无 `Dispose()`，且各自持有 `FontCache`（`GetScaledFont` 缓存的缩放字体）；5 个窗体调用了 `Skin.Dispose()`（Reset_SlaveForm.cs:212、Set_SlaveForm.cs:1640、Up_SlaveForm.cs:133、Warn_SlaveForm.cs:86、Theme_SlaveForm.cs:66），Master/DataWave/Oscilloscope 未调用。
- 现状每个子窗体通过 `ShowChildForm(() => new Xxx_SlaveForm(), …)`（Master_Form.cs:1310–1330）每次新建，反复开关会重复走一遍 Skin 构造与字体创建。
- 控件侧已有正确样板：`Oscilloscope.RebuildFonts()`（1507 行起）与 `DataWaveform.RebuildFonts()` 均“先建新、再释放旧”，本项不动。

#### 目标

- 相同 `(family, size, style, unit)` 的字体全进程只创建一次；换肤/缩放/回退不再产生新 Font 对象；
- 8 个 Skin 生命周期对称（`Dispose` 释放自身持有的资源）；子窗体关闭时 Skin 被释放；
- GDI 字体句柄数量在反复换肤/开关窗后保持平稳。

#### 方案

- **S1 共享字体缓存**：在 `StudioTheme` 内增加进程级缓存（`Dictionary<FontKey, Font>` + `lock`，UI 线程为主无需并发字典；`FontKey` 为 `(string family, float size, FontStyle style, GraphicsUnit unit)` 值类型）；`UiFont/NumericFont/MonoFont/NormalizeFont` 统一走 `GetOrCreateFont`；设上限（如 512）并在超限时输出一条【警告】日志（正常用量应 < 200）。`UiTypography.WindowTitleFont` 的静态缓存改为直接取共享缓存或保留（改后删除重复字段）。
- **S2 Skin 去重**：删除各 Skin 的 `FontCache` 与 `GetScaledFont`（Master/DataWave/Oscilloscope/Set/Up/Reset/Theme 内各自实现），统一改为「`baseFont` + 目标字号 → `StudioTheme.GetScaledFont(baseFont, size)`」（新增到共享缓存，按 `family|style|size|unit` 取）；`Skin` 的 `Dispose()` 只保留对 Tooltip 等自身资源的释放。
- **S3 Dispose 对齐**：`MasterFormSkin`、`DataWaveSlaveFormSkin`、`OscilloscopeSlaveFormSkin` 实现 `IDisposable`（退订 `HostForm.Resize`、释放 Tooltip 等）；`DataWave_SlaveForm`、`Oscilloscope_SlaveForm` 的 `FormClosed` 处理中调用 `Skin.Dispose()`；Master 走 `Environment.Exit(0)`，可不加（加了也无害）。
- **S4 度量脚本**：通过 `GetGuiResources(Process.GetCurrentProcess().Handle, 0)`（GDI 对象数）在“打开/关闭子窗体 5 轮 + 切换四主题 3 轮”前后采样。

#### 改动点

`UI/StudioTheme.cs`；8 个 `UI/*Skin.cs`（去 FontCache、改共享缓存、补 Dispose）；`Forms/DataWave_SlaveForm.cs`、`Forms/Oscilloscope_SlaveForm.cs`（Skin.Dispose）；`UI/UiTypography.cs`（可选简化）。

#### 验收标准

- [ ] `StudioTheme.UiFont/NumericFont/MonoFont/NormalizeFont` 底层全部命中共享缓存：稳态（字体键固定后）重复调用新增 `new Font` 次数 = 0（临时计数器验证，验收后移除）；
- [ ] 8/8 Skin 具备对称 `Dispose` 或被统一释放；反复开关 DataWave、Oscilloscope 各 5 次后 GDI 对象数回落至基线 ±5；
- [ ] 四套主题切换 3 轮后 GDI 对象数无持续增长；
- [ ] 界面字号、字形与现状一致（同 family/尺寸/样式/单位，走查 8 窗体）。

---

### O5 公共绘制助手统一（P2）

#### 现状（证据）

- `UI/RoundedPathBuilder.cs`（38 行，`Create(RectangleF, float)`）仅被 5 个文件使用：`WarnActionButton`、`WarnCardView`、`WarnMessageView`、`WarnRailView`、`WindowButton`。
- 另有 **16 个控件/视图**自行书写 `.AddArc(` 圆角路径：`ParamRowViews`（8 处）、`DataWaveform`、`UpPrimaryButton`、`UpFileSlotView`、`TrendSparkline`、`ThemePreviewCard`、`SideNav`、`ResetActionButton`、`OscilloscopeOverviewView`、`MeasurementDeckView`、`InstrumentToggle`、`InstrumentSegment`、`FormulaChainView`、`FirmwareProgressBar`、`UpSessionStats`、`UpTransferMetrics`。
- 其中 **6 个类定义私有圆角路径函数**：`DataWaveform.CreateRoundedPath`（198 行）、`FirmwareProgressBar.CreateRoundedPath`（136 行）、`InstrumentSegment.CreateRoundedPath`（162 行）、`InstrumentToggle.CreateRoundedPath`（166 行）、`OscilloscopeOverviewView.CreateRoundedPath`（243 行）、`MeasurementDeckView.CreateRoundRect`（209 行）。
- 局部重复：`ChannelCardPanel.BlendColor`（496 行）≈ `PaletteBuilder.Mix` 的 RGB 线性插值；`ThemePreviewCard.WithAlpha`（526 行）≈ `StudioTheme.WithAlpha`（692 行）。

#### 目标

- 圆角矩形路径只有一个实现（`RoundedPathBuilder`）；非圆角矩形的弧线（仪表弧、进度环、靶环、圆点）不在统一范围；
- 颜色插值/alpha 叠加只保留 `PaletteBuilder.Mix` / `StudioTheme.WithAlpha` 两个入口。

#### 方案

- **S1** 逐文件替换：把私有 `CreateRoundedPath/CreateRoundRect` 的调用改为 `using GraphicsPath path = RoundedPathBuilder.Create(bounds, radius);`（`Rectangle` 可隐式转 `RectangleF`；圆角半径 clamp 规则沿用 `RoundedPathBuilder` 现有实现，若个别控件有特殊半径钳制则作为参数或调用前计算）。替换一个、编译一次、走查该控件外观。
- **S2** `ChannelCardPanel.BlendColor(from, to, t)` 保留签名但内部改为 `PaletteBuilder.Mix(from, to, t)`（`Mix` 的取整/权重语义先比对，若舍入不同则直接删除改用 `Mix`，该函数为逐帧动画服务，属于动态插值，允许保留 `Mix` 调用）；删除 `ThemePreviewCard.WithAlpha`，改调 `StudioTheme.WithAlpha`。
- **S3 白名单**：`InstrumentSegment`、`FirmwareProgressBar`、`OscilloscopeOverviewView` 等文件里如果是弧形/环形而非圆角矩形，保留不动并在审计脚本白名单注明文件+行。

#### 改动点

上述 16 个控件文件中实际属于“圆角矩形”的部分；`Controls/ChannelCardPanel.cs`、`Controls/ThemePreviewCard.cs`。

#### 验收标准

- [ ] 私有 `CreateRoundedPath` / `CreateRoundRect` 定义 = 0；
- [ ] `.AddArc(` 仅出现在 `RoundedPathBuilder.cs` 与白名单（仪表弧/进度环等）；
- [ ] 8 窗体走查圆角无差异（圆角半径、抗锯齿、边线像素对照）；
- [ ] `dotnet build` 0 警告。

---

### O6 布局缩放内核统一与 FormAutoScaler 退役（P2）

#### 现状（证据）

**6 个 Skin 各自复制了同一套缩放机制**（`CaptureDesignBounds` / `ScaleChildren` / `GetScaledFont` / `FindRequired<T>` / `HandleHostResize` / `IsApplyingLayout` / `DesignDpiScale` / `DesignBounds`、`DesignFontSizes` 字典），且参数互不相同：

| Skin | 设计尺寸 | 缩放方式 | 钳位 | 备注 |
|---|---|---|---|---|
| `MasterFormSkin` | 1514×860×DPI | **X/Y 独立缩放**，字号与圆角取 `min(scaleX, scaleY)` | 0.62–1.6（X、Y 各自） | 宽屏铺满特性，不能改成纯等比（MasterFormSkin.cs:200–208） |
| `DataWaveSlaveFormSkin` | 1784×860×DPI | 等比 + 居中偏移 | 0.70–1.25 | 230–235 行 |
| `OscilloscopeSlaveFormSkin` | 1514×860×DPI | 等比 + 居中偏移 | **0.31**–1.30 | 202–208 行 |
| `SetSlaveFormSkin` | 1514×860（**不乘 DPI**） | 等比 | 0.62×DPI–1.0×DPI，字号 `scale/DPI` | 378–386 行，唯一不乘 `DesignDpiScale` 的实现 |
| `UpSlaveFormSkin` | 1200×920×DPI | 等比 | 0.80–1.25 | 329–334 行 |
| `ThemeSlaveFormSkin` | 840×640 | 等比，按屏幕工作区适配 | `ComputeLayoutScale` 自算 | 固定尺寸窗体 |
| `WarnSlaveFormSkin` | 720×480 | 等比，按屏幕工作区适配 | `ComputeLayoutScale` 自算 | 固定尺寸窗体 |
| `ResetSlaveFormSkin` | 946 设计宽 | `ApplyDesignBounds` 比例法 + **`FormAutoScaler.ApplyAutoScale(this, 0.62f)`**（Reset_SlaveForm.cs:52–53） | 0.62 | **两套缩放并存** |

- `Core/FormAutoScaler.cs`（346 行）代码引用仅 3 处：`Reset_SlaveForm.cs` 2 处（实例化 + `ApplyAutoScale`）与类定义自身；其余窗体已全部改为 Skin 内缩放。

#### 目标

- 把“抓取设计坐标 → 按比例还原 Bounds/字号 → 居中偏移 → 字体缩放 → Resize 防重入 → 清理”收敛为一个参数化助手 `UI/SkinLayoutEngine.cs`；
- 每个窗体只声明自己的参数（设计尺寸、钳位、等比/XY、偏移方式），行为与现状逐项一致；
- Reset 去掉双套缩放之一，删除 `Core/FormAutoScaler.cs`（选删方案时）。

#### 方案

- **S1 新增 `UI/SkinLayoutEngine.cs`**（`internal sealed class`，组合式，不强制继承）：构造入参：
  - `Form Host`、`float DesignWidth/DesignHeight`、`bool ScaleByDpi`、`ScaleAxes { Uniform, Independent }`、`float MinScale/MaxScale`（或 `Func<float,float,float>` 计算 scale）、`bool CenterOffset`；
  - 对外：`ApplyLayout()`（抓取首次调用时快照、计算 scale、还原控件）、`Font GetScaledFont(Font baseFont, float size)`（转调 `StudioTheme` 共享缓存）、`T FindRequired<T>(string name)`、`Dispose()`（退订 Resize）。
  - 内部沿用现有跳过规则：`WindowButton`、背景层不参与缩放；`HostForm.SuspendLayout/ResumeLayout`；`IsApplyingLayout` 防重入；`Chrome?.RelayoutButtons()` 收尾。
- **S2 迁移顺序**（先等比后特例，每迁一个窗体单独提交）：
  1. `DataWaveSlaveFormSkin`（0.70–1.25 + 居中偏移）→ 2. `OscilloscopeSlaveFormSkin`（0.31–1.30）→ 3. `SetSlaveFormSkin`（0.62×DPI–1.0×DPI，注意保留“设计值不乘 DPI”的原语义）→ 4. `UpSlaveFormSkin`（0.80–1.25）→ 5. `MasterFormSkin`（`Independent` 模式 + 装饰取 min + 半径重算逻辑留在 Skin）→ 6.（可选）`ThemeSlaveFormSkin`。
  2. 每个 Skin 迁移后删除自己的 `CaptureDesignBounds/ScaleChildren/GetScaledFont/FindRequired/HandleHostResize` 副本（`FindRequired` 移入 Engine 或保留为静态工具，二选一全项目统一）。
- **S3 Reset 收敛**：把 `AlignCardLayout` 的坐标法改为 Engine 等比缩放（参数：设计 946×?、钳位 0.62），移除 `FormAutoScaler` 调用；验证含串口失败弹窗、复位三阶段状态与 DPI 切换后删除 `Core/FormAutoScaler.cs`。风险顾虑大时可先只做 S1/S2，Reset 保持现状（本项允许部分完成）。
- **S4 明确不做**：`WarnSlaveFormSkin`（自算、步骤固定）与 `ThemeSlaveFormSkin` 的自算逻辑可不迁；不统一各窗体的钳位数值（保留每个窗体现有观感）。

#### 改动点

新增 `UI/SkinLayoutEngine.cs`；修改 5–6 个 `UI/*Skin.cs`；`Forms/Reset_SlaveForm.cs`（若 S3）；删除 `Core/FormAutoScaler.cs`（若 S3）；`LG_Production_System.csproj` 无需手改（SDK 隐式包含）。

#### 验收标准

- [ ] 每个迁移窗体：在 1366×768@100%、1920×1080@100%、1920×1080@125%、2560×1440@150%（可用系统缩放模拟）下与迁移前截图对照，控件位置差异 ≤ 1 px（舍入）或肉眼不可辨；
- [ ] `Master_Form` 在 21:9 宽屏仍铺满无两侧露底；`Oscilloscope_SlaveForm` 在小屏（钳位 0.31）仍完整显示；
- [ ] `Set_SlaveForm` 在 125%/150% DPI 下字号与控件比例与现状一致（不要“顺手统一”为乘 DPI）；
- [ ] 迁完后 `CaptureDesignBounds`/`ScaleChildren` 私有副本 = 0（`SkinLayoutEngine` 内 1 份）；`FindRequired` 副本 = 1 份（或统一保留在 Engine）；
- [ ] `FormAutoScaler` 引用 = 0 且文件已删（若 S3 执行）或保持 Reset 单处（若缓期）。

---

### O7 规范门禁、死代码清理与文档同步（P2）

#### 现状（证据）

- **死代码**：`StudioTheme.PaintBackdrop`（约 65 行）全仓库无调用——`HudBackdropView` 用的是自己的 `private static PaintBackdrop`；`Core/FormAutoScaler.cs` 仅 Reset 一处使用；`Forms/Console_SlaveForm.cs` + `Console_SlaveForm.Designer.cs` 在仓库中无任何实例化引用（csproj 仍编译）；`Theme_SlaveForm.{cs,Designer.cs,resx}` 放在项目根目录而非 `Forms/`。
- **文档过期**：
  - 根 `README.md` 引用不存在的文件：`FormAuto_Class.cs`（25、59 行）、`SerialPort_Class.cs`（57 行）、`Waveform_Decompress_Class.cs`（60 行）、`MasterWindowChrome.cs`（67 行）；
  - `CODE_STYLE.md` 第 9 章：436 行“构造函数只允许…`FormAutoScaler`…”、454 行“`Set_SlaveForm`、`Up_SlaveForm` 仍使用 `ApplyStudioTheme()`”（代码引用 0 处）、479 行“缩放仍由 `FormAutoScaler.ApplyAutoScale(this, 0)` 在 `Shown` 统一处理”（实际仅 Reset 一处）、501 行“避免复合控件被 `FormAutoScaler` 二次缩放错位”。
- **无自动门禁**：本方案 §1.2 与各优化项的全部数字均来自一次性手写盘点，后续没有机制阻止回退（例如新写的 Designer 里再塞 `StudioTheme.Xxx`）。

#### 目标

- 死代码删除；错误/过期文档与现状一致；新增一个零依赖的审计脚本，把本方案所有可静态判定的指标变成一条命令的 PASS/FAIL。

#### 方案

- **S1 死代码清理**：
  - 删除 `StudioTheme.PaintBackdrop` 及其 XML 注释；
  - 删除 `Forms/Console_SlaveForm.cs`、`Console_SlaveForm.Designer.cs` 及 resx（确认无 Designer/资源引用后与主分支维护者确认提交）；
  - `Theme_SlaveForm` 是否移入 `Forms/`：可选项（收益低、要同步命名空间与 resx 路径），建议不做或在独立提交中做；
  - `StudioTheme.cs` 内其余未使用私有成员一并清理（以 `-p:GenerateDocumentationFile=true` + IDE 引用计数核对）。
- **S2 文档同步**：
  - `README.md` 目录树按现有 84 个 `.cs` 文件与 `Core/` 实际文件名更新（`SerialPortOpener`、`WaveformDecompressor`、`HighPrecisionTimer`、`ConsoleHelper`、`FormAutoScaler` 若保留）；
  - `CODE_STYLE.md` 9.1/9.4：删除 `ApplyStudioTheme()` 与 `FormAutoScaler` 的现行性表述，改为“窗体构造只允许 `InitializeComponent()`、`Skin` 构造与 `Apply()`、`Skin.AttachBackdrop()`、必要的布局事件转发；缩放由 Skin/`SkinLayoutEngine` 负责”；
  - `Docs/UI设计规范/README.md`：在目录结构/规范索引中补入《主题与窗口外壳统一优化方案》《项目UI代码优化方案》及对应可行性分析（仅补条目，不改动既有规范正文）。
- **S3 新增审计脚本 `Tools/ui-audit.ps1`**（PowerShell 7，无第三方依赖；退出码非 0 表示失败）：

  | # | 指标 | 当前基线 | 目标 |
  |---|---|---:|---:|
  | 1 | Designer 内 `StudioTheme.` 代码调用（排除 `// = StudioTheme.` 注释） | 60 | 0 |
  | 2 | Designer 内 `Color.FromArgb` 无 `// = StudioTheme.` 注释的行 | 864 | 0 |
  | 3 | 运行期（Controls/UI/Forms 非 Designer）`Color.FromArgb` 白名单外 | 0 | 0 |
  | 4 | `StudioTheme.Shade(` | 0 | 0 |
  | 5 | `StudioTheme` Color 属性数 / 别名属性数 | 74 / 23 | 51 / 0 |
  | 6 | `PaletteBuilder.Mix(` + `ThemePalette.Mix(` 调用数 | 247 | ≤ 30（锁定实际值） |
  | 7 | `BuildChartCache` 内 `new Bitmap(` 出现位置 | 每帧 | 仅重建分支（出现次数 1） |
  | 8 | 私有 `CreateRoundedPath` / `CreateRoundRect` 定义 | 6 | 0 |
  | 9 | 无 `Dispose` 的 Skin 数 | 3 | 0 |
  | 10 | `FormAutoScaler` 代码引用 | 3 | 0（若 S3 执行） |
  | 11 | 编译 `dotnet build -p:GenerateDocumentationFile=true` | 0 错 0 警 | 0 错 0 警 |
  | 12 | 审计：Designer 着色属性未在对应 Skin 重绑的清单 | 待脚本产出 | 0 |

- **S4 落地约束**：在 `CODE_STYLE.md` 9 章末尾加一行“提交前运行 `pwsh Tools/ui-audit.ps1`，非 0 不提交”。

#### 改动点

新增 `Tools/ui-audit.ps1`；删除 `StudioTheme.PaintBackdrop`、`Console_SlaveForm.*`；修改 `README.md`、`CODE_STYLE.md`、`Docs/UI设计规范/README.md`。

#### 验收标准

- [ ] `pwsh Tools/ui-audit.ps1` 在最终状态全 PASS，且脚本自身在其基线快照上能复现本表“当前基线”列；
- [ ] 死代码删除后 `dotnet build` 0 警告；
- [ ] `README.md` 内不再出现不存在的源文件名；`CODE_STYLE.md` 不再出现 `ApplyStudioTheme`；9.4 的缩放描述与代码一致。

---

## 4. 落地顺序与依赖

| 阶段 | 内容 | 预估 | 前置 | 回退粒度 |
|---|---|---|---|---|
| 阶段 1 | **O1** 主题刷新闭环（P0 缺陷） | 2.5–3.5 天 | 先把工作区 v1.1 改动提交为基线（`git commit`） | 按窗体提交，可单窗回退 |
| 阶段 2 | **O2** 波形缓存复用与零大对象重绘 | 1.5–2 天 | 无（可与阶段 1 并行，文件不重叠） | 按控件提交 |
| 阶段 3 | **O3** 派生色令牌化 + 别名收敛 | 2–3 天 | 阶段 1 完成（Designer 中 `ScopeCardTop` 等已改字面量） | 按 Skin/派生令牌分组提交 |
| 阶段 4 | **O4 + O5 + O7** 字体/资源、绘制助手、清理与门禁 | 2.5–4 天 | 阶段 1 完成（Designer 注释已规范） | 按项提交 |
| 阶段 5 | **O6** 布局缩放统一（回归面最大，放最后，允许缓期） | 2.5–3.5 天 | 阶段 1–4 完成 | 按窗体提交 |

**关键路径**：阶段 1 → 阶段 3 → 阶段 4；阶段 2 独立；阶段 5 最后且可整体缓期（-2.5～-3.5 天）。
**最小可用集**（若只有 1 天）：只做 O1 中「`ThemedWindow.BackColor` + DataWave/Master/Oscilloscope/Up 四窗体 `RefreshTheme()` 补绑」——修复最直观的换肤缺陷（约 0.5–1 天）。

---

## 5. 验收总表

**编译与静态门禁**

- [ ] `dotnet build LG_Production_System.slnx -nologo -p:GenerateDocumentationFile=true` → 0 错误、0 警告；
- [ ] `pwsh Tools/ui-audit.ps1` 全 PASS（12 项指标，见 O7 S3 表）。

**主题**

- [ ] 四套主题 × 8 窗体热切换，无旧主题残留；重点：DataWave 六张卡片与波形画布底色、Master 数码管与三张读数卡、Oscilloscope 画布底色、Up 面板；
- [ ] 连续“默认 → 午夜蓝 → 琥珀暖光 → 石墨高对比 → 默认”两轮无色相漂移；
- [ ] 各窗体 `RefreshTheme()` 只重绑颜色，不重置业务状态（进行中的采样/升级/提示态保持）。

**绘制与性能**

- [ ] Oscilloscope / DataWaveform 稳态 `BuildChartCache()` 托管分配 < 64 KB/帧（优化前 2.0–2.2 MB/帧）；
- [ ] 20 Hz 连续 30 min：Gen2 次数与私有字节平稳；
- [ ] 状态矩阵（实时/暂停/清空/时间窗/自动滚动/缩放/DPI/冻结/回读叠加）截图对照无残影。

**资源**

- [ ] 开关 DataWave、Oscilloscope 各 5 次 + 切换主题 3 轮后，GDI 对象数回落基线 ±5；
- [ ] 8/8 Skin 具备对称释放路径。

**布局（仅当 O6 实施）**

- [ ] 1366×768@100%、1920×1080@100%/125%、2560×1440@150% 对照通过；主窗体宽屏仍铺满；Oscilloscope 小屏 0.31 钳位仍有效。

**功能回归**（所有阶段共用）

- [ ] 主窗体三路采样、数码管、趋势带、链路遥测；CMOS 波形连接/暂停/保存/搜索/成像参数；偏移值波形采集/记录/清空/保存；参数设置读写；固件升级握手/传输/完成；波特率复位；提示窗三路关闭；主题窗切换——行为与现状一致。

---

## 6. 不做清单

1. 不引入 MVVM、依赖注入、第三方 UI/主题框架；不重写 AntdUI 控件；不新增 NuGet 包。
2. 不把 `Forms/*.cs` 业务代码（7,735 行）迁入 UI 层；不拆业务窗体；不对 >800 行的大类做一次性拆分（仅在触碰某方法时可按 partial 加文件，不搬逻辑、不改行为）。
3. 不修改 51 个语义令牌的色值与含义，不新增主题；不改变“深色”体系。
4. 不删除 Designer 全部颜色（方案 B 暂缓，见可行性分析 §6）；不改 `WarnSlaveFormSkin`/`ThemeSlaveFormSkin` 的固定尺寸自算缩放。
5. 不建设自动 UI 截图回归平台；验收以人工作战矩阵 + 审计脚本为准。
6. 不改 `DataGridView` 记录表逻辑、不改 `WaveformDecompressor` / 串口 / 协议 / 定时器周期。

---

## 7. 关联文档

- 《主题与窗口外壳统一优化方案｜LG Production System》（`Docs/UI设计规范/规范文档/`）
- 《项目UI代码优化方案 可行性分析｜LG Production System》（`Docs/UI设计规范/规范文档/`）
- `CODE_STYLE.md` 第 9 章（界面与交互）
- 《主题配色窗体 UI 设计规范｜LG Production System》等 7 份窗体规范