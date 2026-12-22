# 项目文字显示美化方案｜LG Production System

> 适用范围：`LG_Production_System`（.NET 10 WinForms + AntdUI 2.4.19）
> 目标：解决「文字太挤、暗光看不清、各窗体字号忽大忽小、文字贴着控件」四类文字显示问题。**不改业务逻辑、不改交互流程、不改主题切换机制、不引入新依赖**
> 状态：**v1.1 已按《项目文字显示美化方案 可行性分析》（S1–S10）修订并落地实施**——2026-12-21 验收：`dotnet build` 0 错 0 警、`Tools/ui-audit.ps1` 20/20 PASS、运行期探针与实机截图核对通过
> 编制日期：2026-12-19　修订日期：2026-12-21
> 代码基线：`master@b9e20ca`（v1.0 现状盘点基线）；实施基线 `219a446`（T1–T5 落地，同批完成目录重组：`UI/{Theme,Layout,Shell,Skins,Drawing}`、`Forms/`、`Controls/{Common,Master,Reset,Settings,Theme,Upgrade,Warn,Waveform}`）

**v1.1 修订记录（对应可行性分析 S1–S10）**

| 条目 | 修订/落地内容 | 位置 |
|---|---|---|
| S1 | T2 改为「只缩不放」：`FontScale = Math.Min(1F, Scale / FontScaleDivisor)`，删除 `MinFontScale/MaxFontScale`；效果对照表按 B 重算；验收口径改为「`Scale ≥ 1.0` 时同层级同档；`Scale < 1.0` 只允许按 Snap 结果下移」 | `UI/Layout/SkinLayoutEngine.cs`；§4-T2 |
| S2 | 新增盒高判定式与最小窗口表：8 窗体 `minScale` 统一 0.85（Set 为 0.85×dpi）；`SkinLayoutEngine.ApplyMinimumWindowSize()` 在布局前写入 `Host.MinimumSize` | `UI/Skins/*.cs`、`Forms/Oscilloscope_SlaveForm.Designer.cs`、`Forms/Up_SlaveForm.Designer.cs`；§4-T2 |
| S3 | 行高/盒高统一：`MinTextHeight(pt) = 偶化(LineHeightPx(pt) + 4)`（9→20、10→22、11→24、13→26、14→28、18→36、22→42、34→62）；Designer 18pt 标题盒高 34→36；门禁 18 盒高表同步 | `UI/Theme/UiTypography.cs`、`Tools/ui-audit.ps1`；§4-T3 |
| S4 | 占位符统一 ≥ 7:1（`PlaceholderText` 权重 0.86，四主题最差 7.78:1）；`DangerBadgeText` 写明 0.45（最差 5.80:1）；`TextMuted` 注明背景限定（不得画在 `SurfaceRaised` 上）；50% 亮度数值注明取四主题最差 | `UI/Theme/ThemeDerived.cs`、`Tools/ui-audit.ps1` 门禁 16；§4-T4 |
| S5 | 三族字体回退恢复：`HarmonyOS Sans SC→微软雅黑→Microsoft YaHei`、`Bahnschrift→Segoe UI`、`Cascadia Mono→Consolas`；`NormalizeFont` 把旧族名（微软雅黑/Microsoft YaHei→UiFontFamily，Segoe UI→NumericFontFamily，Consolas→MonoFontFamily）归一 | `UI/Theme/StudioTheme.cs`；§4-T1 |
| S6 | 新增「宽度规则」与 Set 参数行 9F 例外登记；宽文案嫌疑清单登记在 §4-T3；2026-12-21 实机回归后 Set 底部注释、Up 底部注脚、Master 时钟胶囊已修复（见 §10.4） | §4-T1、§4-T3、§10.4 |
| S7 | 门禁 16 占位阈值 6→7；门禁 18/19 扫描范围扩到 7 窗体（补入 `Set_SlaveForm`）；`SkinLayoutEngine` 增加 `#if DEBUG` 运行期文字自检 | `Tools/ui-audit.ps1`、`UI/Layout/SkinLayoutEngine.cs`；§4-T5 |
| S8 | 缩略预览卡 `ThemePreviewCard` 豁免 9pt 地板：`PreviewFont` 按卡面比例缩放，不参与档位吸附与门禁 14/18 | `Controls/Theme/ThemePreviewCard.cs`；§4-T2 |
| S9 | 状态行、目标口径、缩放表、效果表、盒高表、派生色表、门禁表、改动文件总览、窗体数、风险表同步 | 本文 |
| S10 | 提交拆分：T1–T5 已由 `219a446` 提交；v1.1 修订（S1–S9）保留在工作区，建议按「P0 缩放与最小窗口 / 文档与门禁」拆两次提交后打 `v1.1-text` 标签 | §5 |

**编号约定**：文字类工作项 `T1–T5`，优先级 `P0`（直接对应四类抱怨）> `P1`（门禁与验收）。每项按「现状（证据）→ 目标 → 方案 → 改动点 → 验收」组织。

---

## 0. 摘要

四个问题在代码里对应的是同一根因链：**排版没有单一数据源**——字号写在各窗体 Designer、Skin、自绘控件三处，随各自画布比例连续缩放并被 9pt 下限一刀切；文字盒仍是按 7–8pt 画的，运行时被抬到 9pt 后顶满边框；颜色上基础令牌达标，但派生色与 `WithAlpha` 文字把对比度拉到 1.9–4.4:1，小字细笔画再打一折。

| 用户感受 | 代码根因（实测） | 方案项 |
|---|---|---|
| 一个界面字体小、另一个界面字体特别大 | 同一「卡片标题」层级：Oscilloscope 16pt、DataWave/Set 12pt、Up 11.5pt、Master 10.5pt；Designer 共 227 处显式字体，字号 5.6–22pt（29 个不同值）；7 套缩放规则让字号随窗口在 0.31–1.6 倍间连续变化（Reset 20pt 最大变 32pt）；`UiFont` 内置 9pt 钳制又把小字全部压成 9pt | T1、T2 |
| 太挤、字体与控件贴太近 | 68 个单行标签的设计高度只有 12–16px，却按 7–8pt 设计、运行时被钳到 9pt（行高约 15px）；Master 左卡「端口」标签底 y=221、下拉框顶 y=222（间距 **1px**）；标题与副标题 0–2px；自绘控件文字左内边距 `2px` | T3 |
| 暗光下看不清字 | 基础文字令牌 8.1–17.6:1 达标；但 `PlaceholderText` 2.5–3.2:1、`TraceChipFore` 1.9–2.3:1、`OscilloscopeChannelView` 用 alpha 80–190 画文字（1.98–5.29:1）；截图实测 9pt 细字峰值像素亮度只有 (130,151,166)（令牌为 (174,194,209)）；按 50% 屏幕亮度模拟 `TextMuted` 降到 3.13:1；含中文的文案用 Cascadia Mono 显示 | T4 |
| 字号不统一 | `UiTypography` 已有 `SectionTitleSize/BodySize/MinimumSize` 三个常量，但外部引用为 **0**，尚未落地；Up 窗体 Designer 仍用 微软雅黑/Consolas/Segoe UI，与其他窗体不同族 | T1 |

对应 5 个工作项：

| 编号 | 工作项 | 优先级 | 预估工作量 | 主要收益 |
|---|---|---|---|---|
| T1 | 统一字体族与五级文字阶梯 / 五档数字阶梯 | P0 | 1–1.5 天 | 跨窗体同层级字号一致；删除 5–8pt 原始字号 |
| T2 | 字号缩放改「档位吸附 + 只缩不放」，并用 `MinimumSize` 兜底最小窗口 | P0 | 0.5–1 天 | 字号只落在 8 个允许值；大窗口不虚大、小窗口不缩没 |
| T3 | 间距与呼吸感：盒高、行距、控件内边距 | P0 | 1–1.5 天 | 不顶边、不贴控件、不压标题 |
| T4 | 暗光可读性：对比度红线 + 派生色 / alpha 文字整改 | P0 | 1–1.5 天 | 四套主题 50% 亮度模拟下仍可读 |
| T5 | 静态门禁与验收（`ui-audit.ps1` 扩展） | P1 | 0.5–1 天 | 防回退、可机检 |

合计 **4–6.5 人天**（单人，含四主题与三档分辨率人工回归），拆 5 阶段实施，每阶段独立编译、独立回退。（v1.1 注：按可行性分析 §6 重估为全量 6–10 人天、基于工作区收尾 2–3.5 人天；本轮已按修订内容落地。）

---

## 1. 目标与验收口径

把四句主观要求转成可量化的验收指标：

| 用户要求 | 量化口径 | 现状实测 |
|---|---|---|
| 不要太挤 | 单行文字盒高度 ≥ `LineHeightPx(pt) + 4` 并向上取偶（9pt→20px、10pt→22px、11pt→24px、13pt→26px、14pt→28px、18pt→36px、22pt→42px、34pt→62px）；块间距 ≥ 标题组→内容 12px、卡片内边距 ≥ 16px、行距 ≥ 8px | 68 个文字盒 12–16px；标题→副标题 0–2px；卡片内边距 12–20px 混用 |
| 字体与控件不要贴太近 | 标签→输入控件垂直 ≥ 6px、同行水平 ≥ 8px；控件内文字到边框 水平 ≥ 10px / 垂直 ≥ 6px；自绘控件文本距边 ≥ 8px | Master 多处 1–4px；`WaveInstrumentViews` 左内边距 2px |
| 暗光也能看清字 | 信息文字对比度（四套主题最差值）：正文/字段标签 ≥ 15:1，辅助说明 ≥ 11:1，占位符 ≥ 7:1，禁用态 `TextMuted` ≥ 8:1（仅限 `Surface`/`ControlBack` 底，不得画在 `SurfaceRaised` 上）；**50% 亮度模拟**（RGB×0.5，启发式）下：正文 ≥ 4.5:1（四主题最差 4.64:1）、辅助 ≥ 3:1（最差 3.61:1）；禁止 alpha 文本；9pt 小字用实色且颜色不低于 `TextSecondary` 档 | 基础令牌 8.1–17.6:1；派生/alpha 文本 1.9–5.7:1；TextMuted 50% 亮度 3.13:1 |
| 统一字体大小 | 全项目文字字号只落在 `AllowedSizes = {9, 10, 11, 13, 14, 18, 22, 34}` 8 档（文字角色档 `{9,10,11,13,18}` + 数字角色档 `{11,14,18,22,34}`，13/14 为公共档）；**同层级跨窗体必须同档**（`Scale ≥ 1.0` 时字号恒等于基准；`Scale < 1.0` 时只允许按 Snap 结果下移）；缩略预览 `ThemePreviewCard` 例外不参与档位约束；同屏文字档位 ≤ 5；字号只允许档位吸附，不连续缩放 | Designer 5.6–22pt 共 29 个不同字号；Skin 5–17pt（Set 皮肤 23 处调用、13 种）；控件 5.2–34pt（约 30 种） |

---

## 2. 现状盘点（2026-12-19 实测）

### 2.1 字号来源与分布

**（1）Designer 显式字体**（`Forms/*.Designer.cs`，正则 `\.Font = new Font(...)` 统计）：

| Designer 文件 | 显式字体数 | 字号范围 | < 9pt 数 | 带字体的控件中 H<18px 数 | 典型贴边控件 |
|---|---:|---:|---:|---:|---|
| `Master_Form.Designer.cs` | 64 | 7–17pt | 40 | 24 | `LabelPortSelectA(h=13)`、`LabelFormulaTitle(h=14)`、`LabelSensorAMeta(h=16)` |
| `DataWave_SlaveForm.Designer.cs` | 58 | 6–20pt | 37 | 20 | `LabelHeaderKicker(6pt,h=12)`、`LabelLinkSubtitle(6pt,h=14)`、`LabelPortCaption(8pt,h=14)` |
| `Up_SlaveForm.Designer.cs` | 49 | 6–16pt | 35 | 13 | `LabelHeaderKicker(6pt,h=12)`、`LabelLinkSubtitle(7.5pt,h=14)`、`LabelProgressCaption(7.5pt,h=16)` |
| `Oscilloscope_SlaveForm.Designer.cs` | 30 | 5.6–22pt | 21 | 6 | `LabelViewHint(5.6pt,h=12)`、`LabelChartSubtitle(8pt,h=12)` |
| `Reset_SlaveForm.Designer.cs` | 19 | 7–20pt | 7 | 5 | `LabelResetNote(7.5pt,h=16)`、`LabelResetProtocol(7.5pt,h=16)` |
| `Set_SlaveForm.Designer.cs` | 1 | 6.5pt | 1 | 0 | 其余控件字体全部在 `SetSlaveFormSkin.cs` 里用 `UiFont(...)` 赋值 |
| `Theme_SlaveForm.Designer.cs` | 6 | 8.2–16pt | 3 | 0 | 字体主要在 `ThemeSlaveFormSkin.cs` |
| `Warn_SlaveForm.Designer.cs` | 0 | — | — | — | 全部自绘控件：`5.25–10.5F × LayoutScale` |

**（2）Skin 与自定义控件里的字号字面量**：

- `SetSlaveFormSkin.cs` 23 处 `UiFont/NumericFont/MonoFont` 调用：原始字号 **5、5.5、5.6、6、6.5、7、7.5、8、8.5、9、9.5、12、17**（13 种），如 `subtitle.Font = MonoFont(5.5F)`（507 行）、`nameLabel.Font = UiFont(8.5F)`（630 行）、`writeButton.Font = UiFont(7F, Bold)`（667 行）；
- `ResetSlaveFormSkin.cs` 4 处（7.5 / 8 / 9 / 12）、`ThemeSlaveFormSkin.cs` 4 处（8.8 / 9 / 10 / 16）；
- 31 个自绘控件里还有约 30 种原始字号（5.2–34pt），如 `Oscilloscope.cs:148-154`、`DataWaveform.cs:153-159`、`WaveInstrumentViews.cs:129/269-273`、`WarnCardView.cs:491-498`（`6.75F × LayoutScale`）、`WarnRailView.cs:306-309`（`5.25F × LayoutScale`）。

