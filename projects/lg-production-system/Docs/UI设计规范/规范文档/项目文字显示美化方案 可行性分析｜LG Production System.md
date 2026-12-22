# 项目文字显示美化方案 可行性分析｜LG Production System

> 审查对象：`Docs/UI设计规范/规范文档/项目文字显示美化方案｜LG Production System.md`（v1.0，2026-12-19）
> 分析日期：2026-12-21
> 代码基线：`master@b9e20ca` + 工作区未提交实现（数据快照 2026-12-21 09:45；核对期间工作区仍在并行变动，`Master_Form.Designer.cs` 09:36 有更新、`Tools/ui-audit.ps1` 09:28 补齐 18–20 项，数字可能随下一次改动漂移）
> 核对方式：① 方案逐条与源码/Designer 比对；② `dotnet build`（警告即错误）；③ `Tools/ui-audit.ps1` 全量 20 项；④ 四主题 54 令牌对比度脚本复算；⑤ 本机实机截图（2560×1600 @125% DPI，DPI 感知）4 档窗口 + HEAD 基线临时构建同尺寸对照；⑥ Designer 字体/盒高解析抽样。

**总结论：方案方向正确、工程上总体可行（T1/T3/T4 可行；T2 需重订算法后才可行；T5 可行但要接受“启发式门禁”的边界）；但方案 v1.0 有 4 处必须先修订的口径/算法问题（S1–S4），另有 6 项需补齐（S5–S10）。工作区已提前落地约 70% 的实现（56 文件、约 +2.0k/−1.5k，全部未提交），并存在 2 个 P0 级问题：字体回退实际失效；小窗字号不回缩导致重叠（已实机复现）。建议先出方案 v1.1、修 P0、拆分提交，再冻结验收。**

> **状态回写（2026-12-21 收尾后）**：本文为 2026-12-21 上午对方案 v1.0 的审查记录，保留原文不改；S1–S10 的落地状态与验收结果已回写到文末「§10 回写」，方案正文已升为 v1.1（含 §10 实施与验证记录）。一句话：**S1–S6、S8、S9 已采纳并落地；S5/S1/S2 两个 P0 已修复；S7 部分采纳（18 扩至 7 窗体 + Debug 自检，16 仍为源码复算、18/19 未降级）；S10 仅完成 T1–T5 主体提交（`219a446`），v1.1 修订仍在工作区待拆分提交。**

---

## 0. 结论速览

| 维度 | 结论 | 依据 |
| --- | --- | --- |
| 方向与价值 | 可行，值得做 | 把 30+ 种字号收敛到 8 档、盒高/间距网格化、对比度红线、20 项自动门禁；工作区实测门禁 20/20 PASS、构建 0 错 0 警 |
| 方案成熟度 | 已出 v1.1 并落地（原：需修订后再冻结 v1.1） | 4 项必改（S1–S4）+ 6 项完善（S5–S10）已逐条修订；S1–S6、S8、S9 落地，S7 部分采纳，S10 待拆提交 |
| 逐项可行性 | T1 高；T2 改算法后高；T3 高；T4 高；T5 中（启发式边界） | 第 4 节（现已全部落地） |
| 最大技术风险 | 字号缩放与几何缩放失配 | 1250×710 @125% DPI 实测：趋势标题压副标题、`9600` 截成 `960`；HEAD 基线同尺寸正常（§2.4）；v1.1 以「只缩不放 + minScale 0.85 + MinimumSize」消除，最小窗口实测见方案 §10.2 |
| 实现现状 | v1.1 已落地：编译 0 错 0 警、门禁 20/20 PASS、12 张实机截图核对通过 | 方案 §10；S1–S8 修复与文档仍在工作区未提交 |
| 工作量 | 原估 4–6.5 人天偏低 → 全量 6–10 人天；基于当前工作区收尾 2–3.5 人天 | 第 6 节 |
| 建议 | 已按建议执行：出 v1.1 → 修 P0 → 门禁收口 → 实机回归；剩 S10 拆提交 | 第 9 节、§10 |

---

## 1. 审查对象、基线与实测方法

### 1.1 审查对象

方案 v1.0 把需求拆为 5 项：

- **T1**：统一字体族（`HarmonyOS Sans SC` / `Bahnschrift` / `Cascadia Mono`）与字号阶梯：文字 `{9,10,11,13,18}` + 数字 `{11,14,18,22,34}`，合并允许集 `{9,10,11,13,14,18,22,34}`；
- **T2**：字号由连续缩放改「档位吸附」，把 `FontScale` 收窄到 `0.90–1.15`；
- **T3**：4px 网格的盒高（`MinTextHeight`）、行距、控件内边距，Master 左卡做样板；
- **T4**：四主题统一的对比度红线、3 个派生文字色重定义、`WithAlpha` 文字清理、`TextMuted` 降级为禁用专用；
- **T5**：`Tools/ui-audit.ps1` 新增门禁 13–20 与验收总表。

### 1.2 核对基线

| 项目 | 实测结果 |
| --- | --- |
| Git 基线 | `master@b9e20ca`；工作区 56 文件修改（09:37 快照 +1984/−1448；09:41 已变为 +1990/−1509，仍在变动），另 `?? 方案.md`、`?? shot.png` |
| 编译 | `dotnet build LG_Production_System.slnx -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true` → **0 错 0 警** |
| 静态门禁 | `pwsh -File Tools/ui-audit.ps1 -SkipBuild` → **20/20 PASS**；其中 16 项实测：`其他最差 5.80:1（amber/DangerBadgeText@SurfaceRaised）；Placeholder 最差 6.89:1（amber/PlaceholderText@ControlBack）` |
| 对比度复算 | 解析 `ThemeCatalog.cs` 4 主题 54 令牌 + `ThemeDerived.cs` 公式，按 WCAG 相对亮度复算（§2.3） |
| 实机 | 本机 2560×1600 @125% DPI（`GetDpiForWindow=120`）；DPI 感知截图 1892×1075（125% 原生）/ 1514×860 / 1250×710 / 960×545；并用 HEAD `b9e20ca` 临时构建做 1250×710 同尺寸对照（§2.4、附录 A） |
| Designer 核对 | 8 个 Designer 统计 `new Font(` / `.Font = new Font(`、字号分布、标签盒高 |

### 1.3 工作区实现快照（对照方案 T1–T5）

| 项 | 状态 | 证据 / 遗留 |
| --- | --- | --- |
| T1 字号/字体族 | 已落地 | 门禁 14 = 0；8 个窗体 Designer 全部改为三族规范字体、字号 ∈ 允许档；但 Set 参数名/输入/下拉实际用 `9F`（方案为 Body 10 / Input 11），属未登记的妥协（F14） |
| T2 字号吸附 | 已落地初版，**需返工** | `SkinLayoutEngine.cs:209` `FontScale = Math.Clamp(Scale / FontScaleDivisor, MinFontScale, MaxFontScale)`（0.90–1.15），`:330` 改为 `SnapFontSize(designFontSize * FontScale)`；小窗回归见 §2.4 |
| T3 间距/盒高 | 基本落地 | Master 左卡 360×336、`TrendC` y438/h170 等已按方案改；门禁 18/19 PASS；但 18 只扫 5 个窗体（Set/Theme 不在内），Set 由工厂方法生成的标签与运行时 `new Label` 不在静态门禁内 |
| T4 对比度/alpha | 已落地 | 门禁 15 = 0、16 PASS、17 = 0；派生色实际改了 4 个（方案写 3 个）；`Resolve*FontFamily` 回退失效（F12） |
| T5 门禁 | 已落地 | 13–20 全部实现并 PASS；边界：18 不解析对象初始化器与 Set 工厂；19 只看 Designer 同父静态坐标；20 只认静态字面量；16 是“解析源码复算”而非运行时值 |

