# LMS 上位机 UI 美化设计方案 可行性分析｜LMS Production System

> **归档说明（2026-12-24）**：本文对应方案 **v1.1（LDS 配色 + LG 方法论）**，仅作历史依据留存；方案已于当日**重写为 v2.0「对齐 LDS 上位机同风格」**（`规范文档/LMS 上位机 UI 美化设计方案｜LMS Production System.md`）。本文中仍有效的技术结论（`themeChanged` / `addThemeListener`、`bui_common.qss` 落点 `BuiToolPage`、`BuiCustomPlot::applyThemeTokens()`、Qt 6 无 `box-shadow`、动态属性 repolish、20Hz 刷新禁止取色/重刷）已并入 v2.0 §3.4 / §7 / §8；LG 五级字号、对比度门禁、圆角白名单等结论不再适用。

> 审查对象：`规范文档/LMS 上位机 UI 美化设计方案｜LMS Production System.md`（v1.0，2026-12-24）
> 分析日期：2026-12-24
> 代码基线：`LMS_Production_System` 分支 `faeture/LZL-重构UI` @ `73b3d57`，工作区含未提交改动（`app_communication.*`、`aui_select_*dialog.cpp`、`aui_status_bar.*`、`global_settings.json` 等）
> 核对方式：源码逐条比对；PowerShell 统计脚本复算调色板 / QSS / 字号 / 字体 / 圆角 / 硬编码色；WCAG 2.1 相对亮度复算对比度；核对 `BuiStyleFile` 主题刷新链路与 `loadStyleFile` 约束；核对 Qt 6.11.1 QSS 解析能力（`Qt6Gui.dll` 属性字符串）与现有动态属性 repolish 写法；核对 2026-12-24 10:00–10:43 运行日志（`bin/logs/LOG_20261224-100029 / 103046`）与上午采集会话记录
> 说明：本次为只读核对，未改 LMS 源码、未重新构建；运行证据取自上午运行日志与采集会话文件。修订结论已落入方案 **v1.1**（方案文首「修订记录」R1–R12，与本文 S1–S12 一一对应）

---

## 0. 结论速览

**一句话：方向正确、主体可行（令牌 / 公共组件 / 9 页逐页美化都能落地），但 v1.0 有 3 个必须先改的 P0 级缺口（S1–S3）与 9 项需修订/补齐的问题（S4–S12）；先出 v1.1、补第 8/9 页基线，再按「阶段 0 → 第 1 页试点」推进。**

| 维度 | 结论 | 关键依据 |
| --- | --- | --- |
| 方向与价值 | 可行，值得做 | 45 令牌 / 1114 处令牌引用 / QSS 0 硬编码，底子健康；问题集中在页面层裸选择器、语义色滥用与 cpp 硬编码色；与 LDS / LG 方法论一致 |
| 方案成熟度 | 需修订后再冻结（v1.0 → v1.1） | 3 项 P0：S1 实时主题切换下 C++ 颜色不刷新、S2 「全局公共 QSS」无落点、S3 布局约束自相矛盾；另有 S4–S12 |
| 逐项可行性 | 阶段 0：中高→高（补 S1/S2/S7 后）；第 1–9 页：高（第 4 页细节/工作量最多） | §4 逐项评估；第 8/9 页缺实机基线（S9） |
| 最大技术风险 | 切主题后图表/HTML/内联色仍是旧主题色（S1）；公共 QSS 误挂主窗体导致标题栏 QSS 主题刷新失效（S2） | `BuiStyleFile::setTheme()` 只重载已登记控件 QSS；`m_stylefileNames` 是单值 `QMap`，主窗体已登记 `bui_title_bar.qss` |
| 对比度/规范 | 主表数字复算一致；3 处需改：`success-text` 浅色在 `bg-base` 仅 4.40；小号 `accent` 文字门槛不符 WCAG；G4 圆角白名单与胶囊高度不自洽 | F8–F10、S4、S5 |
| 现状基线完整度 | 7/9 页有截图；第 8/9 页缺，v1.0「页面构造后异常退出」不成立/未证实 | F13、S9、§5.4 复现清单 |
| 工作量 | 原 7–10 人天偏低 → 修订 **8.5–13 人天** | 阶段 0 1.5–2.5 天 + 第 8 页 1–1.5 天（含补基线 0.5 天） |
| 建议 | 冻结 v1.1 → 补第 8/9 页基线并复现 → 阶段 0 → 第 1 页试点 → 逐页推进 | §8 |

---

## 1. 审查对象与基线

### 1.1 审查对象

方案 v1.0 的范围：阶段 0（令牌增量 + 公共组件 + 外壳）+ 第 1–9 页逐页美化；核心约束「只改 UI 层，不改业务逻辑、信号槽、数据结构与依赖，不新增第三方库；每页独立 commit + 深/浅双主题实机截图验收」。本分析逐项核对：① 方案引用的现状数字与事实；② 每项改动在现有代码结构下能否落地、落点在哪；③ 静态门禁与验收口径是否可执行；④ 工作量估算与顺序是否合理；⑤ 是否存在遗漏或内部矛盾。

### 1.2 实测基线（2026-12-24，`HEAD 73b3d57`）

