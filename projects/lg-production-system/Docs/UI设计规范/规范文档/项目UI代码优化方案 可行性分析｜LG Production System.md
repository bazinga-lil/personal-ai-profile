# 项目UI代码优化方案 可行性分析｜LG Production System

> 分析对象：`Docs/UI设计规范/规范文档/项目UI代码优化方案｜LG Production System.md`（状态：v1.0 方案定稿）
> 分析日期：2026-12-19
> 核对依据：① 方案与当前工作区源码逐项比对（`UI/` 20 文件、`Controls/` 39 文件、9 个 Designer、`Core/FormAutoScaler.cs`）；② 本机实测 `dotnet build LG_Production_System.slnx -nologo -p:GenerateDocumentationFile=true` 通过（0 错误 0 警告）；③ PowerShell 正则在读文件统计（行数、色号、混色、字体、路径、缩放参数等）；④ 与《主题与窗口外壳统一优化方案 v1.1》（已落地于工作区）的能力边界对照。

---

## 0. 结论摘要

**总体可行，建议实施；但必须按“先提交基线 → O1 → O2/O3 → O4+O5+O7 → O6（可缓期）”的顺序分阶段做，不能把 O6 与 O1–O3 打包并行。**

| 优化项 | 结论 | 一句话依据 |
|---|---|---|
| O1 主题刷新闭环 | **可行，P0，立即做** | 缺陷与违规均有确凿静态证据（4 窗体 Designer 色未重绑、60 处 Designer `StudioTheme.*`、基类 BackColor 不刷新）；改动是“补赋值 + 改字面量”，不改结构、不改契约 |
| O2 波形缓存复用 | **可行，收益明确** | 两个控件均已有 `Clear(BackColor)` 全幅清屏与 `ChartCacheBitmap` 字段，只需把 `new Bitmap` 移入尺寸判断分支；风险集中在渲染残留，可逐状态截图验收 |
| O3 派生色令牌 + 别名收敛 | **可行** | 编译期可校验；247 处 `Mix`、79 种权重需先做一次归并审计再替换；别名 55 处引用改名机械；依赖 O1（Designer 中别名引用先改字面量） |
| O4 字体与资源生命周期 | **可行，低风险** | 共享字体缓存有 `UiTypography.WindowTitleFont` 的现成先例；补齐 3 个 Skin 的 `Dispose` |
| O5 公共绘制助手 | **可行，低风险** | `RoundedPathBuilder` 已在 5 个 Warn/窗口按钮文件中验证；替换 6 份私有圆角函数；弧形类保留白名单 |
| O6 布局缩放统一 | **有条件可行，建议最后做（可缓期）** | 6 个 Skin 的缩放参数互不相同（Master 为 X/Y 独立、Oscilloscope 下限 0.31、Set 不乘 DPI），必须逐项照抄参数；回归面 6 窗体 × 多分辨率/DPI，纯可维护性收益，无缺陷/性能收益 |
| O7 门禁、死代码、文档 | **可行，低风险** | 纯删死代码、改文档、加一个零依赖 PowerShell 审计脚本 |

**前置条件（必须满足后才能开工）**：当前工作区有 **75 项未提交改动**（`git status --short`：66 修改 / 2 删除 / 7 新增，属于 v1.1 主题与窗口外壳落地：`ThemedWindow`、`WindowChrome`、`ThemeCatalog`、`PaletteBuilder` 等），HEAD 仍停在 `935e713`（2026-12-19 09:49）。若直接在其上叠加优化提交，回滚时会与 v1.1 混在一起。**先提交 v1.1（或打 tag）作为本方案的基线提交**，再开始阶段 1。

---

## 1. 分析范围与基线事实

### 1.1 基线规模（实测）

| 区域 | 文件数 | 行数 |
|---|---:|---:|
| `UI/` 合计 | 20 | 8,836 |
| ├ 主题内核（StudioTheme / ThemeManager / ThemePalette / PaletteBuilder / ThemeCatalog） | 5 | 1,815 |
| ├ Skin（8 个 `*Skin.cs`） | 8 | 5,752 |
| ├ 窗口外壳（ThemedWindow / WindowChrome / WindowChromeMetrics） | 3 | 789 |
| └ 公共助手（RoundedPathBuilder / TrackedTextPainter / UiTypography / WarnToneSpec） | 4 | 480 |
| `Controls/` | 39 | 14,620 |
| `Forms/*.Designer.cs`（8 个）+ `Theme_SlaveForm.Designer.cs` | 9 | 7,056 |
| `Core/FormAutoScaler.cs` | 1 | 346 |
| **UI 优化范围合计** | **69** | **30,858** |
| 对照：Forms 业务代码（不在范围） | 9 | 7,735 |

其他基线：`.cs` 文件总数 84（含 `Properties/Resources.Designer.cs` 63 行、`Program.cs` 等）；工程 `LG_Production_System.slnx` + `LG_Production_System.csproj`（.NET 10 WinForms，AntdUI 2.4.19）。

### 1.2 核验方法说明