**（3）关键机制：9pt 钳制只兜底、不统一**：

- `StudioTheme.UiFont/NumericFont/MonoFont(size, style)` 内部先走 `UiTypography.ClampSize(size)`（`StudioTheme.cs:681-696`）→ **任何 < 9F 的入参在运行期都会变成 9pt**，于是控件里 5.2 / 6.2 / 6.4 / 7.2 / 8.2 全部变成同一个 9pt，设计层级消失；
- `SkinLayoutEngine.ScaleChildren` 对 Designer 字体做 `designFontSize × FontScale` 后同样 `ClampScaledSize(9F)`（`SkinLayoutEngine.cs:328-336`），但 **控件 Bounds 仍按 7–8pt 设计高度还原** → 文字盒装不下 9pt 字；
- 唯一绕过下限的路径：`ParamRowViews.cs:231` 直接调 `StudioTheme.GetOrCreateFont(StudioTheme.MonoFontFamily, Math.Max(3.8F, Font.Size * 0.72F), ...)`，9pt 父字体得 6.48pt、理论下限 3.8pt；
- `UiTypography` 现有 5 个常量：`WindowTitleSize=18F`（外部 1 处引用）、`HintSize=9F`（6 处）、`SectionTitleSize=12F / BodySize=10F / MinimumSize=9F`（外部引用 **0** 处）——阶梯表尚未真正启用。

**（4）同层级跨窗体对比（设计基准值，运行期还会被缩放）**：

| 层级 | Master | DataWave | Oscilloscope | Set | Up | Reset |
|---|---|---:|---:|---:|---:|---:|
| 页头标题（最终统一 18pt，由 `UiTypography` 重设） | 15→18 | 20→18 | 22→18 | 18 | 16→18 | 13→18 |
| 卡片/面板主标题 | 10.5 / 13 / 14 | 12 | **16** | 12 | 11.5 | 11 / 13 |
| 说明/副标题 | 7–8 | 6–7.5 | 5.6–8 | 5–7.5 | 6–7.5 | 7.5–8 |
| 字段标签 | 7–8 | 6–8 | 5.6–8.5 | 5–7.5 | 6.5–8 | 7.5–8 |
| 文本最大字号（非页头） | 17（页头）、14 | 20 | 22 | 17 | 16 | 20 |

同一「面板主标题」Oscilloscope 为 16pt，Master 的 `LabelSamplingTitle` 只有 10.5pt（**1.5 倍差**）；`LabelViewHint` 5.6pt、Set 的 `rangeLabel` 5F 都是文字，却被钳成 9pt 后与 8.5pt 的 `nameLabel` 一样大。

**（5）7 套缩放规则**：

| 窗体 | 设计画布 | 轴向 | 缩放范围 | DPI 处理 | 字号实际倍率 |
|---|---|---|---|---|---|
| Master | 1514×860 | 独立（X/Y 分开） | 0.62–1.60 | `scaleByDpi=true` | 0.62–1.60× |
| Oscilloscope | 1514×860 | 等比 | **0.31–1.30** | `scaleByDpi=true` | 0.31–1.30×（0.31 时所有字都被压到 9pt） |
| DataWave | 1784×860 | 等比 | 0.70–1.25 | `scaleByDpi=true` | 0.70–1.25× |
| Set | 1514×860 | 等比 | 0.62–1.00×dpi | `scaleByDpi=false`，`FontScaleDivisor=dpi` | ≤ 1.00× |
| Reset | 946×569 | 等比 | 0.62–**1.60** | `scaleByDpi=true` | 0.62–1.60×（20pt→32pt） |
| Up | 1200×920 | 等比 | 0.80–1.25 | `scaleByDpi=true` | 0.80–1.25× |
| Theme / Warn | 720×480 等 | 各自 `ScaleResolver` / `ComputeLayoutScale`（0.7–4.0） | 自定义 | 自定义 | 0.7–4.0×（受窗体尺寸约束） |

> **v1.1 实施后（2026-12-21）**：字号倍率全部统一为 `FontScale = Math.Min(1F, Scale / FontScaleDivisor)`（只缩不放，大窗恒为 1.0）；8 个窗体 `minScale` 统一 0.85（Set 为 `0.85 × dpi`），`Host.MinimumSize` 由 `SkinLayoutEngine.ApplyMinimumWindowSize()` 按「设计宽高 × 0.85」写入；见 §4-T2 最小窗口表。

**（6）字体族不一致**：`StudioTheme` 定义三族 `HarmonyOS Sans SC / Bahnschrift / Cascadia Mono`（缺省回退 微软雅黑 / Segoe UI / Consolas），但 `Up_SlaveForm.Designer.cs` 仍写死 `微软雅黑 ×24 / Consolas ×15 / Segoe UI ×2`；`StudioTheme.NormalizeFonts` 只处理「规范族缺失→回退」，不会把 微软雅黑 归一到 HarmonyOS。另外 Master/Oscilloscope/DataWave 有大量中文文案挂在等宽字体上（如 `LabelSensorAMeta`「端口 A 未连接」用 Cascadia Mono，CJK 走字体链接回退，笔画与拉丁字符不一致、更细更暗）。

### 2.2 拥挤与贴边（实测）

**（1）盒高与 9pt 钳制错配**：汉字 9pt 行高约 15–16px，而 Designer 里按 7–8pt 画的单行标签高度只有 12–16px。典型：

- `Master_Form.Designer.cs`：`LabelPortSelectA / LabelBaudRateA / LabelSensorAConnect`、`LabelFormulaTitle` h=13–14px；`LabelSensorAMeta / LabelSensorAAge / LabelSensorCMeta`、`LabelSamplingEnglish` h=16px；
- `DataWave_SlaveForm.Designer.cs`：`LabelHeaderKicker(h=12)`、`LabelLinkSubtitle(h=14)`、`LabelPortCaption(h=14)` 等 20 处；
- `Up_SlaveForm.Designer.cs`：`LabelHeaderKicker(h=12)`、`LabelLinkSubtitle(h=14)` 等 13 处；
- `Oscilloscope_SlaveForm.Designer.cs`：`LabelViewHint(h=12)` 等 6 处。

**（2）Master 左卡（PanelSensorA，360×310）实测间距**：

| 相邻元素 | 现状 | 问题 |
|---|---|---|
| `SensorATitleLabel` y12 h22 → `LabelSensorAEnglish` y36 | 间隙 **2px** | 标题与副标题贴住 |
| 读数槽 `PanelSensorAReadout` 底 y184 → `LabelSensorAMeta` y190 h16 | 间隙 6px、盒高 16px | 9pt 字顶满盒 |
| `LabelSensorAMeta` 底 y206 → `LabelPortSelectA` y208 h13 | 间隙 **2px**、盒高 13px | 标签贴元信息且装不下 9pt |
| `LabelPortSelectA` 底 y221 → `SensorAPortSelector` y222 h36 | 间隙 **1px** | 标签直接压在输入框边框上 |
| 下拉框底 y258 → `SensorAZeroButton` y266 h32 | 间隙 8px | 尚可 |
| 归零按钮右 x152 → `LabelSensorAFooter` x160 | 水平 8px、文字 y274 与按钮 y266 垂直错位 | 垂直未居中对齐 |
| `PanelSamplingSettings`：`LabelSamplingTitle` y12 h20 → `LabelSamplingEnglish` y32 | 间隙 **0px** | 标题与副标题完全贴住 |
| `LabelCBase` 右 620 → `SensorCValueInput` x624 | 水平 **4px** | 标签贴输入框 |
| `LabelPeriodUnit` 右 296 → `ButtonPeriodPlus` x300 | 水平 **4px** | 单位贴按钮 |

**（3）自绘控件内边距**：`WaveInstrumentViews.cs:359/389` `paddingX = Math.Max(2, (int)Math.Round(2F * uiScale))` → 文字距控件左边界只有 **2px**，`captionTop = bounds.Top + 8 × uiScale`；`FormulaChainView.cs:157-159` 说明文字用 alpha 215 的强调色画在 10% 填充的卡片上；`ReadoutFrame.cs:129` 的 tag 文字距框边同样缺少统一内边距常量。

### 2.3 暗光可读性（实测）

**（1）基础语义色令牌达标**（WCAG 相对亮度对比度，对 `Surface`）：

| 令牌 | 深空青 | 午夜蓝 | 琥珀暖光 | 石墨高对比 |
|---|---:|---:|---:|---:|
| TextPrimary | 17.0 | 16.8 | 16.6 | 17.6 |
| TextSecondary | 13.2 | 13.4 | 12.0 | 14.7 |
| TextTertiary | 11.3 | 11.6 | 9.8 | 11.8 |
| TextMuted | 10.0 | 10.3 | 8.1 | 10.0 |
| Success / Warning / Danger | 10.6 / 10.2 / 6.7 | 10.2 / 10.8 / 7.2 | 9.9 / 8.5 / 6.0 | 11.5 / 11.6 / 6.8 |
| AccentDim（仅作描边/轨道） | 3.6 | 3.1 | 3.6 | 5.3 |

**（2）派生色 / alpha 文字把对比度拉到红线以下**（四套主题取值范围）：

| 位置 | 现值公式 / alpha | 对 `Surface`（或 `ControlBack`）对比度 | 判定 |
|---|---|---:|---|
| `ThemeDerived.PlaceholderText` | `Mix(CardBorder, TextTertiary, 0.27)` | **2.53–3.19** | 不达标（< 4.5） |
| `ThemeDerived.TraceChipFore` | `Mix(ChannelB, CtaText, 0.66)` | **1.87–2.30** | 不达标 |
| `ThemeDerived.ResetSubText` | `Mix(AccentDim, TraceThreshold, 0.65)` | 4.47–5.83 | 小字不达标（< 11） |
| `StudioTheme.AccentDim` 直接当文字色（`UpSlaveFormSkin.cs:472`、`DataWaveform.cs:1184`） | 令牌本身 | **3.08–5.28** | 不达标 |
| `OscilloscopeChannelView.cs:221-224`：secondary@180 / muted@150 / 置灰@92 / 置灰@80 | `WithAlpha` | 正常 5.29–7.85 / **3.82–4.44**；置灰 **2.64–2.94** / **1.98–2.14** | 不达标 |
| `OscilloscopeChannelView.cs:243`：value@190 / 无值@120 | `WithAlpha` | 9.55–10.05 / 4.51–4.67 | 无值态不达标 |
| `UpLinkStatusView.cs:113` | `TextSecondary@150` | 4.92–5.70 | 小字不达标 |
| `ThemePreviewCard.cs:187/210` | `TextMuted@150` / `@120` | 4.35–4.44 / 2.9–3.2 | 预览注释不可辨 |
| `FormulaChainView.cs:159` | `accentColor@215` | 依赖强调色，约 7–9 | 改实色 |
| `SetSlaveFormSkin.cs:297` | `Mix(AccentDim, TraceThreshold, 0.67)` | 4.6–5.8 | 小字不达标 |

**（3）截图实测（`shot.png`，1514×860，默认主题，scale=1.0）**：在标签文字包围盒内取最亮像素：

| 标签 | 设计字号→运行字号 | 令牌值（RGB） | 实测峰值像素 | 与 `Surface` 实测对比度 | 令牌名义对比度 |
|---|---|---|---|---:|---:|
| `LabelSensorAMeta`「端口 A 未连接」 | 7.4→9pt Cascadia Mono | (174,194,209) | **(130,151,166)** | **6.06** | 10.01 |
| `LabelPortSelectA`「端口」 | 8→9pt Cascadia Mono | (186,205,220) | (152,174,190) | 8.00 | 11.25 |
| `LabelSensorAEnglish`「通道 01…」 | 8→9pt Bahnschrift | (159,231,228) | (124,202,204) | 9.79 | 11.7 |
| `LabelSensorAHint`「● 离线」 | 7→9pt HarmonyOS | (174,194,209) | (174,194,209) | 10.01 | 10.01 |

结论：**9pt 常规字重 + 小字号的细笔画经 ClearType 抗锯齿后峰值亮度只有令牌值的 60%–75%**，再叠加低亮度屏幕就迅速不可读。

**（4）50% 屏幕亮度模拟**（全部 RGB×0.5，对 `Surface`）：

| 颜色 | 100% 亮度 | 70% | 50% |
|---|---:|---:|---:|
| TextPrimary | 17.0 | 8.51 | **4.67** |
| TextSecondary | 13.2 | 6.74 | **3.83** |
| TextTertiary | 11.3 | 5.86 | **3.40** |
| TextMuted | 10.0 | 5.28 | **3.13** |
| 实测峰值 (130,151,166) | 6.06 | 3.44 | **2.23** |

→ 暗光下只有 `TextPrimary` 档还能保持 ≥4.5:1，`TextMuted`/细笔画的 9pt 小字必然糊掉。所以「暗光能看清」不能只靠换色，必须 **提档（颜色层级）+ 加粗/加大（字号字重）+ 去 alpha + 去 CJK 等宽混排** 四件事一起做。

