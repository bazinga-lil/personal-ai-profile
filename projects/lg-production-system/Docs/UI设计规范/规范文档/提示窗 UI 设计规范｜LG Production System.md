# 提示窗 UI 设计规范｜LG Production System

这份规范把 **Warn_SlaveForm** 从“一个通用深色弹窗”重新定义为“一台紧凑的预警终端”：左侧 96px 的严重度栏承担余光识别，右侧按“结论 → 原因与动作 → 证据 → 操作”四拍阅读，整窗只用一套中性灰阶和四个语义色。设计基准 **720 × 480**，所有尺寸落在 4px 栅格，可直接映射到 WinForms / AntdUI。

它回答三个问题：有多严重、发生了什么、下一步做什么。目标读者是产线操作员、设备工程师与维护人员；使用场景是近距离操作台，以鼠标和键盘为主，不假设触摸。

- **一眼定级**：4px 侧栏色条 + 状态环字形 + 英文代码 + 中文级别，四重编码，色弱和黑白截图也能读。
- **结论先行**：标题是结果，正文是原因和下一步，元数据是证据；装饰不得抢正文。
- **固定画布**：720 × 480，不拉伸、不改窗口大小，统一比例缩放，标题和按钮不随文案长度跳动。
- **单一动作**：只有“确定”一个主按钮；Enter、Esc、右上关闭三路等价。
- **仪器细节**：1px 细线、4px 栅格、等宽数字、≤10% 辉光；不用玻璃拟态、霓虹渐变和装饰性 HUD。

![提示窗 · 警告态](../视觉稿/提示窗/提示窗_警告态.png)

# 设计判断

## 目标与定位

视觉方向是“工业仪表”，不是“消费级深色 App”。高端感来自精度：细线、刻度、等宽数字、克制的微光，以及每个状态都能追溯到一条明确的语义规则；不来自大面积高饱和色、发光边框或玻璃拟态。

窗体只承担一件事：在一次操作之后，用最短路径让操作员确认“结果是什么、为什么、现在该做什么”。因此界面的重心必须是“级别 + 标题 + 正文”，来源、时间、级别代码是支撑证据，按钮是唯一的出口。

与主窗体、参数设置、固件升级、CMOS 波形和偏移值波形共用同一套 StudioTheme 基底，但提示窗更小、更静：背景不铺满网格，只保留侧栏刻度、页头标尺和四角括号，避免在小尺寸里堆叠仪表元素。

## 现状问题与改造方向

| 现状 | 造成的问题 | 改造方向 |
|---|---|---|
| 622 × 399，`SizableToolWindow` 允许拖拽改大小；`AlignAlertLayout` 逐项改坐标补偿 | 窗口比例一变，状态环被压扁、文字和按钮错位，布局靠补丁维持 | 720 × 480 固定画布，去掉可调整窗口，统一比例缩放（0.75–1.5） |
| 顶部 92px 与底部 86px 两个色带 Panel 叠在内容上，靠 `SendToBack` 修层级 | 结构脆弱，新增控件容易再次被色带盖住 | 左侧分区 + 平面层级，色带改为侧栏色条，不再覆盖内容 |
| 级别只靠右上角 7.5px 小字和 2px 顶线 | 余光扫视识别弱；色弱用户只能读一行小字 | 96px 严重度侧栏 + 4px 色条 + 字形 + 英文代码 + 中文级别 |
| 正文 206px、10.5pt，超过 400 字直接截断 | 串口占用、文件路径等长错误读不全，关键信息常在结尾被吃掉 | 196px 视窗、6 行可见，超出滚动，不截断，可选中复制 |
| 只有“确定”按钮，无 Esc、无页内关闭 | 键盘流不顺手，关闭只能瞄准标题栏小按钮 | Enter / Esc / 页内关闭三路一致，焦点环清晰可见 |
| “成功”判定先于否定词 | “保存不成功”会被判为成功，标题、配色和按钮全错 | 否定式优先级最高；Danger → Warning → Success → Info → 默认 Warning |
| 100% 绝对坐标 + 运行时逐项对齐，底部提示与按钮位置互相推算 | 改一处文案就要重算布局，缩放后容易重叠 | 固定坐标表 + 4px 栅格，纵向尺寸链一次算清 |
| 背景每次构造生成 Bitmap，圆角、阴影多层嵌套 | 高频弹窗产生额外分配和重绘 | 背景按设计尺寸缓存一份，控件只画一次，重复弹出不重新分配 |
| 英文副标题 7.5px 灰字信息量低 | 看起来像装饰，缺少“仪器感” | 标尺、等宽元数据、状态码和侧栏刻度共同构成仪表语言 |

## 设计原则

1. **一眼定级**：颜色不是唯一通道，位置（左侧栏）、形状（状态环字形）、文字（WARNING / ERROR）、颜色同时编码。
2. **结论先行**：标题必须是操作员能复述的结果，不用“警告！”“出错了”这类空话；正文先讲原因，再讲下一步。
3. **仪器细节而非装饰**：刻度、细线、等宽数字和局部微光都要有功能理由；任何不承载信息的发光和动画都删掉。
4. **单一动作**：“确定”是唯一主按钮，不引入第二个同等权重的选择；关闭和确认语义相同，因为本窗不承担决策。
5. **固定画布**：字号、间距、控件尺寸从同一套设计坐标换算；缩放只做等比，不允许 X/Y 独立拉伸。
6. **文案像操作员说话**：说明“发生了什么 / 为什么 / 下一步”，不出现命令字、寄存器地址、`ACK` / `NAK`、帧头帧尾和原始报文。
7. **颜色预算**：≥95% 面积为中性灰阶，语义色只出现在侧栏色条、状态环、状态代码、级别值和按钮描边这五处。

## 参考与取舍