| 项 | 实测值 | 备注 |
| --- | --- | --- |
| 调色板 | `s_darkPalette` / `s_lightPalette` 各 45 令牌；QSS 引用 41 个；未定义 0；已定义未用 4（`status-sep` `warning-tint` `error-tint` `info-tint`） | 与方案一致 |
| QSS 总量 | 40 个文件 / 5430 行（`wc -l` 口径）/ 1114 处令牌引用 / 0 处 `#RRGGBB` | 方案写 5434 行，差 4 行 |
| 在用 / 遗留 | 在用 9 页：34 个 / 4873 行 / 1027 令牌 / 122 处字号（13 种）；未挂载遗留：6 个 / 557 行 / 87 令牌 / 19 处字号（`page_optical_module` 1 + `page_scope` 3 + `page_scope_decoder` 2） | 方案未拆分；`aui_page.cpp:106-114` 三个 scope 页面已注释，module 未注册 |
| 字号 | 141 处 / 13 种：10pt(2) + 11–28px | 用的 122 处仍为 13 种 |
| 字体栈 | 53 处 / 12 套；`Consolas → Microsoft YaHei Mono → Monaco` 13 处，另有 `"Consolas","Microsoft YaHei"` 3 处 | 方案数字准确 |
| 圆角 | `3px` 137 处（含 2 处复合 `3px 3px 0 0`）；另有 4px / 8px / 0 / `3`（无单位）/ 50% | 方案数字准确 |
| 硬编码色（`code/ui` 不含 `meteral/`） | 221 处 / 14 文件：页面相关 6 文件 51 处（device_info 23、database_info 10、database 8、test 8、image 1、database_report 1）；基础层 8 文件 170 处 | 方案漏 `aui_page_image.cpp:492` 1 处；部分计数偏差（F12） |
| 导航页面 | 9 个（曲线校准、图像显示、精度测试、数据库、更改数据、电机控制、用户登录、设备信息、设置） | 与方案一致 |
| 主题切换 | **实时**：`DrvSettings::signalSettingsChanged` → `BuiStyleFile::setTheme()`（`bui_style_file.cpp:523-548`），无需重启 | 方案 §6 写「改 theme 后重启」不准确（F14） |
| 页面构造 | `BuiToolPage::addPage` 默认 `deleteWhenHidden=false`（`bui_tool_page.cpp:97-124`）：前 8 页启动即构造；仅设置页传 `true`（`aui_page.cpp:123-126`），点击时构造、切走 `deleteLater` | 与方案第 8 页「构造后异常退出」推断冲突（F13） |

---

## 2. 事实核验（F1–F16）

| 编号 | 方案说法（位置） | 实测 / 复算 | 判定 |
| --- | --- | --- | --- |
| F1 | 45 令牌、41 引用、0 未定义、4 未用（§2.2） | 一致 | 准确 |
| F2 | 40 QSS / 5434 行 / 1114 令牌 / 0 硬编码 hex（§2.2） | 40 / 5430（wc）/ 1114 / 0；含未挂载遗留 6 个 557 行，在用口径 34 个 4873 行 | 基本准确；需拆在用/遗留 |
| F3 | `font-size` 141 处 / 13 种（§2.2） | 一致（在用 122 / 13 种；遗留 19 / 4 种） | 准确 |
| F4 | 12 套字体栈、Consolas 栈 13 处（§2.2） | 53 处 / 12 套；Consolas 栈 13 处（另有 3 处含 Consolas 回退中文） | 准确 |
| F5 | `3px` 137 处（§2.2） | 137 处（含 2 处 `3px 3px 0 0`）；另有 4px/8px/0/`3`(无单位)/50% | 准确 |
| F6 | 各页 QSS 行数 764 / 624 / 232 / 206 / 124 / 345 / 262（§5） | 是「非空行」口径（`Measure-Object -Line`），对应总行 884 / 718 / 269 / 241 / 144 / 394 / 311 | 数字准确但口径未注明 |
| F7 | 9 个页面（§5） | `aui_page.cpp` 共 9 个 `addPage`；scope/module 未挂载 | 准确 |
| F8 | 对比度主表（§3.5） | 全部复算一致（±0.01）：fg 15.03/13.68/12.22 与 13.03/14.25/15.04；fg-muted 7.11/6.47/5.78 与 5.54/6.05/6.39；fg-muted/selection 3.63（深）；fg/selection 7.67/11.45；accent-fg/accent 4.01/4.23；accent/bg-panel·elevated 4.07/3.64 与 4.00/4.23；success 6.06/3.20；warning 7.03/2.98；error 4.79/4.97；info 8.79/3.55；fg-disabled 2.70/2.56 | 准确 |
| F9 | 新增 `success-text` 浅 `#1B7F35`（4.81:1，§3.5） | 对 `bg-panel` 4.81 ✓；对 `bg-base #ECEFF2` 仅 **4.40 ✗**；改 `#197A33` 后 4.70 / 5.14 / 5.42（base/panel/elevated） | 需改值（S4） |
| F10 | 「≥18px/600 大字」「16px/600 例外」（§3.5） | WCAG 2.1 大字 = 24px 常规或 18.66px 粗体（14pt bold）；18px/600 与 16px/600 都不算大字；4.01/4.23 既 <4.5（正文）也仅 >3.0（大字门槛）。`accent` 小字（3.64/4.00）用 ≥16px/600 也不达标 | 口径需改（S4） |
| F11 | `aui_page_calibration.cpp` 3 处 `resolveTokens`（§2.2） | 实测 6 处调用：4 个状态样式常量（`:2388-2416` 区域）+ 2 处 `setStyleSheet` | 计数偏差（S10） |
| F12 | 硬编码色：device_info 15、database_info 9、database 8、test 8（§2.2） | device_info 23（17 hex + 6 QColor）；database_info 10（8 hex + 2 QColor）；database 8 ✓；test 8 ✓；**漏列** image 1（`aui_page_image.cpp:492` `QColor(217,83,25)`）与 database_report 1（`:69` 阴影） | 计数偏差（S10） |
| F13 | 第 8/9 页未截因「页面构造后主窗体异常退出」（§2.1） | 与代码不符：设备信息页启动即构造（`aui_page.cpp:118` + 默认 `deleteWhenHidden=false`），若构造崩溃前 7 页截图不可能；设置页才是点击时构造。10:30–10:43 日志停留在曲线校准页（`triggerShowEventLogic`），无 `AuiPageDeviceInfo::showEvent`；上次采集记录显示 relaunch 进程存在但窗口 0×0 / 标题为空，并伴随 `QSqlQuery::exec: database not open` 循环 | **未证实**，须按 §5.4 复核（S9） |
| F14 | 主题切换「设置 → 主题切换或改 json 后重启」（§6） | `BuiStyleFile::initFromSettings` 订阅 `DrvSettings::signalSettingsChanged`，设置页改 theme 后**实时** `setTheme()`（`bui_style_file.cpp:523-548`），无需重启 | 描述不准确，且引出 S1 |
| F15 | 「默认策略写在全局公共 QSS」（§4.2） | 现有样式均按控件 `loadStyleFile(path, widget)` 加载；`m_stylefileNames` 为 `QMap<QWidget*, QString>` 单值映射（`bui_style_file.cpp:237-242`）；主窗体已登记 `bui_title_bar.qss`（`aui_mainwindow.cpp:214`）；无全局 QSS | 缺落点（S2） |
| F16 | 动态属性 `btnType` / 状态属性（§4.2 / §5 第 7 页） | `page_data_modify.cpp` 构造时设 `btnType`；运行期改 `isEnabled/isReady` / `stateColor` 的现有代码都调用 `unpolish()+polish()`（`aui_page_motor_control.cpp:3821-3826/3896-3897`、`aui_status_bar.cpp:152-157`、`aui_page_test.cpp:1184-1191`、`aui_page_calibration.cpp:2541-2546`）；登录页 `m_statusLabel` 已有 32 处 `updateStateColor(...)` 写入 `stateColor=ok/err/warn/info/default` | 方案未写 repolish；`state="ok/err"` 可改为复用 `stateColor`（S8、R12） |