**（5）`TextMuted` 被大量用于常驻信息文字**：运行时 `Controls/UI/Forms` 中 `TextMuted` 出现在 `ForeColor` / `DrawString` / 画刷相关代码约 132 处（24 个文件），其中多为副标题、提示语、元信息等需要看清的文字，而不是禁用态。

---

## 3. 方案总览

```
┌──────────────────────────── UiTypography（唯一排版令牌） ───────────────────────────┐
│ 字体族：UI = HarmonyOS Sans SC / Numeric = Bahnschrift / Mono = Cascadia Mono       │
│ 文字档（TextRole）：Title 18B · Heading 13B · Subheading 11B · Body 10 · Caption 9 │
│ 数字档（NumericRole）：Display 34B · Hero 22B · Value 18B · Metric 14B · Input 11B  │
│ 行高/盒高：LineHeightPx(pt)=ceil(pt×1.667)；MinTextHeight=LineHeightPx+4（取偶）     │
│ 间距阶梯：4 / 6 / 8 / 12 / 16 / 24（4px 网格）                                       │
│ 字号吸附：SnapFontSize(size) → 只允许 {9,10,11,13,14,18,22,34}                       │
└──────────────────────────────────────────────────────────────────────────────────┘
        ▲ 取字号/字体                  ▲ 布局缩放                       ▲ 文字取色
┌───────┴────────────┐  ┌──────────────┴──────────────┐  ┌───────────┴──────────────┐
│ Forms/*.Designer   │  │ SkinLayoutEngine             │  │ 文字色分级（T4）          │
│ 基准字号只用 9/10/ │  │ FontScale=Min(1, Scale/Div)  │  │ 标题/正文/字段 → TextPrimary │
│ 11/13/18 + 数值档   │  │ 只缩不放；字号 = Snap(设计值× │  │ 副标题/单位 → TextSecondary  │
│ Skin / Controls    │  │ FontScale)；MinimumSize 兜底 │  │ TextMuted 仅禁用态           │
│ 全部改调 UiTypography│ │ 页头标题固定 18              │  │ 禁止 WithAlpha 文本          │
│                    │  │ 自定义 UiScale 同样走 Snap   │  │ 缩略预览按比例例外           │
└────────────────────┘  └─────────────────────────────┘  └──────────────────────────┘
        ▲ 盒高/间距规则（T3）              ▲ 静态门禁（T5）：Tools/ui-audit.ps1
```

**原则**：

1. **SSOT**：字号、行高、盒高、间距全部由 `UiTypography` 定义，Designer/Skin/控件只引用角色，不再写自己的数字；
2. **只收口、不推翻**：继续用 `StudioTheme` 共享字体缓存、`SkinLayoutEngine` 与现有 51+3 个色板令牌，不新建主题体系；
3. **可机检**：每条规则都能在 `ui-audit.ps1` 里静态判定（字号白名单、alpha 文本计数、对比度表、盒高/间距采样）；
4. **热路径零新增开销**：字体继续走 `StudioTheme` 进程级缓存；`SnapFontSize` 只是 8 项常量表的循环，不产生分配；T4 只改颜色取值，不加分支。

---

## 4. 分项方案

### T1 统一字体族与「五级文字 + 五档数字」字号阶梯（P0）

#### 目标

- 全项目 UI 文字只有 5 个文字档 + 5 个数字档；每个控件/标签都能说出它属于哪个角色；
- 字体族统一：含中文/混排文案一律 `UiFontFamily`；纯数字读数用 `NumericFontFamily`；纯 ASCII 等宽（时间、版本、日志、十六进制）用 `MonoFontFamily`；**禁止用等宽字体渲染中文**；
- 删除所有 < 9pt 的原始字号（`5F / 5.5F / 5.6F / 6F / 6.2F / 6.4F / 6.5F / 6.8F / 7F / 7.2F / 7.4F / 7.5F / 7.875F / 8F / 8.2F / 8.5F / 8.8F` 等）。

#### 字号阶梯

| 角色（`TextRole`） | 字号 | 字重 | 字体族 | 用途 | 现状归并（→ 新档） |
|---|---:|---|---|---|---|
| `Title` | 18pt | Bold | UI | 页头标题（固定，不参与缩放） | 已统一 18；Designer 占位 13–22 → 18 |
| `Heading` | 13pt | Bold | UI | 卡片/面板主标题：「感测头 A」「测量结果 C」「实时轮廓」「连接与升级方式」 | 10.5 / 11.5 / 12 / 13 / 14 / 16 → 13 |
| `Subheading` | 11pt | Bold | UI | 分区小标题、列头、卡内子标题、表格分组 | 10.5 / 11 / 11.5 / 12 → 11 |
| `Body` | 10pt | Regular（按钮/强调 Bold） | UI | 字段标签（端口/波特率/采样周期/基准 C…）、按钮文字、输入框文字、正文说明 | 7–10 混用 → 10 |
| `Caption` | 9pt | Regular | UI（纯数字可用 Mono/Numeric） | 副标题、单位、提示、时间、版本、状态胶囊、元信息、版本号 | 5–8.5 → 9 |

| 数字角色（`NumericRole`） | 字号 | 字重 | 用途 | 现状归并 |
|---|---:|---|---|---|
| `Display` | 34pt | Bold | 固件环形进度百分比 | 34（保留） |
| `Hero` | 22pt | Bold | 主读数占位、超大三通道读数 | 18 / 20 / 22 → 22 |
| `Value` | 18pt | Bold | 通道大读数、复位结果大数字、全量程数值 | 14 / 16 / 17 / 18 / 20 → 18（次级 14 归 `Metric`） |
| `Metric` | 14pt | Bold | 卡内关键数值、倒计时、合计值 | 11–14 → 14 |
| `Input` | 11pt | Regular/Bold | 输入框、下拉框、步进器数值 | 9–12 → 11 |

补充规则：

- 大于 18pt 的字号只允许出现在数字显示档，不得用于文字标题或按钮；
- 同一个窗体里文字档最多同时出现 `Heading / Subheading / Body / Caption`（Title 固定）+ 数字档，不允许再出现 12、12.5、13.5、15、16、17、20 等中间值；
- `UiTypography` 中现有 `SectionTitleSize(12F) / BodySize(10F) / HintSize(9F)` 的命名收敛为 `HeadingSize / BodySize / CaptionSize`，`MinimumSize = CaptionSize = 9F`；旧名（`WindowTitleSize / SectionTitleSize / HintSize`）保留为兼容别名，**v1.1 发布后的下一版删除**（v1.1 仍保留，已无外部引用依赖）。
- **字体前置条件与回退（S5）**：不随安装包分发字体；目标机未安装 `HarmonyOS Sans SC / Bahnschrift / Cascadia Mono` 时，`StudioTheme.Resolve*FontFamily` 依次回退 `微软雅黑 → Microsoft YaHei`、`Segoe UI`、`Consolas`；`NormalizeFont` 把旧族名（`微软雅黑 / Microsoft YaHei` → `UiFontFamily`，`Segoe UI` → `NumericFontFamily`，`Consolas` → `MonoFontFamily`）归一到当前可用族。验收：无 HarmonyOS 字体的机器上启动，界面回退到微软雅黑、无方框/宋体突变。
- **Set 参数行例外登记（S6）**：`SetSlaveFormSkin` 的 17 行参数行采用「参数名 `UiFont(9F)`、输入/下拉 `NumericFont(9F)`、副行说明 Caption 9」，低于 Body 10 / Input 11；理由：17 行参数在 1514×860 设计画布内放不下 10/11 档，层级改由「颜色（Primary/Secondary）+ 字重」区分。`ParamRowViews` 副行 `SnapFontSize(Font.Size × 0.72)` 同样落 9pt，属同一例外。其余窗体不适用该例外。

#### 代码接口（`UI/UiTypography.cs` 扩展）

```csharp
/// <summary>文字角色：全项目仅允许这五档文字字号</summary>
internal enum UiTextRole
{
    /// <summary>页头标题 18pt Bold（固定不缩放）</summary>
    Title,
    /// <summary>卡片/面板主标题 13pt Bold</summary>
    Heading,
    /// <summary>分区小标题/列头 11pt Bold</summary>
    Subheading,
    /// <summary>正文/字段标签/按钮 10pt</summary>
    Body,
    /// <summary>副标题/单位/提示 9pt</summary>
    Caption
}

/// <summary>数字显示角色：只用于读数与输入值，不用于文字标题</summary>
internal enum UiNumericRole
{
    /// <summary>环形进度百分比 34pt Bold</summary>
    Display,
    /// <summary>主读数占位 22pt Bold</summary>
    Hero,
    /// <summary>通道大读数/结果数字 18pt Bold</summary>
    Value,
    /// <summary>卡内数值/倒计时 14pt Bold</summary>
    Metric,
    /// <summary>输入框/下拉/步进数值 11pt</summary>
    Input
}

internal static class UiTypography
{
    /// <summary>允许出现的全部字号档位（吸附目标）</summary>
    public static readonly float[] AllowedSizes = { 9F, 10F, 11F, 13F, 14F, 18F, 22F, 34F };
    // v1.1：不再设 MinFontScale / MaxFontScale —— 字号倍率由 SkinLayoutEngine 按「只缩不放」计算
    // FontScale = Math.Min(1F, Scale / FontScaleDivisor)

    /// <summary>取文字角色字号（pt）</summary>
    public static float SizeOf(UiTextRole role)
    {
        switch (role)
        {
            case UiTextRole.Title: return 18F;
            case UiTextRole.Heading: return 13F;
            case UiTextRole.Subheading: return 11F;
            case UiTextRole.Body: return 10F;
            default: return 9F;
        }
    }

    /// <summary>取数字角色字号（pt）</summary>
    public static float SizeOf(UiNumericRole role)
    {
        switch (role)
        {
            case UiNumericRole.Display: return 34F;
            case UiNumericRole.Hero: return 22F;
            case UiNumericRole.Value: return 18F;
            case UiNumericRole.Metric: return 14F;
            default: return 11F;
        }
    }

    /// <summary>按文字角色取界面字体：Heading/Subheading/Title 默认 Bold，Body/Caption 默认 Regular</summary>
    public static Font FontOf(UiTextRole role, bool? isBold = null)
    {
        bool bold = isBold ?? (role == UiTextRole.Title || role == UiTextRole.Heading || role == UiTextRole.Subheading);
        return StudioTheme.UiFont(SizeOf(role), bold == true ? FontStyle.Bold : FontStyle.Regular);
    }

    /// <summary>按数字角色取数字字体（Bahnschrift），默认 Bold</summary>
    public static Font NumericFontOf(UiNumericRole role, bool isBold = true)
    {
        return StudioTheme.NumericFont(SizeOf(role), isBold == true ? FontStyle.Bold : FontStyle.Regular);
    }

    /// <summary>单行行高（px，96 DPI 基准）：ceil(pt × 1.667)</summary>
    public static int LineHeightPx(float size)
    {
        return (int)Math.Ceiling(size * 1.667F);
    }

    /// <summary>单行文字盒最小高度（px）：行高 + 4 并向上取偶</summary>
    public static int MinTextHeight(float size)
    {
        int raw = LineHeightPx(size) + 4;
        return raw + (raw % 2);
    }

    /// <summary>字号吸附：吸附到 AllowedSizes 中最近的一档，等距时取小档，不低于 9pt</summary>
    public static float SnapFontSize(float size)
    {
        float best = AllowedSizes[0];
        float bestDistance = float.MaxValue;
        for (int i = 0; i < AllowedSizes.Length; i++)
        {
            float distance = Math.Abs(AllowedSizes[i] - size);
            if (distance < bestDistance - 0.001F)
            {
                bestDistance = distance;
                best = AllowedSizes[i];
            }
        }

        return best;
    }
}
```

#### 各窗体映射要点（主要项）

| 窗体 | 现有代表值 | 收敛后 |
|---|---|---|
| Master | 感测头 A 13 / 测量结果 C 14 / 采样标题 10.5 / 遥测标题 10.5 | Heading 13：感测头 A、测量结果 C、三块面板标题统一 13 Bold |
| Master | 字段标签 7–8 / 按钮 8.5–14 / 输入 11 / 提示 7.4–8 | 字段标签与按钮 Body 10（归零按钮 Bold，+/- 符号按钮可用 `Value` 数字档）；输入 `Input` 11；提示 Caption 9 |
| DataWave | 卡片标题 12 / 下拉 10 / 副标题 6 | 卡片标题 Heading 13；下拉 `Input` 11；副标题/提示 Caption 9 |
| Oscilloscope | 卡片标题 16 / 副标题 8 / 控件读数 18 | 卡片标题 Heading 13；副标题 Caption 9；读数 `Value` 18（大读数 `Hero` 22） |
| Set | 卡片标题 12 / 名称 8.5 / 说明 5–7.5 / 全量程 17 | 卡片标题 Heading 13；参数字段名 Body 10；说明 Caption 9；全量程数值 `Value` 18 |
| Up | 卡片标题 11.5 / 字段 8 / 输入 9–11 / 大数字 16 | 卡片标题 Heading 13；字段 Body 10；输入 `Input` 11；进度值 `Hero/Value` |
| Reset | 复位标题 11 / 大数字 20 / 波特率 16 / 按钮 12 | 复位标题 Heading 13；结果数字 `Value` 18；波特率 `Value` 18；开始按钮 Body 10 Bold（或 Subheading 11 Bold） |
| Warn / Theme | 自绘 5.25–10.5 × LayoutScale / 16–13.5 | 标题 `Title` 18（WarnCardView 已用）；正文 Body 10；注释 Caption 9；预览卡标题 Heading 13 |

#### 改动点