- 行数：`Get-Content` 逐文件计数（本机实测）。
- 色号/混色/别名/字体/圆角/缩放参数：PowerShell 正则在 `bin/obj` 之外的全部 `.cs` 上统计；对同一指标出现口径差异时（例如“StudioTheme 代码行”与“行尾注释”混在同一直线上），已按“排除 `// = StudioTheme.` 注释”二次过滤后取真实调用数。
- 行为判定（切主题是否重绑）：以“Designer 中给某控件属性赋值了默认主题色，而对应 `*Skin.cs` 全文没有对该控件的该属性赋值，且 `RefreshTheme()` 也未间接调用会设置它的方法”为未覆盖判定；对 Reset/Warn/Theme 等有状态机重刷的窗体只判“部分/是”，不做绝对断言，列入 O1 的审计脚本核对范围。

---

## 2. 事实核验（证据表）

| 编号 | 事实 | 证据（位置 / 统计） |
|---|---|---|
| F1 | DataWave 的 6 张卡片与波形画布底色不跟随主题切换 | `DataWave_SlaveForm.Designer.cs:237-239`（`PanelLinkCard.Back/BackColor = Color.FromArgb(14, 23, 32)`、`BorderColor = (30, 46, 56)`）、`:763-765`（`PanelChartCard` 同值）；`DataWaveSlaveFormSkin.cs` 仅对 6 张卡赋值 `Radius`（245–250 行），全文无这些卡的 `Back/BackColor/BorderColor` 赋值；`WaveformView.BackColor = (13, 21, 29)` 见 Designer:893，Skin 未设置 |
| F2 | Master 数码管与三张读数卡不跟随 | `Master_Form.Designer.cs:148-149`：`LedDisplayA.OffColor = (28,40,51)`、`OnColor = (58,224,207)`（B/C 同理）；`MasterFormSkin.cs` 全文 0 处 `LedDisplay` 引用；Designer 共 242 处 `Color.FromArgb`，Skin 颜色赋值 38 处（集中在页头/状态胶囊/遥测/归零按钮） |
| F3 | Oscilloscope 画布底色不跟随 | `Oscilloscope_SlaveForm.Designer.cs:284`：`OscilloscopeView.BackColor = Color.FromArgb(14, 23, 32)`；`Oscilloscope.cs:702` `graphics.Clear(BackColor)` 直接使用该属性；`OscilloscopeSlaveFormSkin.cs` 未设置 `OscilloscopeView.BackColor` |
| F4 | Designer 违反 CODE_STYLE 9.1 | 真实 `StudioTheme.*` 代码调用 **60 处**：`Set_SlaveForm.Designer.cs` 51 处（如 116 行 `Font = StudioTheme.UiFont(7.5F, FontStyle.Regular)`、130 行 `AddHairline(this, 0, 63, 1514, StudioTheme.Hairline)`）、`Oscilloscope_SlaveForm.Designer.cs` 9 处（如 449 行 `this.ChannelViewA.BackColor = StudioTheme.ScopeCardTop;`）；另有 5 处 `// = StudioTheme.` 注释（Oscilloscope 1、Warn 4）。对照 `CODE_STYLE.md:452` 明文禁止 |
| F5 | Designer 硬编码色几乎无规范注释 | 9 个 Designer 共 869 处 `Color.FromArgb`（Master 242、DataWave 205、Up 165、Oscilloscope 129、Reset 64、Set 40、Theme 17、Warn 6、Console 1），其中仅 5 处带 `// = StudioTheme.` 注释（864 处未标注），对照 `CODE_STYLE.md:447` 要求 |
| F6 | 基类窗体 BackColor 不随主题刷新 | `ThemedWindow.cs:42` 构造时 `BackColor = StudioTheme.BackgroundBottom;`；`:105-115` `HandleThemeChanged` 只调 `Chrome.RefreshFrame()` → `RefreshThemeVisuals()` → `Invalidate(true)`，未更新 `BackColor` |
| F7 | 各窗体热切换覆盖差异 | 是：Set（`StyleHeader/StyleCards/StyleLinkCard/StyleVerifyCard/StyleParameterRows/StyleStatusBar` 全跑）、Theme（全量）、Warn（自绘控件拉令牌 + `Invalidate(true)`）；部分：Reset（`RefreshTheme()` 重设页头/结果/容器/页脚并 `SetState(当前阶段)`，静态卡片色未逐一确认）；否：Master、DataWave、Oscilloscope、Up |
| F8 | Oscilloscope 每帧分配整幅位图与数组 | `Oscilloscope.cs:699` `new Bitmap(Width, Height, Format32bppPArgb)`，`:771` Dispose 旧图；`:716-718` `GetRange` ×3（`:1677` 每次返回新数组）；设计尺寸 `OscilloscopeView.Size = 1014×536`（Designer）→ 2.07 MB/帧；触发链：`Oscilloscope_SlaveForm.cs:550-570`（50 ms 定时器）→ `DataGridView_Calculate()`（397 行）→ `:419` `AddDataPoints` → `Oscilloscope.cs:556` `InvalidateChart()` |
| F9 | Oscilloscope 概览每 100 ms 分配 6 个数组 | `Oscilloscope_SlaveForm.cs:443-449`（`TelemetryRefreshDivider >= 2` → `UpdateOverview()`）；`Oscilloscope.cs:589-594` 每次 `new double[320]` ×6 |
| F10 | DataWaveform 每帧分配整幅位图 | `DataWaveform.cs:778` `new Bitmap(...)`，`:848` Dispose 旧图；设计尺寸 1056×536 → 2.16 MB/帧；入口 `DataWave_SlaveForm.cs:768` `WaveformView.SetData(pixels, thresholds)` → `:606` `InvalidateChart()` |
| F11 | 混色调用散落 | `PaletteBuilder.Mix(` 241 处（UI 127 + Controls 114）+ `ThemePalette.Mix(` 6 处 = 247 处；权重字面量 79 种；`WithAlpha(` 259 处；示例同式重复：DataWave 的 `SearchWaveformButton.BackActive` 与 `ReadImagingButton.BackActive` 均为 `Mix(StudioTheme.WarnRailTop, StudioTheme.ScopeChannelA, 0.11)` |
| F12 | StudioTheme 23 个别名属性 | `StudioTheme.cs` 中 74 个 `public static Color` 转发到 `ThemeManager.CurrentPalette.*`，去重后仅 51 个字段；分组：`Surface`×5、`SurfaceRaised`×5、`CardBorder`×3、`Hairline`×3、`SurfaceInset`×3，另 9 组×2；代码中 `StudioTheme.<别名>` 引用 55 处（`ScopeCardTop` 24、`ScopeBorder` 7、`ScopeInset` 5、`MasterSurfaceTop` 4、`MasterHairlineSoft` 4 等） |
| F13 | 字体直建与 Dispose 不齐 | `StudioTheme.cs:874-888` 三个字体方法每次 `new Font(...)`；Skin 中 42 处调用（Set 28、Reset 6、Theme 5、Up 1、DataWave 1、Oscilloscope 1）；`:892-918` `NormalizeFont` 回退分支每次 `new Font`；8 个 Skin 中 5 个有 `Dispose()`（Set/Up/Reset/Theme/Warn），Master/DataWave/Oscilloscope 无；5 个窗体调用 `Skin.Dispose()`（Reset:212、Set:1640、Up:133、Warn:86、Theme:66） |
| F14 | 圆角路径与小工具重复 | `RoundedPathBuilder` 仅被 5 个文件引用（WarnActionButton、WarnCardView、WarnMessageView、WarnRailView、WindowButton）；16 个控件/视图含手写 `.AddArc(`；6 处私有圆角函数（DataWaveform:198、FirmwareProgressBar:136、InstrumentSegment:162、InstrumentToggle:166、OscilloscopeOverviewView:243、MeasurementDeckView:209）；`ChannelCardPanel.BlendColor:496`、`ThemePreviewCard.WithAlpha:526` 与公共实现重复 |
| F15 | 缩放 6 套副本 + 参数不一致 | `CaptureDesignBounds/ScaleChildren` 在 Master、DataWave、Oscilloscope、Set、Up、Theme 6 个 Skin 重复；Master X/Y 独立 0.62–1.6；DataWave 0.70–1.25；Oscilloscope 0.31–1.30；Up 0.80–1.25；Set 0.62×DPI–1.0×DPI（设计值不乘 DPI）；Reset 用 `ApplyDesignBounds` + `FormAutoScaler.ApplyAutoScale(this, 0.62f)`（`Reset_SlaveForm.cs:52-53`）两套并存；`FormAutoScaler` 代码引用 3 处（Reset 2 + 类自身、346 行） |
| F16 | 死代码与过期文档 | `StudioTheme.PaintBackdrop` 无调用（`HudBackdropView` 是自成一套的 private 方法）；`Console_SlaveForm` 无外部引用（`Select-String "Console_SlaveForm"` 仅命中自身 2 文件与 csproj）；`Theme_SlaveForm.*` 位于项目根；`README.md` 行 25/57/59/60/67 引用不存在的 `FormAuto_Class.cs`、`SerialPort_Class.cs`、`Waveform_Decompress_Class.cs`、`MasterWindowChrome.cs`；`CODE_STYLE.md` 436/454/479/501 行仍写 `ApplyStudioTheme()`（代码引用 0）、`FormAutoScaler` 为通用缩放（实际仅 Reset） |

