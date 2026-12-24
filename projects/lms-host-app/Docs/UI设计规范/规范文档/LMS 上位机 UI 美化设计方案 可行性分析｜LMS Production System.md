# LMS 上位机 UI 美化设计方案 可行性分析｜LMS Production System

> 审查对象：`规范文档/LMS 上位机 UI 美化设计方案｜LMS Production System.md`（**v2.0**，2026-12-24 重写：对齐 LDS 上位机同风格）
> 分析日期：2026-12-24
> 代码基线：`LMS_Production_System` 分支 `faeture/LZL-重构UI` @ `db0e77b`（含 `73b3d57` 对光舵机 / 对光像素）；LDS 基准：`LDS_Production_System` v1.3.1 @ `56d7c65`
> 核对方式：源码逐条比对；PowerShell 复算（调色板、QSS、令牌引用、字号、圆角、硬编码色、对象名集合）；LMS ↔ LDS 逐页对象名 / 选择器 diff；LDS 基准值抽查
> 说明：只读核对，未改 LMS 源码、未重新构建。上一轮 v1.0（对应方案 v1.1）分析归档在 git 历史（`058921d`）；本文对应方案 v2.0，修订建议 S1–S10 供并入 **v2.1**

---

## 0. 结论速览

**一句话：v2.0「跟 LDS 一个风格」的主线成立，「看起来像同一系列」可达——令牌与关键基准值抽查与 LDS 源码一致；但「LMS 多出来的功能也要美化」这一半没落地：全篇 0 次提到 12-24 09:20 刚并入的对光舵机（6 个控件 + 2 张卡），另有 12 个 LDS 专属控件名被当成 LMS 落点（照写是死规则），多类 LMS 独有控件也没有目标值。先补 S1–S3 三个 P0，再冻结 v2.1 开工。**

| 维度 | 结论 | 关键依据 |
| --- | --- | --- |
| 同风格 / 同系列 | **可行，可达** | LDS 33 令牌（29 色 + 4 图标）；抽查 LDS 基准值一致：校准横幅 26px / 10px、连接块 20px 实底、登录 `#loginButton` 17px + 字距 8px、`#statusLabel` 13px / 9 14 / 10px、image 按钮 13px / 6px / accent、标题栏 13px / 600 |
| 现状数字 | 基本准确，4 处要改 | 56 令牌 ✓；41 文件 / 5218 行 / 1171 引用 / 0 hex ✓；「16 个旧令牌」应为 **18 删 + 5 改名**；G7 硬编码色现测 **32**（不是 50）、基础层 191（不是 170）；G3 / G4 现状有 19px×1、3px×54 |
| LMS 独有功能 | **不够（P0，S1）** | 对光舵机 6 控件 + `leftTopModule6` + `rightTopModule4`、电机调试区、测试页 `qlRepeatPrecision` / `buttonOneKeyAlignment` / KPI 栅格、校准 T/R 双头与 `modelInfoCard` / `sensorInfoCard`、登录 `showPasswordButton` / `passwordHint`、弹窗 `modelSourceLabel`：0 次或半句，无目标值 |
| 基准可信度 | 需澄清（S2） | LDS 侧栏只注册 7 页；电机控制被注释、cpp 空壳（只剩 247 行 QSS）；图像显示 / 更改数据只有 QSS 无页面类 → 这 3 页是「同语言新造」，「强基准」只有 6 页 |
| 落点对象名 | **12 个 LDS 专属 #id 被写成 LMS 目标（P0，S3）** | `#testInfoShowNowProductDistance` `#qlIntercept` `#qlTestResult` `#qlMeasureRange` `#fittingStatTile` `#fittingStatTitle` `#testStatTile` `#testStatTitle` `#adjInfo` `#adjInfoShowResult` `#adjInfoShowResultVal` `#modelInfoShowSerialNumber` —— LMS 代码 0 命中；LMS 实际控件名（`testInfoShowNowDistance` / `qlLinearPrecision` / `qlRepeatPrecision` / `nowHeadTailDistance` / `kpiCell` / `AuiPDIC_resultShow_*`）方案没给值 |
| 门禁 / 方法 | 2 处自相矛盾（S2、S5） | G6 禁裸选择器 vs LDS 基准页本身是裸选择器（data_modify 39/44、image 15/21、motor 31/53、device_info 11/56、test_table 21/21）；G3 / G4 要 0R 后 0 违例，但 3px 有 17 处在第 3/4/8 页、19px 1 处在第 3 页 |
| 工作量 | 上调约 1 天 | 7.5–12 → **8.5–13 人天**（+ LMS 独有功能补样式与验收 ~1 天；第 6 页 1 → 1.5 天） |
| 建议 | 补 S1–S3 → 冻结 v2.1 → 0R → 1R…9R，每页补 LMS 独有功能截图 | §7 |

---

## 1. 审查对象与基线

### 1.1 审查对象

v2.0 方案范围：阶段 0R（令牌回到 LDS 33 + 10 扩展 = 43、重写 `bui_common.qss`、外壳 / 弹窗 / 设置）+ 第 1–9 页逐页「回正」（v1.1 已落地的 7 页按 LDS 对应页 QSS 改回）+ 第 8 / 9 页重做。本轮重点核对：① 方案的现状数字与事实；② 「同 LDS 同系列」的基准是否站得住；③ **LMS 多出来的功能（LDS 没有的页面与控件）有没有落到 LDS 语言下的目标样式**；④ 落点 objectName 在 LMS 代码里是否存在；⑤ 静态门禁、验收与工作量是否自洽。

### 1.2 实测基线（2026-12-24，`db0e77b`）