- `UI/Theme/UiTypography.cs`：新增 `UiTextRole / UiNumericRole / AllowedSizes / FontOf / NumericFontOf / LineHeightPx / MinTextHeight / SnapFontSize`；
- `UI/Theme/StudioTheme.cs`：`UiFont/NumericFont/MonoFont` 保留 `ClampSize` 兜底，但把 `ClampSize` 改为 `SnapFontSize`（入参不在档位表则吸附，杜绝 9.25 / 11.3 这类值）；`NormalizeFonts` 增加「微软雅黑→HarmonyOS Sans SC、Segoe UI→Bahnschrift、Consolas→Cascadia Mono（仅当目标族已安装）」，目标族未安装时切回回退族（S5，见上文前置条件）；
- 7 个窗体的 Designer / Skin / 31 个自绘控件：按上表替换字号字面量；`ParamRowViews.cs:231` 的 `Math.Max(3.8F, Font.Size * 0.72F)` 改为 `FontOf(UiTextRole.Caption)`；含中文的 `MonoFont(...)` 调用改 `UiFont(...)`。

#### 验收

- `new Font(` 只出现在 `StudioTheme.cs`（缓存创建处）与 Designer 占位中，Designer 占位字号 ∈ `AllowedSizes`；
- 所有 `UiFont/NumericFont/MonoFont/FontOf/NumericFontOf` 入参 ∈ `AllowedSizes`；`GetOrCreateFont(` 直接调用仅存在于 `StudioTheme.cs / UiTypography.cs / SkinLayoutEngine.cs`；
- `dotnet build` 0 错 0 警。

---

### T2 字号缩放改「档位吸附 + 只缩不放」，并以 `MinimumSize` 兜底最小窗口（P0）

#### 现状

- `SkinLayoutEngine.cs:209/328-336`：`FontScale = Scale / FontScaleDivisor`，`target = ClampScaledSize(designSize × FontScale)` → 字号随几何比例连续变化，Master 最大 1.6×、Reset 最大 1.6×、Oscilloscope 0.31–1.3×；不同窗体 `FontScaleDivisor` 还不一致（Set 除以 dpi、其余不除）；
- 自定义控件的 `UiScale`（`Oscilloscope.UiScale / DataWaveform.UiScale / WaveInstrumentViews.UiScale / Warn*.LayoutScale / ThemePreviewCard.scale`）各自乘字号，不走同一策略。

#### 目标

- **字号永远只落在 `AllowedSizes` 的 8 个档位上**；
- **只缩不放**（S1 方案 B）：`FontScale = Math.Min(1F, Scale / FontScaleDivisor)`——`Scale ≥ 1.0` 时任何窗体、任何 DPI 下角色字号恒等于基准（「同层级同档」成立）；`Scale < 1.0` 时字号按几何比例回缩并吸附，不放大跨档；
- 页头标题继续固定 18pt（现有 `UiTypography.ApplyPageHeader / ApplyCustomPageHeader / ApplyHeaderTitle` 在 layout 末尾重设的机制保留）；
- 各窗体 `FontScaleDivisor` 的差异消除：DPI 的影响已由「pt 是物理单位 + 几何缩放按 DPI 归一」承担，统一按 `FontScale = Math.Min(1F, Scale / FontScaleDivisor)`；Set 的 `FontScaleDivisor = dpi` 保留（它把 125%/150% 下的物理放大抵消为 1.0），其余窗体 `FontScaleDivisor = 1` 时直接吃 `Scale`；
- **最小窗口（S2）**：所有窗体 `minScale = 0.85`（Set 为 `0.85 × dpi`）；`SkinLayoutEngine.ApplyMinimumWindowSize()` 在算出 `DpiScale` 后、读取 `Host.ClientSize` 前写入 `Host.MinimumSize = ceil(设计宽高 × Dpi系数 × 0.85) + 窗口边框`，用户无法把窗口拖到文字装不下的尺寸；
- **缩略预览例外（S8）**：`ThemePreviewCard` 等缩略示意不参与档位吸附与 9pt 地板，按卡面比例缩放（`PreviewFont`）。

#### 算法（`SkinLayoutEngine.ScaleChildren`）

```csharp
// 现状：targetFontSize = UiTypography.ClampScaledSize(designFontSize * FontScale);
// 改为：
float rawSize = designFontSize * FontScale;
float targetFontSize = UiTypography.SnapFontSize(rawSize);
if (Math.Abs(child.Font.Size - targetFontSize) >= 0.25F)
{
    child.Font = GetScaledFont(child.Font, targetFontSize);
}
```

并在 `ApplyLayout()` 里按「只缩不放」计算 `FontScale`（删除 `UiTypography.MinFontScale / MaxFontScale`）：

```csharp
// ApplyLayout（v1.1）：只缩不放，Scale ≥ 1.0 时恒为 1.0
FontScale = Math.Min(1F, Scale / FontScaleDivisor);
```

#### 最小窗口与 minScale（S2）

判定式：`LineHeightPx(SnapFontSize(pt × FontScale)) ≤ 设计盒高 × Scale`。按 `MinTextHeight = 偶化(LineHeightPx + 4)`，各档文字装进自己盒子的最低 `Scale`：

| 字号 / 设计盒高 | 9pt / 20px | 10pt / 22px | 11pt / 24px | 13pt / 26px | 18pt / 36px |
|---|---:|---:|---:|---:|---:|
| 所需 Scale ≥ | 0.80 | 0.78 | 0.80 | 0.85 | 0.87 |

统一 `minScale = 0.85`（13pt 以上靠 Snap 下移一档仍可装入），并由 `SkinLayoutEngine.ApplyMinimumWindowSize()` 写入 `Host.MinimumSize`：

| 窗体 | 设计客户区 | minScale（改前 → 改后） | 最小客户区 @125% DPI（实测） |
|---|---:|---|---:|
| Master | 1514×860 | 0.62 → 0.85 | 1609×914 |
| Set | 1514×860 | 0.62 → 0.85（`0.85 × dpi`） | 1609×914 |
| Oscilloscope | 1514×860 | 0.31 → 0.85（Designer `MinimumSize` 480×320 → 1287×731） | 1609×914 |
| DataWave | 1784×860 | 0.70 → 0.85 | 1896×957 |
| Up | 1200×920 | 0.80 → 0.85（Designer `MinimumSize` 1080×860 → 1020×782） | 1275×978 |
| Reset | 946×569 | 0.62 → 0.85 | 1006×605 |
| Theme | 720×480 级 | 0.70 → 0.85（构造与 `ComputeLayoutScale` 下限） | 714×544 |
| Warn | 自绘（`Resizable=false`） | 0.75 → 0.85（`ComputeLayoutScale` 下限） | 900×600（自尺寸） |

> 取舍：不接受 8pt 紧凑档，坚持「无 < 9pt」红线；若业务必须允许更小窗口，应先放大对应文字盒，而不是放宽 `minScale`。

自定义控件与自定义缩放窗体（不走 `SkinLayoutEngine` 的路径）同样处理：

- `Oscilloscope / DataWaveform / OscilloscopeChannelView / OscilloscopeLegendView / OscilloscopeRecordView / OscilloscopeOverviewView / WaveInstrumentViews / FormulaChainView / TrendSparkline / ThemePreviewCard`：`Font = UiFont(baseSize * CurrentScale)` → 先乘再 `UiTypography.SnapFontSize(...)`（或直接用 `FontOf/UiFont` 传入 `SnapFontSize(baseSize * CurrentScale)`）；
- `ThemeSlaveFormSkin`、`WarnSlaveFormSkin` 自己的 `scale`：同上；Warn 五个自绘控件的 `LayoutScale` 乘法后统一吸附（其设计基准字号同步按 T1 改为 9/10/11/13）。

#### 效果对照（按 S1-B「只缩不放」重算，以 T1 收敛后的基准字号为例）

| 角色（基准） | 原表现（v1.0，各窗体/窗口） | 新表现（v1.1：`FontScale = Min(1, Scale/Divisor)` → Snap） |
|---|---|---|
| Heading 13 | Master 13×0.62=8.1→钳 9；Reset 13×1.6=20.8；Oscilloscope 16×1.3=20.8 | `Scale ≥ 1.0` → 恒 13；`Scale 0.85` → 11.05 → 11；`Scale 0.66` → 8.6 → 9 |
| Body 10 | Master 10×1.6=16；DataWave 10×0.7=7→钳 9 | `Scale ≥ 1.0` → 恒 10；`Scale < 1.0` → 9.0–9.9 → 9（小窗紧凑态） |
| Caption 9 | Oscilloscope 9×0.31=2.8→钳 9；Reset 9×1.6=14.4 | 恒 9（9pt 下限，不再放大） |
| 数值 Value 18 / Hero 22 / Display 34 | Master 1.6× 放大到 28.8 / 35.2 / 54.4 | `Scale ≥ 1.0` → 恒 18 / 22 / 34；`Scale 0.85` → 15.3→14 / 18.7→18 / 28.9→34；`Scale 0.66` → 11.9→11 / 14.5→14 / 22.4→22 |
| 页头标题 18 | 各窗体最终 18 | 固定 18（不参与 Snap） |

> 注：v1.0 表内「11.7–14.95 → 13 或 14」「9.0–11.5 → 9/10/11」等为旧 0.90–1.15 方案的算错值，已按 S1-B 重算替换。`Scale ≥ 1.0` 时所有窗体、所有 DPI 下角色字号恒等于基准，「同层级同档」成立。

#### 改动点

- `UI/Layout/SkinLayoutEngine.cs`：`FontScale = Math.Min(1F, Scale / FontScaleDivisor)`（只缩不放）；`ClampScaledSize` → `SnapFontSize`；新增 `ApplyMinimumWindowSize()` 写 `Host.MinimumSize`；`#if DEBUG` 在布局末尾执行 `RunTextSelfCheck`；
- 各 Skin（`UI/Skins/*.cs`）`ApplyLayout`/`RefreshTheme`：`minScale` 统一 0.85（Master 0.62→0.85、Oscilloscope 0.31→0.85、DataWave 0.70→0.85、Reset 0.62→0.85、Up 0.80→0.85、Set 构造 0.62→0.85 且 `Layout.MinScale = 0.85 × dpi`、Theme 0.7→0.85、Warn `ComputeLayoutScale` 0.75→0.85）；`ApplyHeaderTitle`、`ApplyPageHeader` 的固定字号不被吸附覆盖；
- 自定义 `UiScale` 控件：字号乘法套 `SnapFontSize`；`Controls/Theme/ThemePreviewCard.cs` 用 `PreviewFont(baseFont, scale)` 按卡面比例缩放（S8 例外）；
- Designer `MinimumSize`：`Forms/Oscilloscope_SlaveForm.Designer.cs` 480×320 → 1287×731、`Forms/Up_SlaveForm.Designer.cs` 1080×860 → 1020×782（其余窗体由 `ApplyMinimumWindowSize()` 运行期写入）。

#### 验收

- 任意窗口尺寸下运行时的 `control.Font.Size` 均 ∈ `AllowedSizes`（Debug 构建由 `SkinLayoutEngine.RunTextSelfCheck` 输出 `[UI自检]` 日志；`ui-audit.ps1` 门禁 14 静态核对调用点）；
- `Scale ≥ 1.0` 时同层级跨窗体同档；`Scale < 1.0` 只允许按 Snap 结果下移一档（如 Body 10 → 9）；
- 窗口无法被拖小于上表 `MinimumSize`；最小窗口下无重叠、无裁切（逐窗体实机截图核对）。

---

### T3 间距与呼吸感：盒高、行距、控件内边距（P0）

#### 间距阶梯（4px 网格）

`4 / 6 / 8 / 12 / 16 / 24 px`（设计坐标，96 DPI 基准），所有新数值只从这 6 个值里取。

| 场景 | 最小间距 | 说明 |
|---|---:|---|
| 单行文字盒高度 | 见下表 | 取代当前 12–16px 的「贴字盒」 |
| 字段标签 → 输入控件（上下） | **6px** | Master 当前 1–2px；Up/Reset/DataWave 同类布局同样检查 |
| 同行标签 → 输入框（左右） | **8px** | 「基准 C」→输入框当前 4px；`ms`→`+` 当前 4px |
| 主标题 → 副标题 | **4px** | 当前 0–2px |
| 标题组 → 内容 | **12px** | |
| 卡片内边距（四边） | **16px** | 当前 12–20px 混用；小卡片不小于 12px |
| 卡片/分区之间 | **12px / 16px** | 同组卡片 12px，跨分区 16px |
| 控件内文字到边框 | 水平 **≥ 10px**，垂直 **≥ 6px** | 含按钮、输入框、下拉框、自绘卡片 |
| 自绘控件文本距绘制边界 | **≥ 8px** | `WaveInstrumentViews.paddingX` 2→10；`ReadoutFrame` 的 tag 左起 ≥ 8px |
| 相邻可点击控件 | **8px** | |
| 表单行间距（多行表单） | **8px** | Set 的 17 行参数、Up 的日志/统计行 |
| 状态胶囊/徽标文字到边框 | 水平 **8px**，垂直 **4px** | 高度随字号取 `MinTextHeight` 以上 |
| 图标/色点 → 文字 | **8px** | |

**文字盒高度表**（由 `UiTypography.MinTextHeight(size)` 统一给出）：