---

## 3. 逐项可行性与风险评估

### O1 主题刷新闭环与 Designer 规范整改

| 维度 | 结论 |
|---|---|
| 技术可行性 | **高**。全部是现有属性赋值/字面量替换，不新增类型、不改控件树、不改 `RefreshTheme()` 契约（`ThemedWindow.cs:105-115` 已统一调度 8 个 Skin） |
| 证据充分度 | **高**。4 个缺口窗体的代表性控件均已在 F1–F3、F7 核实到“Designer 有、Skin 无”；Reset 的“部分覆盖”留到审计脚本逐控件核对 |
| 前置依赖 | 无（阶段 1）；需要 Windows 设计器（Visual Studio）做一次 `Set_SlaveForm` / `Oscilloscope_SlaveForm` / `Warn_SlaveForm` 的打开-保存往返验证（如果本机不可用，至少保证 `InitializeComponent` 只含字面量与静态方法调用） |
| 主要风险 | ① 漏绑某个控件 → 换肤残留（中）；② Designer 手改被设计器保存覆盖（低）；③ 默认色板值抄错导致设计期预览与默认主题不一致（低） |
| 缓解 | ① O7 审计脚本输出“Designer 着色属性 → 对应 Skin 是否赋值”清单，目标 0；② 按 `CODE_STYLE.md:447` 只写常量 + 行尾注释，改完做一次往返保存；③ 注释与字面量由脚本按 `ThemeCatalog` 默认色板配对生成、人工复核 |
| 工作量 | 2.5–3.5 天：S1（60 处替换 + 869 处注释）= 0.7–1 天；S2（4 窗体补绑 + Reset 核对）= 1.3–1.8 天；S3 基类 1 行 = 0.05 天；S4 审计与四主题走查 = 0.5–0.7 天 |
| 回退 | 按窗体分提交；任一窗体回归即回退该窗体提交，不影响其他 |
| 判断 | **可行，P0 立即实施**。若工期只允许 1 天，先做“S3 + DataWave/Master/Oscilloscope/Up 四窗体的核心卡片与画布补绑”，收益最直观 |