| 项 | 实测 | 备注 |
| --- | --- | --- |
| 调色板 | `s_darkPalette` / `s_lightPalette` 各 56 令牌（两套键集合一致） | 方案 §3.1 ✓；目标 43 = 56 − 18 删 + 5 新增（`close-hover` + 4 图标） |
| QSS | 41 文件 / 5218 行 / 1171 处 `@token@` 引用 / 0 处 `#RRGGBB` | 含 6 个未挂载遗留文件 557 行 → **在用 35 个 / 4661 行** |
| 主题链路 | `setTheme` `bui_style_file.cpp:419` → `notifyThemeChanged()` `:430`；`addThemeListener` `:440`；`BuiCustomPlot::applyThemeTokens` `bui_custom_plot.cpp:929`；`bui_common.qss` 挂 `pages`（`BuiToolPage`，`aui_page.cpp:129`） | Stage 0 基础设施在 ✓ |
| v1.1 已落地 | `348d831` → `db0e77b` 8 个 commit：阶段 0 + 曲线校准 / 图像显示 / 精度测试 / 数据库 / 更改数据 / 电机控制 / 用户登录 7 页 | 设备信息、设置两页 QSS 未动 ✓ |
| LMS 寻呼页 | 9 页：曲线校准、**图像显示**、精度测试、数据库、**更改数据**、**电机控制**、用户登录、设备信息、设置 | `aui_page.cpp:78–123` |
| LDS 寻呼页 | 7 页：曲线校准、精度测试、激光干涉仪测试、数据库、用户登录、设备信息、设置 | `aui_page.cpp:81–125`；`直线电机控制` 在 `:103` 被注释 |
| 字号现状 | 有 `19px` 1 处（`aui_page_test.qss:221`，v1.1 Bahnschrift 读数）不在 G3 白名单；`pt` 0 处 ✓ | 第 3 页回正时清 |
| 圆角现状 | `border-radius: 3px` **54 处**（0R 范围 27、第 3/4/8 页 17、遗留 6 文件 10）+ 胶囊 12/14/16/20px 若干 + 无单位 `0` 1 处 | G4 白名单不含 3px → 需按页清 |
| 硬编码色现状 | 页面 32 处（device_info 23、database_info 6、calibration 1、image 1、database_report 1；database 0、test 0）；基础层 191 处 | 方案 §7.2 G7 写的 50 / 170 是 v1.1 前旧数 |

---

## 2. 事实核验 F1–F14

| 编号 | 方案说法（位置） | 实测 / 复算 | 判定 |
| --- | --- | --- | --- |
| F1 | 调色板 56 令牌、目标 43 = LDS 33 + 10 扩展（§3.1、§4.1） | 56 / 56 键集合一致；LDS 33 = 29 色 + 4 图标 ✓；10 扩展 = `chart-1..6` + `shadow` + `success-text` / `warning-text` / `error-text` ✓；33 + 10 = 43 ✓ | 准确 |
| F2 | QSS 41 文件 / 5218 行 / 1171 引用 / 0 hex（§3.1） | 复算一致（原始行 5218，非空行 4513）；**需注明在用 35 文件 / 4661 行**（41 里含 6 个未挂载遗留 557 行） | 准确，口径要补（S10） |
| F3 | Stage 0 基础设施在（§3.1 / §3.4） | `setTheme` → `notifyThemeChanged()`、`addThemeListener`、`applyThemeTokens`、`bui_common.qss` 437 行挂 `pages`（`aui_page.cpp:129`）均实测存在 | 准确 |
| F4 | v1.1 落地 8 commit；设备信息、设置未动（§3.1） | commit 与文件一致；两页 QSS 无 v1.1 改动 | 准确 |
| F5 | LDS 33 令牌 = 29 色 + 4 图标；图标资源同名可用（§2.2 / §4.1.2） | LDS `themePalette` 33 个；4 组图标 PNG（共 8 个，白 / 黑）在 LMS / LDS 的 `meteral/icon/` 同名存在 | 准确 |
| F6 | LDS 关键基准值（§2.3–2.5） | 校准 `#modelInfoShowName` 26px / bold / radius 10 / min-height 42 / letter-spacing 1px ✓；测试 `#modelInfoShowConnect` 20px / bold / radius 8 / 实底 success·error ✓；登录 `#loginButton` 17px bold / letter-spacing 8px / radius 22 / 渐变 ✓、`#statusLabel` 13px / padding 9 14 / radius 10 ✓；image `#ImageElementCalibrationPlots` `bg-panel` + border + radius 8 + padding 10 ✓、`QPushButton` 13px / 500 / radius 6 / accent ✓；标题栏 13px / 600 ✓ | 准确 |
| F7 | 旧令牌引用计数（§3.2） | `fg-muted` 88、`status-bg` 5、`success-tint` 9、`warning-tint` 3、`error-tint` 4、`accent-tint` 8、`hover-tint` 7、`selection` 32、`bg-active` 24、`bg-disabled` 26、`border-focus` 12…… 合计 1171 ✓ | 准确 |
| F8 | 「删除 16 个 LMS 独有旧令牌」（§9-2） | §4.1.3 实列 **18 删 + 5 改名 = 23 个旧名**（删：`status-sep` `border-focus` `bg-active` `bg-disabled` `info` `info-tint` `info-text` `glow` `success-hover` `warning-hover` `error-hover` `success-fg` `error-fg` `accent-tint` `hover-tint` `cat-calib` `cat-module` `cat-test`；改名：`fg-muted` `status-bg` `success-tint` `warning-tint` `error-tint`）；56 − 18 + 5 = 43 ✓ | **数字错（S4）** |
| F9 | G7 基线：6 文件 50 处 + 基础层 170（§7.2） | 现测：页面 **32** 处（device_info 23、database_info 6、calibration 1、image 1、database_report 1；database / test 已 0）；基础层 **191** 处（style_file 103、base_color 40、schematic 28、custom_plot 14、view 2、shadow 2、dialog 1、plot_style 1） | **基线过期（S5）** |
| F10 | G3 / G4 现状（§7.2） | 19px×1（`aui_page_test.qss:221`）；`3px`×54（0R 27 / 第 3·4·8 页 17 / 遗留 10）；胶囊 12/14/16/20px；无单位 `0`×1 | **门禁时序矛盾（S5）** |
| F11 | 「LDS 电机控制 在用（247 行）」「图像 / 更改数据 QSS 作参考」（§2.0） | LDS 电机控制页类 `AuiPageMotorControl` 被 `aui_page.cpp:103` 注释、cpp 空壳（只 `setObjectName` + `loadStyleFile`）；QSS 247 行只覆盖 `leftTopModule1–5` / `rightTopModule1–3`。LDS 无 图像显示 / 更改数据 页面 cpp，只登记 QSS | **表述不准（S2）** |
| F12 | `bui_common.qss` 挂 `BuiToolPage`、勿挂主窗体（§4.5） | `pages = new BuiToolPage(...)`（`aui_page.cpp:67`）；`loadStyleFile(":/qss/bui/common/bui_common.qss", pages, false)` `:129`；主窗体 QSS 仍登记 `bui_title_bar.qss` | 准确 |
| F13 | 「LMS 独有页面（图像显示、更改数据）按同一语言补齐」（文首） | 方案 0 次提及 对光舵机（`leftTopModule6` / `rightTopModule4` / `module6Servo*` 6 控件）、`bottomBtn1-4` + `debugLabel`、`qlRepeatPrecision`、`kpiLabel` / `kpiCell`、`modelInfoCard` / `sensorInfoCard`、`modelSourceLabel`；只在 1 处写「#buttonOneKeyAlignment 等同理」、1 处写 `showPasswordButton` / `passwordHint` 值 | **P0 缺口（S1）** |
| F14 | 方案引用的 objectName 都是 LMS 落点（§5 各页） | 12 个方案 `#id` 在 LMS 代码 0 命中（只在 LDS 存在）：`#testInfoShowNowProductDistance` `#qlIntercept` `#qlTestResult` `#qlMeasureRange` `#fittingStatTile` `#fittingStatTitle` `#testStatTile` `#testStatTitle` `#adjInfo` `#adjInfoShowResult` `#adjInfoShowResultVal` `#modelInfoShowSerialNumber`；LDS QSS 里另有约 20 个 id 在 LMS 不存在（`modelInfoSerialNumberTitle` `modelInfoShowSerialNumberStatus` `loginCard` `showPasswordSwitch` `sourceLabel` `classLabel` `classCombo` 等，已剔除类名与循环生成名） | **P0（S3）** |