| 字号 | `LineHeightPx(pt)`（96 DPI 基准） | 单行文字盒最小高度 `MinTextHeight` | 按钮/输入/下拉最小高度 |
|---|---:|---:|---:|
| 9pt（Caption） | 16px | **20px** | 32px |
| 10pt（Body） | 17px | **22px** | 36px |
| 11pt（Subheading/Input） | 19px | **24px** | 36px |
| 13pt（Heading） | 22px | **26px** | — |
| 14pt（Metric） | 24px | **28px** | — |
| 18pt（Title/Value） | 31px | **36px** | — |
| 22pt（Hero） | 37px | **42px** | — |
| 34pt（Display） | 57px | **62px** | — |

> 统一口径（S3）：`LineHeightPx(pt) = ceil(pt × 1.667)`；`MinTextHeight(pt) = 偶化(LineHeightPx(pt) + 4)`（奇数 +1）。`MinTextHeight` 是 **96 DPI 设计基准值**；运行期物理高度 = 设计盒高 × Scale × DpiScale，门禁 18 比的是 Designer 设计坐标。Designer 中三个 18pt 页头/分区标题盒高已从 34px 改为 36px（`Master_Form`、`DataWave_SlaveForm`、`Oscilloscope_SlaveForm`）。

#### Master 左卡（PanelSensorA）整改示例（先做样板，再推广）

| 元素 | 现状（y / 高度 / 字体） | 目标（y / 高度 / 字体） |
|---|---|---|
| 卡片顶内边距 | 标题 y12 | y10（10–36，26px，Heading 13） |
| 副标题 | y36 / 16px / 8pt→9pt（与标题间隙 2px） | y40 / 20px / Caption 9（间隙 4px，至 y60） |
| 读数槽 | y64 / 120px（至 184） | y68 / 112px（至 180，腾出 8px） |
| 端口元信息 | y190 / 16px / 7.4→9pt | y188 / 22px / Body 10（间隙 8px，至 y210） |
| 「端口 / 波特率 / 连接」标签 | y208 / 13px / 8→9pt | y216 / 22px / Body 10（间隙 6px，至 y238） |
| 下拉框 / 开关 | y222 / 36px | y244 / 36px（间隙 6px，至 y280） |
| 归零按钮 | y266 / 32px | y288 / 32px（间隙 8px，至 y320） |
| 归零提示 | y274 / 18px | 与按钮同高居中 y293 / 22px；水平间距 ≥ 8px |
| 卡片底内边距 | 310 − 298 = 12px | 332 − 320 = 12→16px（卡片高 310→336，**+26px**） |

腾挪来源：读数槽 120→112（−8px）、标题组上移 2px、上方间距压缩（−4px）；仍需要的约 14px 从「趋势区」高度 184→170 回收（`TrendC` y416→y438、h184→170），总画布 1514×860 不变。其余两卡（感测头 B 同构；测量结果 C 按同样 6px/8px 规则对齐）与底部三栏按同一张表执行。

#### 各窗体整改清单（按文件）

| 窗体 / 文件 | 主要整改 |
|---|---|
| `Master_Form.Designer.cs` + `MasterFormSkin` | 三张感测头卡片按上表；底部采样/运算链/遥测三栏：标题组 0px→4px、标题组→内容 12px、`基准 C`→输入 4→8px、`ms`→`+` 4→8px、遥测三行行高 18→22、状态条 16→20 |
| `Set_SlaveForm.Designer.cs` + `SetSlaveFormSkin.cs` | 卡片标题 12→Heading 13、标题→副标题 4px；表单行标签→控件 8px、行距 8px；按钮/下拉/输入内边距统一（`Padding` 水平 ≥ 10px）；参数行容器高按 `MinTextHeight` 重算（当前多在 28–34px 之间） |
| `DataWave_SlaveForm.Designer.cs` + `DataWaveSlaveFormSkin.cs` | `LabelHeaderKicker(h=12)` 等 20 处文字盒高度改 `MinTextHeight`；卡片标题 12→13；标题→副标题 4px；卡片内边距 16px |
| `Oscilloscope_SlaveForm.Designer.cs` + `OscilloscopeSlaveFormSkin.cs` | `LabelViewHint(h=12)` 等 6 处盒高；卡片标题 16→13；卡片内边距 16px；通道卡内文字行距 ≥ 8px |
| `Up_SlaveForm.Designer.cs` + `UpSlaveFormSkin.cs` | 13 处 h=12–16 的文字盒；卡片标题 11.5→13；字段标签 8→10 且高度 22；拖放槽/进度区的说明文字距边 ≥ 8px |
| `Reset_SlaveForm.Designer.cs` + `ResetSlaveFormSkin.cs` | 5 处 h=16 文字盒→20/22；标题 11→Heading 13；页脚提示 8pt→Caption 9 且高度 20；`FooterBrand` 与 `FooterHint` 间距 ≥ 12px |
| `Theme_SlaveForm` + `ThemeSlaveFormSkin.cs` | 页脚提示 8.8→Caption 9、按钮/当前主题标签间距 8px；预览卡内边距按比例保持 ≥ 10px |
| 自绘控件 | `WaveInstrumentViews.cs` paddingX 2→10、captionTop 8→10；`ReadoutFrame.cs` tag 左距 ≥ 8px；`FormulaChainView` 说明文字距卡边 ≥ 8px；`WarnCardView/WarnMessageView/WarnRailView` 文本距边 ≥ 8×LayoutScale；`SideNav` 菜单项图标与文字间距 ≥ 8px |

#### 改动方式（两级）

1. **静态几何整改（主）**：直接改 Designer 的 `Bounds`/`Size` 与 Skin 里的运行时 `Bounds` 以符合上表；文字盒高度的唯一来源是 `UiTypography.MinTextHeight(size)`，Skin 里动态创建的 Label 用它算高度（如 `SetSlaveFormSkin`、`ResetSlaveFormSkin` 中运行时 `new Label { Size = ... }` 处）；
2. **审计兜底（防回退）**：`ui-audit.ps1` 门禁 18/19——对 `Forms` 目录下 7 个窗体 Designer（`Master / DataWave / Oscilloscope / Up / Reset / Theme / Set`），所有带 `Font` 的 `Label` 控件：`Height >= MinTextHeight(字体档位)`（盒高表与 `UiTypography.MinTextHeight` 一致）；与下方 6px 内最近的输入控件（Select/Input/Button）不允许出现「标签底 ≤ 控件顶 < 标签底 + 6px」且水平重叠的情形。Set 其余标签由 `SetSlaveFormSkin` 工厂方法（`CreateLabel / CreateMonoLabel`）运行时生成，不在门禁 18 静态范围内，由 Debug 自检 `RunTextSelfCheck` 兜底。

#### 宽度规则（S6，v1.1 新增）

字号抬升后文字横向变长（6–8pt → 9–13pt 约 +30%–80%），固定宽度控件除高度外还要约束宽度：

| 类别 | 规则 | 清单 |
|---|---|---|
| 关键字段 / 按钮 | **不允许省略号、不允许折行**：控件宽 ≥ `TextRenderer.MeasureText(text, font).Width + 左右内边距`（内边距按 T3：水平 ≥ 10px，状态胶囊 ≥ 8px） | 端口、波特率、采样周期、基准 C、实测读数及单位（`mm` / `ms`）、按钮文案、状态胶囊 |
| 非关键 Caption / 说明 | 允许 `AutoEllipsis` 或换行，但必须逐项登记 | 侧栏导航说明（允许省略）、长说明文字（允许折行） |
| Set 参数行 | 9F 为例外登记（见 T1 补充规则）；参数名与输入值必须完整显示 | 17 行参数名、全量程数值 |
| 缩略预览 | `ThemePreviewCard` 按比例缩放，不套 9pt 地板与宽度规则 | 主题预览卡 |

**验收**：逐窗体检查「关键文案省略/折行清单 = 0」（运行期探针量测控件宽 vs 文本 `MeasureText` 宽）。

**v1.1 宽文案嫌疑清单与回归结果（最小窗口 Scale 0.85；原生尺寸 Scale 1.0 下为 0）**

| 窗体 | 控件 | 现象 | 处理结果（2026-12-21 实机回归） |
|---|---|---|---|
| Set | `LabelDetectionNote`、`LabelMeasureNote` | 文案宽略超盒宽（最小窗口折行后被盒高裁切） | **已修复**：文案按语义显式分两行，盒 `(24,650,525,40)`，原生/最小窗均完整显示 |
| Up | `LabelDeviceHint`、`LabelProtocolFooter` | 文案宽略超盒宽（最小窗口折行裁切） | **已修复**：`LabelProtocolFooter` 宽 220→300；`LabelBootloaderFooter` 左移 252→336、宽 300→216 让位；`LabelDeviceHint` 宽 224→244 |
| Master | `LabelClock` | 时钟胶囊右缘与右上角窗口按钮区域重叠，原生尺寸与最小窗口均被截断（如只显示 `12–21 10:`） | **已修复**：`LabelClock` 宽 122→150；`MasterFormSkin.ArrangeHeaderChips` 按「页眉宽 − 窗口按钮预留宽」限位，空间不足时三枚页眉胶囊整体左移（已登记 `ExternallyPlaced`） |
| Master | `LabelSensorAUnit` / `LabelSensorBUnit`（"mm"）、`LabelSensorCHint` | 探针提示盒宽不足（最小窗口） | 实机截图为完整显示，保留观察 |
| Reset | 动态卡片序号 `AddCardIndex`（40×18 放 13pt）、`AddCardSubtitle`（高 `14×scaleY` 放 9pt） | 盒高矮于字高（运行期 `new Label`，不在门禁 18 范围） | 最小窗口实机截图（1006×605）无可见裁切，暂保留 |

#### 验收

- Master 左卡按上表截图对照：标签→下拉框 6px、标题→副标题 4px、文字盒高度 ≥ 20/22px；
- 全部窗体无文字被裁切（逐窗体实机截图检查，见 §10 验收记录）；
- `ui-audit.ps1` 的盒高/间距检查 0 违规；
- 关键文案省略/折行清单 = 0（上表 Set / Up / Master 时钟已于 2026-12-21 修复并截图核对；侧栏导航的 `AutoEllipsis` 属「非关键 Caption」，按宽度规则允许，见 §10.4）；

---

### T4 暗光可读性：对比度红线 + 派生色 / alpha 文字整改（P0）

#### 对比度红线（四套主题统一，取最差主题）

| 文字层级 | 颜色令牌 | 全亮显示器最低对比度 | 50% 亮度模拟最低 |
|---|---|---:|---:|
| 标题、正文、字段标签、按钮、输入值、关键提示 | `TextPrimary` / `BodyText` | **≥ 15:1** | **≥ 4.5:1** |
| 副标题、单位、辅助说明、元信息、版本/时间 | `TextSecondary` | **≥ 11:1** | **≥ 3:1** |
| 仅装饰性、非信息文字（水印、分隔说明） | `TextTertiary` | ≥ 9:1 | — |
| 占位符 | 新 `PlaceholderText`（权重 0.86，四主题最差 **7.78:1**） | **≥ 7:1** | — |
| 禁用态 | `TextMuted`（仅此用途） | ≥ 8:1（仅对 `Surface`/`ControlBack` 底；`SurfaceRaised` 上 amber 为 7.61:1，禁用文字不得画在 `SurfaceRaised` 上） | — |
| 状态文字 | `Success / Warning / Danger / Accent` 及 `*Pale` 变体 | **≥ 4.5:1**（Danger 6.0–7.2 已达标） | — |

> 50% 亮度模拟为 RGB×0.5 的启发式近似，表内数值取**四主题最差**：正文 4.64:1、辅助 3.61:1。

**用法硬规则**：

1. 信息类文字（包括所有 9pt Caption）颜色不得低于 `TextSecondary`；`TextMuted` **只允许**用于禁用/不可用态与装饰元素，禁止再做副标题、提示、元信息、页脚说明，且禁用文字不得画在 `SurfaceRaised` 底上（amber 7.61:1 < 8:1）；
2. 禁止用 `StudioTheme.WithAlpha(...)` 给任何 `DrawString` / `ForeColor` / 文字画刷上透明度——弱化只用「换颜色档位」实现，不用 alpha；`WithAlpha` 仅用于填充、描边、光晕、网格；
3. 纯数字/ASCII 才可用等宽字体；含中文文案一律 `HarmonyOS Sans SC`（消除 CJK 字体链接回退造成的细笔画）。

#### 派生文字色重定义（`UI/ThemeDerived.cs`）

| 派生色 | 现公式 → 现对比度 | 新公式 → 新对比度（四主题） |
|---|---|---|
| `PlaceholderText` | `Mix(CardBorder, TextTertiary, 0.27)` → 2.53–3.19 | `Mix(ControlBack, TextTertiary, 0.86)` → **四主题最差 7.78:1**（amber @ `ControlBack`，≥ 7:1） |
| `TraceChipFore` | `Mix(ChannelB, CtaText, 0.66)` → 1.87–2.30 | 实色 `TextTertiary` → **11.3–12.5**（对 `Surface`） |
| `ResetSubText` | `Mix(AccentDim, TraceThreshold, 0.65)` → 4.47–5.83 | 实色 `TextSecondary` → **12.0–14.7** |
| `DangerBadgeText` | `Mix(AccentTrack, DangerPale, 0.25)`（v1.0 表与实现不一致） | 保留 `Mix(AccentTrack, DangerPale, 0.45)`（权重 0.45）→ **四主题最差 5.80:1**（amber @ `SurfaceRaised`）≥ 4.5 达标；9pt 及以下小字可改实色 `DangerPale` |
| `AccentButtonFore / WriteButtonFore / LinkPillFore` | 11.1–16.1 / 8.9–10.8 / 7.1–8.5 | 已达标，保留 |

#### alpha 文字与低对比文字清理清单

