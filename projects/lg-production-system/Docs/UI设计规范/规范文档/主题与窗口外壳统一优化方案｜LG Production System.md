# 主题与窗口外壳统一优化方案｜LG Production System

> 适用范围：`LG_Production_System`（.NET 10 WinForms + AntdUI 2.4.19）
> 目标：统一主题颜色管理，统一所有窗体的关闭 / 最小化 / 最大化按钮规格与位置
> 状态：v1.1 已按可行性分析修订，待按阶段实施
> 修订依据：《主题与窗口外壳统一优化方案 可行性分析｜LG Production System》

---

## 0. 修订记录（v1.1，2026-12-19）

| 编号 | 修订内容 | 对应问题 |
|---|---|---|
| R1 | `ThemedWindow` 改为 `public class` | 原 `internal` 基类被 public 窗体继承会报 CS0060 |
| R2 | 按钮定位改用 `header.ClientSize`，并在缩放、DPI 变化、布局后重算；新增无页头窗体回退锚点 | 原伪代码混用 `header.Right/Top`（父容器坐标），且只在 `OnLoad` 算一次 |
| R3 | `WindowChrome` 降为“增量层”：复用 AntdUI.Window 的无边框、最大化 NC 修正、边缘缩放、`WM_DPICHANGED`、DWM 暗色与边框色；不再重写这些逻辑 | 原方案与 AntdUI 2.4.19 已有能力重叠，无条件 `WM_NCCALCSIZE → 0` 会破坏最大化 |
| R4 | 拖动与 DWM 写入方单一化：所有页头 `DragMove = false`；DWM 颜色只保留一套写入方，不再 P/Invoke 34–36 | 避免 PageHeader 内置拖动与 Chrome 双重触发、AntdUI `BorderColor` 与 P/Invoke 互相覆盖 |
| R5 | 8 个 Skin 建立 `RefreshTheme()` 契约；标明其中 5 个 Skin 目前没有刷新逻辑 | 原来只有 4 处 `ThemeChanged` 订阅，删反射后其余 5 个 Skin 会残留旧主题色 |
| R6 | AntdUI 同步改为 `Style.SetPrimary / SetSuccess / SetWarning / SetError` + 中性色 `Style.Set`；`LoadCustom` 仅作可选且须给全键；保留 `Invalidate(true)` | `LoadCustom` 只给 5 个键覆盖不到底色/边框/hover；Button 等在 `OnPaint` 实时读 Style |
| R7 | `Application.SetColorMode(Dark)` 只在 `Program.cs` 调一次；写明 Win11+ 限制与 Win10 回退路径 | 官方：深色模式仅 Win11+、高对比度禁用；`AntdUI.Config.Mode` setter 也会调用它 |
| R8 | Snap Layouts 补充 `MinimumSize` 审计（≤500 epx，争取 ≤330 epx）与 `HTMAXBUTTON` 区域消息处理说明 | Windows 11 贴靠布局官方要求 |
| R9 | 令牌方案改为“51 个语义令牌显式数据 + 组件态派生”；保留 `WithAlpha` 透明度辅助 | 手调色板难以从 13 个种子逐项还原，避免视觉回归风险 |
| R10 | 工作量与文件清单补入 Controls（36 个文件、316 处 `Shade`）；Designer 903 处 `FromArgb` 给出处理策略；修正 P/Invoke 与 Console 现状 | 原清单仅 18 个文件，未包含 Controls |

---

## 1. 结论

当前问题不是“缺一个更好的配色函数”，而是两类外观决策被分散到了每个窗体里：

- **主题**：颜色源头分散在 Designer 的 `Color.FromArgb(...)`、Skin/控件的 `StudioTheme.Shade(r, g, b)` 和 51 个语义色板之间，靠 `ThemeManager` 运行时反射遍历控件树“猜着换色”来兜底。
- **关闭键**：8 个窗体存在 4 套窗口外壳、5 种按钮规格，尺寸与位置由各窗体 Designer 坐标和各自 `ScaleChildren` 缩放决定。

**最优方案（v1.1 修订后）：**

1. **主题** → “设计令牌（Design Token）单一数据源 + 控件主动取色 + `ThemeChanged → Skin.RefreshTheme()` 刷新”；AntdUI 用官方 `Style.SetXXX` 同步；原生 `SetColorMode(Dark)` 只作为 Win11 增强；
2. **关闭键** → 抽 `public` 的 `ThemedWindow : AntdUI.Window` 基类 + `WindowChrome` 增量外壳，窗口按钮由外壳运行时创建、按同一份常量锚定在页头（无页头窗体锚定客户区）右上角；无边框、边缘缩放、DPI 自动缩放、DWM 暗色基础全部复用 AntdUI.Window 已有能力。

最终效果：**加主题只改一张令牌表，加窗体不写按钮。**

---

## 2. 现状盘点

### 2.1 主题现状

| 项目 | 现状 |
|---|---|
| 色板 | `ThemePalette` 定义 51 个语义色字段，4 套主题：深空青、午夜蓝、琥珀暖光、石墨高对比 |
| 入口 | `StudioTheme` 静态属性读取 `ThemeManager.CurrentPalette`；历史色号走 `StudioTheme.Shade(...)` |
| 换色机制 | `ThemeManager`（625 行）反射遍历已登记窗体的每个控件，读取并改写全部 `Color` / `Color?` 属性 |
| 映射逻辑 | `ThemePalette.MapColor` 按 HSL 把默认主题色映射到目标主题（`MapSaturatedColor` / `MapNeutralColor`），配合 `ShadeCache`、`DerivedBaseCache`、`ColorStates` 处理派生色与二次切换 |
| 硬编码 | 8 个 `Forms/*.Designer.cs` 共 **903 处** `Color.FromArgb(...)`；`Shade` 运行期共 **505 处**（UI/Forms 189 处 + Controls 36 个文件 316 处） |
| 刷新订阅 | `ThemeChanged` 只有 **4 处**订阅：`MasterWindowChrome`、`ThemeSlaveFormSkin`、`UpSlaveFormSkin`、`ResetSlaveFormSkin`；其余 5 个 Skin（Master、DataWave、Oscilloscope、Set、Warn）没有任何刷新处理 |

**问题：**

- 反射只能覆盖公开的 `Color` / `Color?` 属性，自绘控件缓存的 `Brush` / `Pen` 字段、AntdUI 内部按自身色板计算的状态色（hover、禁用、下拉弹层、滚动条）覆盖不到；
- 5 个 Skin 在 `Apply()` / 状态切换时一次性给属性赋色，删掉反射后它们不会随主题刷新（`Invalidate(true)` 只能重绘，不能改回旧主题属性值）；
- 两套语义色同值时依赖 `ContainsExactColor` 做二义性兜底，颜色一多映射结果不可预期；
- 新增一套主题需要手填 51 个色值，且要与派生规则保持协调；
- 换主题成本随控件数量增长，逻辑脆弱，`ThemeManager` 六百多行里大半是映射与反查代码。

### 2.2 窗口按钮现状