> F2 注：6 个遗留文件 = `page_optical_module/aui_page_model.qss` 169 + `page_scope/aui_page_scope.qss` 67 + `aui_page_scope_menu.qss` 96 + `aui_page_scope_record.qss` 52 + `page_scope_decoder/aui_page_scope_decoder.qss` 85 + `aui_page_scope_decoder_item.qss` 88 = **557** 行（169 + 215 + 173）

---

## 3. 需要完善的项 S1–S10

### S1【P0】LMS 多出来的功能没有落到「同一套 LDS 语言」的逐件规格（方案最主要缺口）

**位置**：文首「LMS 独有页面（图像显示、更改数据）按同一语言补齐」、§2.3–2.4 组件表、§5 第 1 / 2 / 3 / 5 / 6 / 7 页

**问题**

- 方案对 9 页中的 6 页是「照 LDS 对应页复刻」，但 LMS 相对 LDS **在用版本** 多出：3 个页面（图像显示、更改数据、电机控制 —— LDS 侧栏均未注册）与 6 类页内功能；方案给它们的规格合计不到 20 行，且大多没有 objectName 落点、没有状态值。
- 最硬的一条：**12-24 09:20 并入的 `73b3d57 feat(servo): 新增对光舵机与对光像素`**（早于 UI 分支 8 个 commit 1 小时，`db0e77b` 已含）在电机控制页新增 `leftTopModule6`（高角度 / 低角度 / - / + / 步进）与 `rightTopModule4`（当前角度），共 6 个新控件（`module6ServoHighBtn` `LowBtn` `DecBtn` `IncBtn` `StepValueEdit` `AngleEdit`）。**方案全文 0 次出现「舵机」「对光」「Servo」「像素」**。LDS `aui_page_motor_control.qss` 只到 `leftTopModule5` / `rightTopModule3`，没有这些选择器 → 按方案「逐值照 LDS」落地，舵机两张卡会掉成无背景无边框的裸控件。
- 同理缺值：校准页 `modelInfoCard` / `sensorInfoCard`（v1.1 新增两卡，与方案「LDS 两块 bg-panel 面板」冲突见 S6）、测试页 `#qlRepeatPrecision`（重复精度）与 `#kpiLabel` / `#kpiCell`（KPI 栅格）、`#buttonOneKeyAlignment`（仅一句带过）、登录 `#showPasswordButton` / `#passwordHint`（有值但未进验收表）、弹窗 `#modelSourceLabel`（`AuiSelectModelDialog`，LDS 是 `#sourceLabel` + `#classLabel` / `#classCombo`，类名 `SelectModelDialog`）。

**LMS 独有功能 → 代码落点 → v2.0 覆盖**