| 文件:行 | 现状 | 新做法 |
|---|---|---|
| `Controls/OscilloscopeChannelView.cs:221-224` | `accent/primary/secondary/muted = WithAlpha(..., 255/120/180/92/150/80)` | 全部实色：primary=`TextPrimary`、secondary=`ScopeTextSecondary`、muted=`ScopeTextMuted`、accent=`ChannelAccent`；`IsDimmed` 置灰只降颜色档（primary→`TextSecondary`，secondary→`ScopeTextMuted`），不再用 alpha |
| `OscilloscopeChannelView.cs:243-247` | 无值态 `TextPrimary@120`、有值 `ChannelAccent@120` | 无值 `TextTertiary` 实色；置灰 `ScopeTextMuted` 实色 |
| `Controls/UpLinkStatusView.cs:113` | `SolidBrush(WithAlpha(TextSecondary, 150))` | `SolidBrush(StudioTheme.TextSecondary)` |
| `Controls/FormulaChainView.cs:159` | `captionBrush = WithAlpha(accentColor, 215)` | `StudioTheme.AccentPale` 或 `TextSecondary` 实色 |
| `Controls/DataWaveform.cs:1184` | `WithAlpha(AccentDim, 172)` 文本 | `StudioTheme.TextTertiary` 实色 |
| `Controls/ThemePreviewCard.cs:187/210` | `TextMuted@150` / `@120` 预览注释 | `TextSecondary` 实色（预览示意也需可辨） |
| `UI/UpSlaveFormSkin.cs:472` | `valueColor = StudioTheme.AccentDim` | `StudioTheme.TextTertiary` 或 `ScopeTextSecondary` |
| `UI/SetSlaveFormSkin.cs:297` | `Mix(AccentDim, TraceThreshold, 0.67)` | `StudioTheme.ScopeTextSecondary` |
| `UI/SetSlaveFormSkin.cs:506/519` | `subtitle = ResetSubText` / `index = TraceChipFore` | 随 ThemeDerived 新定义自动变亮（→ `TextSecondary` / `TextTertiary`） |
| `UI/ResetSlaveFormSkin.cs:491/521` | `TraceChipFore` / `ResetSubText` | 同上随 ThemeDerived 自动修复 |
| `UI/SetSlaveFormSkin.cs:808/918` | `PlaceholderColor = PlaceholderText` | 随 ThemeDerived 自动修复（2.5–3.3 → 6.9–8.1） |
| `Controls/OscilloscopeLegendView.cs:133` | 非高亮样本 `WithAlpha(color, 70)`（图例色块，非文字） | 保留（装饰）；若图例文字同步置灰则改实色 `ScopeTextMuted` |
| `Controls/OscilloscopeChannelView.cs / WaveInstrumentViews` 其余 alpha | 光晕、描边、网格 | 保留（非文字），审计白名单只放行「非文字颜色」 |

#### 小字与字重补充

- 9pt 以下字号在 T1 全部取消；9pt Caption 的常规字重文字一律 `TextSecondary` 起步（在 50% 亮度下 3.83:1，配合提亮后达标）；关键状态/关键小标在 9pt 上用 `Bold`（如「● 在线」「● 离线」状态胶囊可保留 Bold）；
- 字段标签（「端口」「波特率」「采样周期」）由 `TextTertiary(8pt)` 升为 `Body 10pt + TextPrimary`，同时解决「小」和「暗」；
- 9pt 的等宽中文（`LabelSensorAMeta`、`LabelSensorAAge`、`LabelSensorCMeta`、`LabelSensorCAge`、`LabelFormulaTitle`、`LabelTelemetry*` 等 25 个 Master 标签，以及 DataWave/Oscilloscope 同类）改 `UiFontFamily`；只保留纯 ASCII 的等宽（`LabelClock`、版本号、日志视图、地址/十六进制）；
- 不改 4 套主题的 51 个基础语义令牌（经实测已满足红线）；只改 `ThemeDerived` 的 3 个派生文字色与调用点的使用方式。

#### 验收

- 四套主题下，所有「文字色 × 所在背景」组合的对比度脚本计算：按上表红线全 PASS；
- `WithAlpha` 出现在文字绘制路径（`DrawString` 的 brush、`ForeColor` 赋值）的次数 = 0；
- 截图按 RGB×0.5 压暗后，正文/字段标签/提示文字仍可辨认（人工核对）；
- 4 主题热切换后半透明/低对比文字不回归。

---

### T5 静态门禁与验收（P1）

#### `Tools/ui-audit.ps1` 新增门禁项

| 编号 | 指标 | 目标 | 判定方式 |
|---|---|---:|---|
| 13 | 运行时非 `StudioTheme` 处 `GetOrCreateFont(` 直接调用 | 0 | 正则扫描（白名单 `StudioTheme.cs / UiTypography.cs / SkinLayoutEngine.cs`） |
| 14 | 非允许档位字号字面量：`new Font(..., size)`（Designer）与 `UiFont/NumericFont/MonoFont(允许档位)` | 0 | 提取 `new Font` 与 `Ui*Font(` 的字面量，校验 ∈ `{9,10,11,13,14,18,22,34}`；动态参数须为 `SizeOf(...)` / `SnapFontSize(...)` |
| 15 | 文字绘制路径 `WithAlpha(` 计数 | 0 | 扫描 `DrawString/DrawText/ForeColor/.*Brush` 同行含 `WithAlpha(`；白名单：非文字描边/光晕（单独清单） |
| 16 | 派生文字色对比度（`PlaceholderText / TraceChipFore / ResetSubText / LinkPillFore / AccentButtonFore / WriteButtonFore / DangerBadgeText`）四主题最差值 | ≥ 4.5:1（`PlaceholderText` ≥ 7:1） | 解析 `ThemeCatalog` 4×54 色值 + `ThemeDerived` 权重计算相对亮度（试算底 `Surface / SurfaceRaised / ControlBack`）；v1.1 实测：其他最差 5.80:1（amber/DangerBadgeText@SurfaceRaised）、Placeholder 最差 7.78:1（amber/PlaceholderText@ControlBack） |
| 17 | 常驻信息文字使用 `TextMuted` 作为 `ForeColor`（非禁用态分支） | 0 | 扫描 `ForeColor = StudioTheme.TextMuted`（白名单：禁用态方法/独占分支，逐条登记） |
| 18 | Designer 单行文字盒高度 `< MinTextHeight(字体所属档位)` | 0 | 解析 Designer 各控件 `Font` + `Size/Bounds`，与 §4-T3 盒高表比对（Master / DataWave / Oscilloscope / Up / Reset / Theme / Set 共 7 窗体）；Set 工厂方法（`CreateLabel/CreateMonoLabel`）生成的标签与运行期 `new Label` 不在静态范围，由 Debug 自检兜底 |
| 19 | Designer 标签与正下方输入控件（Select/Input/Button）垂直间隙 `< 6px` 且水平重叠 | 0 | 解析父容器内控件矩形（仅 Designer 设计态静态检查），扫描 7 窗体；Skin 运行期重排点（Up / Reset / DataWave）列入人工清单 |
| 20 | 含中文文案使用 `MonoFont/MonoFontFamily` | 0 | 静态扫描 + 人工复核（文案例外白名单：无）；动态拼接文案需人工过清单 |

> 13–20 任一项 FAIL，`ui-audit.ps1` 返回非 0，与现有 12 项门禁同一出口。
>
> 实现边界（S7，v1.1 登记）：16 为「解析源码公式复算」而非运行时反射取值（改公式须同步脚本）；19 只认同父容器 Designer 静态坐标；20 为静态近似（动态拼接漏检）；18 不解析对象初始化器 `new Label { … }`。为此在 `SkinLayoutEngine` 增加 `#if DEBUG` 的 `RunTextSelfCheck`：每次布局末尾对可见 `Label / Button` 检查字号 ∈ `AllowedSizes`、盒高 ≥ `Font.GetHeight()`、文字色 `A == 255`，违规写 `Debug.WriteLine("[UI自检] …")`（Release 不编译）。

#### 验收总表

| 维度 | 验收方法 | 通过标准 |
|---|---|---|
| 编译 | `dotnet build LG_Production_System.slnx -nologo -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true` | 0 错 0 警 |
| 静态门禁 | `Tools/ui-audit.ps1`（含 13–20 项） | 20/20 PASS（退出码 0） |
| 字号统一 | 8 个窗体（Master / Set / DataWave / Oscilloscope / Up / Reset / Theme / Warn），在「原生尺寸 / `MinimumSize` / 常用小窗」× 100% / 125% / 150% DPI 的 DPI 感知截图中检查标题/正文/辅助字号 | `Scale ≥ 1.0` 同层级同档；`Scale < 1.0` 只按 Snap 下移；无 < 9pt；无 20pt+ 文字标题（34pt 仅数值档） |
| 暗光可读 | 四套主题 × 三档窗口；截图 RGB×0.5 模拟低亮度 | 正文/标签/提示可辨；对比度脚本全 PASS（占位符 ≥ 7:1） |
| 呼吸感 | Master 左卡样板 + 全窗体截图；盒高/间距审计 | 标签→控件 ≥ 6px、标题→副标题 ≥ 4px、文字盒高度达标、无文字裁切 |
| 关键文案 | 探针量测控件宽 vs `MeasureText` 宽 + 截图 | 关键字段/按钮省略/折行清单 = 0（已知遗留见 §4-T3） |
| 缺字体回退 | 无 HarmonyOS 字体的机器或临时隐藏字族后启动 | 回退到微软雅黑 / Segoe UI / Consolas，无方框/宋体突变 |
| 主题热切换 | 四主题切换 + 切回默认 | 文字颜色、占位色、状态色全部跟随，无残留旧色 |
| 性能 | 20Hz 界面刷新与串口采样 | 无新增分配/无卡顿（T4 只改常量与颜色取值） |

---

## 5. 落地顺序与工作量

| 阶段 | 内容 | 依赖 | 预估 | 可独立验证 |
|---|---|---|---:|---|
| P1 令牌与门禁先行 | `UiTypography` 扩展（T1 接口、档位表、`SnapFontSize`、行高/盒高函数）；`StudioTheme` 族归一与吸附；先把 13–16/18/20 门禁写成脚本基线（允许暂时 FAIL 并输出清单） | — | 0.5–1 天 | `dotnet build` + 门禁清单导出 |
| P2 字号收敛 | 7 窗体 Designer + Skin + 31 控件按 T1 阶梯替换；`ParamRowViews` 越界修复；`SkinLayoutEngine` 档位吸附（T2） | P1 | 1–1.5 天 | 门禁 13/14/17 转 PASS；三档分辨率截图 |
| P3 间距整改 | Master 左卡样板 → 其余卡片/三栏 → Set/DataWave/Oscilloscope/Up/Reset/Theme；自绘控件内边距 | P2 | 1–1.5 天 | 门禁 18/19 转 PASS；逐窗体截图 |
| P4 暗光对比度 | `ThemeDerived` 三色重定义；alpha 文字清理；`TextMuted` 降级为禁用专用；等宽中文改 UI 字体 | P1 | 1–1.5 天 | 门禁 15/16/17/20 转 PASS；四主题 × 50% 亮度截图 |
| P5 回归与文档 | 四主题热切换、性能抽检、`ui-audit.ps1` 全 PASS、README 与文档索引同步 | P2–P4 | 0.5 天 | `ui-audit.ps1` 退出码 0 |

每阶段结束单独提交，可单独回退；P2/P3/P4 可按窗体拆分提交（每窗体一提交，先做 Master 作为样板，评审通过再推广）。

> v1.1 实际执行顺序：① 修 P0/S5（字体回退）→ ② 修 P0/S1+S2（只缩不放 + 最小窗口）→ ③ S3/S4/S8 口径与豁免 → ④ S7 门禁收口与 Debug 自检 → ⑤ S9 文档同步 → ⑥ 全量回归（见 §10）。S10 提交拆分待执行：建议拆为 `P0：只缩不放 + 最小窗口 + 字体回退` 与 `P1：盒高/对比度口径 + 门禁 + 文档 v1.1` 两次提交并打 `v1.1-text` 标签。

---

## 6. 改动文件总览