---

## 2. 事实核验（方案数字 vs 实测）

| 编号 | 方案说法（位置） | 实测 / 复算 | 判定 |
| --- | --- | --- | --- |
| F1 | Designer 显式字体 227 处：64/58/49/30/19/1/6/0（§2.1） | 按 `.Font = new Font(` 统计 HEAD：**226 处**：64/58/49/30/19/1/**5**/0；Set 另有 12 处工厂方法内 `new Font`（随 `fontSize` 参数传入，未计） | 基本准确（−1 处，Set 说明需补） |
| F2 | Designer 字号 5.6–22pt 共 29 种（§2.1） | 按 `.Font = new Font(` 统计为 **30 种**（5.6–22）；若把工厂内 `new Font` 也算上为 241 处 / 32 种 | 基本准确（±1 档） |
| F3 | `UiTypography.ApplyPageHeader / ApplyCustomPageHeader / ApplyHeaderTitle` 存在（§4-T2 目标） | 存在，页头标题 18pt 固定机制保留 | 准确 |
| F4 | 占位符 `Mix(ControlBack, TextTertiary, 0.80)` → 6.88–8.08；§1 红线「占位/禁用 ≥ 7:1」，§4-T4 表却写「≥ 6:1」、门禁 16 判 `≥6:1` | 四主题复算 **6.89–8.11**；amber 6.89 < 7 → 按 §1 红线不达标，按 §4/门禁 16 达标；权重 0.86 时四主题最差 **7.78**，可达 7:1 | 口径自相矛盾，数值需修正 |
| F5 | 禁用态 `TextMuted` ≥ 8:1（§4-T4） | amber 对 `Surface` 8.11 ✓，对 `SurfaceRaised` **7.61 ✗**（对 `ControlBack` 8.42 ✓）；红线未注明背景面 | 条件不完整 |
| F6 | 50% 亮度模拟：正文 ≥ 4.5、辅助 ≥ 3（§1/§4-T4） | 四主题最差：`TextPrimary` **4.64**（default 4.71）、`TextSecondary` **3.61**（default 3.84）；方案 §2.3 写的 4.67 / 3.83 是 default 单主题值 | 结论成立，数值应改“四主题最差” |
| F7 | T2 效果表：Heading 13「11.7–14.95 → 吸附 13 或 14」（§4-T2） | 按 `SnapFontSize` 实算：`13×0.90=11.7 → 11`（不是 13）；`13×1.15=14.95 → 14`；13pt 只在 `FontScale ≥ 0.962` 时回到 13 | **算错**（§2.1） |
| F8 | §1「同层级跨窗体必须同档」；T2 验收「4 个窗体在 1366×768 / 1514×860 / 1920×1080 下同层级字号一致」 | FontScale 随窗口/DPI 在 0.90–1.15 间变，同一 Heading 会出现 11 / 13 / 14 三档；同一窗口不同 DPI 也不同 | 与目标/验收**自相矛盾** |
| F9 | T2 改动点：「几何压缩后至少 20px 的盒高」（§4-T2） | 盒高同样乘 `Scale`：26px×0.62=16.1px；且字号被 0.90 下限钉住。可容纳条件 `LineHeightPx(size) × FontScale ≤ designHeight × Scale`，13pt 需 `Scale ≥ 0.76`、Body 10 需 `≥ 0.70`、Value 18 需 `≥ 0.79`，与 Master `minScale=0.62` 冲突；已实机复现（§2.4） | **不成立** |
| F10 | 行高/盒高三套口径（§3 公式、§4-T3 表、代码 switch） | 见 §2.2：9pt 行高表写 15/公式给 16；18pt 表写 30/34、公式给 31/36；14/22/34pt 代码 switch 为 30/40/58、公式为 28/42/62；`LineHeightPx` 无调用点 | 三处不一致（需统一） |
| F11 | 「只改 `ThemeDerived` 的 3 个派生文字色」；`DangerBadgeText` 保留 0.25（§4-T4） | 工作区实际改 4 个：`DangerBadgeText` 也由 0.25→0.45，四主题对 `SurfaceRaised` 最差 5.80:1（门禁 16 报出） | 方案未同步实现 |
| F12 | 三族字体「缺省回退 微软雅黑 / Segoe UI / Consolas」（§2.1） | 工作区 `ResolveUiFontFamily` / `ResolveNumericFontFamily` / `ResolveMonoFontFamily` 的未安装分支返回**同名族本身**；`NormalizeFont` 的缺失分支也取同族 → 回退实际失效。本机装有 `HarmonyOS Sans SC`、`Bahnschrift`、`Cascadia Mono`，当前看不出来；产线无字体机器会静默换字体 | 实现级 P0 缺陷 |
| F13 | 门禁 13–20（§4-T5） | 已全部实现并 PASS；实际边界：18 只扫 5 窗体（Theme 的 Designer 在项目根、Set 为工厂式 → 跳过），不解析对象初始化器控件；19 仅同父容器 Designer 静态坐标，不含 Skin 运行期重排；20 只认静态字面量，动态拼接/变量漏检；16 解析源码复算，与 C# 公式是两份实现 | 可用，但需写明“启发式”边界 |
| F14 | T1 映射：Set 参数字段名 Body 10、输入框 Input 11（§4-T1） | `SetSlaveFormSkin` 实际 `nameLabel = UiFont(9F)`、`input/select = NumericFont(9F)`、`ParamRowViews` 副行 `SnapFontSize(Font.Size × 0.72)` → 9pt；参数名与副标题同档，层级靠颜色/字重区分 | 未写入方案的例外 |
| F15 | 方案 §0「状态：v1.0 方案定稿，待评审后按阶段实施」 | 工作区已有 56 文件实现改动，全部未提交；分析期间仍在变动 | 状态失真，需拆提交 |

### 2.1 `SnapFontSize` 实际映射（关键证据）

按现算法 `SnapFontSize(基准 × FontScale)`（`AllowedSizes = {9,10,11,13,14,18,22,34}`，等距取小）：