| 窗体 | 当前方案 | 关闭键规格 / 位置 |
|---|---|---|
| `Master_Form` | 无边框 + `MasterWindowChrome` | 30×28 @ (1376,18)，最小化 30×28 @ (1340,18) |
| `DataWave_SlaveForm` | 无边框（拖动依赖 PageHeader 内置 `DragMove`） | 34×30 @ (1726,17) |
| `Oscilloscope_SlaveForm` | 无边框 | 34×30 @ (1456,17)，另有最小化（1384,17）、最大化（1420,17）均 34×30 |
| `Set_SlaveForm` | 无边框（对象初始化器手写） | 34×30 @ (1456,17) |
| `Up_SlaveForm` | `FormBorderStyle.SizableToolWindow` 系统标题栏 | 系统绘制 |
| `Reset_SlaveForm` | `SizableToolWindow` + `PageHeader.ShowButton = true` | 系统标题栏与 PageHeader 内部按钮两套并存 |
| `Warn_SlaveForm` | `FixedSingle` 系统标题栏 + 卡片内 `WarnCloseButton`（**无 `PageHeaderTitle`**） | 32×32 @ (656,24) |
| `Theme_SlaveForm` | `AntdUI.Window` 标题栏 + 底部“完成” | 系统绘制 |

**问题：**

- 4 套外壳方案、5 种按钮规格，且字号字体各不相同（Bahnschrift 9F、Segoe UI 9F、Segoe UI 10F 等），文本字符 `"✕"` / `"—"` 的字形本身就不一致；
- 位置在 Designer 坐标里写死，再被各 Skin 的 `ScaleChildren` 按画布比例缩放（部分还带居中偏移），导致不同窗体的按钮物理尺寸和边距必然不同；
- 拖动、关闭的 P/Invoke 散落在 `MasterWindowChrome`、`Oscilloscope_SlaveForm`、`Set_SlaveForm` **三处**（`DataWave_SlaveForm` 实际无 P/Invoke，用的是 PageHeader 自带拖动），违反 CODE_STYLE 第 9 章“界面代码与业务代码分层”的要求。

### 2.3 框架已有能力（复用清单，禁止重复实现）

| 能力 | 提供方（AntdUI 2.4.19 / .NET 10.0.16 实测） | 本方案用法 |
|---|---|---|
| 无边框客户区与最大化修正 | `AntdUI.Window.WndProc`：还原状态客户区铺满；最大化按 `GetNonClientMetrics` 修正并返回 1024；`DwmExtendFrameIntoClientArea(1px)` | 直接复用，**不重写** `WM_NCCALCSIZE` |
| 边缘缩放 | `BaseForm` 的 `IMessageFilter` + `Window.ResizableMouseMove`，8×DPI 边距，`Resizable` / `EnableHitTest` 可开关 | 复用，不自写 `HTLEFT/HTRIGHT` 缩放命中 |
| 高 DPI | `BaseForm.WndProc` 处理 `WM_DPICHANGED(0x02E0)`，`AutoHandDpi` 默认 true 自动缩放子控件 | 复用；按钮在其后重新定位 |
| 暗色标题栏/滚动条 | `BaseForm.Dark` / `Mode` → `Win32.WindowTheme`：build < 18985 用属性 19、≥18985 用 20，递归 `SetWindowTheme("DarkMode_Explorer")` | `ThemedWindow` 创建时设 `Dark = true`，Win10 也有效 |
| 边框色 | `Window.SetThemeOK()` → `SetWindowBorderColor(34)`，取 `Window.BorderColor` | 主题切换只更新 `Host.BorderColor`（单一写入方） |
| 圆角/托管 DWM 属性 | .NET 10 `Form.FormBorderColor`、`FormCaptionBackColor`、`FormCaptionTextColor`、`FormCornerPreference`（对应 DWM 33–36，Win11 22000+） | 圆角用 `FormCornerPreference`；不再叠加裸 P/Invoke 34–36 |
| 原生深色控件 | `Application.SetColorMode(SystemColorMode.Dark)`：仅 Win11+ 可用、高对比度禁用、需在创建 UI 前设置；自定义控件承载原生滚动条需 `ControlStyles.ApplyThemingImplicitly` opt-in | `Program.cs` 调一次，作为 Win11 增强 |

---

## 3. 方案总览

```
┌──────────────────────────── 主题层（设计令牌） ────────────────────────────┐
│  ThemeCatalog（唯一数据源：4 套主题的 51 个语义令牌显式表）                 │
│        └─ ThemePalette（51 个语义令牌）                                     │
│              └─ StudioTheme.XXX（唯一取色入口，读 CurrentPalette）          │
│  PaletteBuilder：只从语义令牌派生组件态（按钮悬停/按下、透明叠加等）         │
│  ThemeManager：CurrentPalette / ApplyTheme / ThemeChanged / AttachForm      │
│  ApplyTheme 同步：AntdUI.Style.SetPrimary/SetSuccess/SetWarning/SetError    │
│                   + Style.Set(中性色)；保留各窗体 Invalidate(true)          │
└────────────────────────────────────────────────────────────────────────────┘
┌──────────────────────────── 窗口外壳（统一 Chrome） ───────────────────────┐
│  public class ThemedWindow : AntdUI.Window（复用：无边框/缩放/DPI/暗色）    │
│   ├─ RefreshThemeVisuals() → Skin.RefreshTheme()（换肤契约）                │
│   ├─ WindowChrome（增量层，ThemedWindow.WndProc 唯一入口）                  │
│   │   ├─ WindowButton(Close / Minimize / Maximize)  ← 运行时创建，矢量绘制  │
│   │   └─ Anchor：PageHeaderTitle（有页头）或 窗体客户区（无页头回退）        │
│   └─ 现有 PageHeaderTitle 与业务内容不动（显式 PageHeader.DragMove = false）│
└────────────────────────────────────────────────────────────────────────────┘
```

---

## 4. 主题方案：从“反射换色”到“设计令牌驱动”

### 4.1 三层令牌

| 层 | 内容 | 代码位置 | 使用方 |
|---|---|---|---|
| 原始色（Reference） | 仅作为 `ThemeCatalog` 中 51 个语义令牌的字面量来源 | `ThemeCatalog` 内部 | 不再单独暴露 |
| 语义色（System） | `Surface`、`CardBorder`、`TextPrimary`、`Accent`、`Danger` 等（现有 51 个） | `ThemePalette` + `StudioTheme` | 所有 Skin、控件 |
| 组件色（Component） | `WindowButtonHoverBack`、`WindowButtonPressedBack`、`WindowCloseHoverBack`、`WindowCloseHoverGlyph`、`WindowButtonGlyph` 等 | `PaletteBuilder` / `WindowChrome` | 只给对应组件 |

**纪律：**

- 界面代码、Skin、自定义控件只允许使用语义令牌或组件令牌，不再出现新的 `Color.FromArgb(...)` 字面量；
- 纯透明度叠加统一用 `StudioTheme.WithAlpha(color, alpha)`（或 `Color.FromArgb(alpha, color)` 辅助，不得再写 `Shade(alpha, Color)`）；
- `StudioTheme.Shade(r, g, b)` / `Shade(alpha, r, g, b)` 仅作为迁移期兼容层保留，阶段 4 结束时删除。