| 参考 | 采用 | 不采用 |
|---|---|---|
| ISA-101 / High Performance HMI | 中性底、颜色只给异常与需干预状态、报警必须冗余编码、层级清晰 | 全屏浅灰底（本项目是暗环境仪器台）、大面积报警色、把红色当装饰 |
| ANSI/ISA-18.2 报警呈现 | 未确认 / 已确认状态区分，单事件单窗，优先级由颜色 + 形状 + 文字共同表达 | 完整五级报警矩阵（本窗只有四级语义）、闪烁文字 |
| Siemens iX V6 状态变体 | 用色条而不是整块填充保留信号；状态名、颜色、图标统一；message modal 的信息结构 | Web 组件尺寸、亮色主题、照搬圆角与阴影 |
| Microsoft 警告消息指南 | 结果导向标题、避免重复告警、避免提示音、确认按钮语义清楚 | 系统 MessageBox 外观、把“确定”写成“OK” |
| Material Dialog | 单主操作、动作文案描述结果、内容边距明确 | 大圆角、亮色、高阴影、移动端比例 |
| 工业深色 HMI / 上位机 | 等宽遥测、细分刻度、低对比分层、局部微光、暗色仪器感 | 霓虹紫粉、玻璃拟态、无意义扫描线和装饰性 HUD |