---

## 3. 需修订的问题与改进建议（S1–S12）

### S1【P0 · §3.3 / §3.8 / §8】C++ 颜色不会随实时主题切换刷新，`resolveTokens` 不是刷新机制

- **位置**：§3.3 注释（chart-* 供 QColor 使用，“主题切换时随页面刷新”）、§3.8、§8 风险表、第 1/2/3/4/8 页。
- **问题与证据**：`BuiStyleFile::setTheme()`（`bui_style_file.cpp:393-404`）只做 `setProperty("theme")` + `applyPalette()` + `refreshStyleFile()`（重载已登记控件的 QSS）+ `applyNativeTitleBarTheme()`；**没有页面回调，也没有 themeChanged 信号**。`resolveTokens`（`:482`）只返回解析后的字符串，不会重算 C++ 里已构造的 `QPen/QColor/QBrush`、内联 `setStyleSheet` 常量（如 `aui_page_calibration.cpp:2388-2416` 的 `ENABLED_STYLE` 等）与 `QLabel` HTML（`aui_device_info.cpp:477-720`）。主题切换又是实时的（F14），因此切主题后：第 1/2/3/4 页曲线、柱、阈值线与坐标轴、第 4 页迷你图、第 8 页历史 HTML、第 1 页三态按钮颜色都会停在旧主题，直到重启或状态变化重新触发赋值。
- **修订建议**：
  - 阶段 0 在 `BuiStyleFile` 增加轻量主题通知（推荐静态回调列表 `addThemeListener(std::function<void()>)` 或 `themeChanged(QString)` 信号，在 `setTheme()` 末尾发出；只追加通知，不改 `resolveTokens` / `loadStyleFile` / `refreshStyleFile` 原语义）。
  - 图表/HTML/内联色所在页在构造时注册回调：回调里只做「按新主题取令牌 → 重设 `QPen/QBrush/QColor/HTML`」，并调用 `BuiCustomPlot::applyThemeTokens()`（S7）。
  - 验收加「不重启切深/浅主题」并在每页执行（方案 v1.1 已写入 §1.3 / §7.3）。

### S2【P0 · §4.2 / §6】「全局公共 QSS」没有落点，`loadStyleFile` 一控件只能登记 1 份 QSS

- **位置**：§4.2「默认策略写在全局公共 QSS，页面按 btnType 覆盖」、§6 阶段 0。
- **问题与证据**：
  - 工程没有 qApp 级全局 QSS：样式均以 `BuiStyleFile::loadStyleFile(qssPath, widget)` 挂到具体控件，`m_stylefileNames` 是 `QMap<QWidget*, QString>`（`bui_style_file.cpp:237-242`）；同一控件重复调用会覆盖前一条路径，主题刷新只重载最后一份。
  - 主窗体已登记 `bui_title_bar.qss`（`aui_mainwindow.cpp:214`），不能直接再挂 `common.qss`，否则标题栏 QSS 在主题刷新时失效。
  - 新增 QSS 必须加入 `code/ui/meteral/meteral.qrc`（当前 40 个 QSS 条目），否则 `:/qss/...` 加载失败。
  - `qApp->setStyleSheet()` 不接入 `BuiStyleFile` 的令牌解析与主题刷新，等于另起一套刷新机制，不建议。
- **修订建议（推荐落点）**：新增 `qss/bui/common/bui_common.qss` 并登记 `meteral.qrc`；在 `AuiPage::AuiPage`（`aui_page.cpp`）把 `BuiToolPage*`（centralWidget，`bui_tool_page.cpp:66` `parent->setCentralWidget(this)`，当前未登记任何 QSS）作为宿主调用一次 `loadStyleFile(":/qss/bui/common/bui_common.qss", toolPage)`。`BuiToolPage` 是 9 个页面与侧栏的祖先，样式向下级联；页面自身 QSS 的 `btnType` 规则特异性更高，可覆盖默认。阶段 0 工作量上调为 1.5–2.5 天。

### S3【P1 · §1.2 vs §5】「不重排控件归属」与多页目标自相矛盾

- **位置**：§1.2 布局行「只调整常数；**不重排控件归属、不删功能按钮**」；§5 第 1 页「把现有 group 套入卡片容器」、第 3 页「结果指标改 2 列 KPI 网格」、第 4 页「详情面板拆 3 卡」、第 5 页「改筛选卡+表格卡两卡结构」、第 7 页「新增 `#loginCard` 容器包住现有表单」。
- **问题与证据**：上述目标均需新增容器、调整父子归属或布局结构，按 v1.0 约束实施者无法判断哪些允许，容易在评审/实施时反复拉扯。
- **修订建议**：把 §1.2 布局约束改成可执行边界（v1.1 已改）：**允许**同一页面内新增仅作展示的容器（QWidget / QFrame / QGroupBox）、调整控件父子归属、`stretch` / 边距 / 列宽 / 最大宽常数与纯展示文案；**不允许**删控件或功能按钮、改信号槽连接、改交互流程、改业务判断/数据结构/数据库/通信。补充「优先给现有容器设 objectName / 动态属性走 QSS，确需新增容器时在实施记录里写明新增容器与父级」。

### S4【P1 · §3.5】对比度门禁三处修订：`success-text`、小号 accent、WCAG 大字阈值