| 角色（基准） | 0.90 | 0.95 | 1.00 | 1.05 | 1.10 | 1.15 | 方案表所称 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| Caption 9 | 9 | 9 | 9 | 9 | 10 | 10 | 9 或 10 ✓ |
| Body 10 | 9 | 9 | 10 | 10 | 11 | 11 | 9 / 10 / 11 ✓ |
| Subheading 11 | 10 | 10 | 11 | 11 | **13** | 13 | — |
| Heading 13 | **11** | **11** | 13 | 13 | 14 | 14 | 13 或 14 ✗ |
| Metric 14 | 13 | 13 | 14 | 14 | **18** | 18 | — |
| Value 18 | 18 | 18 | 18 | 18 | **22** | 22 | — |
| Hero 22 | **18** | 18 | 22 | 22 | 22 | 22 | — |
| Display 34 | 34 | 34 | 34 | 34 | 34 | 34 | — |

结论：

- 缩放结果**不保序**：Heading 会掉到 11（与 Subheading 同档），Subheading 在 1.10 升到 13（与 Heading 同档），Metric 1.15 升到 18（= Value），Hero 0.90 掉到 18（= Value）；
- 方案「同一角色最多相邻一档」「跨窗体最多差 1 档」只对 Caption/Body 成立，对 Heading/Value/Metric/Hero 不成立；
- 根因：`AllowedSizes` 是文字档与数字档的并集，`SnapFontSize` 不区分来源角色，两个档位相邻的数值（9/10/11/13/14）在中点附近极容易跨角色。

### 2.2 行高 / 盒高三套口径

| 字号 | 方案表行高（§4-T3） | 公式 `ceil(pt×1.667)` | 方案表盒高 | 公式盒高（+4 取偶） | 代码 `MinTextHeight` |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 9 | 15 | **16** | 20 | 20 | 20 |
| 10 | 17 | 17 | 22 | 22 | 22 |
| 11 | 19 | 19 | 24 | 24 | 24 |
| 13 | 22 | 22 | 26 | 26 | 26 |
| 14 | — | 24 | — | 28 | **30** |
| 18 | 30 | **31** | 34 | **36** | **34** |
| 22 | — | 37 | — | 42 | **40** |
| 34 | — | 57 | — | 62 | **58** |

`UiTypography.LineHeightPx` 仍保留但全项目无调用点；`MinTextHeight` 用硬编码 switch。三处数值互相对不上，验收时无法判断以哪份为准。

### 2.3 对比度复算（四主题，WCAG 相对亮度）

| 指标 | 四主题最差 | 方案红线 | 判定 |
| --- | ---: | ---: | --- |
| `TextPrimary` 对 `Surface` / `SurfaceRaised` | 16.55 / 15.53 | ≥ 15:1 | PASS |
| `TextSecondary` 对 `Surface` / `SurfaceRaised` | 12.02 / 11.27 | ≥ 11:1 | PASS |
| `TextMuted` 对 `Surface` | 8.11 | ≥ 8:1 | PASS |
| `TextMuted` 对 `SurfaceRaised` | **7.61** | ≥ 8:1 | **FAIL（若禁用字画在 SurfaceRaised 上）** |
| `PlaceholderText`（权重 0.80）对 `ControlBack` | **6.89** | §1 写 ≥ 7:1 / §4 写 ≥ 6:1 | 按 §1 FAIL，按 §4 PASS |
| `PlaceholderText`（权重 0.86，建议值）对 `ControlBack` | 7.78 | ≥ 7:1 | PASS |
| 50% 亮度：`TextPrimary` / `TextSecondary` | 4.64 / 3.61 | ≥ 4.5 / ≥ 3 | PASS |

附注：50% 亮度用 RGB×0.5 只是经验模拟（真实显示器调光是 gamma 空间），方案里应注明“启发式”，并以四主题最差值写数；`DangerBadgeText` 0.45 后最差 5.80:1 已由门禁 16 覆盖。

### 2.4 实机复现：小窗 + 125% DPI 的字号回归

| 窗口（物理 px，125% DPI） | 等效几何 `Scale` | 现状（工作区） | HEAD 基线（b9e20ca） |
| --- | ---: | --- | --- |
| 1892×1075（125% 原生） | 1.00 | 正常，三卡 + 趋势 + 三栏完整；读数十位上方标签有旧有轻微裁切 | — |
| 1514×860 | 0.80 | 侧栏 `偏移波形→偏移…`、`CMOS 波形→CMOS…`；时钟折行；读数 `1 mm / mm` 折行；读出头标签裁切 | — |
| 1250×710 | 0.66 | **趋势标题压住「采样历史」；`9600` 被截成 `960`；`等待连接` 胶囊折行裁切** | **无重叠**：标题/数字随 0.66 回缩到 9pt |
| 960×545 | 0.507 | 被 `minScale=0.62` 钳住，第三张卡整块出画 | — |

机制：`Scale=0.66` 时 `FontScale = clamp(0.66, 0.90, 1.15) = 0.90` → Heading 13pt 被吸附到 **11pt**、`Value 18pt` 仍是 **18pt**，而盒高只剩 66%。可容纳条件（DPI 因子双方抵消，按 96 DPI 设计坐标比较）：

```text
LineHeightPx(SnapFontSize(pt × FontScale)) ≤ designHeight × Scale
例：Heading 13pt 在 Scale=0.66：FontScale=0.90 → Snap(11.7)=11pt → LineHeightPx(11)=19 > 26×0.66=17.16  → 溢出
    若 FontScale=0.66：Snap(8.58)=9pt → LineHeightPx(9)=16 ≤ 17.16 → 可容纳（与 HEAD 一致）
```

样板对照（1250×710 @125% DPI，左：HEAD 基线；右：工作区现状）：

![HEAD 基线 1250x710](../视觉稿/文字显示验收/主窗体_重构_1250x710_125DPI_HEAD基线.png)

![工作区现状 1250x710](../视觉稿/文字显示验收/主窗体_重构_1250x710_125DPI.png)

其余截图见附录 A。

---

## 3. 方案需要优化 / 完善的地方（S1–S10）

### S1【P0 · T2】字号缩放算法与「同层级同档」自相矛盾，效果表算错

**问题**：见 F7/F8/§2.1。`FontScale` 随窗口 0.90–1.15 变化，同时用全局 `AllowedSizes` 吸附，结果跨角色跳档；与 §1「同层级跨窗体必须同档」、T2 验收「同层级字号一致」直接冲突；方案表“Heading 11.7–14.95 → 13 或 14”算错。

**建议改法（三选一）**：

| 方案 | 做法 | 优点 | 缺点 |
| --- | --- | --- | --- |
| A 固定字号 | 删除字号随窗口缩放（`FontScale ≡ 1`），只缩几何；小窗靠 `MinimumSize` 兜底 | 最符合“同层级同档”；零跨档 | 小屏/高 DPI 下窗口下限变大（见 S2） |
| **B 只缩不放（推荐）** | `FontScale = Math.Min(1F, Scale / FontScaleDivisor)`；`Snap` 保留 9pt 地板 | 大/中窗字号完全一致；小窗按几何比例回缩，不放大跨档；改动 1 行 | `Scale<0.78` 时 Heading 会与 Subheading 同档（可接受，属小窗紧凑态） |
| C 角色内吸附 | 每角色限定自己的允许集合（如 Heading∈{13,14}、Body∈{10,11}） | 不跨角色 | 需要新写 8 个角色的规则表，Caption/Body 与 Subheading 的邻档仍会撞；工作量+回归最大 |