| 类别 | 文件（v1.1 目录重组后路径） | 改动 |
|---|---|---|
| 排版内核 | `UI/Theme/UiTypography.cs` | 新增角色枚举、`AllowedSizes`、`FontOf/NumericFontOf/SnapFontSize/LineHeightPx/MinTextHeight`，旧常量收敛为兼容别名；v1.1 删除 `MinFontScale/MaxFontScale`，`MinTextHeight = 偶化(LineHeightPx + 4)` |
| 主题内核 | `UI/Theme/StudioTheme.cs` | `ClampSize` → 吸附；`NormalizeFonts` 三族归一；v1.1 `Resolve*FontFamily` 恢复回退（微软雅黑 → Microsoft YaHei / Segoe UI / Consolas），`NormalizeFont` 旧族名归一，新增 `ReplaceFamilyIfNeeded` |
| 布局内核 | `UI/Layout/SkinLayoutEngine.cs` | 字号吸附 `SnapFontSize`；`ClampScaledSize` 退役；v1.1 `FontScale = Math.Min(1F, Scale / FontScaleDivisor)`（只缩不放），新增 `ApplyMinimumWindowSize()` 与 `#if DEBUG` `RunTextSelfCheck` |
| 派生色 | `UI/Theme/ThemeDerived.cs` | `PlaceholderText / TraceChipFore / ResetSubText` 重定义；v1.1 `PlaceholderText` 权重 0.80→0.86（最差 7.78:1），`DangerBadgeText` 标注 0.45（最差 5.80:1） |
| 窗体皮肤 | `UI/Skins/MasterFormSkin.cs`、`SetSlaveFormSkin.cs`、`DataWaveSlaveFormSkin.cs`、`OscilloscopeSlaveFormSkin.cs`、`UpSlaveFormSkin.cs`、`ResetSlaveFormSkin.cs`、`ThemeSlaveFormSkin.cs`、`WarnSlaveFormSkin.cs` | 字号改角色/档位；动态 Label 盒高用 `MinTextHeight`；内边距；alpha 文字修正；`FontScaleDivisor` 用法统一；v1.1 `minScale` 统一 0.85（Set 为 `0.85 × dpi`）；2026-12-21 回归：`MasterFormSkin.ArrangeHeaderChips` 页眉胶囊避让窗口按钮，`Oscilloscope / DataWave / Set` 在 `ArrangeRootControls` 同步自绘控件 `UiScale` |
| 窗体设计器 | `Forms/*.Designer.cs`（8 个窗体：Master / Set / DataWave / Oscilloscope / Up / Reset / Theme / Warn；Warn 全自绘无 Designer 字体） | 字体改为档位（族统一）；标签盒高（v1.1：18pt 标题盒 34→36）；标签/控件/标题组间距；v1.1 `Oscilloscope_SlaveForm` / `Up_SlaveForm` `MinimumSize` 同步 |
| 自绘控件 | `Controls/Common/`、`Master/`、`Settings/`、`Theme/`、`Upgrade/`、`Warn/`、`Waveform/`、`Reset/` 下 30 余个控件（`Waveform/Oscilloscope.cs`、`DataWaveform.cs`、`OscilloscopeChannelView.cs`、`Master/SideNav.cs`、`Master/ReadoutFrame.cs`、`Settings/ParamRowViews.cs`、`Theme/ThemePreviewCard.cs`、`Upgrade/TelemetryLogView.cs` 等） | 字号改角色/吸附；`UiScale` 乘法后 `SnapFontSize`；内边距；alpha 文字改实色；等宽中文改 UI 字体；v1.1 `ThemePreviewCard.PreviewFont` 豁免 9pt 地板（S8） |
| 门禁 | `Tools/ui-audit.ps1` | 新增 13–20 项指标与阈值；v1.1 门禁 16 占位阈值 6→7，门禁 18 盒高表更新并纳入 `Set_SlaveForm`（7 窗体） |
| 文档 | `Docs/UI设计规范/规范文档/项目文字显示美化方案｜LG Production System.md`（本文，v1.1）、`Docs/UI设计规范/规范文档/项目文字显示美化方案 可行性分析｜LG Production System.md`（状态回写）、`Docs/UI设计规范/README.md`、`Docs/README.md`、`README.md` | 方案 v1.1、可行性分析、文档索引同步 |

---

## 7. 不做清单

- **不改** 4 套主题的 51 个基础语义令牌与主题切换机制（`ThemeCatalog / ThemePalette / ThemeManager`）；
- **不改** 窗体圆角、边框、光晕、背景网格、图标等装饰语言（`RoundedPathBuilder`、背景层、`Icon/` 预制资源不动）；
- **不改** 业务逻辑、串口/采样/波形刷新链路，不新增运行时缓存或绘制分支（T1–T4 只涉及字号、颜色取值、几何常量）；
- **不引入** 新字体文件、新 NuGet 包、新 UI 框架；
- **不做** 运行时动态字体缩放（跟随系统字体大小）——DPI 由 WinForms/AntdUI 与 `SkinLayoutEngine` 统一处理一次即可；
- **不重写** 六份 UI 设计规范与 HTML 源稿（后续如需要，再单独同步）。

---

## 8. 风险与对策

| 风险 | 表现 | 对策 |
|---|---|---|
| 字号抬升导致文字溢出 | 7–8pt→9/10pt 后原 13–16px 盒子装不下 | T3 同步放大盒高并压缩读数槽/趋势区等非文字空隙；每窗体截图核对；门禁 18/19 兜底 |
| 字号吸附造成相邻窗体仍差一档 | v1.0 的 0.90–1.15 倍率下，Body 10 在 1.15× 吸附 11、0.9× 吸附 9，且与几何缩放失配导致小窗重叠 | v1.1 只缩不放：`Scale ≥ 1.0` 恒等基准；`Scale < 1.0` 只按 Snap 下移、不放大跨档；`minScale = 0.85` + `MinimumSize` 兜底，小窗不进入重叠区 |
| 产线机器未装 HarmonyOS Sans SC | 回退失效时 GDI+ 静默换默认字体/宋体 | `Resolve*FontFamily` 真实回退微软雅黑 → Microsoft YaHei / Segoe UI / Consolas；缺字体回退纳入验收总表 |
| 字号抬升后固定宽度文案被省略 | Set / Up / Master 在最小窗口下探针检出少量宽嫌疑 | §4-T3 宽度规则：关键字段/按钮不允许省略；嫌疑项已逐项修复（Set/Up 注释与注脚、Master 时钟胶囊及页眉胶囊避让窗口按钮），其余实机截图完整显示，见 §10.4 |
| 暗光提亮后层级变平 | 所有文字都接近白 | 用「字号 + 字重 + 颜色」三层区分：Primary 正文/标题、Secondary 辅助、Tertiary 仅装饰；弱化色只用于非信息元素 |
| 自绘控件触及热路径 | 波形控件 20Hz 重绘 | 仅替换字号常量与颜色取值，不新增分支/缓存/分配；`SnapFontSize` 只在 `UiScale` 变更时计算一次；沿用 `ThemeDerived` 缓存 |
| 迁移面广（31 控件 + 7 窗体） | 漏改 / 回退 | 先做 Master 样板与门禁脚本，按窗体、按阶段提交；编译 + `ui-audit.ps1` 全 PASS 才合并 |

---

## 9. 关联文档

| 文档 | 关系 |
|---|---|
| `Docs/UI设计规范/规范文档/主题与窗口外壳统一优化方案｜LG Production System.md` | 页头标题 18pt 与 `UiTypography.ApplyPageHeader` 的出处；T1/T2 沿用「页头标题固定、窗口按钮/页头统一」的结论 |
| `Docs/UI设计规范/规范文档/项目UI代码优化方案｜LG Production System.md` | O4 共享字体缓存、O6 `SkinLayoutEngine` 收敛的前置基线；本文 T1/T2 在其上扩展 |
| `CODE_STYLE.md` 第 9 章 | 三级归属（Designer → 控件 → Skin）与界面令牌规范；本文新增规则在实施时回写 9.x |
| `Tools/ui-audit.ps1` | 现有 12 项门禁 + 本方案 T5 追加的 13–20 项（v1.1 共 20 项） |
| `Docs/UI设计规范/规范文档/项目文字显示美化方案 可行性分析｜LG Production System.md` | 本文 v1.1 修订依据（S1–S10）；其 §3/§4/§9 状态已回写 |
| `README.md` / `Docs/UI设计规范/README.md` / `Docs/README.md` | 文档索引同步 |

---

## 10. 实施与验证记录（v1.1，2026-12-21）

### 10.1 编译与门禁

| 项 | 命令 / 范围 | 结果 |
|---|---|---|
| 编译 | `dotnet build LG_Production_System.slnx -nologo -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true` | **0 错 0 警** |
| 静态门禁 | `pwsh -NoProfile -File Tools\ui-audit.ps1`（含 13–20 项） | **20/20 PASS**（退出码 0）；门禁 16：其他最差 5.80:1（amber/DangerBadgeText@SurfaceRaised）、Placeholder 最差 7.78:1（amber/PlaceholderText@ControlBack）；门禁 18/19 扫描 7 窗体（Master / DataWave / Oscilloscope / Up / Reset / Theme / Set） |

### 10.2 最小窗口实测（真实 exe，2560×1600 @125% DPI，DPI 感知，`MoveWindow` 缩小后被 `MinimumSize` 钳住）

| 窗体 | 设计画布 | minScale | 最小窗口实测（物理 px） | 与 §4-T2 预期 | 结论 |
|---|---|---|---|---|---|
| Master | 1514×860 | 0.85 | 1609×914 | 1514×860×0.85×1.25 ≈ 1609×914 | 一致，文字正常 |
| Oscilloscope | 1514×860 | 0.85 | 1609×914 | 同上 | 一致，修复后正常 |
| DataWave | 1784×900 | 0.85 | 1896×957 | 1784×900×0.85×1.25 ≈ 1896×956 | 一致，文字正常 |
| Set | 1514×860 | 0.85×dpi | 1609×914 | 同 Master | 一致，修复后正常 |
| Up | 960×736 | 0.85 | 1275×978 | 960×736×0.85×1.25 = 1020×782@96 → 1275×978 | 一致，修复后正常 |
| Reset | 757×455 | 0.85 | 1006×605 | 757×455×0.85×1.25 ≈ 1004×605 | 一致，文字正常 |

### 10.3 实机截图回归（12 张，归档于 `Docs/UI设计规范/视觉稿/文字显示验收/v1.1_实机回归_125DPI/`）

| 窗体 | 原生尺寸（1920×1130） | 最小窗口 | 核对结果 |
|---|---|---|---|
| Master | `主窗体_Master_原生_1920x1130.png` | `主窗体_Master_最小窗_1609x914.png` | 原生/最小窗均正常；时钟胶囊完整显示（`12-21 10:39:13`），侧栏 `CMOS…`、`波特率…` 省略号属允许的 Caption 省略 |
| Oscilloscope | `偏移值波形_Oscilloscope_原生_1920x1130.png` | `偏移值波形_Oscilloscope_最小窗_1609x914.png` | 原生/最小窗均正常；右栏三行通道卡英文名与「最小 — · 最大 —」完整显示不裁切 |
| DataWave | `CMOS波形_DataWave_原生_1920x1130.png` | `CMOS波形_DataWave_最小窗_1896x957.png` | 原生/最小窗均正常 |
| Set | `参数设置_Set_原生_1920x1130.png` | `参数设置_Set_最小窗_1609x914.png` | 原生/最小窗均正常；两卡底部注释两行完整显示 |
| Up | `固件升级_Up_原生_1920x1130.png` | `固件升级_Up_最小窗_1275x978.png` | 原生/最小窗均正常；底栏 `IAP · 每包 1024 字节 · CRC16-CCITT` 与 `引导模式 256000 8N1` 同行不折行，设备卡提示完整 |
| Reset | `波特率复位_Reset_原生_1920x1130.png` | `波特率复位_Reset_最小窗_1006x605.png` | 原生/最小窗均正常 |

> 截图方法：真实 exe 无命令行参数，子窗体由 Win32 坐标点击侧栏导航项打开；抓图用 `PrintWindow(hWnd, hdc, 2)`（本机 `CopyFromScreen` 会截到上层窗口，不可靠）。

### 10.4 回归发现并修复的小窗文字瑕疵（最小窗口 125% DPI）

| 序 | 窗体 / 控件 | 现象 | 根因 | 修复 |
|---|---|---|---|---|
| 1 | Oscilloscope / DataWave / Set 自绘控件（`OscilloscopeChannelView`、波形与图例、`ParamRowViews`） | Oscilloscope 通道行第二行英文与「最小 — · 最大 —」下半截被裁 | 自绘控件 `UiScale` 只在 `Skin.ApplyLayout()` 设一次，窗口缩放时引擎只做 `ScaleChildren`，不回调皮肤 → 盒缩小而字号停留在大窗口比例 | 各 Skin 在 `ArrangeRootControls` 回调中按当前比例同步 `UiScale`；`OscilloscopeChannelView.OnPaint` 两行辅助文字按控件底边反推 y 上限 |
| 2 | Set `LabelDetectionNote`、`LabelMeasureNote` | 最小窗单行折行后被 20px 盒高裁切 | 注释设计宽 525 装不下单行（实测 558 < 566 / 596） | 文案按语义显式分两行，盒改 `(24,650,525,40)`，两尺寸均两行完整显示 |
| 3 | Up `LabelProtocolFooter`、`LabelBootloaderFooter`、`LabelDeviceHint` | 最小窗底部两枚注脚折行被裁、设备卡提示折行 | 注脚盒宽 220 装不下 254；提示受 AntdUI 内部 padding 影响折行 | `LabelProtocolFooter` 宽 220→300；`LabelBootloaderFooter` 左移 252→336、宽 300→216；`LabelDeviceHint` 左移 24→14、宽 224→244 |
| 4 | Master `LabelClock` | 时钟胶囊被右上角窗口按钮区域截断（原生 `1.0×` 也只显示 `12-21 10:28:5`，最小窗更明显） | 胶囊右缘 x=1354 设计 px 伸入窗口按钮预留区（两级缩放下均重叠） | `LabelClock` 宽 122→150；`MasterFormSkin` 新增 `ArrangeHeaderChips`：按「页眉宽 − 窗口按钮预留宽」计算右限，三枚页眉胶囊整体左移并登记 `ExternallyPlaced` |

### 10.5 遗留与边界

- `Theme_SlaveForm` 无实例化入口、`Warn_SlaveForm` 仅在 Reset 失败时 `ShowDialog` 弹出，本轮用 UiProbe 承载走查，未纳入真实 exe 12 张截图；
- S5 缺字体回退已改代码逻辑，本机三族字体均已安装，未在无字体机器上实测；
- Reset 皮肤运行期动态标签（卡片序号 `40×18`、副标题高 `14×scaleY`）未改，最小窗口 1006×605 实机截图无可见裁切；
- 门禁 16 仍为「解析源码复算」，18/19 维持硬门禁未降级为报告型（S7 边界见 §4-T5）；
- S10：T1–T5 主体已由 `219a446` 提交；v1.1 修订（S1–S8 修复、门禁与文档）已由 `ec9f60c` 提交。