- **位置**：§3.5 表与派生规则。
- **问题与证据**：
  - (a) `success-text` 浅色 `#1B7F35` 只对 `bg-panel #F7F9FB` 复算 4.81；对 `bg-base #ECEFF2` 仅 **4.40**（<4.5）。方案未列 `bg-base` 面，而页面级状态文字/状态胶囊会落在 `bg-base` 或卡片上。
  - (b) `accent` 小字：方案写「仅用于 ≥16px/600」，但 `accent` 在深色 bg-elevated 3.64 / light bg-panel 4.00、bg-elevated 4.23 都 <4.5；16px/600 也不是 WCAG 大字（14pt 粗体 ≈ 18.66px）。按方案规则执行会出现大量 4.0 左右的小号强调文字。
  - (c) 主按钮 16px/600 `accent` 底白字 4.01/4.23：方案已说“例外登记”，但「≥18px/600 主按钮文字」的写法仍把 18px/600 当作大字门槛，不准确。
- **修订建议**：
  - `success-text` light 改 **`#197A33`**（bg-base 4.70 / bg-panel 5.14 / bg-elevated 5.42）；`warning-text #8A6200`（base 4.75 / panel 5.20）、`error-text #D1242F`（4.54/4.97）、`info-text #0B7A70`（4.51/4.94）在三面均 ≥4.5（info 余量仅 0.01，落地时按实际底色复算）。
  - 小号强调文字复用现有令牌：深色用 `accent-hover #4593E4`（bg-elevated 4.56 / bg-panel 5.10），浅色用 `accent-pressed #2568B0`（white 5.70 / panel 5.40 / base 4.94）；不新增令牌（仍 56 个）；`accent` 仅用于实底、描边、图标与 ≥19px/600 大字。
  - 把 WCAG 大字口径改为「24px 常规或 18.66px 粗体」；16px/600 主按钮明文写「已登记 AA 例外（4.01/4.23），与 LDS 现网一致」，其余小字主按钮用 `#2A74C2`（白字 4.80）或 `accent-pressed #2668AE`（5.72）。
  - 图表令牌复核（非文字图形门槛 3:1）：浅色 `chart-1` 4.23、`chart-2` 3.74、`chart-3` 3.14、`chart-4` 5.31、`chart-5` 3.37、`chart-6` 5.24 均 ≥3:1（`chart-3` 余量最小，可在实施时微调，非阻塞）；深色 6 色均 ≥4.5（4.56–7.85）。

### S5【P1 · §3.7 / §7.2 G4】圆角白名单与胶囊高度不自洽

- **位置**：§3.7、§4.2、§4.6、§7.2 G4。
- **问题与证据**：G4 只允许 `{4px,8px,11px,22px}`，但方案自身还有：32px 高 `#statusLabel` 胶囊 → 16px（§5 第 7 页）、20px/26px 小胶囊 → 10/13px、40px 大按钮 → 20px、`BuiMenu` 同时写「圆角 4px…圆角 6px」、无圆角容器/表头 `0`。按 v1.0 的 G4 执行，方案自己的目标就会被判红。
- **修订建议**：G4 改为「非胶囊控件仅 `{0,4px,8px}`；胶囊 = 高度一半，允许按高度查表 `{10,11,13,16,20,22}px`（对应 20/22/26/32/40/44px 高）；禁止无单位半径」；`BuiMenu` 统一 4px（去掉 6px）。§3.7 与 §4.2 已同步。

### S6【P1 · §7.2】静态门禁 7 条的可机检性缺口

- **位置**：§7.2 G1–G7。
- **问题与证据 / 修订建议**：
  - **G3**：白名单 `{12,13,14,15,16,17,18,20,22,24,28}px` 与 §3.6 阶梯并集 `{12,13,14,15,16,18,20,22,28}px` 不一致（17/24 不在阶梯里）；另有 `10pt` 2 处，`pt` 应禁止。→ 按阶梯并集执行并禁止 `pt`。
  - **G4**：见 S5。
  - **G5**：「不含 Consolas 与中文字符同规则」无法机检。→ 改为「仅 3 套字体栈；Consolas 只允许出现在白名单选择器（型号代号 / 序列号 / 日志，列清单人工复核）；中文标签不得用 Consolas」。
  - **G6**：只禁了顶层 `QWidget/QLabel/QPushButton {`，漏了 `AuiPageCalibration *`、`AuiPageTest *` 这类通用选择器（I2 自己点名）与页内 `QMessageBox` 覆盖。→ 一并纳入。
  - **G7**：「`code/ui/**/*.cpp` 命中数逐页降至 0（基础色表除外）」不可执行：实测 `code/ui`（不含 `meteral/`）**221 处 / 14 个文件**，只有 51 处在页面相关 6 文件，基础层 8 文件 170 处（`bui_style_file.cpp` 83、`bui_base_color.h` 40、`bui_device_schematic_p1.cpp` 28、`bui_custom_plot*.cpp` 16、`bui_shadow_effect.cpp` 2、`bui_dialog.cpp` 1）。→ G7 写死目标清单 `device_info 23 + database_info 10 + database 8 + test 8 + image 1 = 50 → 0`，`database_report.cpp:69` 1 处阴影色可留可改；基础层 170 处白名单豁免；扫描排除 `meteral/`、`build-qt/`，区分 hex 与 `QColor(`。
  - **G1/G2**：需剔除注释行（防注释里的示例色值/令牌误报）；G2 同时校 `s_darkPalette` / `s_lightPalette` 键集合一致。G1–G6 只对**在用 34 个 QSS**执行（未挂载遗留 6 个不纳入本轮门禁）。

### S7【P1 · §3.8 / §4.7 / §5 文件清单】QCustomPlot 样式落点没写全

- **位置**：§3.8、§4.7、§5 第 1–4 页文件清单。
- **问题与证据**：
  - 曲线色写死在页面 cpp：`aui_page_calibration.cpp:965-985`（`Qt::blue/cyan/green/red/red` ×2 张图）、`aui_page_test.cpp:372-377`（6 个 `QColor`）与 `:597`（纯黄高亮）、`aui_page_image.cpp:492`（`QColor(217,83,25)`，方案漏列）、`aui_page_database_info.cpp:1047/1051/1063`（`QColor(100,100,100)`/`QColor(0,125,253)`/`Qt::red`/`Qt::blue`）。
  - 轴、刻度、网格画笔不在页面里：`code/ui/base_ui/plot/bui_custom_plot_style.cpp`（`setBasePen/setTickPen/setSubTickPen` 等 12+ 处）；默认色表在 `bui_base_color.h`（40 hex），`BuiCustomPlot::plot()` 未传色时按序取色（`bui_custom_plot.cpp:193/455`）。只改页面 QSS 与页面 cpp，轴/网格不会变成 `fg-muted`/`grid-line`。