### O2 波形控件整图缓存复用与零大对象重绘

| 维度 | 结论 |
|---|---|
| 技术可行性 | **高**。`BuildChartCache()` 已“向位图写 → 整幅 `Clear(BackColor)` → 全量绘制”，复用位图只需把 `new Bitmap` 移入 `ChartCacheBitmap == null || 尺寸不符` 分支，并删除末尾 `Dispose + 赋值`；`EnsureChartCache()` 已有尺寸判断；`Dispose(bool)` 已有释放（Oscilloscope:1605、DataWaveform:1487）。`GetRange`→复写缓冲、`6×double[320]`→复用字段均为局部改动 |
| 线程安全 | 绘制与 `UpdateOverview` 均在 UI 线程；`BuildChartCache()` 中 `DataLock` 内完成快照拷贝的既有约束不变（复用缓冲仍在该锁内拷贝）；无跨线程访问新风险 |
| 主要风险 | ① 复用后出现残影/漏清（低，`Clear(BackColor)` 整幅覆盖）；② 尺寸变化时忘记释放旧位图（低，重建分支强制 `Dispose`）；③ 复用通道缓冲被 hover/重绘逻辑异步引用（低，`RenderChannel1/2/3` 只在 UI 线程的绘制与 hover 方法内使用） |
| 缓解 | 逐状态截图对照（实时/暂停/清空/时间窗切换/自动滚动/冻结/回读叠加/窗口缩放/跨屏 DPI）；尺寸缩小再放大与最小化还原专项检查；按控件分提交 |
| 收益量化 | Oscilloscope 20 Hz 稳态：2.07 MB×20 ≈ **41 MB/s** 位图分配 → 0；`GetRange` 3×（≤500×8 B）×20 ≈ 0.24 MB/s → 0；概览 6×320×8 B×10 ≈ 0.15 MB/s → 0。DataWaveform：2.16 MB/帧 → 0。以上为上限估算（取决于 WM_PAINT 合并率），以 `GC.GetAllocatedBytesForCurrentThread()` 实测为准 |
| 验证方法 | 临时在 `BuildChartCache()` 内用 `GC.GetAllocatedBytesForCurrentThread()` 差值 + `GC.CollectionCount(2)` 打印【诊断】日志（验收后移除）；连续 20 Hz 30 min 长跑；`Process.PrivateMemorySize64` 采样 |
| 工作量 | 1.5–2 天：Oscilloscope 缓存 + 快照缓冲 0.6–0.8 天、概览缓冲 0.3 天、DataWaveform 0.3 天、测量与走查 0.3–0.6 天 |
| 判断 | **可行，P1**。与 O1/O3 文件基本不重叠，可与阶段 1 并行 |

### O3 派生色令牌化与 StudioTheme 别名收敛

| 维度 | 结论 |
|---|---|
| 技术可行性 | **高**（编译期可检）。派生值逐位相等可通过一次性对照脚本验证；别名删除后 55 处引用由编译器兜底 |
| 主要难点 | ① 247 处 Mix 的“归并归类”是人工判断：79 种权重中只有出现 ≥2 次或有明确组件语义的（预计 25–40 个）值得升为 `ThemeDerived` 字段，其余一次性权重保留在调用点（或降为局部变量），不可为凑指标硬合并；② 派生表缓存必须**绑定 `ThemePalette` 实例**（`ConditionalWeakTable<ThemePalette, DerivedColors>` 或放 `ThemePalette` 构造期预计算），严禁 `static` 只算一次，否则二次切换主题会取到旧值 |
| 前置依赖 | **依赖 O1**：`Oscilloscope_SlaveForm.Designer.cs` 中 9 处 `StudioTheme.ScopeCardTop` 必须先在 O1 改为字面量，否则删除 `ScopeCardTop` 别名会编译失败；`ThemePreviewCard` 等控件引用 `StudioTheme.WithAlpha` 的保留不动 |
| 主要风险 | 派生公式抄错（如 `Mix(A,B,w)` 的参数顺序/取整方式与 `WithAlpha` 不一致）→ 视觉色差；缓解：对照表逐主题逐字段比较 `ToArgb()`，任何不等即阻断 |
| 验证方法 | 迁移前后各用一个一次性 C# 对照程序/脚本，对 4 套主题输出 `令牌名 → 原表达式 RGB → 新令牌 RGB`，要求 100% 相等；四主题走查按钮三态与胶囊 |
| 工作量 | 2–3 天：Mix 组合审计与归类 0.5 天、`ThemeDerived` 实现 0.5–1 天、逐 Skin/控件替换 0.6–0.9 天、别名改名 0.3 天、对照验证 0.3–0.5 天 |
| 判断 | **可行，P1**。排在阶段 3，依赖 O1 |