推荐 **B**，并把 §1/T2 的表述统一为：

```csharp
// SkinLayoutEngine.ApplyLayout
FontScale = Math.Min(1F, Scale / FontScaleDivisor);   // 只缩不放；删除 MinFontScale/MaxFontScale
// ScaleChildren
float targetFontSize = UiTypography.SnapFontSize(designFontSize * FontScale);
```

效果（B）：`Scale ≥ 1.0` 时所有窗体、所有 DPI 下角色字号恒等于基准（同层级同档成立）；`Scale=0.8`：Heading 13→11、Body 10→9、Caption 9→9；`Scale=0.66`：13→9、18→11、22→14、34→22；与 HEAD 在小窗下的可读性一致且保持 9pt 下限。方案 T2 的「效果对照」表要按 B 重算并替换；验收口径改为「Scale ≥ 1.0 时同层级同档；Scale < 1.0 时只允许按 Snap 结果下移」。

### S2【P0 · T2/T3】「几何压缩后至少 20px 盒高」不成立；最小窗口量与 `MinimumSize` 未定义

**问题**：见 F9/§2.4。盒高与 `Scale` 同比例，字号被 0.90 下限钉住；方案没有给出可容纳判定式，也没有定义每个窗体的最小可缩放比例。另外 `Oscilloscope` 的 `minScale=0.31`、`MinimumSize=480×320` 意味着 9pt 字（地板）要放进 31% 的盒子里，必烂——这是旧账，但方案声称解决文字显示却未纳入。

**建议补充**：

1. 在 T3 增加判定式：`LineHeightPx(SnapFontSize(pt × FontScale)) ≤ designHeight × Scale`；按公式行高反算（9pt=16px、10pt=17px、11pt=19px、13pt=22px、18pt=31px）：9pt/20px 盒需 `Scale ≥ 0.80`，10pt/22px 需 `≥ 0.77`，11pt/24px 需 `≥ 0.79`，13pt/26px 需 `≥ 0.85`，18pt/34px 需 `≥ 0.91`（若按 S3 把 18pt 盒改为 36px 则 `≥ 0.86`）；
2. 给 7+1 个窗体补 `minScale / MinimumSize` 表并写入方案：建议统一 `minScale ≥ 0.85`——Master/Set/Oscilloscope `0.62/0.62/0.31 → 0.85`（1514×860 设计 → 1287×731 @100% DPI，125% DPI 下约 1609×914 物理像素），DataWave `0.70 → 0.85`（约 1516×765），Reset `0.62 → 0.85`（约 804×484），Theme `0.70 → 0.85`（约 714×544），Up 已是 0.80（960×736，勉强达标），Warn 的自绘 `LayoutScale` 同样设下限 0.85；若某窗体必须更小，应先按判定式放大对应文字盒；
3. 若业务必须允许更小的窗口，则只能让字号允许 8pt 紧凑档，并修订「无 < 9pt」红线——两者只能选一个，方案里要明确取舍。

### S3【P1 · T3】行高 / 盒高统一口径（三处不一致）

**问题**：见 F10/§2.2。文档公式、文档表、代码 switch 三套数；`LineHeightPx` 死代码；`MinTextHeight` 有 14/22/34 三档只在代码里有，方案表没有。

**建议**：二选一并同步三处（文档 §3/§4-T3、`UiTypography`、`ui-audit.ps1` 的 `$boxHeightBySize`）：

- 方案 1（推荐，改动小）：以 96 DPI 常量表为准，删掉公式表述与 `LineHeightPx`；文档表补全 14/22/34 行（26/37/57 或按实测行高），并把 9pt 行高 15→16、18pt 行高 30→31、盒高 34→36 改对；
- 方案 2：删掉 switch，`MinTextHeight` 由 `LineHeightPx` 推导；`LineHeightPx` 用 `TextRenderer.MeasureText("国Ag", font)` 实际量测（自动随 DPI）——更准，但门禁脚本要同步改。

同时补一句：「MinTextHeight 的 96 DPI 设计基准值；运行期物理高度 = 设计盒高 × Scale × DpiScale，门禁 18 比的是 Designer 设计坐标」。

### S4【P1 · T4】对比度红线两套阈值；`TextMuted` 缺背景限定；50% 数值取单主题

**问题**：见 F4/F5/F6/§2.3。

**建议**：

- 占位符统一写 **≥ 7:1**（与 §1 对齐），权重 0.80→**0.86**（四主题最差 7.78:1）；门禁 16 的 Placeholder 判定从 `≥6` 改 `≥7`；
- `TextMuted` 禁用态注明「对 `Surface`/`ControlBack` ≥ 8:1；`SurfaceRaised` 上 amber 7.61 < 8，禁用文字不得画在 `SurfaceRaised` 上，或该行阈值改 7.5:1」；
- 50% 亮度数值改四主题最差（4.64 / 3.61），注明 RGB×0.5 为启发式模拟；
- 将 `DangerBadgeText` 0.45 写入 §4-T4 派生色表（现表写“保留 0.25”与实现不一致）；
- 门禁 16 的派生色→背景配对表写死（当前 16 只试 `Surface/SurfaceRaised/ControlBack` 三个固定底；`TraceChipFore` 实际在 `Surface` ✓，`DangerBadgeText` 实际在 `ParamRowViews` 行底上，建议补成显式映射）。

### S5【P0 · 实现 / T1】缺字体回退失效，方案未明确“目标机字体前置条件”

**问题**：见 F12。`ResolveUiFontFamily()` 的未安装分支 `return "HarmonyOS Sans SC"`（Numeric/Mono 同理）→ 回退等于没有；`NormalizeFont` 的缺失分支也再取同族名。方案 §7 明确「不引入新字体文件」，那么产线机器没装 HarmonyOS Sans SC 时就会由 GDI+ 静默换字体（通常是系统默认字体/宋体），与“美化”目标相反，而且用户和截图都发现不了（开发机装了）。

**建议（三选一，需写进方案）**：

1. **恢复回退（推荐）**：`ResolveUiFontFamily` 未安装时回退 `微软雅黑`；`ResolveNumericFontFamily` → `Segoe UI`；`ResolveMonoFontFamily` → `Consolas`；`NormalizeFont` 真正做「旧族名→规范族（仅当已安装）→ 备选族」；
2. **内置字体**：把 HarmonyOS Sans SC 等字体文件随安装包分发（需改 §7“不引入新字体”，注意授权许可与体积）；
3. 明确「部署前置条件：目标机必须预装三族字体」，并把字体检查加进启动自检（缺字体时写日志并显示一次提示）。

无论选哪条，都要补一行验收：「无 HarmonyOS 字体的机器上启动，界面回退到微软雅黑、无方框/宋体突变」——在没装字体的机器或卸载字体后验证一次。

### S6【P1 · T3/T1】缺「文字宽度/文案适配」规则；Set 的妥协例外没登记

**问题**：