- **修订建议**：阶段 0 在 `BuiCustomPlot` 增加 `applyThemeTokens()` 公共 helper（统一 axis / tick / grid / legend / 字体，读取令牌），各页构造时与 `themeChanged` 回调各调用一次；页面只负责数据曲线 / 柱 / 阈值线取 `chart-*` / `error` / `warning`。`bui_custom_plot*.cpp` 写进 §5 文件清单与 §1.2 允许改范围（base_ui plot 属 UI 层）；`bui_base_color.h` 色表不改（仅作未传色时兜底）。

### S8【P1 · §5 第 7 页】登录页 `#statusLabel` 动态属性与 `QDialog` / 密码提示的可执行性

- **位置**：§5 第 7 页（`#statusLabel`、`QDialog`、`密码要求`）。
- **问题与证据**：登录页 `m_statusLabel` 已有 **32 处** `setText` + 32 处 `AuiStatusBar::updateStateColor(...)`，`updateStateColor` 已在 `aui_status_bar.cpp:152-157` 完成 `stateColor` 赋值 + `unpolish/polish`，值域 `ok/err/warn/info/default`；v1.0 要求“在设置文案的位置一起改 `setProperty("state", ...)`”会平白改 32 处调用，且与现有机制重复。`密码要求` label 有两处（`aui_page_user_login.cpp:187` 主页面、`:1195` 注册对话框）。两个对话框分别 `new QDialog(this)`（`:127`、`:1118`），页面 QSS 的 `QDialog` 规则可级联。
- **修订建议**：QSS 直接写 `#statusLabel[stateColor="ok"]` / `["err"]` / `["warn"]` / `["info"]` / `["default"]`，**不改 32 处 `setText`**；两处 `passwordRequirementsLabel` 都设 `objectName("passwordHint")`；`QDialog` 规则仍可上收到公共弹窗层（页面级移除，由 `bui_common.qss` 级联）。

### S9【P2 · §2.1 / §2.2】现状基线与统计口径

- **位置**：§2.1 第 8/9 页行与说明、§2.2。
- **问题与证据**：① 第 8/9 页「异常退出」未证实且与代码矛盾（F13）；② 全量 QSS 统计混入 6 个未挂载遗留页面（557 行 / 87 令牌 / 19 处字号）；③ 每页 QSS 行数是“非空行”口径，与总行数 5430 对不上，易被误读为错数。
- **修订建议**（v1.1 已改）：第 8/9 页改为「本轮未采集到实机图（原因未证实），阶段 0 前按 §7.3 复现清单 5 步补拍基线」；§2.2 拆「在用 9 页 34 文件 / 4873 行 / 1027 令牌 / 122 处字号」与「遗留未挂载 6 文件 / 557 行（不改、门禁排除）」；逐页行数注明「总行 / 非空行」双口径。

### S10【P2 · §2.2 / §5】硬编码色与调用点计数修正

- **位置**：§2.2 内联样式行、§5 第 1/4/8 页。
- **问题与证据**：calibration `resolveTokens` 实测 6 处（4 个状态样式常量 + 2 处 `setStyleSheet`）；`aui_device_info.cpp` 23 处（17 hex + 6 `QColor`）；`aui_page_database_info.cpp` 10 处（8 hex + 2 `QColor`）；漏列 `aui_page_image.cpp:492` 1 处与 `aui_page_database_report.cpp:69` 1 处。
- **修订建议**：按实测值写进 §2.2 与 §5（v1.1 已改），作为第 4 页、第 8 页验收对账基线；`database_report.cpp:69` 阴影色可列入 G7 白名单或顺手换 `@shadow@`。

### S11【P2 · §4.6】弹窗阴影：QSS 不支持 `box-shadow`

- **位置**：§4.6 `BuiMessageBox`「阴影 radius 12」、`BuiMenu` 圆角。
- **问题与证据**：Qt 6.11.1 的 QSS 解析器无 `box-shadow`（`Qt6Gui.dll` 属性字符串无此项）；工程用 `BuiShadowEffect`（`QGraphicsDropShadowEffect`）实现弹窗阴影（`bui_message_box.cpp:231`、`bui_dialog.cpp:76`、`bui_dialog.cpp:76` 的 `BuiShadowEffect(..., -3, 3, 20, false)`）。`BuiMenu` 同一行写「圆角 4px … 圆角 6px」自相矛盾。
- **修订建议**：§4.6 明确「阴影走现有 `BuiShadowEffect`，radius 12 是构造参数，不是 QSS」；`BuiMenu` 统一 4px（S5）。另：`letter-spacing` 在 `Qt6Gui.dll` 有属性字符串、工程 `aui_page_test.qss` / `aui_page_calibration.qss` 已有 13 处在用，登录页字距 4px 可用，但需截图核对 QPushButton 上实际生效。

### S12【P2 · §1.3 / §7.3 / §8】性能门禁与动态属性 repolish 缺失

- **位置**：§1.3 验收、§7.3 运行期验收、§8 风险。
- **问题与证据**：用户红线「界面美化不得拖慢实时刷新」；曲线/精度测试页存在 20Hz/周期刷新（日志中 `INFO_S_VA 舵机角度上报: 900` 等）。方案未限制「不得在刷新槽里 `setStyleSheet` / `resolveTokens` / repolish」；也未写「运行期改动态属性后必须 `unpolish()+polish()`」（现有工程已按此写法，见 F16）。
- **修订建议**：① 不在 20Hz 刷新槽内做样式/令牌/属性切换；颜色在构造或主题回调时缓存为成员 `QPen/QColor`；② 动态属性运行期改值必须 `unpolish/polish`，只在状态变化时触发；③ 验收加「改动前后刷新日志间隔与 CPU 占用对比 + 任务管理器目视」；④ 不重启切主题 + 重启复核。

---

## 4. 逐项可行性评估（T0–T9）