### 4.2 主题定义：51 个语义令牌显式表 + 组件态派生

现有四套色板经过手工调校，包含 `Scope*`、`Warn*`、`Channel*`、`Trace*`、`Grid*` 等带主题审美取向的专有色；用 13 个种子派生很难逐项还原，反而把风险推迟到视觉回归。v1.1 改为：

```csharp
internal static class ThemeCatalog
{
    // 单一数据源：51 个语义令牌逐项显式定义；新增主题 = 增加一行完整色板
    public static readonly ThemePalette[] All =
    {
        new("deep-teal",     "深空青",     "默认深色主题", true,  /* 51 个令牌 */),
        new("midnight-blue", "午夜蓝",     "...",          false, /* 51 个令牌 */),
        new("amber",         "琥珀暖光",   "...",          false, /* 51 个令牌 */),
        new("graphite",      "石墨高对比", "...",          false, /* 51 个令牌 */),
    };
}

internal static class PaletteBuilder
{
    // 只派生组件态：由语义令牌确定性计算，不替代 51 个语义令牌
    public static Color WindowButtonHoverBack(ThemePalette p)   => Mix(p.SurfaceRaised, p.TextPrimary, 0.08);
    public static Color WindowButtonPressedBack(ThemePalette p) => Mix(p.SurfaceRaised, p.TextPrimary, 0.14);
    public static Color WindowButtonGlyph(ThemePalette p)       => p.TextSecondary;
    public static Color WindowButtonGlyphHover(ThemePalette p)  => p.TextPrimary;
    public static Color WindowCloseHoverBack(ThemePalette p)    => p.CloseHoverBack; // 标准红系组件令牌，独立于 Accent
    public static Color WindowCloseHoverGlyph(ThemePalette p)   => p.CloseHoverGlyph;
    public static Color Mix(Color a, Color b, double bWeight)   => /* 线性混色 */;
}
```

**约束：**

- `ThemeCatalog`、`PaletteBuilder` 单独放文件；`ThemePalette` 只保留 51 个只读令牌字段与构造函数，不再包含 `MapColor` 一类的动态映射逻辑；
- 迁移时用脚本/单元测试对比 v1.0 与 v1.1 的 4×51 个令牌值逐项相等，确认零偏差后再进入界面回归；
- 组件态令牌按需扩充，但不得把某个主题的专有色写进组件代码。

### 4.3 取色与刷新：拉模式 + Skin 刷新契约

- 控件和 Skin 在 `Apply()` / `OnPaint()` 时直接读 `StudioTheme.XXX`（或 `ThemeManager.CurrentPalette`），现有自绘控件的取色方式不变；
- `ThemeManager` 只保留：`Themes` / `CurrentPalette` / `ApplyTheme(string key)` / `ThemeChanged` 事件 / `AttachForm` / `DetachForm`；
- 切换主题 = 更新 `CurrentPalette` → 同步 AntdUI 样式 → 触发 `ThemeChanged(previous, current)` → 各存活窗体 `RefreshThemeVisuals()` → 所有存活窗体 `Invalidate(true)`，**不再递归遍历控件树改色**；
- `ThemedWindow` 统一登记、订阅、退订；`ThemeChanged` 委托带新旧色板参数，Skin 不需再全局查表。

```csharp
public class ThemedWindow : AntdUI.Window
{
    public WindowChrome Chrome { get; }

    public ThemedWindow()
    {
        Chrome = new WindowChrome(this);
    }

    protected override void OnHandleCreated(EventArgs e)
    {
        base.OnHandleCreated(e);
        ThemeManager.AttachForm(this);                 // 登记 + 在首次显示前设置应用图标
        ThemeManager.ThemeChanged -= HandleThemeChanged;
        ThemeManager.ThemeChanged += HandleThemeChanged; // 防句柄重建重复订阅
    }

    protected override void OnLoad(EventArgs e)
    {
        base.OnLoad(e);
        // 有 PageHeaderTitle 用页头；没有（Warn_SlaveForm）回退到窗体客户区右上角
        Chrome.AttachAnchor(Controls.Find("PageHeaderTitle", true).FirstOrDefault());
    }

    protected override void OnFormClosed(FormClosedEventArgs e)
    {
        ThemeManager.ThemeChanged -= HandleThemeChanged;
        ThemeManager.DetachForm(this);
        Chrome.Dispose();
        base.OnFormClosed(e);
    }

    private void HandleThemeChanged(ThemePalette previous, ThemePalette current)
    {
        if (IsDisposed == true)
        {
            return;
        }
        RefreshThemeVisuals();   // 各窗体转发给 Skin.RefreshTheme()，按当前业务状态重绑主题色
        Chrome.RefreshFrame();   // 边框色等帧属性
        Invalidate(true);        // 必须保留：AntdUI 控件在 OnPaint 实时读 Style
    }

    protected virtual void RefreshThemeVisuals()
    {
    }
}
```

**8 个 Skin 的刷新契约**（`RefreshTheme()` 必须按**当前业务状态**重刷属性，不得重置业务状态）：

| Skin | 现状 | `RefreshTheme()` 必须重做的事 |
|---|---|---|
| `MasterFormSkin` | **无 ThemeChanged，仅靠反射** | 页头/导航/侧栏/数据面板/状态胶囊按当前在线/离线状态重新取色；重设 AntdUI 控件的显式颜色属性 |
| `DataWaveSlaveFormSkin` | **无 ThemeChanged，仅靠反射** | 采集卡/参数行/波形容器/公共控件显式颜色重绑 |
| `OscilloscopeSlaveFormSkin` | **无 ThemeChanged，仅靠反射** | 通道选中色、通道卡片、读数面板、示波区边框/网格颜色重绑 |
| `SetSlaveFormSkin` | **无 ThemeChanged，仅靠反射** | 参数卡、输入控件外框/标签、分段选择、危险区提示重绑 |
| `WarnSlaveFormSkin` | **无 ThemeChanged，仅靠反射** | 按当前判级 `tone` 重新调用 `ShowWarn` 的配色分支，刷新卡片/文字/主按钮/关闭键 |
| `UpSlaveFormSkin` | 已有 `HandleThemeChanged`（品牌图标 + `ApplyControlLocks`） | 原逻辑整体迁入 `RefreshTheme()` 并补齐升级阶段相关颜色 |
| `ResetSlaveFormSkin` | 已有 `HandleThemeChanged`（`SetState` 按当前阶段重取色） | 原逻辑整体迁入 `RefreshTheme()` |
| `ThemeSlaveFormSkin` | 已有 `HandleThemeChanged` → `ApplyThemeVisuals` | 原逻辑整体迁入 `RefreshTheme()`；保持当前主题标记与预览卡片 |

**补充规则：**