| LMS 独有功能 | 代码落点（LMS） | LDS 是否有 | v2.0 覆盖 |
| --- | --- | --- | --- |
| 对光舵机第 6 轴卡（高 / 低角度、-/ +、步进） | `aui_page_motor_control.cpp:708` `#leftTopModule6`，`:715 leftTopModule6_Init`，`:3979` 起 6 个 `module6Servo*` 控件 | 无（LDS motor cpp 空壳；QSS 只到 `leftTopModule5`） | **未提** |
| 舵机当前角度第 4 状态卡 | `:759` `case 3: rightTopModule4_Init`，`:4020` 起 `#rightTopModule4` + `module6ServoAngleEdit` | 无（QSS 只到 `rightTopModule3`） | **未提** |
| 电机控制 4 个调试按钮 + 调试标签 | `:776` `#BottomModule`，`:782` `#debugLabel`，`:788/799/810/820` `bottomBtn1-4` | 无 | 一句「保留功能与位置，ghost 降级」，无 objectName / 值 |
| 电机控制分区标题 / 模块标题 / 空卡 | `:610 / :731` `#sectionTitle`，`:625…749` `#moduleTitle`，`:708` 前 `leftTopModuleEmpty` | LDS 只有通用 `QLabel` 13px 规则 | 只提「6 轴标题 / 状态读数」一句，无 objectName |
| 精度测试：一键对准 | `aui_page_test.cpp:870` `#buttonOneKeyAlignment`（`:125–132` 槽） | 无 | 一句「`#buttonOneKeyAlignment` 等同理」 |
| 精度测试：重复精度 / 线性精度 / KPI 栅格 | `#qlRepeatPrecision`、`#qlLinearPrecision`、`#testInfoShowErrPP`、`#errMAX`；`:1022` `#kpiCell`、`:1027` `#kpiLabel`、`QLabel[kpi="accent"]` | 无 `qlRepeatPrecision`、`kpiLabel`（仅 `qlLinearPrecision`） | **未提**（只写「KPI 栅格布局可保留」） |
| 曲线校准：双感测头 T/R 横幅 + 双序列号 + partial 连接态 | `aui_page_calibration.cpp:1288–1296` `modelInfoShowNameT/R`、`modelInfoShowSerialNumberT/R`、`#modelInfoShowConnect[partial=true]` | LDS 单头（单横幅、单序列号、无 partial） | 提到双横幅 / partial；未连接态留了「若 LDS 用 border-strong 照 LDS」（LDS 无此态 → S6） |
| 曲线校准：v1.1 两卡 | `:1424` `#modelInfoCard`、`:1434` `#sensorInfoCard` | 无（LDS 是 `#modelInfo` / `#fittingInfo` 两块无边框面板） | 与方案「两块 `bg-panel` 面板」矛盾（S6） |
| 登录：显示密码按钮、密码提示 | `#showPasswordButton`、`#passwordHint`（主页面 + 注册对话框） | LDS 无（0 命中） | 有值 ✓（透明文字按钮 13px / 12px 斜体） |
| 弹窗：选择型号的设备类型过滤提示 | `aui_select_model_dialog.cpp:203` `#modelSourceLabel`；类 `AuiSelectModelDialog` | LDS `#sourceLabel`（12px / fg / 字距 1px，右对齐）+ `#classLabel` / `#classCombo`；类 `SelectModelDialog` | **未提映射** |
| 页面：图像显示（整页） | `aui_page_image.cpp`：`:379` `infoGroup`（v1.1 已改 QFrame）、`:496` `widgetCmos`、`:502` `chartCmosTitle`、`ImageCtrlDailog`、4 按钮 | LDS 只有 QSS（未加载），无页面类 | 有段落，缺 4 个落点（S7） |
| 页面：更改数据（整页） | `aui_page_data_modify.cpp`：`calibrationRadio` / `accuracyTestRadio`（QRadioButton 分段）、双头序列号、`SerialNumberCopyButton`、`updateButton` | LDS 只有 QSS（未加载），无页面类 | 有段落，分段选择无唯一做法（S8） |
| 数据库：「远程数据库：」文案 | `aui_page_database*` | LDS 无 | 未提（小） |

**修订建议**

- 在 §5 之后新增一节「**§5.11 LMS 独有功能补齐（同一 LDS 语言）**」，逐件给：落点 objectName → 目标令牌 / 形态 / 字号 / 圆角（从 LDS 已有组件里选最近的同族：卡片 `bg-elevated` + border + 8px；次级标题 `16px fg-secondary letter-spacing 2px`；标题 `14px bold`；读数 `22px/700`；默认按钮 accent 实底 6px；状态色三件套）；具体值见本文 **§4**，可直接抄。
- 「电机控制」由「照 LDS 复刻」改成两段写：**LDS 通用件**（1–5 卡、1–3 状态卡、使能三态、输入 / 按钮，照 LDS 原值）+ **LMS 扩展件**（第 6 卡、第 4 状态卡、调试区、分区标题，按 §4 补）。
- 每件补验收态（有反馈 / 无反馈、禁用、hover、空态、partial、T/R 双头 4 态）。

### S2【P0】G6 与「照 LDS 逐值复刻」冲突；LDS 的电机 / 图像 / 更改数据不是「在用」基准页

- **位置**：§7.2 G6、§2.0 表（「LDS 电机控制 在用」「图像 / 更改数据 作参考」）、文首
- **事实**
  1. LDS 自己的基准 QSS 大量是**顶层裸选择器**：`page_data_modify.qss` 39/44、`aui_page_image.qss` 15/21、`aui_page_motor_control.qss` 31/53、`aui_page_device_info.qss` 11/56、`aui_page_test_table.qss` 21/21。方案要求页面级 QSS「不得出现顶层无前缀 `QWidget` / `QLabel` / `QPushButton` / `QLineEdit` / `QMessageBox {`」→ 照 LDS 复刻必然违反 G6。
  2. 但 Qt 的 `loadStyleFile(qss, pageWidget)` 是挂在页面控件上的样式表，只作用该控件子树，不污染其它页（LDS 就是这么用）。**裸选择器在页面级 QSS 里是安全的**；真正要拦的是挂公共祖先 `BuiToolPage` 的 `bui_common.qss` 与主窗体。
  3. LDS 侧栏注册 7 页：曲线校准、精度测试、**激光干涉仪测试**、数据库、用户登录、设备信息、设置；`直线电机控制` 被注释（`aui_page.cpp:103`），`aui_page_motor_control.cpp` 只有 `setObjectName("AuiPageMotorControl")` + `loadStyleFile` — 没有任何控件；QSS 247 行是老版本遗留样式。LDS 无 图像显示 / 更改数据 的页面 cpp，只登记了 QSS。