ISA-101 与 High Performance HMI 的核心是“正常灰阶、异常才用颜色”。本项目是暗环境下的单机操作台，因此把浅灰底改成 `#070C12–#0E1922` 的深灰分层，同时保留“颜色只给异常”的预算；这属于环境适配，不改变原则。主要参考：[High Performance HMI](https://blog.isa.org/the-high-performance-hmi)、[ISA-101 设计层级](https://www.tdl-ia.com/insights/isa-101-hmi-design-philosophy-style-guide-display-hierarchy.html)、[Alarm Indication on the HMI](https://www.currycontrols.com/controls/scada-hmi/hmi-design/alarm-indication/)、[Siemens iX Message Modal](https://ix.siemens.io/docs/components/message-modal/guide)、[Microsoft Warning Messages](https://learn.microsoft.com/sk-SK/windows/win32/uxguide/mess-warn)。

# 视觉系统

## 色彩

基底是“抬起来的黑”，不是 `#000`。窗体、侧栏、正文面板、元数据区分四级明度；同一屏只允许一个语义色相。所有色值以 sRGB 为准，WinForms 用 `Color.FromArgb` 落地。

| 令牌 | 色值 | 用途 | 约束 |
|---|---|---|---|
| BackgroundTop | `#090E14` | 窗体外部底色 | 与卡片形成第一级明度差，不用纯黑 |
| WarnSurfaceTop | `#0E1922` | 卡片顶部渐变起点 | 只用于卡片，不用于控件 |
| WarnSurfaceBottom | `#070D14` | 卡片底部渐变终点 | 与 `BackgroundBottom` 接近，形成“浮起”感 |
| RailTop | `#0B151E` | 侧栏顶部 | 比卡片再暗半级，形成独立舱位 |
| RailBottom | `#081018` | 侧栏底部 | 与侧栏顶部 3% 明度差即可 |
| SurfaceInset | `#070C11` | 正文面板、键帽底 | 比卡片暗一档，形成内凹 |
| Hairline | `#1A2732` | 面板描边、分隔线、标尺基线 | 1px，不用于大面填充 |
| CardBorder | `#1E2E38` | 卡片外框 | 比 Hairline 强一档，保证边界 |
| TextPrimary | `#E8F0F6` | 标题、时间 | 不用 `#FFFFFF` |
| TextSecondary | `#8999A7` | 元数据值、侧栏中文、说明 | 正文之外的默认色 |
| TextTertiary | `#6E8592` | 关闭按钮、键帽字 | 承载信息的文字下限 |
| TextMuted | `#586674` | 英文索引、标签、装饰编号 | 不得承载唯一信息 |
| BodyText | `#DCE4EE` | 正文 | 比标题低半档，降低眩光 |
| ControlLine | `#22343F` | 键帽描边、控件边界 | 比 Hairline 略亮 |

语义色承担状态，不承担装饰。括号内为在 `#0E1922` 卡片上的近似对比度。

| 语义令牌 | 色值 | 用途 | 约束 |
|---|---|---|---|
| Warning | `#F5B54C` | 警告、需检查输入（约 9.8:1） | 不用于普通说明 |
| Danger | `#F87171` | 失败、阻塞、断链（约 6.9:1） | 只给真正的失败 |
| Success | `#4ADE80` | 完成、保存成功（约 9.7:1） | 必须同时有勾选字形 |
| Accent / Info | `#3AE0CF` | 通知、系统提示（约 10.6:1） | 与主界面强调色一致 |
| AccentPale | `#C9FCF4` | 冷青按钮文字 | 只用于实心或半透明冷青底 |
| CtaText | `#03201D` | 冷青实心按钮上的深色字 | 本窗按钮用半透明底，不直接用 |

级别配色组合固定为四组，不允许在业务代码里临时取色：

| 级别 | 主色 | 浅色文字 | 底色（alpha） | 描边（alpha） | 英文代码 | 中文名 |
|---|---|---|---|---|---|---|
| Warning | `#F5B54C` | `#FBE2AE` | 12% | 40% | WARNING | 警告 |
| Danger | `#F87171` | `#FFD1D1` | 12% | 40% | ERROR | 错误 |
| Success | `#4ADE80` | `#C8F7D8` | 12% | 40% | SUCCESS | 成功 |
| Info | `#3AE0CF` | `#C9FCF4` | 12% | 40% | NOTICE | 通知 |

状态底色统一用 10%–17% 透明度的同色相，不新增第二种色值。例如警告按钮底色顶部 17%、底部 10%，描边 40%；正文面板两角的括线 22%。

## 字体

三套字体各司其职：中文界面用 HarmonyOS Sans SC，数字与元数据用 Bahnschrift，英文索引与代码用 Cascadia Mono。数字必须等宽，时间必须能按位对齐；中文与英文分 span 设置字体，避免 Cascadia Mono 缺字时回退到宋体。

| 层级 | 字体 | 字号 / 字重（1×） | WinForms 点值 | 用途与规则 |
|---|---|---|---|---|
| 窗体标题 | HarmonyOS Sans SC | 24px / 700 | 18pt / Bold | 字距 0.3px；只出现一次，超过 18 个汉字省略号截断，全文进正文或日志 |
| 英文副标题 | Cascadia Mono | 9px / 400 | 6.75pt | 大写，字距 2.4px；只做索引，不承载唯一信息 |
| 正文 | HarmonyOS Sans SC | 14px / 400 | 10.5pt | 行高 24px（1.71）；字距 0.2px；最多 6 行可见，超出滚动 |
| 元数据标签 | HarmonyOS Sans SC + Cascadia Mono | 8px / 400 | 6pt | 中文 8px、英文 7.5px；字距 1.1–1.4px；颜色 TextMuted |
| 元数据值 | Cascadia Mono / Bahnschrift | 10.5px | 8pt | 时间用 Bahnschrift 等宽数字；级别用主色 + 700 |
| 侧栏代码 | Cascadia Mono | 10px / 700 | 7.5pt / Bold | 大写，字距 1.1px；与级别一一对应 |
| 侧栏中文 | HarmonyOS Sans SC | 11px / 400 | 8.25pt | 只写“警告 / 错误 / 成功 / 通知” |
| 按钮 | HarmonyOS Sans SC | 12px / 700 | 9pt / Bold | 字距 1.2px；文案固定“确定” |
| 键帽 | Cascadia Mono | 7px / 400 | 5.25pt | 仅 ENTER / ESC，不承载唯一信息 |

规则：同一屏不超过 6 个字号；承载信息的文字不小于 9px（6.75pt）；7–8px 只允许出现在英文索引、标签和键帽；正文对比度不低于 4.5:1，标题与关键读数不低于 7:1。Windows 未安装 HarmonyOS Sans SC 时回退微软雅黑，Bahnschrift 回退 Segoe UI，Cascadia Mono 回退 Consolas。

## 间距、圆角、描边与阴影

| 令牌 | 值 | 用法 |
|---|---|---|
| 栅格 | 4px | 所有坐标、间距、控件高度取 4 的倍数 |
| 侧栏宽 | 96px | 固定；不随内容或文案变化 |
| 内容左边距 | 32px | 侧栏与内容之间；右侧同样 32px |
| 上边距 | 22–24px | 标题、关闭按钮 |
| 下边距 | 24px | 主按钮底边到卡片底边 |
| 内容宽 | 560px | 720 − 96 − 32 − 32 |
| 圆角 | 14 / 10 / 8 / 4px | 卡片 14、正文面板 10、按钮和关闭 8、键帽 4 |
| 描边 | 1px | 卡片、面板、控件；侧栏色条 4px；标尺 1px |
| 卡片阴影 | `0 24 64 rgba(0,0,0,.45)` | 只给卡片；内部控件不加投影 |
| 内高光 | `inset 0 1px 0 rgba(255,255,255,.06)` | 卡片与按钮顶部，模拟玻璃边缘的极细亮线 |
| 聚焦环 | `0 0 0 2px rgba(tone,.55)` 偏移 2px | 键盘聚焦必须可见，不能只靠边框变色 |

## 背景与品牌

背景只做三件事：给深度、给方向、给边界。卡片从 `#0E1922` 到 `#070D14` 做 155° 线性渐变；左上角叠一层同色相径向辉光，透明度不超过 10%；右下角叠一层冷蓝 `rgba(74,110,206,0.05)`，避免整屏只有一种色相；四角 14px 括号，透明度 22%，只做“仪表边框”的暗示。

提示窗内部**不铺 56px 网格**——主界面已经有 `StudioTheme.PaintBackdrop` 的网格和辉光，弹窗再铺一次会变成噪声。标尺、侧栏刻度和细线已经足够提供仪器参照。

品牌标记不再重复：状态环就是本窗的品牌符号；标题栏保留 AntdUI 原生图标和“提示”文本即可。背景必须缓存为一张 720 × 480 的 Bitmap，在 `OnPaintBackground` 一次绘制；不要每次 `new Warn_SlaveForm()` 重新生成。

# 布局规范

## 画布与栅格

| 区域 | 位置 / 尺寸 | 说明 |
|---|---|---|
| 设计画布 | 720 × 480 | WinForms ClientSize；标题栏在客户区之外 |
| 严重度侧栏 | 0, 0 / 96 × 480 | 固定宽度，承载状态环、代码、确认指示 |
| 页头 | 128, 0 / 560 × 104 | 标题、副标题、页内关闭 |
| 页头标尺 | 128, 104 / 560 × 7 | 前 40px 主色，其余细线；下方刻度 |
| 正文面板 | 128, 120 / 560 × 196 | 内嵌深色面板，标签 + 正文视窗 |
| 元数据条 | 128, 332 / 560 × 48 | 三列：来源 / 时间 / 级别 |
| 页脚分隔线 | 128, 396 / 560 × 1 | 与元数据条间距 16 |
| 键位提示 | 128, 412 / 300 × 44 | ENTER / ESC，垂直居中 |
| 主按钮 | 512, 412 / 176 × 44 | 右边距 32，下边距 24 |

横向尺寸链：`96 + 32 + 560 + 32 = 720`。

纵向尺寸链：`104（页头） + 16 + 196（正文） + 16 + 48（元数据） + 16 + 84（页脚） = 480`。页脚内部：分隔线 1 + 15 + 44（按钮） + 24（下边距） = 84。

坐标读数约定：`布局规范` 用窗体绝对坐标；`组件规范` 为阅读方便，X 以内容区左边界 128 为原点（例如正文面板写作 (32, 120)，实际控件位置是 128, 120）。落地以绝对坐标为准。

## 分区职责

| 区域 | 尺寸 | 内容 | 回答的问题 |
|---|---|---|---|
| 01 严重度侧栏 | 96 × 480 | 4px 色条、64px 状态环、ALERT / WARNING / 警告、ACK 指示 | “有多严重？要不要立刻处理？” |
| 02 页头 | 560 × 104 | 标题、英文副标题、页内关闭 | “发生了什么？” |
| 03 正文 | 560 × 196 | MESSAGE 标签、正文、滚动 | “为什么？下一步做什么？” |
| 04 元数据 | 560 × 48 | 来源、时间、级别 | “这条提示可不可信？什么时候发生的？” |
| 05 页脚 | 560 × 84 | 键位提示、确定按钮 | “怎么继续？” |

## 缩放与窗口

- 窗体固定 **720 × 480**，`Resizable = false`，不提供最大化 / 最小化；`StartPosition = CenterParent`，`ShowInTaskbar = false`。
- 缩放只允许等比：`factor = min(可用宽 / 720, 可用高 / 480)`，夹在 **0.75–1.5**。侧栏宽度、状态环、按钮和字体全部乘同一个 factor；状态环保持正方形。
- 0.75× 时正文为 10.5px（约 7.9pt），仍可读；如果项目未来上触摸屏，最小缩放提高到 1.0，避免 33px 高的按钮。
- 现有的 `FormAutoScaler.ApplyAutoScale` 按 X/Y 分别缩放，对仪表窗不合适；本窗应计算单一比例，或在 `OnShown` 里只改 `ClientSize` 后按设计坐标表一次性重排。禁止在运行时逐项 `Left/Top/Width` 补丁。

# 组件规范

## 严重度侧栏

- 侧栏 96 × 480，背景 `#0B151E → #081018` 垂直渐变，右侧 1px `#1A2732` 分隔；它是本窗唯一有独立背景的区域。
- 左缘 4px 状态条，颜色取当前级别主色，全高；条上每 24px 压一道 1px 的 `rgba(4,7,11,.62)` 暗刻度，形成“校准条”而非纯色块。
- 侧栏右缘 5px 宽细刻度，32px 一格，透明度 5.5%；与左缘形成两侧刻度，暗示“仪表舱位”。
- 状态环 64 × 64，位置 (16, 28)，复用 `AlertGlyphView`：外环 1.6px、内环 1px、12 格环形刻度、中心字形、四角 1px 括号。四级别字形固定：
  - Warning：竖线 + 点（感叹号）
  - Danger：两条对角线（×）
  - Success：折线（勾）
  - Info：点 + 竖线（i）
- 侧栏文字块位于 (16, 116)：`ALERT` 7.5px Mono / 字距 2.2 / TextMuted；其下 11px 是代码 `WARNING` 10px Mono Bold / 字距 1.1 / 主色；再下 8px 是中文“警告” 11px / TextSecondary。
- 底部确认指示位于 (16, 424)：6px 圆点 + 7px Mono 文本，间距 7px。Danger 时圆点做 1.2s 呼吸（透明度 1 → 0.35 → 1），其他级别保持常亮；文本固定为 `ACK REQUIRED` / `COMPLETE` / `NOTICE`。
- 侧栏不放假按钮、不叠第二列数据、不放图标墙；它的任务是“余光可辨”，不是信息面板。

## 页头

- 标题位置 (32, 22)，尺寸 500 × 38，24px / 700 / `#E8F0F6`，单行，垂直居中；建议不超过 18 个汉字，超出省略号，完整内容放正文或日志。
- 标题必须是结果句：`串口连接失败`、`采样周期无效`、`文件已保存`、`参数已恢复`。禁止 `警告！`、`出错了`、`是否继续？`。若调用方没有提供具体标题，按级别回退：`操作未完成` / `请注意` / `操作成功` / `系统提示`。
- 英文副标题位置 (32, 64)，470 × 18，9px Mono / 字距 2.4 / TextMuted，全大写，按级别固定：
  - `SYSTEM ALERT · CHECK INPUT`
  - `SYSTEM ALERT · ACTION REQUIRED`
  - `SYSTEM STATUS · COMPLETE`
  - `SYSTEM NOTICE · INFORMATION`
- 页内关闭 32 × 32，位置 (656, 24)，圆角 8，1px `#1A2732`，底色 `rgba(10,19,27,.6)`，`×` 15px / TextTertiary。悬停只把描边和文字抬到主色，**不使用红色填充**，避免把关闭做成危险动作。关闭与“确定”、Esc 完全等价。
- 页头只放这三样东西。不要在右上角再放状态胶囊、版本号或第二个图标；级别已经在侧栏讲清楚了。

## 页头标尺

- 位置 (32, 104)，560 × 7。基线 1px：前 40px 用主色 55%，其余 `#1A2732`。
- 基线下缘叠两层刻度：16px 一格、4px 高的 9% 白细线；80px 一格、7px 高的 34% 主色细线。
- 标尺的作用是分隔“标题区”和“正文区”，同时给出一把可读的尺度；它不做加载进度、不做扫描动画。主色段固定 40px，不随内容或时间变化。

## 正文面板

- 面板 560 × 196，位置 (32, 120)，圆角 10，1px `#1A2732`，背景 `#081018 → #060B11` 垂直渐变，顶部 1px 内高光 2.5%。
- 面板左上与右下各有一个 7px 的 1px 括线，主色 22%；不使用四边全框的“科技感角标”。
- 标签位于面板内 (16, 12)：10 × 2 的主色短横 + `MESSAGE` 8px Mono / 字距 1.6 / TextMuted + `/ 通知正文` 8px UI / TextMuted。
- 正文位于面板内 (20, 38)，520 × 144，14px / 行高 24px / BodyText；6 行可见（144px），超出后垂直滚动。
- 滚动条 4px 宽，轨道透明，滑块主色 30%；支持滚轮、拖动、`PageUp/PageDown/Home/End`。打开时滚动位置归零。
- 正文可选中，`Ctrl+C` 复制选区；没有选区时复制整段。禁止横向滚动，长路径和长英文单词按字符换行。
- 关键参数可用 700 字重和 `#E8F0F6` 高亮，例如 `COM7`、`12 ms`、文件名；高亮不超过每段 3 处，避免正文花掉。
- 保留换行；不解析 HTML、不自动识别链接；文件路径按纯文本显示。
- 不截断。UI 软上限 2000 字符，超出时仍显示全文并滚动；完整内容始终进运行日志。旧的 400 字截断必须移除。
- 文案边界：不出现命令字、寄存器地址、`ACK` / `NAK`、状态码、帧头帧尾和原始报文；技术细节只进源码常量、注释与日志（见 `CODE_STYLE.md` 9.8）。

## 元数据条

- 位置 (32, 332)，560 × 48，顶部 1px `#1A2732`；三列宽 188 / 196 / 176，列间 1px 分隔线。
- 标签位于每列顶部 8px：`来源 SOURCE`、`时间 TIME`、`级别 LEVEL`；中文 8px UI，英文 7.5px Mono，TextMuted。
- 值位于标签下 7px，10.5px：
  - 来源：Mono 大写，默认 `SYSTEM`；调用方可以传 `WarnSource`（后续接口），为空时回退 `SYSTEM`。
  - 时间：Bahnschrift 等宽数字，`yyyy-MM-dd HH:mm:ss`，在窗体每次变为可见时取当前时间，不在重绘时刷新。
  - 级别：主色 + 700 的英文代码，与侧栏代码一致。
- 三列不得为空；缺少来源时仍显示 `SYSTEM`，缺少时间时显示 `--`，缺少级别时按判定规则计算。元数据条不放假数据、不放版本号、不放装饰编号。

## 页脚与主按钮

- 页脚分隔线 (32, 396)，560 × 1，`#1A2732`。
- 键位提示 (32, 412)，高 44，垂直居中：`[ENTER] 确认`、1px 分隔、`[ESC] 关闭`。键帽最小 38 × 20，圆角 4，1px `#22343F`，底 `#0A131A`，7px Mono / TextTertiary；说明文字 9px / TextMuted。
- 主按钮 176 × 44，位置 (512, 412)，右 32、下 24；圆角 8；填充 `tone 17% → 10%` 垂直渐变；1px 主色 40% 描边；文字 `#FBE2AE` 等浅色，12px / 700 / 字距 1.2；内高光 10%；外阴影 `0 10 24 rgba(0,0,0,.28)`。
- 悬停：填充抬到 22% → 14%，描边 52%；按下：填充 12% → 8%，文字不变；聚焦：2px 主色 55% 外环，偏移 2px。
- 文案固定“确定”，不随级别变化，不做“是 / 否”；按钮宽度固定，避免文案长度造成布局跳动。危险级别也不把按钮做成整块红色实心，避免在暗环境里形成第二个发光面。
- 不提供“取消”。如果未来需要“查看日志”，放在主按钮左侧 16px，用无底色的文字链接，字号 9px，绝不能与主按钮同权重。

## 标题栏与窗口

- 沿用 AntdUI.Window 原生标题栏：高约 36px，标题 `提示`，`FormCaptionBackColor = #070C12`，`FormCaptionTextColor = #8999A7`，`BorderColor = #1E2E38`，`Mode = Dark`，`Dark = true`。
- `Resizable = false`，`MaximizeBox = false`，`MinimizeBox = false`，`ShowInTaskbar = false`，`StartPosition = CenterParent`；`ControlBox` 保留原生关闭，关闭行为与“确定”一致。
- 客户区 720 × 480，卡片圆角 14 在客户区内绘制；标题栏与客户区之间不画额外分隔线，避免双层边框。
- 不在窗体内做“假遮罩”模拟父窗体变暗；模态变暗应由父窗体或系统负责，否则多显示器下会出现色差和层级错误。

# 状态与交互

## 四种级别

| 级别 | 主色 | 默认标题 | 侧栏代码 | 中文名 | 副标题 | 确认指示 | 典型触发 |
|---|---|---|---|---|---|---|---|
| Warning | `#F5B54C` | 请注意 | WARNING | 警告 | SYSTEM ALERT · CHECK INPUT | ACK REQUIRED | 采样周期非法、输入不完整、需要检查参数 |
| Danger | `#F87171` | 操作未完成 | ERROR | 错误 | SYSTEM ALERT · ACTION REQUIRED | ACK REQUIRED | 串口打开失败、端口占用、保存失败、断链 |
| Success | `#4ADE80` | 操作成功 | SUCCESS | 成功 | SYSTEM STATUS · COMPLETE | COMPLETE | 文件保存成功、导出完成、连接成功 |
| Info | `#3AE0CF` | 系统提示 | NOTICE | 通知 | SYSTEM NOTICE · INFORMATION | NOTICE | 参数恢复默认、将在下次连接生效 |

四种状态共用同一套布局，只换主色、字形、标题、代码、副标题和确认指示；正文长度变化不改变任何控件位置。视觉稿覆盖全部四态，见 `提示窗_警告态.png`、`提示窗_错误态.png`、`提示窗_成功态.png`、`提示窗_通知态.png`。

## 级别判定规则

判定必须按优先级从高到低执行，命中即停；不能先匹配“成功”：

1. **否定式优先**：正文含 `不成功`、`未成功`、`未能`、`未完成`、`失败`、`错误`、`异常`、`无法`、`拒绝`、`超时`、`不存在`、`未找到`、`无效`、`未连接`、`占用`、`关闭失败`、`报警`、`故障`、`断线`、`断开`、`超限`、`越界`、`过载` → **Danger**。
2. **警告类**：含 `警告`、`注意`、`请输入`、`请先`、`请检查`、`不能`、`不足`、`冲突` → **Warning**。
3. **成功类**：含 `成功`、`完成`、`已保存`、`已导出`、`已恢复`、`已连接` → **Success**；前提是第 1 步没有命中否定词。
4. **通知类**：含 `提示`、`通知`、`说明`、`将在下次` → **Info**。
5. **默认**：**Warning**。本窗是提示 / 警告窗，未知语义不应被降级成通知。

`部分成功，部分失败` 按 Danger 处理：只要有一个失败，就不允许绿色标题和成功按钮。建议把现有 `ResolveAlertTone` 的顺序改为“先否定 / 失败，再警告，再成功，最后通知”，并把 `成功` 的匹配移到否定词之后。

标题优先用调用方传入的具体结果句；没有时按上表默认标题回退。级别代码和中文名由级别推导，不允许调用方单独改色。

## 展示、复用与去重

- 每次 `ShowDialog` 前必须重新判定级别、刷新时间、清空滚动位置和选区；同一个实例被连续弹出多次时，`OnVisibleChanged` 里也要刷新，避免上次的红色残留到这次的成功提示。
- 先算好全部颜色和文案，再一次性显示；不要先显示旧配色再切换，避免一帧的“颜色闪跳”。
- 空正文回退 `操作失败`。正文为纯空白时同样回退，避免出现空面板。
- **同一条件不重复弹窗**。调用方应在业务层去重；如果同一提示已经可见，更新现有窗体的文案而不是再叠一个。设计上不允许出现两层提示窗。
- 提示窗是模态，但不强制父窗体最小化；`StartPosition = CenterParent`，多显示器时以父窗体所在屏幕的工作区为准。
- 展示期间不阻塞串口线程和采样线程；只做 UI 层阻塞。关闭后调用方继续原流程。

## 键盘与焦点

- 初始焦点放在“确定”（`AcceptButton = ConfirmButton`），Enter 直接触发；`CancelButton` 也指向同一按钮，Esc 关闭，语义与确认相同。
- Tab 顺序：页内关闭 → 正文（可聚焦以滚动） → 确定；Shift+Tab 反向。焦点环 2px 主色 55%，偏移 2px，任何主题下都可见。
- 正文获得焦点时：滚轮、方向键、PageUp/PageDown/Home/End 滚动；`Ctrl+C` 复制选区，无选区复制全文。
- 点击窗体外部不关闭；模态边界不可穿透。点击标题栏可拖动。
- 不允许空格键在非按钮区域触发关闭；不允许双击背景关闭。

## 长文本与边界

- 6 行以内完整显示，第 7 行开始滚动；滚动条只在需要时出现，出现时不压缩正文宽度（覆盖式 4px）。
- 单行超长路径、URL、文件名按字符换行，不出现横向滚动条；中文按字换行，英文按单词优先、超长单词按字符。
- UI 软上限 2000 字符；超过时仍滚动显示，完整原文写日志；不做 400 字截断。
- 正文中的换行符保留；连续空行最多压缩为 1 行，避免恶意空白撑高。
- 不允许把堆栈、异常对象 `ToString()`、原始帧或十六进制数组直接塞进正文；需要在调用方转成操作员语言。

# 动效

| 对象 | 时长 | 曲线 | 说明 |
|---|---|---|---|
| 窗体入场 | 160ms | cubic-bezier(.2,.8,.2,1) | 透明度 0 → 1，向上位移 10 → 0；只做一次 |
| 侧栏色条 | 220ms | ease-out | 从上到下“通电”，头部 2px 亮段；不做循环扫描 |
| 状态环 | 260ms | ease-out | 外环 0 → 360° 描边，中心字形延迟 140ms、120ms 淡入 |
| Danger 确认点 | 1200ms | ease-in-out | 透明度 1 → 0.35 → 1，只作用于 6px 圆点；其他级别常亮 |
| 按钮悬停 | 120ms | ease-out | 填充与描边变化，不做位移和缩放 |
| 按钮按下 | 80ms | ease-out | 填充压暗，文字不动 |
| 关闭 | 120ms | ease-in | 透明度 1 → 0，缩放 1 → 0.98；不做反向擦除 |

规则：不闪烁正文、不闪烁边框、不做循环辉光；单次动画不超过 300ms；WinForms 允许 30fps，不追求 60fps；整个窗体只用一个 `Timer`，`Hide` / `FormClosed` 时停止。系统关闭动画（`SPI_GETCLIENTAREAANIMATION = 0`）时，所有动效降级为直接显示，只保留按钮悬停的颜色变化。

不给提示音。报警声音由报警系统统一管理，提示窗不重复发声；Microsoft 的警告指南也明确不建议对普通警告加蜂鸣。

# 无障碍与工业环境

- **对比度**：正文 `#DCE4EE` 在 `#070C11` 上约 13:1；四个主色在 `#0E1922` 上均 ≥ 6.9:1；TextMuted 只用于索引，不承载唯一信息。
- **冗余编码**：颜色、位置（左侧栏）、形状（字形）、文字（代码 + 中文）四路同时表达级别；黑白截图或色盲模拟下仍能区分 Warning / Danger / Success / Info。
- **色弱**：Warning 琥珀与 Danger 红在色相上接近，靠 `!` / `×` 字形、`WARNING` / `ERROR` 代码和“警告 / 错误”中文区分；Success 用勾，Info 用 i。禁止只换颜色。
- **触控**：按钮 44px 高、关闭 32px，默认按鼠标 / 键盘设计；若部署触摸屏，最小缩放提到 1.0，关闭按钮可放大到 40px。
- **眩光**：卡片最亮面 `#0E1922`，不使用纯白和纯黑；正文亮度低于标题；背景辉光不超过 10%，避免在暗车间形成光斑。
- **字体回退**：HarmonyOS Sans SC → 微软雅黑；Bahnschrift → Segoe UI；Cascadia Mono → Consolas。中文与英文分开设字体，禁止让中文落进等宽字体后回退成宋体。
- **DPI**：4px 栅格 + 单一比例缩放；1.25× / 1.5× 下线条保持 1px 逻辑像素，状态环保持正圆；背景位图按 2× 生成再降采样，避免拉伸糊。
- **阅读距离**：50–70cm 操作台，1× 下正文 14px（约 10.5pt），标题 24px；0.75× 下正文 10.5px 仍是下限，再小不允许。

# WinForms / AntdUI 落地映射

## 控件树与坐标

| 控件 | 类型 | 位置 / 尺寸 | 关键属性 |
|---|---|---|---|
| Warn_SlaveForm | AntdUI.Window | ClientSize 720 × 480 | Resizable=false；Maximize/Minimize=false；ShowInTaskbar=false；CenterParent；Dark/Mode Dark |
| PanelContent | AntdUI.Panel | 0,0,720,480 | 圆角 14；边框 1px `#1E2E38`；背景由缓存位图绘制 |
| RailCanvas | 自定义 Control / Panel | 0,0,96,480 | 渐变、4px 色条、24px 暗刻度、右缘 32px 细刻度 |
| AlertGlyphView | 现有自绘控件 | 16,28,64,64 | Tone 随级别；保持正方形 |
| LabelRailKicker | AntdUI.Label | 16,116,72,18 | ALERT；7.5pt Mono；TextMuted |
| LabelRailCode | AntdUI.Label | 16,136,80,18 | WARNING/ERROR/SUCCESS/NOTICE；7.5pt Mono Bold；主色 |
| LabelRailName | AntdUI.Label | 16,160,72,20 | 警告/错误/成功/通知；8.25pt；TextSecondary |
| AckDot | 自绘 Control | 16,424,6,6 | 6px 圆点；Danger 呼吸 |
| LabelAck | AntdUI.Label | 28,420,68,16 | ACK REQUIRED / COMPLETE / NOTICE；5.25pt Mono |
| LabelTitle | AntdUI.Label | 128,22,500,38 | 18pt Bold；单行；省略号 |
| LabelSubtitle | AntdUI.Label | 128,64,470,18 | 6.75pt Mono；字距 2.4；TextMuted |
| CloseButton | AntdUI.Button | 656,24,32,32 | 圆角 8；1px Hairline；`×` |
| RulerView | 自绘 Control | 128,104,560,7 | 40px 主色段 + 16/80px 刻度 |
| PanelMessage | AntdUI.Panel | 128,120,560,196 | 圆角 10；边框 Hairline；内渐变 |
| MessageView | 只读 RichTextBox / 自绘文本 | 148,158,520,144 | 无边框；10.5pt；行高 24px；4px 滚动条；可选中复制 |
| MetaBar | 自绘 Control 或面板组 | 128,332,560,48 | 三列 188/196/176；1px 分隔 |
| LabelMetaSource | AntdUI.Label | 128,340,188,32 | 8px 标签 + 10.5px 值 |
| LabelMetaTime | AntdUI.Label | 332,340,180,32 | Bahnschrift 等宽数字 |
| LabelMetaLevel | AntdUI.Label | 528,340,160,32 | 主色 10.5px Bold |
| DividerFooter | Panel / 自绘线 | 128,396,560,1 | `#1A2732` |
| KeyHint | AntdUI.Label 组合 | 128,412,300,44 | 键帽 + 说明，垂直居中 |
| ConfirmButton | AntdUI.Button | 512,412,176,44 | 圆角 8；主色半透明底；`AcceptButton` / `CancelButton` |

正文视图的具体实现二选一：① 无边框只读 `RichTextBox`，`ScrollBars = Vertical`，用 `WM_PAINT` 自绘 4px 滚动条；② 自绘 `MessageTextView`，内部维护行高 24px 和滚动偏移，便于完全控制主题。不要用 `Label` + 截断，也不要用会显示系统滚动条的普通 `TextBox`。

## 字体映射

WinForms 的 `Font.Size` 以 pt 为单位，96 DPI 下 `1pt = 1.333px`。设计稿按 px，落地按 pt：

| 设计 px | WinForms pt | 典型用途 |
|---|---|---|
| 24 | 18 | 标题 |
| 16 | 12 | 备用大标题 / 强调 |
| 14 | 10.5 | 正文 |
| 12 | 9 | 按钮 |
| 11 | 8.25 | 侧栏中文 |
| 10 | 7.5 | 侧栏代码 |
| 9 | 6.75 | 英文副标题、键位说明 |
| 8 | 6 | 元数据标签 |
| 7.5 | 5.625 | 英文小标 |
| 7 | 5.25 | 键帽 |

所有字号用 `GraphicsUnit.Point`；如果改用 `Pixel`，必须同步调整 `AutoScaleMode`，否则 125% / 150% DPI 下会二次放大。现有 `AutoScaleMode.Font` 保留，但设计值以 96 DPI 为基准。

## 颜色映射（C# `Color.FromArgb`）

| 令牌 | ARGB | 说明 |
|---|---|---|
| WarnSurfaceTop | 14, 25, 34 | `#0E1922` |
| WarnSurfaceBottom | 7, 13, 20 | `#070D14` |
| RailTop | 11, 21, 30 | `#0B151E` |
| RailBottom | 8, 16, 24 | `#081018` |
| SurfaceInset | 7, 12, 17 | `#070C11` |
| Hairline | 26, 39, 50 | `#1A2732` |
| CardBorder | 30, 46, 56 | `#1E2E38` |
| BodyText | 220, 228, 238 | `#DCE4EE` |
| TextPrimary | 232, 240, 246 | `#E8F0F6` |
| TextSecondary | 137, 153, 167 | `#8999A7` |
| TextTertiary | 110, 133, 146 | `#6E8592` |
| TextMuted | 88, 102, 116 | `#586674` |
| Warning | 245, 181, 76 | `#F5B54C` |
| Danger | 248, 113, 113 | `#F87171` |
| Success | 74, 222, 128 | `#4ADE80` |
| Accent | 58, 224, 207 | `#3AE0CF` |

透明度统一用 `Color.FromArgb(alpha, tone.R, tone.G, tone.B)`：12% → alpha 31；17% → 43；10% → 26；22% → 56；40% → 102；55% → 140；8% → 20。不要为每个级别新增一组硬编码色值，用主色 + alpha 计算。

## 绘制与结构建议

- **不要继续叠 Panel**。侧栏背景、色条、刻度、标尺、元数据分隔线可以集中到一个 `WarnFormSkin` 或两个自绘控件里，一次 `OnPaint` 画完；这比在 Designer 里放 6 个 Panel 更稳，也避免 `SendToBack` 补丁。
- **背景缓存**：720 × 480 的渐变、辉光、四角括号生成一次 `Bitmap`，所有实例共享；绘制时 `DrawImageUnscaled`。窗体缩放时由 GDI+ 拉伸，可接受轻微柔化；不要在每次构造时重新 `Graphics.FromImage`。
- **状态环复用**：`AlertGlyphView` 现在画 12 格刻度、四角括号和中心字形，直接放大到 64 × 64 即可；内部线宽按 64 基准固定，不随缩放变粗。
- **正文滚动**：`MessageView` 需要自己处理行高（24px × factor）、滚动偏移和 4px 滑块；不要在 `Label` 上做 `TextMultiLine` 后截断。行高与字号必须成对缩放，避免 0.75× 时行距塌陷。
- **计时器**：入场、呼吸、悬停只用一个 `Timer`（约 16ms tick）；`FormClosed` / `Hide` 时 `Stop()` 并置空，防止窗体关闭后仍在回调。
- **缩放**：在 `OnShown` 一次性计算 `factor`，按设计坐标表重设控件位置；不要逐项判断 `PanelMessage.Bottom + 18` 之类的相对推算。标题、正文、按钮全部由同一张坐标表驱动。
- **DPI 感知**：项目已有 `FormAutoScaler`，但本窗建议单独走等比路径；`AutoScaleDimensions` 保持 96 DPI 设计值，避免和系统缩放叠加。

# 验收清单

- [ ] 100% 下客户区 720 × 480，居中父窗体，不可拖动改变大小，无最大化 / 最小化。
- [ ] 1366 × 768、1920 × 1080、1280 × 720 三种分辨率下完整可见，不被任务栏遮挡。
- [ ] 0.75× 下无重叠、无裁字；状态环仍是正圆；按钮高度不低于 33px（桌面鼠标可点）。
- [ ] 四种级别同时具备：4px 侧栏色条、字形、英文代码、中文名；转灰度截图仍可区分。
- [ ] 标题为结果句，单行省略；正文 6 行可见，第 7 行开始滚动，无 400 字截断。
- [ ] 长路径 / 长英文单词按字符换行，无横向滚动条，无文字溢出面板。
- [ ] 正文可选中，`Ctrl+C` 可用；打开时滚动到顶部。
- [ ] 时间在每次显示时刷新；来源缺省为 `SYSTEM`；级别值与侧栏代码一致。
- [ ] Enter、Esc、页内关闭三种方式行为一致；焦点环在键盘操作时可见；Tab 顺序符合规范。
- [ ] `保存不成功`、`部分成功，部分失败` 均判为 Danger，不出现绿色标题。
- [ ] 正文、标题、按钮无协议字段、寄存器地址、`ACK` / `NAK`、原始帧。
- [ ] Danger 只有 6px 圆点呼吸，正文、边框、按钮不闪；系统关闭动画时呼吸停止。
- [ ] 连续打开 50 次无 GDI 对象增长、无残留 Timer；关闭后无回调。
- [ ] 未安装 HarmonyOS Sans SC / Bahnschrift / Cascadia Mono 的机器上字体回退正确，无宋体混入。
- [ ] 125% / 150% DPI 下无模糊、无二次缩放错位；背景位图不拉伸变形。
- [ ] 视觉稿与实现截图对照：侧栏 96、内容 560、正文 196、元数据 48、按钮 176 × 44 一致。

# 交付物与边界

规范轮只交付设计规范与视觉资料，**不修改代码**：`Warn_SlaveForm.cs`、`Warn_SlaveForm.Designer.cs`、`Warn_SlaveForm.resx` 保持原样；现有调用点只设置 `WarnText`，行为不受影响。代码落地见文末「落地记录（2026-12-14）」。

- 规范文档：`Docs/UI设计规范/规范文档/提示窗 UI 设计规范｜LG Production System.md`（本文件）。
- 视觉稿：`Docs/UI设计规范/视觉稿/提示窗/` 五张 2× PNG——警告态 1440 × 960、错误态 1440 × 960、成功态 1440 × 960、通知态 1440 × 960、布局标注 1920 × 1280。
- HTML 源稿：`Docs/UI设计规范/HTML源稿/warn.html`（`#warning` / `#danger` / `#success` / `#info` 四态）、`warn.css`、`warn-redline.html`。
- 预览：直接打开 `warn.html`，改 hash 或在地址后加 `#danger` 等即可切换状态；`warn-redline.html` 需要与 `warn.html` 同目录，因为它用 iframe 引用视觉稿。

下一步实现建议（已于 2026-12-14 落地，保留作为实现路径记录）：

1. 新增侧栏绘制与 `WarnFormSkin`，替换现有 `PanelHeaderBand` / `PanelFooterBand` / `PanelTopEdge` 叠层。
2. 把正文从截断 `Label` 换成可滚动只读视图，去掉 400 字限制。
3. 修正 `ResolveAlertTone` 的否定词优先级，并把 `占用` 归入 Danger。
4. 增加可选的 `WarnTitle`、`WarnSource` 字段；为空时保持现有默认标题与 `SYSTEM`。
5. 计算单一缩放比例，移除按 X/Y 逐项补偿的 `AlignAlertLayout`。

# 落地记录（2026-12-14）

本规范已按上述尺寸与状态落地到 WinForms，`Warn_SlaveForm` 改为 720 × 480 固定画布的单层自绘：

- 新增控件：`WarnCardView`（卡片、页头、标尺、元数据、键位）、`WarnRailView`（侧栏与确认点）、`WarnMessageView`（正文面板、滚动与选区）、`WarnActionButton`、`WarnCloseButton`。
- 新增皮肤与语义：`WarnSlaveFormSkin`（等比布局、状态注入、单计时器）、`WarnToneSpec`（级别颜色与文案）、`RoundedPathBuilder`、`TrackedTextPainter`。
- 去除叠层 Panel、`AlignAlertLayout` 与 400 字截断；否定词优先判级，`占用` 归入 Danger；新增可选 `WarnTitle`、`WarnSource`。
- 落地时的三处取舍：
  1. 背景不缓存位图：渐变与辉光直接画进双缓冲表面，零位图分配，重复弹窗不累积内存。
  2. 不画卡片内阴影：窗口本身有系统投影，内阴影会吃掉 720 × 480 画布的有效边缘。
  3. 不做 160ms 入场动画：顶层窗体逐像素淡入在深色背景上会闪烁，只保留 Danger 的 6px 圆点呼吸。
- 缩放注意：`AntdUI.Window.ClientSize` 的读写包含边框与标题栏开销，按 720 × 480 设置后真实客户区正好是 720 × 480；`AutoScaleMode` 固定为 `None`，缩放只由皮肤按 `DeviceDpi` 计算一次，避免二次放大。

# 参考资料

- ISA, *How to Maximize Operator Effectiveness with a High-Performance HMI*：<https://blog.isa.org/the-high-performance-hmi>
- TDL, *ISA-101 explained: HMI philosophy, style guide, display levels*：<https://www.tdl-ia.com/insights/isa-101-hmi-design-philosophy-style-guide-display-hierarchy.html>
- Curry Controls, *Alarm Indication on the HMI*：<https://www.currycontrols.com/controls/scada-hmi/hmi-design/alarm-indication/>
- Siemens Industrial Experience, *Message modal — usage*：<https://ix.siemens.io/docs/components/message-modal/guide>
- Siemens Industrial Experience, *Release V6.0.0 — status variants*：<https://ix.siemens.io/blog/2026/11/25/release-6>
- Microsoft Learn, *Warning Messages*：<https://learn.microsoft.com/sk-SK/windows/win32/uxguide/mess-warn>
- Nordson, *HMI Interaction and Style Guide*：<https://emanuals.nordson.com/adhesives/styleguide/HMI_Style_Guide_08-13-2019.pdf>
- Fuji Electric, *Designing User-Friendly HMI Screens: Layout, Color, and Workflow Tips*：<https://americas.fujielectric.com/designing-user-friendly-hmi-screens-layout-color-and-workflow-tips/>
- Material Design, *Dialogs*：<https://m1.material.io/components/dialogs.html>
- Smart HTML Elements, *Alarms operator screen*：<https://www.htmlelements.com/industrial/demos/screens/alarms/index.html>