- 方案只约束了高度/间距，没有约束宽度。字号从 6–8pt 提到 9–13pt 后文字横向变长 30–80%，固定宽度控件只能出现省略号或折行：实测 1514×860@125% 下侧栏 `偏移波形→偏移…`、`CMOS 波形→CMOS…`，1250×710 下 `9600→960`、`mm` 折行；方案验收只写了“无文字被裁切”，没有说明哪些允许省略、哪些必须完整；
- 工作区把 Set 参数名/输入/下拉都设为 9F（方案为 Body 10 / Input 11），`ParamRowViews` 的副行 `SnapFontSize(Font.Size×0.72)` 也落到 9pt → 参数名与副行同档，层级只靠颜色/字重。方案里没有这条例外。

**建议**：

1. T3 增加「宽度规则」：关键字段/按钮（端口、波特率、实测值、按钮文案）不允许省略号，最小宽 = `TextRenderer.MeasureText(text, font).Width + 左右内边距`；非关键 Caption/说明允许 `AutoEllipsis` 或换行，逐项列清单；
2. 把 Set 的例外写进 T1 映射表（「Set 参数行：名称 9F、输入/下拉 NumericFont 9F、副行 Caption 9；理由：17 行参数在 1514×860 内放不下 10/11，颜色/字重区分层级」），或改回 10/11 并同步改 Set 布局——二选一，不要两头都对不上；
3. 在验收总表加一行：「逐窗体检查关键文案省略/折行清单 = 0」。

### S7【P1 · T5】门禁 18–20 的实现边界要写进方案，并补 2 个盲区

**现状与边界**（`Tools/ui-audit.ps1` 09:28 版）：

| 门禁 | 已实现 | 盲区 / 误判风险 | 建议 |
| --- | --- | --- | --- |
| 18 盒高 | 扫 5 窗体（Master/DataWave/Oscilloscope/Up/Reset）的 Label `.Font=new Font(字面量)` + `Size/Bounds` | ① Theme 的 Designer 在项目根、未扫；② Set 用 `CreateLabel/CreateMonoLabel` 工厂生成，不扫；③ 对象初始化器 `new Label{...}` 不扫；④ 未排除 `AutoSize=true`（现数据恰好都够高） | 把扫描范围改成“Forms 目录 + 项目根 Theme Designer”，并加 Set 工厂调用解析（`CreateLabel(..., new Size(w,h), ..., fontSizeF)`，本次抽检 29 条、1 处 h=20<22 的 10pt 例外）；对象初始化器至少列入“人工复核清单”；排除 AutoSize |
| 19 间隙 | 同父容器、Designer 静态 `Location` 的 Label→Input/Button 间隔 <6px | 只认同父容器；若标签与控件在 `TableLayoutPanel`/`FlowLayoutPanel` 或由 Skin 运行期重排，结果不代表运行时 | 写明“仅 Designer 设计态静态检查”；Up/Reset/DataWave 的 Skin 重排点列入人工清单 |
| 20 等宽中文 | Designer `Cascadia Mono` 控件的 `.Text` 含 CJK；非 Designer 的 `X.Font=MonoFont` + `X.Text="中文"`；对象初始化器含 `MonoFont`+中文；同行 `MonoFont`+中文 | 动态拼接（`$"通道 {i}"`、变量、资源）漏检；`MonoFont` 与 `.Text` 跨行分行但中间隔了其他代码也漏 | 写明“静态近似 + 改后人工过一遍动态文案”；或在 Debug 构建 `ThemePreviewCard`/各控件 `OnPaint` 不必要——更简单是加一个“Mono 字体控件清单”人工签核 |
| 16 对比度 | 解析 `ThemeCatalog` 54 色 + `ThemeDerived` 两种公式文本复算 | 源码解析 → C# 改公式时脚本可能静默不同步（目前只支持 `Mix(palette.a, palette.b, w)` 与 `palette.x`）；固定 3 个试算底图 | 让门禁直接调用编译产物（pwsh 7.6 跑在 .NET 上，反射加载 `StudioTheme`/`ThemeDerived` 取运行时色值，或 Debug 模式导出对比度表）；背景按“派生色→实际使用面”映射 |

补充：**门禁 18/19 建议降级为“报告型/基线清单”**（不阻塞构建），硬门禁保留 13/14/15/16/17/20——18/19 的解析器维护成本高、误判代价大，本次已 0 违规；如需硬门禁，先把 18 的扫描范围补全（Set/Theme/初始化器）再升级。

### S8【P2 · T2】缩略预览卡（`ThemePreviewCard`）不宜套 9pt 地板

`ThemePreviewCard` 是 384×222 的缩略示意，`scale = ClientSize.Width / 384F`，但字号仍 `SnapFontSize(13F*scale)` / `SnapFontSize(9F*scale)`：当主题窗按 `minScale 0.7` 缩到 0.7 时，卡宽 269，所有文字被吸附到 9pt（原本 ~6.3pt），预览卡内文字相对卡面变大 40%，有重叠风险。且 `ThemeSlaveFormSkin` 只把它排除在 `captureFontFilter`（不参与主引擎字号）之外，控件自身仍用 9pt 地板。建议在 T2 写明例外：「缩略示意/水印一类的非信息性预览允许按比例小于 9pt，不参与档位吸附与门禁 14/18」。

### S9【P2 · 文档】方案自身需要同步的状态与数字

- §0 状态行「v1.0 定稿，待评审后实施」→ 与工作区实际（56 文件已实现）不符；建议改成「v1.1 已按可行性分析修订；实施中」；
- §4-T4 派生色表同步 `DangerBadgeText` 0.45、Placeholder 权重 0.86、3 色→4 色；
- §4-T2 效果表按 S1-B 重算；§4-T3 表按 S3 统一；§1/T2/T5 的“同层级同档”“占位≥7:1”口径统一；
- §6 改动文件总览：`Theme_SlaveForm.Designer.cs` 在项目根不在 `Forms/*.Designer.cs`；窗体数写“7 个窗体 + 主题窗 + 提示窗”实际为 7 + Theme（Warn 在 7 内）——改成 8 个窗体；
- §4-T1「兼容别名保留两轮迁移后删除」的“两轮”没有定义，建议改为“v1.1 发布后删除”。

### S10【P2 · 流程】先拆提交、再继续，避免评审/回退边界混乱

工作区 56 文件全未提交且分析期间仍在变动（与上一篇《项目UI代码优化方案 可行性分析》R1 同类风险）。建议立刻按方案 §5 的阶段拆成独立提交并打标签（至少 `phase-T1T4`、`phase-T3`、`phase-T5` 三个），之后任何 P0 修复（S1/S2/S5）单独提交；`?? shot.png` 是临时截图（12-19），不要混进提交。

---

## 4. 分项可行性与风险评估（逐项 T1–T5）