| 项 | 可行性 | 关键前提 / 改动落点 | 风险 | 备注 |
| --- | --- | --- | --- | --- |
| T0 阶段 0：令牌 + 公共组件 + 外壳 | 中高 → 高（补 S1/S2/S7 后） | `bui_style_file.cpp`（56 令牌 + `themeChanged`）；新增 `qss/bui/common/bui_common.qss` 挂 `BuiToolPage` + `meteral.qrc`；`BuiCustomPlot::applyThemeTokens()`；外壳 3 个 QSS；`aui_page.cpp` 一行加载 | 中 | 1.5–2.5 天；先做「`btnType` 默认规则在全局 QSS + 页面覆盖」的优先级验证（用第 5 页 `page_data_modify` 当样板最快） |
| T1 曲线校准 | 高 | `aui_page_calibration.qss`（884 行）+ cpp（6 处 `resolveTokens`、`:965-985` 10 条 QPen、`:2388-2416` 状态常量、空态）+ `aui_select_model_dialog.*` | 中 | 页内控件最多；删 `AuiPageCalibration *` 前先给根节点补 `color:@fg@`；第 1 页试点 |
| T2 图像显示 | 高 | `aui_page_image.qss`（144 行）+ cpp（`:492` 橙色线、空态 label、按钮列宽 180–200px） | 低 | 体量最小之一，可与第 7 页并作小试点 |
| T3 精度测试 | 高 | `aui_page_test.qss`（718）+ `aui_page_test_table.qss`（52）+ cpp（`:372-377`、`:597`、KPI 网格、两个下拉） + `aui_select_test_model_dialog.*` | 中 | 6 条曲线映射 `chart-1..6` 后需实机确认区分度；KPI 网格按 §1.2 边界 |
| T4 数据库 | 中高 | 5 个 QSS + `database*.cpp`（10 处硬编码色、6 迷你图 Y 轴裁切/边距、分类色表 8→`chart-1..6`、导出按钮层级） | 中高 | 细节最多；`database_head/view/info/report` 都在本页，截图要覆盖两个库与详情加载；轴边距需实机调到无裁切 |
| T5 更改数据 | 高 | `page_data_modify.qss`（241）+ `aui_page_data_modify.cpp`（布局两卡、列宽上限、`btnType`） | 低 | 已有 `btnType` 范式，最适合作为「全局 QSS + 页面覆盖」的首个样板 |
| T6 电机控制 | 高 | `aui_page_motor_control.qss`（394）+ cpp（颜色/属性/布局常数） | 中 | 保留 `[isEnabled][isReady]` 选择器与已有 unpolish/polish；6 轴卡 + 5 状态卡状态截图多；调试按钮仅弱化不删（待确认） |
| T7 用户登录 | 高 | `aui_page_user_login.qss`（269）+ cpp（`#loginCard`、两处 `#passwordHint`、`stateColor` 复用） | 中 | 32 处状态调用无需改；`QDialog` 均挂 `this`；Tab/回车回归 |
| T8 设备信息 | 高（前提：先补基线） | `aui_page_device_info.qss`（311）+ cpp（23 处硬编码色 → 令牌；HTML 在 `themeChanged` 回调重生成；版本选择弹窗） | 中 | 未截图前不应开工；若复现出崩溃，单列问题、不在美化 commit 内修 |
| T9 设置 + 公共弹窗 | 中高 | 5 个 settings QSS（187 行）+ `bui/settings/*.cpp` 布局常数 + 公共弹窗 QSS | 中 | 设置页即主题切换入口，实时 `setTheme()` 会刷新所有已登记控件；设置页本身 `deleteWhenHidden=true`，切走即销毁，验证时注意别在切走后找它 |

结论：**9 页与阶段 0 的改动点都能在「只改 UI 层」范围内实现**，没有需要改业务代码的阻塞项；风险集中在 S1/S2/S7 三处基础设施落点，已在 v1.1 明确。

---

## 5. 建议验收与复现方法

### 5.1 静态门禁（修订版，可直接写进检查脚本）

| 门禁 | 规则（v1.1 修订） |
| --- | --- |
| G1 | 在用 34 个 QSS 0 处 `#RRGGBB` / `rgb(` / `rgba(`（剔除注释行；与现状持平） |
| G2 | 所有 `@token@` 在 `s_darkPalette` / `s_lightPalette` 均有定义且键集合一致；未定义 0；剔除注释 |
| G3 | `font-size` 仅允许 `{12,13,14,15,16,18,20,22,28}px`；禁止 `pt`（现状 10pt 2 处清零） |
| G4 | 非胶囊 `border-radius` 仅 `{0,4px,8px}`；胶囊 `{10,11,13,16,20,22}px`（对应 20–44px 高）；禁止无单位半径 |
| G5 | 仅 3 套字体栈；`Consolas` 仅出现在型号/序列号/日志白名单选择器；中文标签不得用 Consolas |
| G6 | 页面 QSS 无顶层 `QWidget/QLabel/QPushButton/QLineEdit {`、无 `AuiPage* *` 通用选择器、无页内 `QMessageBox` 覆盖（公共文件除外） |
| G7 | 5 个页面 cpp（device_info 23、database_info 10、database 8、test 8、image 1 = 50 处）→ 0；`database_report.cpp:69` 1 处可留可改；基础层 8 文件 170 处白名单豁免；排除 `meteral/`、`build-qt/` |

实施建议：阶段 0 先跑一次脚本打印基线（G1–G7 的当前命中数），再改代码；G1–G6 只扫在用 34 个 QSS，遗留 6 个不动。

### 5.2 运行期验收矩阵

- 每页：深色 + 浅色截图（2560×1600 @125% DPI），必备状态见方案 §7.1。
- **不重启切主题**：在页面加载/图表已绘制/状态胶囊已显示的情况下，从设置页切换主题 → 回本页截图（图表曲线/坐标轴、状态胶囊、历史 HTML、迷你图都要换色）；再重启复核一次。这是 S1 的验收点，不可省。
- 弹窗与动态态：`QMessageBox` / `BuiMessageBox`、hover / pressed / disabled / 选中行、使能三态（电机）、错误提示（登录）。
- 不回归业务：只读点开核对登录/退出、库切换、筛选、启停禁用逻辑、设置保存（不改值）。

### 5.3 性能验收

- 修改前后对比曲线/精度测试页的刷新日志间隔（如 `INFO_S_VA 舵机角度上报` 周期）与任务管理器 CPU 占用，无肉眼可见卡顿。
- 代码检查：20Hz 刷新槽内不得出现 `setStyleSheet` / `resolveTokens` / `unpolish` / `polish`（Grep 抽查）。
- 颜色对象在构造或 `themeChanged` 回调时缓存为成员，避免每帧构造 `QPen`。