- Skin 中显式赋值的 AntdUI 颜色属性（`DefaultBack`、`BackHover`、`BackActive`、`DefaultBorderColor`、`ForeColor` 等）优先级高于 `Style.SetXXX`，必须在 `RefreshTheme()` 中重新赋值，或干脆删除改走 Style 令牌，不允许“一半令牌、一半旧值”；
- 自定义控件保持现有“在 `OnPaint` 中 `using` 现场创建 `Pen`/`SolidBrush`”的写法（本次核对未发现缓存 `Brush/Pen` 字段）；若后续出现缓存字段，必须加入主题版本判断或重建逻辑；
- 各 Skin 构造函数中的 `ThemeManager.AttachForm(HostForm)` 与 4 处手工 `ThemeChanged += / -=` 全部删除。

### 4.4 迁移完成后删除的旧代码

| 文件 | 删除内容 |
|---|---|
| `UI/ThemeManager.cs` | `MapFromDefault`、`RecolorControl`、`RecolorAttachedForms`、`BuildColorProperties`、`ColorPropertyCache`、`ColorStates`、`ShadeCache`、`DerivedBaseCache`、`RememberDerivedBaseColor`、`TryGetDerivedBaseColor` 等反射换色与反查代码 |
| `UI/ThemePalette.cs` | `MapColor`、`TryMapExactToken`、`TryMapExactPair`、`MapSaturatedColor`、`MapNeutralColor`、`BuildNeutralStops`、`ContainsExactColor` |
| `UI/StudioTheme.cs` | 历史色号入口 `Shade(int r,int g,int b)`、`Shade(int alpha,int r,int g,int b)`；`Shade(int alpha, Color)` 改名为 `WithAlpha(Color color, int alpha)` 保留 |
| 各 `Forms/*.Designer.cs`、`UI/*Skin.cs`、`Controls/*.cs` | 所有硬编码 `Color.FromArgb(...)` 与 `StudioTheme.Shade(...)` 替换为语义/组件令牌（规模见第 8 节） |

`ThemeManager` 预计从 625 行缩减到几十行纯状态与事件管理。

### 4.5 同步 AntdUI 与原生控件

**AntdUI（2.4.19，已核对公开 API）：**

- `AntdUI.Config.Mode`（`TMode.Dark` / `Light`）、`AntdUI.Config.IsDark`
- `AntdUI.Style.SetPrimary(Color)`、`SetSuccess`、`SetWarning`、`SetError`、`SetInfo`
- `AntdUI.Style.Set(Colour, Color)`、`AntdUI.Style.LoadCustom(Dictionary<string, Color>)`、`AntdUI.Style.Clear()`

**反编译确认的行为（决定用法）：**

- `Config.Mode` 的 setter **每次赋值都会调用 `Application.SetColorMode(...)`**、重新应用已缓存的 `tmp_primary/tmp_success/...` 并派发 `EventType.THEME`；`Config` 静态构造函数读取初始 `Application.ColorMode`；
- `Style.LoadCustom(Dictionary<string, Color>)` 直接 `colors = color`（**整体替换**自定义字典，键为 `Colour` 枚举名，共 60 个）并派发 `THEME`；没有传 `IColor` 的重载；
- `Style.SetPrimary/SetSuccess/SetWarning/SetError` 会按当前 `Config.Mode` 自动生成对应的 bg/border/hover/active 系列，适合作为主用法；
- 只有 `PageHeader`、`Panel`、`VirtualPanel`、`LayeredFormModal/FloatButton`、`ThemeConfig` 等少数类型直接处理 `THEME` 事件，`Button` 等是在 `OnPaint` 实时读 `Style`；因此切主题后**必须保留 `Invalidate(true)`**。

**同步映射（`ApplyTheme` 内执行）：**

| AntdUI 键 | 来源令牌 | 调用 |
|---|---|---|
| Primary | `Accent` | `Style.SetPrimary(Accent)` |
| Success | `Success` | `Style.SetSuccess(Success)` |
| Warning | `Warning` | `Style.SetWarning(Warning)` |
| Error | `Danger` | `Style.SetError(Danger)` |
| Info | `Accent` | `Style.SetInfo(Accent)` |
| BgBase / BgContainer / BgElevated | `BackgroundTop` / `Surface` / `SurfaceRaised` | `Style.Set(Colour.BgBase, ...)` 等 |
| Text / TextSecondary / TextTertiary | `TextPrimary` / `TextSecondary` / `TextTertiary` | `Style.Set(...)` |
| BorderColor / BorderSecondary | `CardBorder` / `Hairline` | `Style.Set(...)` |
| Fill / FillSecondary | `SurfaceInset` / `SurfaceRaised` | `Style.Set(...)` |

**调用顺序与约束：**

1. 四套主题全部是深色：`Config.Mode = TMode.Dark` 不放进 `ApplyTheme` 反复设置，由 `Program.cs` 的 `SetColorMode(Dark)` 一次性设定；仅当未来引入浅色主题且明暗变化时才改 `Config.Mode`；
2. `ApplyTheme` 顺序：更新 `CurrentPalette` → `Style.SetPrimary/SetSuccess/SetWarning/SetError`（+ 中性色 `Style.Set`）→ 触发 `ThemeChanged` → 存活窗体 `Invalidate(true)`；
3. 若坚持用 `LoadCustom`：必须提供完整 60 键字典，或在 `LoadCustom` 之后再调用 `SetPrimary/...` 补齐（`LoadCustom` 会整体替换字典）；切换主题时不要先 `Style.Clear()`。

**原生控件（.NET 10）：**

- `Application.SetColorMode(SystemColorMode.Dark)` 在 .NET 10 已转正（无需再抑制 WFO5001），但官方限制：**仅 Windows 11 及以上可用、高对比度模式下不可用、应在创建任何 UI 元素之前设置**；
- 在 `Program.cs` 中只调用一次，且在访问任何 AntdUI 类型之前（`Config` 静态构造函数会读取初始 `Application.ColorMode`）：

```csharp
ApplicationConfiguration.Initialize();
Application.SetColorMode(SystemColorMode.Dark); // Win11+ 生效；Win10 忽略，由 AntdUI 路径兜底
Application.Run(new Master_Form());
```

- 自定义绘制控件若承载 Win32 公共控件（如原生滚动条），默认仍是浅色，需要在 `CreateParams` 覆盖中、`base.CreateParams` 之前 `SetStyle(ControlStyles.ApplyThemingImplicitly, true)`；
- **Win10 验收不依赖 `SetColorMode`**：标题栏/滚动条暗色由 AntdUI 的 `Dark = true`（属性 19/20 + `DarkMode_Explorer`）负责，窗体内容由令牌与自绘背景负责。

---

## 5. 窗口外壳方案：统一按钮 + 增量 Chrome

### 5.1 结构

```
public class ThemedWindow : AntdUI.Window     // 8 个窗体统一继承（不含已无引用的 Console_SlaveForm）
 ├─ WindowChrome（增量层，唯一 WndProc 处理入口，仅做 AntdUI 没做的事）
 │   ├─ WindowButton(Close)                   // 运行时创建，不在设计器里
 │   ├─ WindowButton(Maximize)                // 按需显示
 │   └─ WindowButton(Minimize)                // 按需显示
 ├─ HeaderAnchor：PageHeaderTitle（有页头）或 窗体客户区（无页头回退）
 └─ 现有 PageHeaderTitle 与业务内容不动
```

### 5.2 全项目唯一规格常量