| 项 | 技术可行性 | 证据充分度 | 关键依赖 | 主要风险 | 当前状态 | 剩余工作 |
| --- | --- | --- | --- | --- | --- | --- |
| T1 字体族 + 五级字号 | **高** | 高（门禁 14=0；Designer 全量替换） | 无 | 缺字体回退失效（S5）；Set 例外未登记（S6）；继承 Form.Font 的 AntdUI 控件（开关/按钮等）未逐个核对 | **已落地并修订** | 回退已恢复（S5）；Set 9F 例外已登记（S6）；无字体机器实测未做 |
| T2 档位吸附 | **高**（改 S1+S2 后） | 高（§2.1/§2.4 实算+实机） | T1 | 原算法跨角色 + 小窗回归；`ThemePreviewCard` 未豁免（S8） | **已返工落地** | 只缩不放 + 最小窗口表 + PreviewFont 豁免；最小窗实测见方案 §10.2 |
| T3 间距/盒高 | **高** | 高（门禁 18/19=0；Designer 已按样板上调） | T1、T2 | 宽度/文案溢出未纳入（S6）；Set 工厂标签不在门禁；`MinTextHeight` 三套口径（S3） | **已落地** | 盒高公式统一；宽度规则与嫌疑清单已登记并修复小窗项；门禁 18 已纳入 Set |
| T4 对比度/暗光 | **高** | 高（门禁 15=0、16 PASS；4 主题复算） | 无 | 阈值两套（S4）；`SurfaceRaised` 上 TextMuted；门禁 16 解析源码不同步 | **已落地并修订** | 占位 7:1 + 权重 0.86 + 背景限定写入方案；门禁 16 运行时取值未做（登记为边界） |
| T5 门禁与验收 | **中**（启发式边界） | 中（13–20 已实现；18/19/20 有盲区） | T1–T4 | 18 漏 Set/Theme/初始化器；20 漏动态文案；19 只静态；维护成本 | **已落地（部分收口）** | 18 已补 Set（7 窗体），Theme 靠 UiProbe 承载走查；Debug 自检已加；18/19 未降级；16 运行时取值未做 |

### 4.1 备选方案对比（T2 的 3 个选项）

见 S1 表。结论：**推荐 B（只缩不放）**；A 可作为“极致统一”的备选，但需要接受 MinimumSize 变大；C 不建议（规则表 + 回归成本最高，且仍无法避免 9/10/11 相邻档互撞）。

### 4.2 与既有约束的一致性

- 不引入新包/新框架：方案符合；新增的只是 PS 门禁与 `UiTypography` 纯函数；
- 不引入新字体文件：与「缺字体回退」冲突（S5）——要么改约束内置字体，要么补回退并把字体列为前置条件；
- 性能：`SnapFontSize` 为 8 次循环，`ScaleChildren` 每次 Resize 调用一次/控件；字体缓存沿用共享缓存；`ThemeDebug` 对比度门禁不进运行时。20Hz 刷新路径无影响（T4 只改颜色常量），可行。

---

## 5. 建议的验收与度量方法（修订后可直接用）

### 5.1 编译与静态

```powershell
dotnet build LG_Production_System.slnx -nologo -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true
pwsh -NoProfile -File Tools\ui-audit.ps1
```

通过标准：0 错 0 警；20/20 PASS（其中 18/19 若按 S7 降级，则打印清单为空）。

### 5.2 验收矩阵（补 DPI 与最小窗口两个维度）

| 维度 | 取值 | 方法 | 通过标准 |
| --- | --- | --- | --- |
| 窗体 | Master、Set、DataWave、Oscilloscope、Up、Reset、Theme、Warn（8） | 逐个打开截图 | — |
| 主题 | default / midnight / amber / graphite | 热切换 + 切回 | 文字/占位/状态色跟随，无残留 |
| DPI | 100% / 125% / 150% | 改系统缩放或 `GetDpiForWindow` 核对 | 同层级字号一致；无裁切 |
| 窗口 | ① 原生设计尺寸（1.0×）② `MinimumSize` ③ 常用小窗（如 1250×710@125%） | DPI 感知截图 | ②③ 无重叠/无截断关键文案 |
| 字号 | 运行时 `control.Font.Size` | Debug 断言或抽样 | ∈ AllowedSizes；Scale≥1 时同层级同档 |
| 盒高/间隙 | 门禁 18/19 + 人工 | 脚本 + Master 左卡样板 | 0 违规 |
| 对比度 | 四主题红表 | 门禁 16（运行时取值） | 全部 PASS（占位 ≥7:1） |
| 50% 亮度 | RGB×0.5 | 四主题 × 三档窗口截图人工核对 | 正文/标签/提示可辨 |
| 缺字体 | 无 HarmonyOS 机器或临时隐藏字体 | 启动截图 | 回退到微软雅黑，无方框/宋体突变 |

> 注意：方案原来的「1366×768 / 1514×860 / 1920×1080」没写 DPI。像素尺寸在不同 DPI 下对应完全不同的 `Scale`；请写成「窗口物理像素 × 系统 DPI」两列（例：1514×860 @100% / @125% / @150%）。

### 5.3 建议补一个 Debug 运行期自检（可选，但比静态解析可靠）

在 `SkinLayoutEngine.ScaleChildren` 末尾（仅 `#if DEBUG`）对每个 `Label` 检查：`Font.Size ∈ AllowedSizes`、`Height ≥ Font.Height`（单行、非 AutoSize）、`ForeColor.A == 255`，违规用 `Debug.WriteLine("[UI自检] 窗体.控件 …")` 输出；验收时打开 8 个窗体收集日志即可。它可以直接替代门禁 18/19 的大部分人工与正则工作，也天然覆盖 Set 工厂创建、Skin 运行期重排、DPI 缩放后的真实尺寸。

---

## 6. 工作量与排期（修订）

方案 §5 原估 **4–6.5 人天**。按“从 HEAD 全量实施”重估：

| 阶段 | 内容 | 原估 | 建议估 | 说明 |
| --- | --- | ---: | ---: | --- |
| P1 令牌与门禁 | `UiTypography`、`StudioTheme` 族归一与回退、13–20 门禁 | 0.5–1 天 | 1–1.5 天 | 门禁 18/19/20 的解析与边界处理比预想重（18 要解析 Set 工厂、19 要还原父子容器） |
| P2 字号收敛 | 226 处 Designer + 8 Skin + 30+ 控件 + 吸附算法 | 1–1.5 天 | 1.5–2 天 | 已落地大部分；S1/S2 返工另计 0.5 天 |
| P3 间距整改 | Master 样板 → 其余 7 窗体 + 自绘控件内边距 | 1–1.5 天 | 1.5–2.5 天 | 宽度/省略号回归容易出“修一处冒一处” |
| P4 暗光对比度 | 派生色、alpha 清理、等宽中文、回退 | 1–1.5 天 | 0.5–1 天 | 已基本完成 |
| P5 回归与文档 | 4 主题 × 8 窗体 × 3 DPI + 最小窗口 + 文档 | 0.5 天 | 1–2 天 | 矩阵从 12 张扩到 72+ 张，还要处理首轮问题 |
| **合计** | | **4–6.5 天** | **6–10 天** | 不含文案改写/业务调整 |