- **修订建议**
  - G6 改为：「**公共 QSS**（`bui_common.qss`、外壳、消息框 / 菜单等挂公共祖先的）不得出现裸选择器；**页面级 QSS**（挂在 `AuiPage*` 自身）允许裸选择器或页面类前缀，但页面根节点必须显式 `color:@fg@`；页面内不得写 `QMessageBox` 覆盖（走公共）。」
  - §2.0 表把「LDS 电机控制 在用」改为「QSS 已登记、页面类未注册（247 行；只覆盖 1–5 卡 / 1–3 状态卡）」。
  - 文首「LMS 独有页面（图像显示、更改数据）」→「LMS 独有 3 页（图像显示、更改数据、电机控制）+ 共享页内的 LMS 扩展件（§5.11）」；并写明「与 LDS 并排对照的强基准只有 6 页」。

### S3【P0】12 个 LDS 专属 objectName 被写成 LMS 落点（照写是死规则）

**位置**：§2.3 / §2.4 组件表与字号表、§5 第 1 页 L451、第 3 页 L497 / L499、第 4 页 L518

| 方案引用（位置） | LDS 里是什么 | LMS 实际 counterpart（同语义） |
| --- | --- | --- |
| `#testInfoShowNowProductDistance`（§2.4、§5 第 3 页） | LDS 测试页主距离读数 | LMS 无此控件；LMS 是 `#testInfoShowNowDistance`（现 18px）与 `#nowHeadTailDistance`（头尾距离，现 18px）→ 二选一做 28px 主读数 |
| `#qlIntercept` / `#qlTestResult` / `#qlMeasureRange`（§2.4、§5 第 3 页） | LDS 测试页 截距 / 测试结果 / 量程 | LMS 无；LMS 是 `#qlLinearPrecision`、`#qlRepeatPrecision`、`#testInfoShowErrPP`、`#errMAX`（现 19px accent） |
| `#testStatTile` / `#testStatTitle`（§2.3、§5 第 3 页） | LDS 测试页统计瓦片 | LMS 是 `#kpiCell` / `#kpiLabel`（KPI 栅格） |
| `#fittingStatTile` / `#fittingStatTitle`（§2.3、§2.4、§5 第 1 页） | LDS 校准页统计瓦片 | LMS 校准页是 `#fittingInfoRow1Col1/Col2`、`#fittingInfoRow2..4`、`#fittingInfoShowNowDistance` 等（无 StatTile） |
| `#adjInfo` / `#adjInfoShowResult` / `#adjInfoShowResultVal`（§5 第 4 页） | LDS 数据库「调整信息」 | LMS 是 `#adjInfoRow2/#adjInfoRow3`、`#AuiPDIC_resultShow_result` / `_resultVal` |
| `#modelInfoShowSerialNumber`（§5 第 3 页，20px success） | LDS 测试页序列号 | LMS 测试页无该控件（只有 `modelInfoShowName_T/_R`、`WorkpieceDistance`、`SensorDistance`） |

另有约 20 个 LDS QSS 才有的 id，照抄同样落空：`modelInfoSerialNumberTitle`、`modelInfoShowSerialNumberStatus`、`inof_FitInfoShowErrPPnew`、`qlSlope`、`buttonDistanceShortcut`、`testInfoShowNowMotorDistance`、`loginCard`、`showPasswordSwitch`、`sourceLabel`、`classLabel`、`classCombo`、`AuiPDHC_import` 等（已剔除类名 `ImageElementCalibrationPlots` 与循环生成名 `rightTopModule%1`）。

**修订建议**：每个 LMS 页面按 **LMS 自己的 objectName 清单** 重写一遍落点（LDS 值 → LMS 控件名的映射），并新增 **G9 对象名存在性静态检查**（见 §6）。§4 给了映射值建议。

### S4【P1】§9 的「16 个」应为「18 删 + 5 改名」

- **证据**：§4.1.3 删除项 = `status-sep` `border-focus` `bg-active` `bg-disabled` `info` `info-tint` `info-text` `glow` `success-hover` `warning-hover` `error-hover` `success-fg` `error-fg` `accent-tint` `hover-tint` `cat-calib` `cat-module` `cat-test` = **18**；改名 = `fg-muted` `status-bg` `success-tint` `warning-tint` `error-tint` = **5**。56 − 18 + 5 = 43 ✓。
- **建议**：§9 改数字；§4.1 末尾加一句算式「56 − 18（删）+ 5（`close-hover` + 4 图标，其余 5 个为改名带入）= 43」，避免实施者反复对账。

### S5【P1】G3 / G4 / G7 基线过期 + 门禁时序「0R 后 0 违例」做不到

- **证据**
  - `border-radius: 3px` **54 处**：0R 范围 27（`bui_common` 2、settings 8、message / menu / input 10、plot 4、file / info / settings-dialog 3）、**第 3 页 1、第 4 页 3、第 8 页 13**、遗留 6 文件 10。
  - `font-size: 19px` 1 处：`aui_page_test.qss:221`（v1.1 Bahnschrift 读数，5 个选择器 —— 含 `#testInfoShowErrPP` `#errMAX` `#qlLinearPrecision` `#qlRepeatPrecision` `QLabel[kpi="accent"]`）—— G3 白名单没有 19px。
  - 12 / 14 / 16 / 20px 胶囊若干（登录页等）；无单位 `0` 1 处。
  - G7 现值：页面 32、基础层 191（见 F9），方案写的 50 / 170 是旧数。