```csharp
internal static class WindowChromeMetrics
{
    public const int ButtonWidth  = 44;   // 逻辑像素，只乘 DPI，不乘布局缩放
    public const int ButtonHeight = 32;
    public const int RightInset   = 12;   // 距锚点右边缘
    public const int Gap          = 4;    // 按钮间距
    public const int Radius       = 6;    // 圆角
    public const int GlyphStroke  = 2;    // 图标线宽
    public const int FormAnchorTopInset = 16; // 无页头窗体（Warn）锚定窗体客户区时的顶部边距
    // 不再定义 ResizeGrip：边缘缩放复用 AntdUI.Window 内置能力
}
```

按钮自右向左顺序：**关闭 → 最大化 → 最小化**（左到右即 Windows 习惯的 最小化、最大化、关闭）。

### 5.3 按钮定位规则

按钮作为锚点的子控件：有页头时锚定 `PageHeaderTitle`；没有页头时（`Warn_SlaveForm`）作为 `Host` 的直接子控件锚定窗体客户区右上角。

```csharp
private void RelayoutButtons()
{
    float dpi = Host.DeviceDpi / 96F;
    int w = (int)Math.Round(WindowChromeMetrics.ButtonWidth * dpi);
    int h = (int)Math.Round(WindowChromeMetrics.ButtonHeight * dpi);
    int inset = (int)Math.Round(WindowChromeMetrics.RightInset * dpi);
    int gap = (int)Math.Round(WindowChromeMetrics.Gap * dpi);

    int right;
    int top;
    if (AnchorHeader != null)
    {
        // 子控件坐标相对页头客户区，不能用 header.Right / header.Top（那是相对父容器的坐标）
        right = AnchorHeader.ClientSize.Width;
        top = (AnchorHeader.ClientSize.Height - h) / 2;
    }
    else
    {
        // 无页头窗体的回退锚点：窗体客户区右上角
        right = Host.ClientSize.Width;
        top = (int)Math.Round(WindowChromeMetrics.FormAnchorTopInset * dpi);
    }

    int x = right - inset - w;
    CloseBtn.Bounds = new Rectangle(x, top, w, h); x -= gap + w;
    if (ShowMaximize) { MaximizeBtn.Bounds = new Rectangle(x, top, w, h); x -= gap + w; }
    if (ShowMinimize) { MinimizeBtn.Bounds = new Rectangle(x, top, w, h); }
}
```

**关键约束：**

- **重算时机**：`AnchorHeader.SizeChanged`、`Host.ClientSizeChanged`、`Host.DpiChanged`，以及每次 Skin `ApplyLayout()` 之后调用 `Chrome.RelayoutButtons()`；不能只在 `OnLoad` 算一次；
- `CaptureDesignBounds`、`ScaleChildren`、Reset 的 `FormAutoScaler` 必须按类型跳过 `WindowButton`，否则按钮会被画布缩放二次拉伸；
- 按钮创建/重新定位后 `BringToFront()`，确保位于 AntdUI `PageHeader` 自绘内容之上；
- `TabStop = false`，设置 `AccessibleName`（关闭/最小化/最大化/还原）与 Tooltip（最大化/还原文案随 `WindowState` 切换）；
- `Warn_SlaveForm` 的 `CardView` 是全窗自绘控件，透明背景按钮叠在其上会出现“透出窗体 BackColor”的假透明：参照原 `WarnCloseButton` 的叠放方式，`WindowButton` 提供 `OpaqueBack`（取组件令牌，如 Warn 卡片底色）供无页头窗体使用；
- 迁移时检查各页头右侧最后一个元素（状态胶囊、Meta、时钟）与新按钮区之间是否留够 8 DIP 间距；`Warn` 按钮右距 12 DIP、距顶 16 DIP（如需保留原 24 可调 `FormAnchorTopInset`）。

**定位基准说明：** 各窗体设计画布宽度不同（1784 / 1514 / 1200 / 946 / 840…），且 Skin 会按客户区比例缩放并居中，因此锚定“页头客户区右边缘”（无页头时锚定窗体客户区右边缘）而不是写死窗体物理右边缘，保证按钮始终落在页头色带内、跨窗体相对位置一致。

### 5.4 `WindowButton` 只实现一次

- 一个轻量自绘 `Control`，按 `Kind = Close / Minimize / Maximize` 用矢量线绘制图标，不依赖 `"✕"`、`"—"` 文本字符；
- 三态配色全部走组件令牌：

| 状态 | Close | Minimize / Maximize |
|---|---|---|
| 普通 | 透明/OpaqueBack 底 + `WindowButtonGlyph` | 透明/OpaqueBack 底 + `WindowButtonGlyph` |
| 悬停 | `WindowCloseHoverBack`（Windows 标准红系，独立于主题 Accent）+ `WindowCloseHoverGlyph` | `WindowButtonHoverBack` + `WindowButtonGlyphHover` |
| 按下 | `WindowClosePressedBack` + `WindowCloseHoverGlyph` | `WindowButtonPressedBack` + `WindowButtonGlyphHover` |

- 圆角取 `WindowChromeMetrics.Radius`，线宽取 `GlyphStroke`，尺寸只乘 `DeviceDpi / 96`；
- 关闭键悬停红系使用组件令牌，保证四套主题下可识别性一致；
- 无页头窗体（Warn）使用 `OpaqueBack` 避免自绘卡片上的假透明。

### 5.5 `WindowChrome` 职责（增量层，不与 AntdUI 重叠）