### 5.4 第 8/9 页基线补拍与复现清单（阶段 0 前，约 0.5 天）

1. 关闭现有 `LMS_Production_System.exe`，在 `bin/` 目录启动 `bin/LMS_Production_System.exe`，等待主窗体标题出现且日志不再循环 `QSqlQuery::exec: database not open`。
2. 若 10 秒内无窗口：先看日志与任务管理器里进程是否有窗口 / 是否卡在启动初始化，**不要连续重启**。
3. 依次点击侧栏底部「设备信息」「设置」，每步等 1 秒截图（2560×1600 @125% DPI）；记录进程是否仍在、日志有无 `AuiPageDeviceInfo::showEvent` / `AuiPageGlobalSettings` 相关记录。
4. 若某步进程退出：保存最后 30 行日志 + Windows 事件查看器（Application / Application Error）对应时间条目，再判断是否可复现为代码缺陷。
5. 基线截图归档到 `视觉稿/现状基线_20261224/08_设备信息.png`、`09_设置.png`，并在方案 §2.1 补上实机观察。

> 背景：v1.0 的「页面构造后主窗体异常退出」与代码不符（F13）。10:30–10:43 日志停留在曲线校准页，未见设备信息 `showEvent`；上次采集 relaunch 后进程存在但窗口 0×0 / 标题为空，并伴随数据库未连接告警。因此按“采集会话的启动/窗口时序问题”处理，先复核再定性。

---

## 6. 工作量与排期（修订）

| 阶段 | 内容 | 预估 |
| --- | --- | --- |
| 0 | 56 令牌 + `themeChanged` 通知 + `BuiCustomPlot::applyThemeTokens()` + `bui_common.qss` 挂 `BuiToolPage` + `meteral.qrc` + 外壳（标题栏/侧栏/状态栏）+ 双主题壳层截图 | **1.5–2.5 天** |
| 1 | 曲线校准（试点） | 1–1.5 天 |
| 2 | 图像显示 | 0.5 天 |
| 3 | 精度测试 | 1–1.5 天 |
| 4 | 数据库（5 QSS + 图表） | 1–1.5 天 |
| 5 | 更改数据 | 0.5–1 天 |
| 6 | 电机控制 | 1 天 |
| 7 | 用户登录 | 0.5–1 天 |
| 8 | 设备信息（含阶段 0 前补拍第 8/9 页基线 + 复现 0.5 天） | 1–1.5 天 |
| 9 | 设置 + 公共弹窗收尾 | 0.5–1 天 |
| **合计** | 10 个 commit | **8.5–13 人天**（v1.0 为 7–10 天） |

建议顺序：阶段 0 → 第 1 页（定调）→ 第 2 → 3 → 4 → 5 → 6 → 7 → 8 → 9；若想先小后大，可把第 7 页或第 2 页提前做小试点，但阶段 0 不可跳过。每页一个 commit，消息 `style(ui): 美化<页面名>页面（不改业务逻辑）`；只 `git add` 本页文件，工作区业务改动（`app_communication.*`、`aui_select_*dialog.cpp`、`global_settings.json` 等）不得混入。

---

## 7. 主要风险与对策

| 风险 | 等级 | 对策 |
| --- | --- | --- |
| 实时切主题后图表/HTML/内联色仍是旧色（S1） | 高 | 阶段 0 加 `themeChanged` 通知；各页回调重设 `QPen/QColor/HTML`；`BuiCustomPlot::applyThemeTokens()`；每页「不重启切主题」截图 |
| 公共 QSS 挂错控件导致标题栏 QSS 刷新失效（S2） | 高 | `bui_common.qss` 只挂 `BuiToolPage`（未登记 QSS）；主窗体已登记 `bui_title_bar.qss` 不再 load；`loadStyleFile` 单值映射写入实施记录 |
| 删 `AuiPageCalibration *` 等裸选择器后文字变默认黑/低对比 | 中 | 先补根节点 `AuiPageCalibration { color:@fg@ }` 与显式规则再删 `*`；逐控件截图 |
| 动态属性切换后样式不重算 | 中 | 运行期改属性后 `unpolish()+polish()`（现有 motor/status_bar 写法）；只在状态变化时调用 |
| 美化拖慢实时刷新（S12） | 中 | 刷新槽内不做样式/令牌/repolish；颜色缓存成员；性能对比验收 |
| `applyThemeTokens()` 改动波及 base_ui 其它图表 | 中 | helper 只改轴/网格/图例/字体，不改数据接口；`bui_base_color.h` 不动；第 1 页试点先验 |
| 第 8/9 页基线缺失 / 异常退出未证实 | 中 | 阶段 0 前按 §5.4 补拍；若确为崩溃只留证据、单列问题，不在美化 commit 内修 |
| `*-tint` 透明度 16%/12% 全局影响 | 低 | 现仅 `success-tint` 1 处在用、其余 3 个未用；改后全页截图核对 |
| 与工作区未提交业务改动混淆 | 中 | 每页只 `git add` 本页 UI 文件；`git status` 复核；不 stash、不重置用户改动 |
| 回滚 | — | 每页独立 commit，`git revert <hash>` 回退单页；阶段 0 令牌只增不删 |

---

## 8. 结论与建议执行顺序

1. **先冻结 v1.1**：本文 S1–S12 已逐条写入方案 v1.1（文首 R1–R12 + 对应章节）；请确认方案 §9 的 6 个待确认项，重点是新增的 3 项 UI 基础设施改动（`themeChanged` 通知、`BuiCustomPlot::applyThemeTokens()`、`bui_common.qss` 挂 `BuiToolPage`）。
2. **补第 8/9 页基线并复现**（0.5 天）：按 §5.4 五步执行，截图归档，更新 §2.1；不要沿用 v1.0 “异常退出”的说法。
3. **阶段 0**（1.5–2.5 天）：56 令牌 + `themeChanged` + `applyThemeTokens()` + `bui_common.qss` + 外壳；用第 5 页 `page_data_modify` 的 `btnType` 验证「全局默认 + 页面覆盖」优先级；跑一次 G1–G7 基线。
4. **第 1 页曲线校准试点**（1–1.5 天）：验证三卡布局、主/次按钮、状态胶囊、图表令牌 + 不重启切主题 + 性能；通过后再按 2→9 推进。
5. 每页完成即归档截图、勾选 §7 验收清单、单独 commit；阶段 0 与每页的改动范围严格按 §1.2 的允许/不允许边界执行。