- **建议**
  - G3 / G4 的「0 违例」改成**按页清零**（每页回正后该页 0 违例），或写明「0R 后只对 0R 范围文件执行」；G7 基线按 F9 现测值重写（或实施前跑脚本打印）。
  - G4 白名单把 `3px 3px 0 0` 这种复合写法也写进去（或要求拆成单值）。
  - G3 注明第 3 页回正时把 19px 清掉（归 22px 或 20px 档；LDS 测试页大读数是 28 / 22 / 20px）。
  - 说明「页面 QSS 挂页面自身 → 级联优先于公共 `bui_common.qss` 的默认值（如 data-modify 的 4px primary 按钮 vs 公共 6px），不是冲突」。

### S6【P1】三处「照 LDS」但 LDS 没有基准的悬而未决值，要先拍板

1. **校准页未连接横幅**：LDS `#modelInfoShowName` 没有 `[connected]` 规则；方案写「`bg-hover` + `fg-secondary`（若 LDS 用 border-strong，照 LDS）」→ LDS 无此态，直接定 `bg-hover` + `fg-secondary`，不留条件句。
2. **校准页三卡 vs LDS 两块面板**：LMS 当前右栏是 3 张 `bg-elevated + border + 8px` 卡（`#modelInfoCard` `#sensorInfoCard` `#fittingInfo`）；方案目标写「`#modelInfo`、`#fittingInfo` 两块 `bg-panel` 面板（LDS 原样，无边框 / 无圆角）」，回正清单第 8 条又写「保留……右侧三卡布局」——**二选一**：推荐去卡，把 `#sensorInfoCard` 内容并入 `#modelInfo` 恢复 LDS 两块面板；若保留三卡，三卡统一 `bg-panel` 无 border / radius、标题 14px bold。
3. **登录 `#showPasswordSwitch` / `#rememberCheck`**：LDS 是 40×22 开关，LMS 的 `showPasswordButton` 是 `QPushButton` → 方案给了两个候选。建议**只保留一种**：透明文字按钮 13px `fg-secondary`、hover `bg-hover` + `fg`、去边框 / 固定高；`#rememberCheck` 用 LDS 开关 indicator。
4. **`#modelInfoShowSerialNumberR` 未连接 / 未录入态**：补一句（同 LDS 输入框 `bg-input` + border）。

### S7【P1】图像显示页还缺 4 个落点（不是只改 QSS）

- `infoGroup` 恢复 `QGroupBox("图像信息")`：v1.1 `ab8e8e4` 把 `QGroupBox` 改成 `QFrame` + 独立 `#infoTitle`（`aui_page_image.cpp:379`、`:387`）→ 需改 cpp 回去（`QGroupBox` 标题 14px bold），**回正清单要写**（现在只写 QSS 值）。
- 4 个按钮 cpp 写死 `setMinimumHeight(36); setMaximumHeight(36)`（`:446–447`）且 `btnType=secondary`（除读取图像）→ 方案要求「按 LDS 默认 accent、padding 驱动」→ 回正清单补「去掉固定 36px、去掉 btnType（全走默认 accent 或只留读取图像 primary）」。
- `chartCmosTitle`（16px/600，LMS 独有，`:502`）无目标值 → 建议 14px bold `@fg@`（同 QGroupBox title）。
- `widgetCmos`（`:496`）= LDS `#ImageElementCalibrationPlots` 的 LMS 对应（现 `bg-elevated` 无 padding）→ 目标 `bg-panel` + 1px `border` + 8px + `padding:10px`。
- `ImageCtrlDailog`（LMS 独有模态，`FramelessWindowHint`）：给具体值 —— `bg-elevated` + 1px border + 8px；输入 6px / 14px；按钮 6px / 14px。

### S8【P1】更改数据页：分段选择要唯一做法；双头字段未提

- LMS 用两个 `QRadioButton`（`calibrationRadio` 拟合校准库 / `accuracyTestRadio` 精度测试库）切换数据表；LDS `page_data_modify.qss` 没有 `QRadioButton` 规则；方案「分段 或 secondary 按钮组……若 v1.1 已做……保留」→ **给唯一 QSS**：建议 `AuiPageDataModify QRadioButton { background:@bg-elevated@; border:1px solid @border@; border-radius:4px; padding:6px 16px; color:@fg@; font-size:14px; font-weight:500; }`、`::indicator{width:0;height:0;}`、`:checked{background:@accent@; color:@accent-fg@; border-color:@accent@;}`（与 LDS data-modify primary 按钮同值）。
- 补 LMS 独有：双头筛选 `searchLabel_T/_R` + `currentSerialNumber_T/_R`（按 LDS `QLineEdit` 4px）、`SerialNumberCopyButton`（`btnType=secondary`，4px）、`updateButton`（primary，4px）。
- 页面 QSS 用 LDS 的裸规则即可（配合 S2 放宽 G6）。

### S9【P2】验收矩阵与门禁没有 LMS 独有功能的条目

- §7.1 截图 / 验收清单覆盖 9 页，但没有列 LMS 独有功能截图：舵机卡（有反馈 / 无反馈）、调试区（hover）、`#qlRepeatPrecision`、KPI 栅格、`#showPasswordButton`、`#modelSourceLabel`、`ImageCtrlDailog`、分段 radio、双头 T/R partial。
- 新增 **G9（静态）**：页面 QSS 中每个 `#id` 必须在本页 cpp / 本页 QSS 中有定义（`setObjectName` 或字符串常量），不命中即违例（首字母大写类名、`"rightTopModule%1"` 这类模板名走白名单）——可直接拦住 S3 那 12 个死规则。

### S10【P2】口径与措辞

- §3.1「41 个文件 / 5218 行」建议拆「在用 35 / 4661 + 遗留 6 / 557」。
- §2.0「LDS 电机控制 在用（247 行）」→「QSS 已登记、页面类未注册（247 行，仅覆盖 1–5 卡 / 1–3 状态卡）」。
- 文首「LMS 独有页面（图像显示、更改数据）」→「LMS 独有 3 页（图像显示、更改数据、电机控制）+ 共享页内的 LMS 扩展件（见 §5.11）」。

---

## 4. LMS 独有功能补齐清单（建议并入方案 §5.11）