**基于当前工作区收尾**（假设把现有 56 文件实现保留）：修 S5 回退（0.5h）+ 修 S1/S2 算法与 MinimumSize（0.5–1d）+ S3/S4 口径（0.5d）+ S7 门禁补范围/降级（0.5–1d）+ Set 例外与宽度规则（0.5–1d）+ 全量回归（1d）≈ **2–3.5 人天**。先拆提交后再排。

关键路径：S1/S2（算法+最小窗口）→ 全量视觉回归 → 文档定稿；S7 可与回归并行。

---

## 7. 主要风险与对策

| 编号 | 风险 | 概率 | 影响 | 对策 |
| --- | --- | --- | --- | --- |
| R1 | 方案“同层级同档”与 FontScale 变化矛盾，验收永远过不了 | 高（已发生） | 高 | S1 改「只缩不放」 |
| R2 | 小窗/高 DPI 文字重叠（已实机复现） | 高（已发生） | 高 | S1 + S2（MinimumSize/minScale 表） |
| R3 | 产线机器无 HarmonyOS 字体，字体回退失效导致中文变宋体/默认字体 | 中 | 高 | S5 恢复回退 + 缺字体验收 |
| R4 | 字号变大后固定宽度文案被省略/截断 | 高 | 中 | S6 宽度规则 + 关键文案清单 |
| R5 | 静态门禁漏检（Set 工厂、对象初始化器、动态文案、Skin 运行期重排） | 高 | 中 | S7 补范围 + §5.3 Debug 自检 + 人工清单 |
| R6 | 门禁 16 解析源码与 C# 公式漂移 | 中 | 中 | 改为反射读取运行时值 |
| R7 | 已落地实现未提交、与后续修复混在一起，无法回退/评审 | 高（已存在） | 中 | S10 拆提交打 tag |
| R8 | 方案文档与实现偏差（Set 9F、DangerBadgeText 0.45、Theme 未扫描）持续扩大 | 高 | 中 | 出 v1.1 同步 S3/S4/S6/S9 |
| R9 | 工作量继续膨胀挤占回归时间 | 中 | 中 | 控制范围：18/19 降级报告型；不加新需求 |

---

## 8. 不建议做 / 明确不做

- 不为“同层级同档”再引入第三套字号体系（如 12/15/16/20 等非允许档）——与收敛目标相悖；
- 不把 9pt 地板套到缩略预览、水印等非信息文字（S8）；
- 不做全局字号运行期热缩放/用户自定义字号（超出范围，增加缓存与布局回归面）；
- 不引入 Roslyn 分析器/新 NuGet 包来做静态门禁（违反不新增依赖约束），用 PS + Debug 自检即可；
- 不为了过门禁去改业务文案或删控件；文案如需缩写单独走评审；
- 不动 4 套主题的 51 个基础语义令牌（方案已明确）。

---

## 9. 结论与建议执行顺序

1. **先出方案 v1.1** —— ✅ 已完成（方案已升 v1.1 并含修订记录）：按 S1（推荐 B：`FontScale = Min(1, Scale/Divisor)`，删 `MinFontScale/MaxFontScale`）、S2（判定式 + MinimumSize/minScale 表）、S3（盒高统一）、S4（占位 7:1 + 权重 0.86 + 禁用背景 + DangerBadgeText 0.45）、S6（宽度规则 + Set 例外）、S9（状态/数字同步）修订并更正 §2.1 效果表与验收口径；
2. **修两个 P0 实现缺陷** —— ✅ 已完成：S5 恢复三族字体回退（本机已装字体，无字体机器未实测）；S1/S2 改字号算法 + 最小窗口；
3. **拆提交（S10）** —— ⏳ 部分完成：T1–T5 主体已提交 `219a446`；S1–S8 修复、S7 门禁、S9 文档仍在工作区，待拆分提交；
4. **门禁收口（S7）** —— ◐ 部分采纳：18 补入 Set（7 窗体）；16 运行时取值、18/19 降级未做；§5.3 Debug 自检已加（`RunTextSelfCheck`）；
5. **全量回归** —— ◐ 已做 125% DPI 下 6 个真实 exe 窗体原生 + 最小窗口共 12 张截图并修复 4 类小窗文字瑕疵（方案 §10）；100%/150% DPI 与 4 主题 × 8 窗体全矩阵未逐张截；
6. 最后同步 README/文档索引与方案 v1.1 状态 —— ✅ 已完成。

**最终判断**：该方案不是“要不要做”的问题，而是“**先改 4 处口径、修 2 个 P0、再冻结验收**”的问题。按上述修订后，T1–T5 全部可行，预期收益（字号收敛、暗光可读、盒高一致、可回归）能兑现。

---

## 10. 回写：S1–S10 与 T1–T5 落地状态（2026-12-21）

> 本节为可行性分析发出后的回写记录；上方 §0–§9 保留 09:45 审查时的原文及实测数字。

### 10.1 S1–S10 逐项状态