### O4 字体与皮肤资源生命周期统一

| 维度 | 结论 |
|---|---|
| 技术可行性 | **高**。`UiTypography.WindowTitleFont`（`UiTypography.cs:34-48`）已有“静态缓存字体”先例；`StudioTheme.GetScaledFont` 可沿用现有 Skin 的 `family|style|size|unit` 键算法（`MasterFormSkin.GetScaledFont` 与此一致） |
| 缓存边界 | 字体键只与字体族/字号/字重/单位相关，与色板无关 → 缓存为进程级单例，`ApplyTheme` 不需要清空；键空间有限（每窗体字号档约 8–15 个，8 窗体合计应 < 200，设 512 上限并超限打【警告】日志） |
| 主要风险 | 共享缓存把“已释放的字体”再次返回；防止办法：缓存中的 Font 只由缓存持有，调用方不得 `Dispose`（`GetScaledFont` 返回给控件赋值时控件不负责释放；控件侧现有的 `RebuildFonts`/`DataWaveform.RebuildFonts` 自建字体不经过共享缓存，保持现状，互不干扰） |
| 次要风险 | `NormalizeFonts` 改为共享字体后，被替换的旧控件字体不释放是现状行为（本来也不释放），不做扩大化 |
| 验证方法 | 临时给共享缓存加 `new Font` 计数日志：稳态下重复调用增量 = 0；`GetGuiResources(process, 0)` 在“开关子窗体 5 轮 + 切主题 3 轮”前后采样，增量 ≤ 5；8 窗体目检字号无变化 |
| 工作量 | 1–1.5 天（共享缓存 0.3–0.4 天、Skin 去 FontCache 与替换 0.3–0.5 天、Dispose 对齐 0.2 天、测量 0.2–0.4 天） |
| 判断 | **可行，P2** |

### O5 公共绘制助手统一

| 维度 | 结论 |
|---|---|
| 技术可行性 | **高**。`RoundedPathBuilder.Create(RectangleF bounds, float radius)` 的签名可直接接受 `Rectangle`（隐式转换）；在 5 个 Warn/窗口按钮文件中已稳定使用 |
| 边界 | 16 个含 `.AddArc(` 的文件中，部分弧线是仪表弧形/进度环/圆形指示而非圆角矩形，必须逐文件判断并保留（白名单写进审计脚本）；`ParamRowViews` 的 8 处 AddArc 需确认是 2 个圆角矩形还是更多形状，逐处替换 |
| 主要风险 | 半径 clamp 规则差异导致个别控件圆角大小变 1–2 px；缓解：替换前比对 `RoundedPathBuilder.Create` 的 clamp 逻辑（`radius = min(radius, min(w,h)/2)` 类），特殊值调用前先算好；逐个控件走查 |
| 重复小工具 | `ChannelCardPanel.BlendColor` 是逐帧动画颜色插值，内部可直接调 `PaletteBuilder.Mix`（需先确认后者按 `double` 权重、逐通道 `Math.Round`，与原 `MathF.Round` 在 .5 边界可能 1 差值，视觉不可辨）；`ThemePreviewCard.WithAlpha` 直接删，改调 `StudioTheme.WithAlpha` |
| 工作量 | 0.5–1 天（逐文件替换 + 编译 + 走查） |
| 判断 | **可行，P2** |

### O6 布局缩放内核统一与 FormAutoScaler 退役