| 职责 | 做法（v1.1） |
|---|---|
| 继承与无边框 | 统一继承 `public class ThemedWindow : AntdUI.Window`。**复用** AntdUI 的 `WM_NCCALCSIZE`（含最大化修正）、`DwmExtendFrameIntoClientArea`、边缘缩放、`WM_DPICHANGED` 自动缩放。**不再**重写 `CreateParams` 去掉 WS_*，**不再**无条件 `WM_NCCALCSIZE → 0`（确需接管时只允许在 `WindowState != Maximized` 沿用 Master 旧条件，最大化一律交 `base.WndProc`），**不再**把 `WM_NCACTIVATE → 1` 推广到所有窗体（会跳过 AntdUI 的 `WINDOW_ACTIVATE` 事件），**不再**自写 `HTLEFT/HTRIGHT/HTTOP...` 边角缩放 |
| WndProc 入口 | `ThemedWindow` 是唯一重写 `WndProc` 的类：调用 `Chrome.HandleMessage(ref m)`（沿用 AntdUI 的 try/catch 包裹风格），未处理消息一律交 `base.WndProc`；`WindowChrome` 内部不另挂 `NativeWindow` |
| DWM 暗色与边框（单一写入方） | 创建时 `Dark = true`（AntdUI 按系统 build 分支写属性 19/20，并递归 `DarkMode_Explorer`）；`Chrome.RefreshFrame()` 只更新 `Host.BorderColor = CurrentPalette.CardBorder`（由 AntdUI `SetThemeOK` 写属性 34）；圆角用 `Host.FormCornerPreference = FormCornerPreference.Round`。**删除** WindowChrome 中的 P/Invoke 34/35/36 与 Theme 窗体旧的 `FormCaptionBackColor/FormCaptionTextColor` 手工适配（自绘页头没有原生标题栏）。Win10 对 33–36 的支持缺失由 AntdUI 与 DWM 静默忽略 |
| 拖动 | Chrome 为唯一所有者：所有带页头窗体显式设 `PageHeader.DragMove = false`（关闭 PageHeader 自带的 `SC_DRAGMOVE` 拖动与内置双击最大化）。Chrome 给页头及其非交互子标签绑 `MouseDown → ReleaseCapture + SendMessage(WM_NCLBUTTONDOWN, HTCAPTION)`；**跳过** `WindowButton`、`AntdUI.Button`、`Select`、`Input`、`InputNumber`、`Switch`、`Segmented`、以及 `Cursor != Cursors.Default` 的控件。唯一 P/Invoke 放在 `WindowChrome` 内的 `NativeMethods` |
| 双击与最大化拖动 | 双击页头切换最大化/还原（仅 `ShowMaximize && Resizable` 的窗体）；最大化状态下按住页头拖动，先 `Host.MaxRestore()` 再进入拖动（Windows 习惯，纳入验收） |
| 关闭 | 所有 `WindowButton(Close)` 统一 `Host.Close()`：`Up_SlaveForm` 升级中断确认、`Warn_SlaveForm` Esc/确定/关闭三路等价、`Theme_SlaveForm` 底部“完成”按钮语义均保持原样 |
| 缩放 | 复用 AntdUI 的 `Resizable` + `EnableHitTest`（8×DPI 边缘命中）。按各窗体现有能力显式配置；固定尺寸窗体（Warn、Theme，以及现状不允许缩放的窗体）设 `Resizable = false`、`EnableHitTest = false` |
| 贴靠布局（Snap Layouts） | 仅 `ShowMaximize && Resizable` 的窗体启用：对最大化/还原按钮矩形在 `WM_NCHITTEST` 返回 `HTMAXBUTTON`（Win11 生效；Win10 同值退化为普通命中，点击仍由 Chrome 处理），`WM_NCLBUTTONUP` 触发 `Host.MaxRestore()`。注意返回 `HTMAXBUTTON` 后该区域鼠标消息走非客户区：按钮悬停/按下状态由 Chrome 在 `WM_NCMOUSEMOVE / WM_NCLBUTTONDOWN / WM_NCLBUTTONUP / WM_NCMOUSELEAVE` 中统一驱动，不能同时依赖子控件 `Click`。**审计可缩放窗体 `MinimumSize`：换算后最小宽度 ≤500 epx（推荐 ≤330 epx）**，过大需下调，否则贴靠分区失效。固定尺寸窗体不返回 `HTMAXBUTTON`、不响应双击最大化 |
| 最大/最小化调用 | 统一走 `Host.MaxRestore()`（最大化/还原）与 `WindowState = Minimized`（最小化），不直接给 `WindowState` 赋 Maximized 以绕过 AntdUI 的 `winState`/DWM 区域维护 |
| 按钮显隐 | 由 `ThemedWindow` 的 `ShowClose / ShowMinimize / ShowMaximize` 配置（默认只显示关闭），在 `OnLoad` 前设定，不再由 Designer 控件有无决定 |
| 生命周期 | 构造函数创建 Chrome；`OnHandleCreated` 登记窗体并订阅主题；`OnLoad` 调 `AttachAnchor(...)`；`OnFormClosed` 退订、注销并 `Chrome.Dispose()` |

### 5.6 八个窗体的迁移结果

| 窗体 | 按钮配置 | 迁移后 | 删除内容 / 刷新要求 |
|---|---|---|---|
| `Master_Form` | 关闭 + 最小化（最大化不启用） | `ThemedWindow`；`PageHeader.DragMove = false` | 删除 `MasterWindowChrome.cs`、Designer 的 `ButtonHeaderClose`、`ButtonHeaderMinimize` 及颜色/位置设置；`MasterFormSkin.RefreshTheme()` 新增 |
| `DataWave_SlaveForm` | 关闭 | `ThemedWindow` | 删除 Designer `ButtonHeaderClose`、`HandleHeaderCloseClick`；`PageHeader.DragMove = false`；`DataWaveSlaveFormSkin.RefreshTheme()` 新增 |
| `Oscilloscope_SlaveForm` | 关闭 + 最大化 + 最小化（支持贴靠） | `ThemedWindow` | 删除 Designer 三个按钮、`HandleHeaderMouseDown/Close/Minimize/Maximize`、`ReleaseCapture/SendMessage` P/Invoke；`PageHeader.DragMove = false`；审计 `MinimumSize`；`OscilloscopeSlaveFormSkin.RefreshTheme()` 新增 |
| `Set_SlaveForm` | 关闭 | `ThemedWindow` | 删除 Designer `ButtonHeaderClose` 及对象初始化器颜色；表单内拖动/关闭方法与 P/Invoke；`PageHeader.DragMove = false`；`SetSlaveFormSkin.RefreshTheme()` 新增 |
| `Up_SlaveForm` | 关闭（升级中仍弹现有确认） | `FormBorderStyle.None`，`ThemedWindow`，`PageHeader.DragMove = false` | 删除对系统标题栏的依赖；`UpSlaveFormSkin` 现有 `HandleThemeChanged` 逻辑迁入 `RefreshTheme()` |
| `Reset_SlaveForm` | 关闭 | `FormBorderStyle.None`，`ThemedWindow`，`PageHeader.ShowButton = false`，`PageHeader.DragMove = false` | 删除 PageHeader 内部按钮；`ResetSlaveFormSkin` 现有 `HandleThemeChanged` 逻辑迁入 `RefreshTheme()` |
| `Warn_SlaveForm` | 关闭（锚定窗体右上角，无页头回退） | `FormBorderStyle.None`、`Resizable = false`、`EnableHitTest = false`，`ThemedWindow` | 删除系统标题栏、`WarnCloseButton`（`Controls/WarnCloseButton.cs`）、`WarnSlaveFormSkin` 中对应绑定与布局；Esc / 确定 / 关闭仍等价；`WarnSlaveFormSkin.RefreshTheme()` 新增（按当前判级 tone） |
| `Theme_SlaveForm` | 关闭 + 底部“完成”保留 | `ThemedWindow`，`PageHeader.DragMove = false` | 删除旧的标题栏配色适配（`FormCaptionBackColor` / `FormCaptionTextColor` / `BorderColor` 手工设置），由统一外壳接管；`ThemeSlaveFormSkin.RefreshTheme()` 迁入现有 `ApplyThemeVisuals` |
| `Console_SlaveForm` | — | 不纳入本次范围 | 全仓库未检索到实例化代码（仅 csproj 资源项），建议另开提交确认后删除 |

### 5.7 为什么不选另外两条路