原则：**不新造视觉**，从 LDS 已有组件选最近同族，只给 token / 字号 / 圆角 / 状态。

| 功能 | LMS 落点 | LDS 同族参照 | 建议目标（LDS 语言） | 验收态 |
| --- | --- | --- | --- | --- |
| 对光舵机 第 6 轴卡 | `#leftTopModule6`；`module6ServoHighBtn` `LowBtn` `DecBtn` `IncBtn`；`module6ServoStepValueEdit` | `#leftTopModule1–5`（`bg-elevated` + 1px `border` + 8px）；`QLineEdit[objectName*="StepValue"]`；默认 `QPushButton` accent | 卡：`bg-elevated` + border + 8px；`#moduleTitle` 14px bold `fg`；按钮默认 accent 实底 radius 6 / 14px / padding 8 16（hover `accent-hover`、pressed `accent-pressed`、disabled `bg-hover` + `fg-disabled`）；步进输入走既有 `*StepValue*` 规则 | 有反馈 / 无反馈 / 输入 focus / 按钮 disabled |
| 舵机角度 第 4 状态卡 | `#rightTopModule4`；只读 `#module6ServoAngleEdit` | `#rightTopModule1–3`（`bg-elevated` + border + 8px，hover 边 `accent`）；`*Position*` 读数（`success` 字） | 卡同 1–3；读数 `bg-input` + 1px border + radius 6 + `@success@` 字（同 LDS `*Position*`） | 0.0 / 有值 / 未连接 |
| 电机调试区 | `#BottomModule`、`#debugLabel`、`#bottomBtn1-4` | 无（LDS 无此区） | 透明底无边框；`#debugLabel` 12px `fg-disabled`；按钮 ghost：transparent + `fg-secondary` 12px + radius 4 + hover `bg-hover` + `fg` | hover / 点击 |
| 电机分区标题 / 空卡 | `#sectionTitle`、`#moduleTitle`、`leftTopModuleEmpty` | LDS 分区标题 16px `fg-secondary` + 字距 2px；QGroupBox title 14px bold | `sectionTitle` 16px `fg-secondary` letter-spacing 2px；`moduleTitle` 14px bold `fg`；空卡同卡容器 | — |
| 精度测试 读数 / KPI | `#qlRepeatPrecision` `#qlLinearPrecision` `#testInfoShowErrPP` `#errMAX` `QLabel[kpi="accent"]`；`#kpiLabel` `#kpiCell` | LDS 22px/700 读数；stat tile 12px title + 20px/600 value | 读数 22px/700（**禁 19px / Bahnschrift**，Roboto 栈）；`kpi="accent"` 用 `@accent@`、其余 `@fg@`；KPI 卡 `bg-input` + border + 8px；`#kpiLabel` 12px `fg-secondary` | 有数 / 空态 / 深色·浅色 |
| 精度测试 一键对准 | `#buttonOneKeyAlignment` | `#buttonStart/#buttonStop`（accent 实底 / 8px / 14px 600 / min-height 32 / padding 8 20） | 同值 | 可用 / 禁用 |
| 校准 双头 T/R | `#modelInfoShowNameT/R`、`#modelInfoShowSerialNumberT/R` | 单头 `#modelInfoShowName` 26px / 10px / 42 / 字距 1px；序列号 18px | 方案第 1 页已写（T = accent、R = success；未连接 `bg-hover` + `fg-secondary`；partial `warning-bg` + `warning`）→ 删掉条件句即可；`SerialNumberT` 照 `SerialNumberR` 同值 | T / R / 双 / 单侧 / 未连 |
| 校准 感测头卡 | `#modelInfoCard`、`#sensorInfoCard` | LDS `#modelInfo` / `#fittingInfo` 两块 `bg-panel` 无边框面板 | **二选一（推荐去卡）**：`#sensorInfoCard` 内容并入 `#modelInfo`，三卡 → 两块面板；或三卡统一 `bg-panel` 无 border / radius | 三卡 / 两块面板 |
| 登录 显示密码 / 提示 | `#showPasswordButton`、`#passwordHint` | 无（LDS 无） | 方案已有：透明文字按钮 13px `fg-secondary`（hover `bg-hover` + `fg`，去边框 / 固定高）；`#passwordHint` 12px `fg-secondary` 斜体 | 显示 / 隐藏 |
| 弹窗 型号来源提示 | `#modelSourceLabel`（`AuiSelectModelDialog`） | LDS `#sourceLabel`（12px `fg` + 字距 1px 右对齐）；类 `SelectModelDialog` | `#modelSourceLabel` ← LDS `#sourceLabel` 值；类名映射 `SelectModelDialog`→`AuiSelectModelDialog`、`SelectTestModelDialog`→`AuiSelectTestModelDialog` | 过滤命中 / 未命中提示 |
| 图像设置弹窗 | `ImageCtrlDailog` | LDS 对话框写法 | `bg-elevated` + 1px border + 8px；输入 6px / 14px；按钮 6px / 14px | 打开 / radio 选中 |
| 数据库「远程数据库：」 | label（LMS 独有文案） | 无 | 13px `fg-secondary`（无需单独规则） | — |

---

## 5. 逐项可行性评估 T0–T9