| 维度 | 结论 |
|---|---|
| 技术可行性 | **有条件可行**。抽象本身不难（`CaptureDesignBounds`/`ScaleChildren`/`GetScaledFont`/`FindRequired`/`HandleHostResize` 在 6 个 Skin 中高度同构），难的是**行为等价** |
| 必须保留的差异（不可“顺手统一”） | ① `MasterFormSkin` 为 X/Y 独立缩放（`MasterFormSkin.cs:200-208`），字号/圆角取 `min(scaleX, scaleY)`，宽屏铺满依赖它；② `OscilloscopeSlaveFormSkin` 下限 **0.31**（`:208`），是小屏可用性的关键；③ `SetSlaveFormSkin` 设计尺寸**不乘 DPI**（`:378-386`，`fontScale = scale / DesignDpiScale`），若按其他窗体那样乘 DPI 会改变 125%/150% 下的实际显示；④ `DataWaveSlaveFormSkin` 0.70–1.25 + 居中偏移；⑤ `UpSlaveFormSkin` 0.80–1.25；⑥ 各 Skin 的根层跳过列表不同（`Backdrop`、`WindowButton`、`PageHeader` 特殊处理）需参数化保留 |
| Reset 的处置 | Reset 目前是 `ApplyDesignBounds` 比例法 + `FormAutoScaler.ApplyAutoScale(this, 0.62f)` 双套并存（`Reset_SlaveForm.cs:52-53`）。删除 `FormAutoScaler` 需先把 Reset 迁到 Engine 并验证含弹窗路径（`Reset_SlaveForm.cs:115/134/180` 三处 `Warn_SlaveForm`）与 DPI 行为；**只做 S1/S2（其余 5–6 窗体）、保留 Reset 现状也是可接受的降级交付** |
| 回归成本 | 6 窗体 × 3 分辨率（1366×768、1920×1080、2560×1440）× 3 DPI 档（100%/125%/150%）≈ 54 个目检组合，估计 0.8–1.2 天；无法自动化（本机无 UI 测试平台，不建议为此搭框架），用“同尺寸迁移前后 Bounds 数值对照（允许 ±1 px 舍入）+ 截图对照”控制 |
| 主要风险 | 参数抄错或跳过列表漏项导致控件错位/重叠（中）；缓解：逐窗体迁移、逐窗体提交、迁移前后同尺寸跑一次控件 Bounds 日志对比（临时诊断），确认一致后再删旧副本 |
| 收益 | 收敛约 600–800 行重复代码到 1 个约 250–300 行的 `SkinLayoutEngine`；属可维护性收益，**无缺陷修复与性能收益** |
| 工作量 | 2.5–3.5 天（Engine 0.8–1 天、4 个等比 Skin 迁移 0.8–1.2 天、Master 0.4–0.5 天、Reset 与删 FormAutoScaler 0.3–0.4 天、矩阵验收 0.8–1.2 天）；若 Reset 保持现状可省 0.3–0.5 天 |
| 判断 | **有条件可行，放最后，可整体缓期**；若时间紧可只写“保留现状 + 补文档” |

### O7 规范门禁、死代码清理与文档同步

| 维度 | 结论 |
|---|---|
| 技术可行性 | **高**。`Tools/ui-audit.ps1` 只依赖 PowerShell 7（本机已是 7.6.4）与 `dotnet build`；12 项指标全部可用正则/文件存在性/构建结果判定 |
| 主要风险 | 审计脚本误报（如白名单变更）→ 指标 12（Designer 着色属性覆盖）需要解析控件名+属性名，遇继承属性（`ForeColor` vs `BackColor` 等）可能漏判，脚本按“控件名出现且属性名出现在同行或邻近行”近似判定并在报告中列人工复核项；其余 11 项为精确匹配 |
| 删除项确认 | `Console_SlaveForm` 已确认无实例化引用（仅 csproj 的 Compile 项与自身文件）；删除前再跑一次全仓搜索；`Theme_SlaveForm` 位置移动列为可选项，不作为验收硬条件 |
| 工作量 | 1–1.5 天（脚本 0.5–0.7 天、死代码与文档 0.3–0.4 天、在真实整改后回填基线 0.2–0.4 天） |
| 判断 | **可行，P2** |

---

## 4. 度量与验收方法（可操作）

### 4.1 编译门禁

```powershell
dotnet build LG_Production_System.slnx -nologo -p:GenerateDocumentationFile=true
```
期望：0 错误、0 警告（当前基线实测通过）。

### 4.2 静态审计指标（`Tools/ui-audit.ps1`）

| 指标 | 当前基线（实测） | 目标 |
|---|---:|---:|
| Designer 内 `StudioTheme.` 真实代码调用 | 60 | 0 |
| Designer `Color.FromArgb` 行缺 `// = StudioTheme.` 注释 | 864 | 0 |
| 运行期（非 Designer）`Color.FromArgb` 白名单外 | 0 | 0 |
| `StudioTheme.Shade(` | 0 | 0 |
| `StudioTheme` Color 属性数 / 别名属性数 | 74 / 23 | 51 / 0 |
| `PaletteBuilder.Mix(` + `ThemePalette.Mix(` 调用数 | 247 | ≤ 30（锁定实际剩余值） |
| `BuildChartCache` 中 `new Bitmap(` 位置 | 每帧 | 仅尺寸重建分支（每方法 1 处） |
| 私有 `CreateRoundedPath` / `CreateRoundRect` 定义 | 6 | 0 |
| 无 `Dispose()` 的 Skin 数 | 3 | 0 |
| `FormAutoScaler` 代码引用 | 3 | 0（仅当 O6-S3 执行） |
| 审计：Designer 着色属性未在对应 Skin 重绑清单 | 待脚本生成（已知集中在 Master/DataWave/Oscilloscope/Up） | 0 |

### 4.3 性能与资源度量

| 项 | 方法 | 阈值 |
|---|---|---|
| O2 每帧托管分配 | 临时包 `GC.GetAllocatedBytesForCurrentThread()` 于 `BuildChartCache()`，20 次均值 | 优化前 2.0–2.2 MB/帧 → 优化后 **< 64 KB/帧** |
| O2 长时间稳定性 | 20 Hz 连续 30 min，记录 `GC.CollectionCount(2)`、`PrivateMemorySize64` | 无持续增长 |
| O4 字体创建次数 | 共享缓存临时计数器，稳态重复调用 | 新增 `new Font` = 0 |
| O4 GDI 句柄 | `GetGuiResources(Process.GetCurrentProcess().Handle, 0)`：开关子窗体 5 轮 + 切主题 3 轮前后 | 回落基线 ±5，无持续增长 |