---

## 11. 显示打磨记录（v1.1.1，2026-12-21 下午）

> 背景：当日在 VS 设计器中删除一批控件并保存（Master：`BrandHeaderMark`、`LabelStatusRight`；DataWave：`LabelHeaderMeta`、`LabelStatusLeft`/`Right`；Oscilloscope：`LabelHeaderKicker`；Up：`LabelHeaderKicker`、`LabelHeaderMeta`、`PanelStatusBar` 及 `LabelStatus*`；Reset：`LabelFooterBrand`、`LabelResetProtocol`；Theme：`LabelHeaderKicker`）。设计器改写 `.Designer.cs` / `.resx` 带来三类回退，本轮**保留全部删除结果**，只做代码侧修复与实机打磨。

### 11.1 门禁回退修复（3 项，保留设计器删除）

| 门禁项 | 现象 | 修复 |
|---|---|---|
| `[2]` 颜色令牌注释 | 799 处 Designer 着色属性丢失 `// = StudioTheme.X` 注释 | 按 HEAD Designer 的「控件.属性 → 令牌」映射（757 条）+ 值回退表（33 条）+ 9 条窗体级属性补回注释；以 .NET `ReadAllText/WriteAllText` 保持 UTF-8 BOM + CRLF，避免整文件换行 diff |
| `[12]` 设计器着色属性绑定 | DataWave `segmentedItem1..5`、Up `segmentedItem3/4` 被设计器改名；Oscilloscope 新增 `BrandHeaderMark.BackColor` | `DesignerSurfaceBinder.cs` 同步：DataWave `segmentedItem1/2/3/4/5 → TextPrimary`、Up `segmentedItem3/4 → TextSecondary`；Oscilloscope 表新增 `BrandHeaderMark.BackColor → StudioTheme.HeaderBack` |
| `[14]` 字体规范 | `Master_Form.Designer.cs` 中 `ButtonPeriodMinus/Plus` 字体被改成 `new Font("微软雅黑", 18F, Bold, 0)` | 改回 `new Font("Bahnschrift", 18F, FontStyle.Bold, GraphicsUnit.Point, 134)`；两按钮尺寸统一为 `44×40`（原 43 / 56），与 `SamplingPeriodInput(164,72,96×40)`、`LabelPeriodUnit(268,72)` 左右间距 7 / 8 px 对称 |

### 11.2 实机发现的显示瑕疵与修复（4 项）

| 序 | 窗体 / 位置 | 现象 | 修复 |
|---|---|---|---|
| 1 | Master 侧栏导航 `SideNav` | 最小窗口（1303×770）下 7 项中「CMOS 波形」「波特率复位」被省略号截断 | `SideNav.cs`：新增 `CompactFont = UiTypography.FontOf(UiTextRole.Caption)`；`scale < 0.999` 时切到 Caption 档，胶囊内缩 6 → 2.5 px×scale、胶囊宽度取 `Width − 2×sideInset`，文字绘制区左内边距 0.5 px×scale、宽度 `rect.Width − 1 px×scale`；复测 7 项全部完整显示（见 `侧栏导航_最小窗_局部_160x700.png`） |
| 2 | Reset 注脚 `LabelResetNote` | 设计器把 `250×20` 改为 `136×30`，最小窗口（805×484）「15 ms · 直到 3 次应/答」折行后被 20 px 盒高裁切 | `Reset_SlaveForm.Designer.cs` 改回 `Size(250, 20)` |
| 3 | 五窗体卡片副标题 | 副标题是占位文案，与卡片标题重复 | 统一为语义副标题：DataWave「采集参数 → 采集参数 · 读取与同步」「信号读数 → 峰值 · 均值 · 动态范围」；Oscilloscope「采样记录 → 通道读数 · 时间」；Up「固件传输 → 阶段 · 进度 · 校验」「设备信息 → 只读信息 · 握手读取」；Reset「链路设置 → 端口与链路状态」「复位序列 → 连接 · 发送 · 确认」；Set「检测参数 → 速度 · 灵敏度 · 滤波 · 偏移」「测量与通信 → 量程 · 通信 · 边缘值」 |
| 4 | Reset 页头元信息 | 运行时 `HeaderMetaLabel` 文案「波特率复位 · 1250000 8N1」与页面标题重复 | `ResetSlaveFormSkin.cs` 改为「1250000 8N1 · 固定复位速率」 |

### 11.3 验证（2026-12-21 下午，本机 100% DPI，显示区 2048×1280）

| 项 | 结果 |
|---|---|
| 编译 `dotnet build LG_Production_System.slnx -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true` | **0 错 0 警** |
| 静态门禁 `pwsh -NoProfile -File Tools\ui-audit.ps1` | **20/20 PASS** |
| 实机截图（真实 exe，`PrintWindow(hWnd, hdc, 2)`） | 21 张，归档 `Docs/UI设计规范/视觉稿/文字显示验收/v1.1.1_显示打磨_100DPI/` |

**默认 / 最小窗口（12 张）**

| 窗体 | 默认（物理 px） | 最小窗口（物理 px） | 核对结果 |
|---|---|---|---|
| Master | 1498×821 | 1303×770 | 侧栏 7 项完整不截断；周期 −/+ 同尺寸对称；页眉胶囊不被窗口按钮遮挡 |
| Oscilloscope | 1514×860 | 1287×731 | 卡片副标题「通道读数 · 时间」；通道卡不裁切 |
| DataWave | 1784×900 | 1517×765 | 卡片副标题更新；采集参数区正常 |
| Set | 1514×860 | 1287×731 | 两张卡副标题更新；注脚两行完整 |
| Up | 1184×840 | 1036×821 | 两张卡副标题更新；底栏注脚不折行 |
| Reset | 930×530 | 805×484 | 注脚单行完整；页头元信息更新 |

**补录窗体与放大窗口（9 张）**：`主题配色_Theme_默认_840x640.png`、`提示窗_Warn_默认_720x480.png`（经辅助宿主承载，标题 / 正文 / 来源 / 级别均正确）、`侧栏导航_最小窗_局部_160x700.png`，以及 `放大窗口/` 6 张（Master / Oscilloscope / Set 1908×1114、DataWave 1978×1029、Up 1516×1138、Reset 1199×750）无溢出。

> 备注：本轮验收环境为 100% DPI，与 §10 的 125% DPI 互为补充；抓图与关闭子窗体的踩坑（子窗为前台时 `Process.MainWindowHandle` 会变成子窗句柄）见会话记录，不再进入代码。

---

## 12. 界面打磨记录（v1.1.2，2026-12-21 傍晚）

> 背景：在 §11 基础上继续逐窗体巡检（真实 exe 默认 / 最小窗口 + 四主题矩阵 + 趋势卡待机 / 实时探针），本轮聚焦「状态反馈真实、界面文案可读、信息暴露边界、排版细节」。

### 12.1 交互状态与信息层修复（3 项）

| 序 | 窗体 / 控件 | 现象 | 修复 |
|---|---|---|---|
| 1 | Master 侧栏导航 `SideNav` | 点击「日志」打开控制台、或子窗体关闭后，侧栏上一项导航仍保持高亮（假选中态） | `SideNav.cs` 新增 `ClearSelection()`（清空 `SelectedKey` 并重绘）；`Master_Form.cs` 在「日志」分支、`ShowChildForm` 早退分支与 `HandleChildFormClosed`（子窗体全部关闭时）调用 |
| 2 | Master 趋势卡 `TrendSparkline` | 「待机 / 实时」状态画在右侧指标槽起点（x = Width − 164×scale），与「最小 / 最大 / 当前」指标组左缘重叠 | `DrawHeader` 重写：状态紧跟副标「采样历史 · 500 ms/点 · 最近 120 点」之后（副标实宽 + 14 px），实时态先画 4 px 圆点再让 10 px；`StringAlignment.Near`；右侧指标槽只保留三级指标 |
| 3 | Master C 通道「测量结果」卡 `SensorCMeta` | 数据来源行与下方「运算关系 · C = 基准 + A + B」语义重复 | `MasterFormSkin.cs` 按两路连接状态改三段式：「数据来源 · A + B · 实时合成」/「· 等待另一路」/「· 等待两路连接」 |

### 12.2 界面文字与排版打磨（8 项）

| 序 | 窗体 / 位置 | 现象 | 修复 |
|---|---|---|---|
| 1 | Oscilloscope 概览条 `OscilloscopeOverviewView` | 「OVERVIEW · 0 PT」「OVERVIEW · N PT / X s · VIEW a–b s」为装饰性英文，且用 `MonoFont`（等宽字体）绘制中文 | 改为「全览 · 0 点」「全览 · {N:N0} 点 / {X:0.0} 秒 · 视图 {a:0.0}–{b:0.0} 秒」，字体改 `StudioTheme.UiFont`（含 `UiScale` setter） |
| 2 | 五窗体卡片副标题 | 多处副标题仍为占位式短词（「链路与遥测」「实时像素轮廓」「三通道位移波形」…），信息量低 | 统一为「对象 · 维度」语义副标题：DataWave「端口设置 · 链路遥测」「像素 · 阈值 · 寄存回读」；Oscilloscope「偏移曲线 · 单位 mm」「读数 · 范围 · 显示开关」「自动滚动 · 时间窗」；Up「时间 · 类别 · 内容」「串口 · 波特率 · 升级通道」；Set「端口与波特率 · RS-485」 |
| 3 | Set 参数 05「透明体示教方向」 | 范围提示写「上端 / 下端」，下拉选项为「顶端 / 底端」，用词不一致 | `ParamRangeTexts[4]` 改「顶端 / 底端」 |
| 4 | Set 全量程卡 / 注脚 | 可见文案暴露寄存器地址 `0x4026`、`0x4005 – 0x4100`、复位帧 `0x43`，违反 CODE_STYLE 9.8 信息暴露边界 | Designer 与 `SetSlaveFormSkin.cs`：「未读取 / 全量程」「原始值 × 100」「写入默认值 · 重新读取 17 项」「参数总线 · 17 项参数」 |
| 5 | Up 警示弹窗文案 | 握手 / 文件名 / 校验失败提示出现 `ACK`、`NAK` | `Up_SlaveForm.cs` 三处改为「…/4 次应答」「设备拒绝接收文件名，请确认…」「设备校验失败」（`WriteLog` 日志保留原词） |
| 6 | Set 写入错误提示 | 提示语含 `0x4100` | `Set_SlaveForm.cs` 改为「设备保存的是档位码值还是波特率数值」 |
| 7 | Master 侧栏页脚 | 页脚显示「版本 1.2.4」，与 csproj / README 当前版本 v1.2.3 不一致 | `SideNav.cs` 页脚改「版本 1.2.3」 |
| 8 | 代码缩进 | `Up_SlaveForm.cs`、`Warn_SlaveForm.cs` 若干行顶格；`OscilloscopeOverviewView` / `OscilloscopeChannelView` / `OscilloscopeRecordView` / `ParamRowViews` / `SideNav` 类闭合括号缩进错位、文件尾多余空行 | 按上下文缩进修回 4 空格，保持 UTF-8 BOM + CRLF |

### 12.3 验证（2026-12-21 傍晚，本机 100% DPI，显示区 2048×1280）

| 项 | 结果 |
|---|---|
| 编译 `dotnet build LG_Production_System.slnx -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true` | **0 错 0 警** |
| 静态门禁 `pwsh -NoProfile -File Tools\ui-audit.ps1` | **20/20 PASS** |
| 实机截图（真实 exe + 承载宿主 `PrintWindow(hWnd, hdc, 2)`） | 37 张，归档 `Docs/UI设计规范/视觉稿/文字显示验收/v1.1.2_界面打磨_100DPI/` |

**默认窗口（6 张，物理 px）**：Master 1498×821（趋势卡「待机」紧随副标、右侧最小 / 最大 / 当前不再被压；侧栏页脚「版本 1.2.3」；C 卡「数据来源 · A + B · 等待两路连接」）、Oscilloscope 1514×860（卡片副标题更新、概览条「全览 · 0 点」中文字体）、DataWave 1784×900（「端口设置 · 链路遥测」「像素 · 阈值 · 寄存回读」）、Set 1514×860（「端口与波特率 · RS-485」「顶端 / 底端」「未读取 全量程」「原始值 × 100」「写入默认值 · 重新读取 17 项」「参数总线 · 17 项参数」）、Up 1184×840（「时间 · 类别 · 内容」「串口 · 波特率 · 升级通道」）、Reset 930×530（回归无变化）。

**关闭子窗体与趋势探针（5 张）**：`主窗体_Master_关闭子窗后_1498x821.png`（关闭参数设置后侧栏无残留高亮，与初始一致）；`趋势卡_待机_1382x170.png`、`趋势卡_实时_1382x170.png`、`趋势卡_实时_midnight.png`、`趋势卡_实时_amber.png`（整卡 1382×170 承载，待机灰字 / 实时绿点 + 绿字均紧跟副标，指标槽三列对齐）。

**最小窗口（6 张）**：Master 1303×770、Oscilloscope 1287×731、DataWave 1517×765、Set 1287×731、Up 1036×821、Reset 805×484 —— 新增中文概览条、语义副标题、新版全量程与注脚文案均完整显示无折行 / 裁切。

**四主题矩阵（20 张，`四主题/`）**：Master / Oscilloscope / DataWave / Set / Up × default / midnight / amber / graphite，副标题、概览条、状态字颜色均落到主题令牌（TextSecondary / Success），对比度正常。