| 项 | 可行性 | 前提 / 落点 | 风险 | 估时 | 备注 |
| --- | --- | --- | --- | --- | --- |
| 0R | 中高 → 高（补 S2 / S4 / S5 后） | 43 令牌（56 − 18 + 5）、`bui_common.qss` 重写、外壳、弹窗、设置 | 中（1171 处改名 + G6 口径） | 1.5–2.5 天 | G1 / G2 / G8 可机检 |
| 1R 曲线校准 | 高 | 回正 + T/R / partial + 三卡 or 两块面板拍板（S6） | 中 | 1–2 天 | 711 行 QSS，体量最大 |
| 2R 图像显示 | 中高 | 需改 cpp：QGroupBox 恢复、去 36px 固定高、去 btnType、`widgetCmos` 映射（S7） | 中 | 0.5–1 天 | LMS 独有页 |
| 3R 精度测试 | 中高（补 S3 / S5） | LMS 实际读数名：`qlLinearPrecision` / `qlRepeatPrecision` / `nowHeadTailDistance` / `testInfoShowNowDistance` | 中 | 1–1.5 天 | 19px 要清零 |
| 4R 数据库 | 高（补 `adjInfo*` 映射 S3） | 迷你图 6 个保持 `applyThemeTokens` | 中 | 1–1.5 天 | |
| 5R 更改数据 | 中高（补 S8） | QRadioButton 分段唯一 QSS；双头字段 | 中 | 0.5–1 天 | LMS 独有页 |
| 6R 电机控制 | **中（补 S1：舵机 + 第 4 状态卡）** | LDS QSS 只覆盖 1–5 卡 / 1–3 状态卡；舵机 6 控件是新增 | **高** | **1.5 天**（原 1 天上调） | 新增 `73b3d57` UI |
| 7R 用户登录 | 高 | `showPasswordButton` / `passwordHint` 已给值 | 中 | 1–1.5 天 | |
| 8 设备信息 | 高（前提：补基线截图） | 未动，无实机图 | 中 | 1–1.5 天 | |
| 9 设置 + 弹窗 | 中高 | — | 低 | 0.5–1 天 | |
| **合计** | | 原 7.5–12 → **8.5–13 人天**（+1 天 LMS 独有功能补齐 / 验收） | | | |

---

## 6. 验收与门禁增补

1. **G6 改写**：公共 QSS（`bui_common.qss`、外壳、消息框 / 菜单等挂公共祖先的）不得裸选择器；**页面级 QSS（挂在 `AuiPage*` 本身）允许裸选择器 / 页面类前缀**，要求页面根节点显式 `color:@fg@`，页面内不得写 `QMessageBox` 覆盖。
2. **G3 / G4 改为按页清零**（每页回正后该页 0 违例）；G7 按 F9 现测基线重写（页面 32 / 基础层 191 → 最终 0）。G4 白名单补 `3px 3px 0 0` 或要求拆单值。
3. **新增 G9 对象名存在性**：页面 QSS 中每个 `#id` 必须在本页 cpp / QSS 中有定义（排除首字母大写的类名与模板名 `rightTopModule%1` 这类循环生成，需白名单）→ 拦住 12 个 LDS-only 死规则。
4. **LMS 独有功能验收截图**（每项至少深 / 浅各 1 张）：按 §4 清单的「验收态」列。
5. **并排对照页**：校准 / 测试 / 数据库 / 登录 / 设备信息 / 设置（6 页强基准）；图像 / 更改数据 / 电机控制 3 页 LDS 没有，按 §4 清单自查「同语言」而不是并排。

---

## 7. 结论与执行顺序

1. 先把方案 **v2.0 → v2.1**（S1–S10）：补 §5.11 LMS 独有功能补齐清单；改 G6 口径与 G3 / G4 / G7 基线；把 12 个 LDS-only id 换成 LMS 实际 objectName；修 16 → 18；删三处悬而未决的条件句。
2. 开工顺序不变：0R（令牌 43 + `bui_common` + 外壳）→ 1R 曲线校准试点 → 2R…9R；**6R 电机控制预留 1.5 天**（含舵机）。
3. 每页完成时同步：静态门禁（G1–G9）+ 深 / 浅双主题截图（含 LMS 独有功能）+ 方案 §5 补「实施记录」+ `视觉稿/验收/<页>_<日期>/`。
4. 全部完成后补一页「LMS 独有功能」总验收（§4 清单 12 项）。

---

## 附录 A 关键证据位置

| 证据 | 位置 |
| --- | --- |
| LMS 56 令牌 / 43 目标 / 旧名清单 | `code/ui/base_ui/style_cfg/bui_style_file.cpp`（`s_darkPalette` / `s_lightPalette`） |
| 对光舵机 6 控件 + 第 6 卡 / 第 4 状态卡 | `code/ui/app_ui/page/page_motor_control/aui_page_motor_control.cpp:708`、`:715`、`:759`、`:3979`（`leftTopModule6_Init`）、`:4020`（`rightTopModule4_Init`）；commit `73b3d57` |
| 调试区 / 分区标题 | 同文件 `:610`、`:731`（`sectionTitle`）、`:625…749`（`moduleTitle`）、`:776–820`（`BottomModule` / `debugLabel` / `bottomBtn1-4`） |
| 一键对准 / 重复精度 / KPI | `page_accuracy_test/aui_page_test.cpp:125–132`、`:870`、`:1022`、`:1027`；`aui_page_test.qss:215–225`（19px） |
| 双头 T/R / 卡片 | `page_calibration/aui_page_calibration.cpp:1288–1296`、`:1424`、`:1434`；`aui_page_calibration.qss`（`#modelInfoCard, #sensorInfoCard, #fittingInfo`） |
| 图像页 QFrame 化 / 36px 固定高 / 图表容器名 | `page_image/aui_page_image.cpp:379`、`:387`、`:446–447`、`:496`、`:502`；git `ab8e8e4` |
| 更改数据 radio | `page_data_modify/aui_page_data_modify.cpp`（`calibrationRadio` / `accuracyTestRadio`） |
| `modelSourceLabel` | `page_calibration/aui_select_model_dialog.cpp:203` |
| LDS 电机空壳 / 未注册 | `LDS .../aui_page.cpp:103`（注释）；`page_motor_control/aui_page_motor_control.cpp`（仅 `setObjectName` + `loadStyleFile`） |
| LDS 33 令牌 / 图标资源 | `LDS .../base_ui/style_cfg/bui_style_file.cpp`（`themePalette`）；`meteral/icon/` 同名 PNG |