### 4.4 人工视觉矩阵

- **主题矩阵**：8 个在用窗体 × 4 套主题（深空青/午夜蓝/琥珀暖光/石墨高对比）各切换 1 次 + 切回默认 2 轮；重点窗体的 Designer 着色控件清单见方案 O1；
- **O6 矩阵（仅当实施）**：Master / DataWave / Oscilloscope / Set / Up / Reset × 1366×768@100%、1920×1080@100%、1920×1080@125%、2560×1440@150%；每格对照迁移前截图 + 临时 Bounds 日志（±1 px）；
- **性能状态矩阵（O2）**：实时 / 暂停 / 清空 / 时间窗 2s·5s·10s / 自动滚动开·关 / 双击恢复跟随 / 冻结 / 回读叠加 / 窗口缩放 / 跨屏 DPI 切换 / 最小化-还原。

---

## 5. 工作量与排期

| 阶段 | 优化项 | 人天（低–高） | 可并行 | 依赖 |
|---|---|---:|---|---|
| 前置 | 提交工作区 v1.1 基线（`git commit`/tag） | 0.1 | — | — |
| 阶段 1 | O1 主题刷新闭环 | 2.5–3.5 | 与阶段 2 并行 | 前置完成 |
| 阶段 2 | O2 波形缓存复用 | 1.5–2.0 | 与阶段 1 并行 | 无 |
| 阶段 3 | O3 派生色 + 别名收敛 | 2.0–3.0 | 与阶段 2 后段可交叉（文件有交集，建议串行） | O1 完成 |
| 阶段 4 | O4 + O5 + O7 | 2.5–4.0 | 内部可并行 | O1 完成（设计器已规范） |
| 阶段 5 | O6 缩放统一（可缓期） | 2.5–3.5 | — | 阶段 1–4 完成 |
| **合计** | — | **11.0–16.0** | — | — |

**关键路径**：前置 → 阶段 1 → 阶段 3 → 阶段 4 → 阶段 5。阶段 2 不占关键路径。
**压缩选项**：O6 整体缓期（−2.5～−3.5 天）；O6 只做 S1+S2 保留 Reset/FormAutoScaler（约 −0.4 天）；O7 的 `Theme_SlaveForm` 移目录不做。
**最小可用集（1 天）**：O1 的“基类 BackColor + 四窗体核心 Designer 色补绑”，其余排期不变。

---

## 6. 备选方案对比与取舍

### 6.1 主题覆盖策略（O1）

| 方案 | 做法 | 优点 | 缺点 | 结论 |
|---|---|---|---|---|
| **A. Designer 占位 + Skin 全量重绑** | 保留 Designer 默认色，仅改 60 处 `StudioTheme.*` 为字面量并补注释；Skin 补绑缺口控件 | 不破坏 Designer 结构与设计器预览；改动局部、可逐窗体回退；审计可静态判定 | 同一属性在 Designer 与 Skin 各有一份值，需要审计保持一致 | **采用** |
| B. 删除 Designer 显式颜色，Skin `Apply()` 全权设置 | Designer 无颜色，运行时全部由 Skin 写 | 运行时单一来源 | 设计器预览变默认黑/不可读；8 窗体设计器往返验证成本高；设计器保存可能回写默认值；需补大量原静态属性赋值 | 不采用（列为长期方向） |
| C. 主题绑定层/反射换色 | 旧 v1.0 方案 | 零 Skin 改动 | 性能差、隐式、v1.1 已删除 | 不采用 |

### 6.2 波形绘制（O2）

| 方案 | 做法 | 优点 | 缺点 | 结论 |
|---|---|---|---|---|
| **A. 复用整图缓存位图** | 保留 `ChartCacheBitmap`，`Graphics.FromImage` 复用；快照缓冲复用 | 稳态 0 分配；改动小（每控件 ~20–30 行） | 需保证全幅清屏与尺寸重建正确 | **采用** |
| B. 取消整图缓存，直接双缓冲实时绘制 | 去掉位图缓存 | 少一块内存 | 20 Hz 全量抗锯齿绘制 CPU 上升，违背现状设计 | 不采用 |
| C. 降采样/固定上限缓存 | 缩小位图分辨率 | 省内存 | 画质与清晰度下降，违背仪表观感 | 不采用 |

### 6.3 缩放实现（O6）

| 方案 | 做法 | 优点 | 缺点 | 结论 |
|---|---|---|---|---|
| **A. `SkinLayoutEngine` 参数化** | 抽 1 个 helper，逐窗体迁入并保留原参数 | 消除 6 份副本，后续新窗体统一 | 回归面大，需矩阵验收 | 有条件采用（放最后） |
| B. 保留现状，仅补文档/注释 | 不动代码 | 0 回归风险 | 重复代码继续存在 | 可接受备选（O6 缓期时） |
| C. 全部统一为纯等比缩放 | 只留一种模式 | 看起来最整齐 | 破坏 Master 宽屏铺满、小屏 Oscilloscope 下限、Set 不乘 DPI 的原观感 | 不采用 |