| 备选方案 | 不采用原因 |
|---|---|
| 全部改回系统原生标题栏 + DWM 深色 | 代码最少，但 `DWMWA_CAPTION_COLOR` / `DWMWA_TEXT_COLOR` 仅 Win11 支持，Win10 上标题栏无法跟随四套主题；系统标题栏（约 32px）与现有 64px 品牌页头形成双标题栏，或删掉页头后失去品牌标、状态胶囊设计 |
| 全部使用 `AntdUI.Window` 自带标题栏（`PageHeader.ShowButton`） | 按钮尺寸、位置、悬停态由库统一控制，无法满足“全项目 44×32 DIP、距右 12 DIP”的统一规格，也与各窗体自绘 `PageHeader` 重复。AntdUI 只用于内部控件配色 |

---

## 6. 落地顺序（5 个阶段，每阶段可单独编译验收与回退）

### 阶段 1：外壳增量层（1.5–2 天）

- [ ] 新增 `UI/WindowChromeMetrics.cs`、`UI/WindowChrome.cs`、`UI/ThemedWindow.cs`（`public class ThemedWindow : AntdUI.Window`）、`Controls/WindowButton.cs`；
- [ ] `ThemedWindow` 复用 AntdUI.Window 的 `WM_NCCALCSIZE` / 边缘缩放 / `WM_DPICHANGED` / `DarkMode_Explorer`，只做增量消息（`HTMAXBUTTON`、双击、按钮、拖动）；
- [ ] `HeaderAnchor` 支持页头与窗体客户区两种锚定；按钮按 `ClientSize` 计算并挂 `SizeChanged` / `DpiChanged` / 布局后重算；
- [ ] DWM 单一写入方：`Dark = true` + `BorderColor` + `FormCornerPreference`；删除 P/Invoke 34–36 方案；
- [ ] 先迁移 `Master_Form`、`Oscilloscope_SlaveForm`（`PageHeader.DragMove = false`）；验证外观、拖动（单次触发）、关闭、最大化、贴靠、跨屏 DPI；
- [ ] 删除 `MasterWindowChrome.cs`、两个窗体的 Designer 窗口按钮与重复 P/Invoke；`CaptureDesignBounds` / `ScaleChildren` / `FormAutoScaler` 排除 `WindowButton`。

### 阶段 2：其余窗体迁移（2 天）

- [ ] 迁移 `DataWave_SlaveForm`、`Set_SlaveForm`；
- [ ] 迁移 `Up_SlaveForm`、`Reset_SlaveForm`（`PageHeader.ShowButton = false`）；
- [ ] 迁移 `Warn_SlaveForm`（无页头回退锚定、`Resizable = false`、OpaqueBack 叠放）；迁移 `Theme_SlaveForm`（加标准关闭键、保留完成按钮）；
- [ ] 删除 `Controls/WarnCloseButton.cs` 及各 Form 内重复的拖动/关闭/P/Invoke 代码；
- [ ] 每迁完一个窗体立即验证外观与既有交互（Up 升级确认、Warn 三路关闭、Theme 完成按钮）。

### 阶段 3：主题同步与刷新契约（2 天，保留旧反射做兼容）

- [ ] `Program.cs` 在 `ApplicationConfiguration.Initialize()` 后增加一次 `Application.SetColorMode(SystemColorMode.Dark)`（且在访问 AntdUI 类型前）；不写 Win10 依赖；
- [ ] `ApplyTheme` 同步 `AntdUI.Style.SetPrimary/SetSuccess/SetWarning/SetError`（+ 中性色 `Style.Set`）；不重复设置 `Config.Mode`；保留 `Invalidate(true)`；
- [ ] 8 个 Skin 实现 `RefreshTheme()`（5 个新增：Master、DataWave、Oscilloscope、Set、Warn；3 个迁移：Up、Reset、Theme）；`ThemedWindow` 统一调度；
- [ ] `ThemeChanged` 改带新旧色板参数；删除 8 处 `AttachForm` 与 4 处手工订阅；
- [ ] 先不删反射，跑一轮“四套主题 × 全部窗体”属性审计，确认每个 Skin 都已自刷新后再进入阶段 4。

### 阶段 4：删除反射与 `Shade` 清理（3–4 天）

- [ ] 删除 `ThemeManager` 的 `MapFromDefault`、`RecolorControl`、`RecolorAttachedForms`、`BuildColorProperty` 缓存与状态、`ShadeCache`、`DerivedBaseCache` 等；
- [ ] 删除 `ThemePalette` 的 `MapColor` / `TryMapExactToken` / `TryMapExactPair` / `MapSaturatedColor` / `MapNeutralColor` / `BuildNeutralStops` / `ContainsExactColor`；
- [ ] `ThemeManager` 缩减为 `Themes / CurrentPalette / ApplyTheme / ThemeChanged / AttachForm / DetachForm`；
- [ ] 新增 `StudioTheme.WithAlpha(Color, int)`；把 `Shade(alpha, Color)`（约 182 处）机械替换为 `WithAlpha`；
- [ ] 按文件迁移 `Controls` 36 个文件（316 处）与 `UI/*Skin.cs` / `Forms`（189 处）的历史色号 `Shade(r,g,b)` / `Shade(alpha,r,g,b)` 为语义令牌，每迁一个文件编译一次；
- [ ] Designer 的 903 处 `Color.FromArgb` 二选一执行并写明：A）Designer 保留默认主题占位色，运行期主题完全由 Skin 覆盖（审计只约束运行期代码）；B）逐窗体确认 Skin 已覆盖全部主题属性后，再删除对应 Designer 颜色行并做设计器往返回归；
- [ ] 最后删除 `StudioTheme.Shade(...)` 兼容层。

### 阶段 5：收尾回归（1 天）

- [ ] 按第 7 节验收清单全量验收；`grep` 审计门禁；全量 `dotnet build` 0 错误。

---

## 7. 验收清单

**编译与结构**

- [ ] `dotnet build` 0 错误（`ThemedWindow` 为 `public`，不再有 CS0060）；
- [ ] 8 个窗体全部继承 `ThemedWindow`；`MasterWindowChrome.cs`、`WarnCloseButton.cs` 已删除；P/Invoke 只存在于 `WindowChrome` 内的 `NativeMethods`；
- [ ] 审计门禁：`grep "StudioTheme.Shade("` = 0；`ThemeManager` 不再含反射遍历/映射代码；运行期代码（Controls/UI/Skins）无硬编码色号（Designer 按选定策略）。

**窗口外壳与按钮**

- [ ] 8 个窗体的关闭/最小化/最大化按钮统一为 44×32 DIP、右距 12 DIP、垂直居中（无页头 Warn 按窗体客户区右上角、距顶 16 DIP），自右向左为关闭→最大化→最小化；
- [ ] 按钮只在 `OnLoad` 定位一次是不够的：窗口缩放、最大化/还原、100%↔150% 跨屏拖动后按钮尺寸与位置仍符合上述规格；
- [ ] 悬停/按下态所有窗体一致；关闭键悬停为组件令牌定义的标准红系；按钮有 `AccessibleName` 与 Tooltip，`TabStop = false`；
- [ ] 拖动页头只触发一次移动（无 PageHeader 内置拖动叠加）；双击页头只切换一次最大化；点击按钮不会触发拖动；最大化后拖页头可还原并跟随鼠标；
- [ ] 最大化不遮挡任务栏、还原位置正确；`DWM` 边框色在失焦/聚焦、切换主题后不回退（单一写入方）；
- [ ] `Oscilloscope_SlaveForm` 可拖边缩放与最大化；Win11 悬停最大化按钮出现 Snap Layouts 且能贴靠到 1/2、1/3 等分区；其 `MinimumSize` 换算后 ≤500 epx（争取 ≤330 epx）；
- [ ] 固定尺寸窗体（Warn、Theme 等）不可拖边缩放、无最大化按钮、无双击最大化。