---

## 附录 A 关键证据位置

| 主题 | 证据 |
| --- | --- |
| 调色板 / 令牌 | `code/ui/base_ui/style_cfg/bui_style_file.cpp`（`s_darkPalette` / `s_lightPalette` 45×2，`:1-135` 附近）；`resolveTokens` `:482` |
| 样式加载（单值映射） | `bui_style_file.cpp:237-242`（`loadStyleFile` + `m_stylefileNames.insert`）；`refreshStyleFile` `:276-300` |
| 主题实时切换 | `bui_style_file.cpp:393-404`（`setTheme`）、`:523-548`（`initFromSettings` 订阅 `signalSettingsChanged`） |
| 主窗体已登记标题栏 QSS | `code/ui/aui_mainwindow.cpp:214` |
| centralWidget 未登记 QSS | `code/ui/base_ui/tool_bar/bui_tool_page.cpp:66`（`parent->setCentralWidget(this)`） |
| 页面构造 / 挂载 | `code/ui/app_ui/page/aui_page.cpp:78-126`（9 个 `addPage`；`:106-114` 注释的 scope 页；`:118` 设备信息；`:123-126` 设置带 `deleteWhenHidden=true`）；`bui_tool_page.cpp:97-124`、`:152-160` |
| 动态属性 repolish 现有写法 | `aui_page_motor_control.cpp:3821-3826`、`:3896-3897`；`aui_status_bar.cpp:152-157`；`aui_page_test.cpp:1184-1191`；`aui_page_calibration.cpp:2541-2546` |
| 图表 / 轴 / 网格 | 页面曲线：`aui_page_calibration.cpp:965-985`、`aui_page_test.cpp:372-377`、`:597`、`aui_page_image.cpp:492`、`aui_page_database_info.cpp:1047/1051/1063`；轴/刻度/网格：`base_ui/plot/bui_custom_plot_style.cpp`；默认色表：`bui_base_color.h`、`bui_custom_plot.cpp:193/455` |
| 设备信息页 | `code/ui/app_ui/page/page_device_info/aui_device_info.cpp`（`showEvent`、`initData`、`:477-720` HTML/QColor 23 处）；`aui_page_device_info.qss`（311 行） |
| 登录页 | `aui_page_user_login.cpp:127`（修改密码对话框）、`:187` / `:1195`（密码提示 label）、`:1118`（注册对话框）、`m_statusLabel` 32 处 `setText` + `updateStateColor`；`aui_page_user_login.qss:223/234-262` |
| 状态栏状态色 | `code/ui/meteral/qss/aui/status_bar/aui_status_bar.qss`（`QLabel[stateColor="ok|err|warn|info|default"]`） |
| 弹窗阴影 | `bui_message_box.cpp:231`（`BuiShadowEffect`）、`bui_dialog.cpp:76`（`QGraphicsDropShadowEffect` 构造）；`bui_shadow_effect.h` |
| 日志证据 | `bin/logs/LOG_20261224-100029.17368.log`（10:00–10:26，QSS/页面采集）、`LOG_20261224-103046.16268.log`（10:30–10:43，停留在 curve 页，`QSqlQuery::exec: database not open` 循环） |
| 资源清单 | `code/ui/meteral/meteral.qrc`（qss 条目 40 个）；`code/ui/meteral/qss/**` |

---

## 附录 B 复算口径与数据

- **QSS 统计**：`Get-ChildItem code/ui/meteral/qss -Recurse -Filter *.qss`；行数用 `wc -l` 口径（`\n` 计数）或 `Get-Content | Measure-Object -Line`（非空行）；令牌正则 `@([A-Za-z][A-Za-z0-9_-]*)@`；字面量色 `#[0-9a-fA-F]{6,8}\b`；字号 `font-size\s*:\s*([^;]+);`。
- **全量 / 在用 / 遗留**：40 文件 5430 行 1114 令牌 141 字号（13 种）；在用 34 文件 4873 行 1027 令牌 122 字号（13 种）；遗留 6 文件 557 行 87 令牌 19 字号（4 种）。
- **硬编码色**：`code/ui/**/*.cpp,*.h`（排除 `meteral/`）正则 `#[0-9a-fA-F]{6}\b` + `QColor\s*\(`：221 处 / 14 文件；页面相关 6 文件 51 处（device_info 23、database_info 10、database 8、test 8、image 1、database_report 1）；基础层 8 文件 170 处（`bui_style_file.cpp` 83、`bui_base_color.h` 40、`bui_device_schematic_p1.cpp` 28、`bui_custom_plot.cpp` 13、`bui_custom_plot_view.cpp` 2、`bui_shadow_effect.cpp` 2、`bui_dialog.cpp` 1、`bui_custom_plot_style.cpp` 1）。
- **对比度**：WCAG 2.1 相对亮度公式；与方案主表逐项复算一致（F8）；额外复算：`success-text #1B7F35` 于 `#ECEFF2` 4.40 → `#197A33` 于 `bg-base / bg-panel / bg-elevated` = 4.70 / 5.14 / 5.42；`#2A74C2` 白字 4.80；`#4593E4` 于 `bg-elevated #242931` 4.56、于 `bg-panel #1C2026` 5.10；`#2568B0` 于 white / panel / base = 5.70 / 5.40 / 4.94；图表浅色 6 色于 bg-elevated = 4.23 / 3.74 / 3.14 / 5.31 / 3.37 / 5.24，深色 6 色于 bg-elevated = 4.56 / 7.85 / 7.36 / 5.37 / 5.41 / 5.15。
- **Qt QSS 能力**：`Qt6Gui.dll` 存在 `letter-spacing` / `outline` / `font-weight` 字符串，无 `box-shadow`；现有 QSS 中 `letter-spacing` 13 处（test / calibration）；`font-weight: 600` 已在 QSS 使用。

---

> 本分析的全部修订已同步到方案 v1.1；后续若实施中发现新的现状（特别是第 8/9 页基线补拍结果），在方案 §5 对应页「实施记录」与本文附录追加即可。