### 6.4 大文件处理

| 方案 | 做法 | 优点 | 缺点 | 结论 |
|---|---|---|---|---|
| **A. 不专门拆，触碰时按 partial 增文件** | 只在新改动的方法迁移时拆分 | 不引入纯搬迁风险 | 大文件仍在 | **采用** |
| B. 一次性拆 9 个 >800 行类 | 按职责拆成 20+ 文件 | 文件变小 | 纯搬迁、Review 成本高、无行为收益、易冲突 | 不采用 |

---

## 7. 主要风险与缓解

| 编号 | 风险 | 概率 | 影响 | 缓解措施 | 触发后的应对 |
|---|---|---|---|---|---|
| R1 | 在未提交的 v1.1 工作区上继续叠加，回滚粒度混乱 | **高（现状）** | 中 | 开工前提交 v1.1 为基线提交 | 已发现：必须先提交再动工 |
| R2 | O1 漏绑控件，换肤仍有残留 | 中 | 中 | 审计脚本“着色属性→Skin”清单归零 + 四主题人工走查 | 补绑定并重跑脚本 |
| R3 | O2 复用位图出现残影/漏清 | 低 | 中 | `Clear(BackColor)` 已在原逻辑中；状态矩阵截图；尺寸变化/最小化还原专项 | 回退对应控件的单次提交 |
| R4 | 性能验证无自动化框架，数据不可复现 | 中 | 低 | 固定用 `GC.GetAllocatedBytesForCurrentThread` + `CollectionCount(2)` + `GetGuiResources` 三件套，日志格式定死 | 以计数器与句柄数作为替代判据 |
| R5 | O3 派生表跨主题缓存失效（取到旧色板） | 中 | 中 | 派生表与 `ThemePalette` 实例绑定（`ConditionalWeakTable` 或构造期预计算）；禁止 `static` 单次缓存 | 四主题循环切换测试断言颜色 |
| R6 | O6 参数被“顺手统一”，导致布局错位 | 中 | 高 | 参数逐项照抄原值；迁移前后同尺寸 Bounds 日志比对；按窗体提交 | 立即回退该窗体提交，保留旧实现 |
| R7 | Designer 手改后被设计器保存重写/无法加载 | 低 | 中 | 只写字面量+注释（9.1）；改后做一次打开-保存往返 | 用默认色板脚本重新回填 |
| R8 | 字体共享缓存键无界增长 | 低 | 低 | 键为有限组合；设 512 上限并打【警告】日志 | 超限时打印实际键排查异常字号来源 |
| R9 | 审计脚本误报导致门禁失效 | 中 | 低 | 指标 1–11 精确匹配；指标 12 近似判定并标“人工复核” | 调整白名单并回归脚本基线 |

---

## 8. 暂不建议做 / 明确不做

1. **不引入** MVVM、DI、第三方 UI/主题框架或新 NuGet 包；不重写 AntdUI 控件。
2. **不拆** Forms 业务类（7,735 行）与 >800 行大类；不做一次性纯搬迁拆分。
3. **不删** Designer 全部颜色（6.1 方案 B 暂缓）；不改 51 个令牌色值，不新增主题。
4. **不做** 自动 UI 截图回归平台；验收采用人工矩阵 + 审计脚本 + 计数器。
5. **不改** `WarnSlaveFormSkin` / `ThemeSlaveFormSkin` 的固定尺寸缩放；**不改** 串口、协议、`WaveformDecompressor`、DataTable 记录表逻辑与 50 ms/100 ms 节拍。
6. **不强行**把弧形/环形（仪表弧、进度环、靶环）AddArc 统一成 `RoundedPathBuilder`。

---

## 9. 结论与开工建议

1. **总体结论**：方案成立，`O1` 是缺陷修复应最先做，`O2/O3` 收益明确，`O4/O5/O7` 低风险收尾，`O6` 有条件且可缓期。
2. **开工顺序**：提交 v1.1 基线 → 阶段 1（O1，2.5–3.5 天）→ 阶段 2（O2，1.5–2 天）→ 阶段 3（O3，2–3 天）→ 阶段 4（O4+O5+O7，2.5–4 天）→ 阶段 5（O6，可缓期）。
3. **第一天做什么**：`ThemedWindow.HandleThemeChanged` 补 `BackColor`；`DataWaveSlaveFormSkin` / `MasterFormSkin` / `OscilloscopeSlaveFormSkin` / `UpSlaveFormSkin` 的 `RefreshTheme()` 补绑 Designer 面板/卡片/数码管/画布底色，并同步改 `Oscilloscope_SlaveForm.Designer.cs` 9 处 `StudioTheme.ScopeCardTop` 字面量。
4. **验收闭环**：以 `dotnet build -p:GenerateDocumentationFile=true`（0 错 0 警）+ `Tools/ui-audit.ps1` 全 PASS + 四主题八窗体人工走查为每一阶段的完成标准；验收数据（分配字节、GDI 句柄、Bounds 对照）写入阶段提交说明，便于追溯。