**窗体行为**

- [ ] `Warn_SlaveForm`（无页头）关闭键位于右上角标准位置，叠在自绘卡片上无透底杂色；Esc / 确定 / 关闭三路等价；
- [ ] `Up_SlaveForm` 升级中关闭仍弹出原有确认；
- [ ] `Theme_SlaveForm` 右上角关闭与底部“完成”等价；主题选择卡片与当前主题标记正常。

**主题切换（逐窗体，不只查主窗体）**

- [ ] 四套主题热切换：**主窗体、全部业务子窗体（Master / DataWave / Oscilloscope / Set / Up / Reset）、主题配色窗、提示窗（Warn）** 逐个检查，背景、面板、边框、标题栏/页头、文字与自绘控件配色统一，无需重开窗口；
- [ ] 每个 Skin 的显式属性都被 `RefreshTheme()` 刷新（不是仅重绘）：页头背景、状态胶囊、卡片边框、AntdUI 按钮 `DefaultBack/BackHover/ForeColor` 等无旧主题残留；
- [ ] AntdUI 内部状态色同步：`Select` 下拉弹层、`Input` / `InputNumber`、`Switch`、`Segmented` 的选中/焦点/hover 状态在四套主题下一致；
- [ ] 原生滚动条：Win11 跟随 `SetColorMode(Dark)`；Win10 走 AntdUI `DarkMode_Explorer` 路径；承载原生滚动条的自绘控件已加 `ApplyThemingImplicitly` opt-in；
- [ ] 切换回默认主题后无残留色、无逐次色相漂移；连续“默认 → 主题 A → 主题 B → 默认”两轮无漂移；特别注意继承父级背景的分割线残留与切回默认主题后的标题栏/边框色差；
- [ ] 主题切换后无事件订阅泄漏（窗体关闭后再切主题不报错、不触碰已释放控件）；
- [ ] Win11 22631 与 Win10 各跑一遍标题栏/边框：不发白、不失焦变回系统默认色。

---

## 8. 改动文件总览

**新增**

| 路径 | 说明 |
|---|---|
| `UI/ThemeCatalog.cs` | 四套主题唯一数据源（51 个语义令牌显式表） |
| `UI/PaletteBuilder.cs` | 组件态令牌派生与混色辅助（`Mix`） |
| `UI/ThemedWindow.cs` | `public class` 统一窗体基类：主题登记、刷新契约、Chrome 生命周期、`WndProc` 唯一入口 |
| `UI/WindowChrome.cs` | 增量窗口外壳：锚定/按钮定位/拖动/双击/`HTMAXBUTTON`/DWM 边框色刷新/唯一 `NativeMethods` |
| `UI/WindowChromeMetrics.cs` | 全项目唯一窗口按钮尺寸与边距常量 |
| `Controls/WindowButton.cs` | 统一关闭/最小化/最大化按钮控件（矢量绘制 + 组件令牌 + `OpaqueBack`） |

**修改**

| 路径 | 说明 |
|---|---|
| `UI/ThemeManager.cs` | 缩减为 `Themes / CurrentPalette / ApplyTheme / ThemeChanged / AttachForm / DetachForm`，同步 AntdUI 样式 |
| `UI/ThemePalette.cs` | 移除颜色映射方法，仅保留 51 个只读令牌字段与构造函数 |
| `UI/StudioTheme.cs` | 删除历史色号 `Shade`，新增 `WithAlpha`，保留令牌入口、字体与预制资源加载 |
| `Program.cs` | 一次性调用 `Application.SetColorMode(SystemColorMode.Dark)`（先于任何 AntdUI 类型访问） |
| 7 个在用的 `Forms/*.cs` 与 `*.Designer.cs` + `Theme_SlaveForm.cs` / `.Designer.cs` | 改继承 `ThemedWindow`，设置按钮显隐与 `PageHeader.DragMove = false`，删除窗口按钮、重复 P/Invoke/事件，清理硬编码色 |
| 8 个 `UI/*Skin.cs` | 移除各自的 `ThemeManager.AttachForm` 与手工订阅，实现 `RefreshTheme()`；清理 `Shade`；布局跳过 `WindowButton` |
| `Controls/*.cs`（36 个文件） | 迁移 316 处 `StudioTheme.Shade(...)` 为语义/组件令牌或 `WithAlpha` |

**删除**

| 路径 | 说明 |
|---|---|
| `UI/MasterWindowChrome.cs` | 并入 `WindowChrome` |
| `Controls/WarnCloseButton.cs` | 由统一 `WindowButton` 取代 |
| `ThemeManager` / `ThemePalette` / `StudioTheme` 内的映射、反查与 `Shade` 兼容代码 | 阶段 4 完成后删除 |
| `Forms/Console_SlaveForm.cs`（另行确认） | 全仓库未发现实例化，不纳入本次迁移，建议单独提交删除 |

**规模提醒**：`StudioTheme.Shade` 共 505 处（Controls 316 + UI/Forms 189）；Designer `Color.FromArgb` 共 903 处；改动文件数量约 60 个，排期按第 6 节 5 个阶段拆分，每阶段独立可回退。

---

## 9. 参考资料

- Material Design 3 — Design tokens：<https://m3.material.io/foundations/design-tokens>
- Carbon Design System — Color tokens & themes：<https://v10.carbondesignsystem.com/guidelines/color/overview/>
- Application.SetColorMode(SystemColorMode) Method：<https://learn.microsoft.com/en-us/dotnet/api/system.windows.forms.application.setcolormode?view=windowsdesktop-10.0>
- What's new in WinForms for .NET 10：<https://learn.microsoft.com/zh-cn/dotnet/desktop/winforms/whats-new/net100>
- Form.FormBorderColor Property：<https://learn.microsoft.com/en-us/dotnet/api/system.windows.forms.form.formbordercolor?view=windowsdesktop-10.0>
- DWMWINDOWATTRIBUTE（dwmapi.h）：<https://learn.microsoft.com/zh-cn/windows/win32/api/dwmapi/ne-dwmapi-dwmwindowattribute>
- Support snap layouts for desktop apps on Windows 11：<https://learn.microsoft.com/en-us/windows/apps/desktop/modernize/ui/apply-snap-layout-menu>
- AntdUI Theme 文档：<https://gitee.com/hotabbit/AntdUI/blob/main/doc/wiki/en/Theme.md>
- 本机核对：AntdUI 2.4.19 `AntdUI.dll` 与 .NET 10.0.16 `System.Windows.Forms.dll` 反编译（`Window`、`BaseForm`、`Config`、`Style`、`PageHeader`、`Win32`、`Application.SetColorMode`、`Form` 托管 DWM 属性）