| 条目 | 状态 | 落地内容 / 证据 | 位置 |
|---|---|---|---|
| S1 只缩不放 | ✅ 已采纳（B） | `FontScale = Math.Min(1F, Scale / FontScaleDivisor)`；删除 `MinFontScale/MaxFontScale`；方案 §4-T2 效果表按 B 重算，验收口径改为「`Scale ≥ 1.0` 同层级同档；`< 1.0` 只按 Snap 下移」 | `UI/Layout/SkinLayoutEngine.cs`；方案 §4-T2 |
| S2 最小窗口 | ✅ 已采纳 | `ApplyMinimumWindowSize()` 布局前写入 `Host.MinimumSize`；8 窗体 `minScale` 统一 0.85（Set 为 0.85×dpi，Warn 的 `ComputeLayoutScale` 0.75→0.85）；Designer `MinimumSize`：Oscilloscope 480×320→1287×731、Up 1080×860→1020×782；125% DPI 实测最小窗 Master/Oscilloscope/Set 1609×914、DataWave 1896×957、Up 1275×978、Reset 1006×605，与方案表一致 | 各 Skin；方案 §4-T2、§10.2 |
| S3 盒高统一 | ✅ 已采纳 | 单一公式：`MinTextHeight(pt) = 取偶(LineHeightPx(pt) + 4)` → 9→20 / 10→22 / 11→24 / 13→26 / 14→28 / 18→36 / 22→42 / 34→62；`ui-audit.ps1` 的 `$boxHeightBySize` 同步；3 个 18pt 标题盒高 34→36 | `UI/Theme/UiTypography.cs`、`Tools/ui-audit.ps1`；方案 §4-T3 |
| S4 对比度口径 | ✅ 已采纳 | `PlaceholderText` 权重 0.80→0.86（四主题最差 7.78:1）；门禁 16 占位阈值 6→7；方案写入「占位 ≥ 7:1、`TextMuted` 仅限 `Surface/ControlBack`、50% 亮度取四主题最差 4.64/3.61、`DangerBadgeText` 0.45（最差 5.80:1）」；门禁 16 仍为源码复算（运行时取值未做，登记为边界） | `UI/Theme/ThemeDerived.cs`、`Tools/ui-audit.ps1`；方案 §4-T4 |
| S5 字体回退（P0） | ✅ 已修复 | `ResolveUiFontFamily` 未装时回退 `微软雅黑`→`Microsoft YaHei`；数值 `Segoe UI`；等宽 `Consolas`；`NormalizeFont` 重写（旧族名→规范族→备选族），新增 `ReplaceFamilyIfNeeded`。本机三族均已安装，未在无字体机器实测 | `UI/Theme/StudioTheme.cs`；方案 §4-T1、§10.5 |
| S6 宽度规则 + Set 例外 | ✅ 已采纳并修复小窗项 | 方案 §4-T3 新增宽度规则（关键文案不得省略/折行，非关键 Caption 允许省略）与宽文案嫌疑清单；Set 参数行 9F 例外登记进 §4-T1；实机回归后修复：Set 两条底部注释两行排版、Up 底部两枚注脚与设备卡提示加宽/让位、Master 时钟胶囊加宽并新增页眉胶囊避让窗口按钮、Oscilloscope/DataWave/Set 自绘控件 `UiScale` 随窗口同步 | `Forms/Set_SlaveForm.Designer.cs`、`Forms/Up_SlaveForm.Designer.cs`、`Forms/Master_Form.Designer.cs`、`UI/Skins/MasterFormSkin.cs` 等；方案 §4-T3、§10.4 |
| S7 门禁收口 | ◐ 部分采纳 | 门禁 18 纳入 `Set_SlaveForm`（7 窗体）并同步盒高表；`SkinLayoutEngine` 新增 `#if DEBUG` `RunTextSelfCheck`（字号 ∈ AllowedSizes、盒高 ≥ `Font.GetHeight()`、文字色 A=255）；边界写入方案 §4-T5。未做：16 运行时反射取值、18/19 降级为报告型、18 解析对象初始化器与 Theme 窗体 | `Tools/ui-audit.ps1`、`UI/Layout/SkinLayoutEngine.cs`；方案 §4-T5 |
| S8 预览卡豁免 | ✅ 已采纳 | `ThemePreviewCard` 新增 `PreviewFont(baseFont, scale)` 按卡面比例缩放（5 处），不参与档位吸附与门禁 14/18；方案 §4-T2 已写明例外 | `Controls/Theme/ThemePreviewCard.cs`；方案 §4-T2 |
| S9 文档同步 | ✅ 已完成 | 方案升 v1.1（状态行、10 行修订记录、§1/§2/§4/§5/§6/§8/§9 同步、新增 §10 验收记录）；本可行性分析加回写；`Docs/UI设计规范/README.md`、`Docs/README.md`、根 `README.md` 索引同步 | 三份文档 + 方案 |
| S10 拆提交 | ⏳ 部分完成 | T1–T5 主体已由 `219a446` 提交；S1–S8 修复、S7 门禁、S9 文档及目录重排仍在工作区未提交；建议按「P0 缩放与最小窗口 / 文档与门禁」拆两次提交并打 `v1.1-text` 标签；`?? shot.png` 不提交 | git 工作区；方案 §5、§10.5 |

### 10.2 收尾验收结果（2026-12-21）

| 项 | 结果 |
|---|---|
| `dotnet build`（警告即错误） | 0 错 0 警 |
| `Tools/ui-audit.ps1` | 20/20 PASS（门禁 16：其他最差 5.80:1、Placeholder 最差 7.78:1；门禁 18/19 扫描 7 窗体） |
| 实机截图回归 | 真实 exe + 125% DPI，6 个可打开窗体 × 原生 / 最小窗口 = 12 张，归档 `视觉稿/文字显示验收/v1.1_实机回归_125DPI/`；核对结论与修复记录见方案 §10.3、§10.4 |
| 未覆盖项 | Theme / Warn 仅 UiProbe 承载走查；100% / 150% DPI、4 主题全矩阵未逐张截图；无字体机器未实测；S10 拆提交未完成 |

---

## 附录 A：实机对照截图（`视觉稿/文字显示验收/`）

| 文件 | 说明 |
| --- | --- |
| `主窗体_重构_1892x1075_125DPI.png` | 工作区现状，125% DPI 原生尺寸：整体正常，三卡/趋势/三栏完整 |
| `主窗体_重构_1514x860_125DPI.png` | 工作区现状，1514×860@125%（Scale 0.80）：侧栏省略号、时钟折行、读数单位折行 |
| `主窗体_重构_1250x710_125DPI.png` | 工作区现状，1250×710@125%（Scale 0.66）：趋势标题压副标题、`9600→960`、胶囊折行裁切 |
| `主窗体_重构_1250x710_125DPI_HEAD基线.png` | HEAD `b9e20ca` 临时构建，同尺寸：字号随 0.66 回缩到 9pt，无重叠 |

其余三张：

![工作区 1514x860 125% DPI](../视觉稿/文字显示验收/主窗体_重构_1514x860_125DPI.png)

![工作区 1892x1075 125% DPI](../视觉稿/文字显示验收/主窗体_重构_1892x1075_125DPI.png)

> 截图方法：PowerShell 先 `SetProcessDPIAware()`，再 `MoveWindow` 指定物理像素并 `CopyFromScreen` 截窗（进程 DPI 未感知时 `MoveWindow` 会被系统按 125% 虚拟化，得到错误的大窗，不能用于核对）。

## 附录 B：本次核对涉及的源码/脚本位置

| 位置 | 用途 |
| --- | --- |
| `LG_Production_System/UI/UiTypography.cs` | `AllowedSizes`、`SnapFontSize`、`MinTextHeight`（switch）、`LineHeightPx`（无调用）、`MinFontScale=0.90 / MaxFontScale=1.15` |
| `LG_Production_System/UI/SkinLayoutEngine.cs:177-211, 293-339` | `DpiScale`/`Scale`/`FontScale` 计算与 `SnapFontSize` 应用 |
| `LG_Production_System/UI/StudioTheme.cs:648-678, 746+` | 三族 `Resolve*FontFamily`（回退失效）与 `NormalizeFont` |
| `LG_Production_System/UI/ThemeDerived.cs:66-88` | `PlaceholderText`(0.80, :83)、`DangerBadgeText`(0.45, :74)、`TraceChipFore`、`ResetSubText` |
| `LG_Production_System/UI/SetSlaveFormSkin.cs` | Set 参数行 9F 例外（`nameLabel.Font` 等）、`TraceChipFore` / `PlaceholderText` 使用点 |
| `LG_Production_System/Controls/ThemePreviewCard.cs:105-109, 398-475` | 缩略预览 `scale` 与 `SnapFontSize(…×scale)` |
| `LG_Production_System/Controls/ParamRowViews.cs:225-233` | 副行字号 `SnapFontSize(Font.Size×0.72)` → 9pt |
| `Tools/ui-audit.ps1:534-696` | 门禁 18/19/20 实现（5 窗体、静态解析） |
| `LG_Production_System/Forms/Master_Form.Designer.cs` | 左卡 360×336、`TrendC` y438/h170、Form.Font 9F |
| `Docs/UI设计规范/规范文档/项目文字显示美化方案｜LG Production System.md` | 审查对象 v1.0 |