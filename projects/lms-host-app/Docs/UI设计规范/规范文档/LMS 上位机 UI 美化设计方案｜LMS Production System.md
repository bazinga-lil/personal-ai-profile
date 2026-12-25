# LMS 上位机 UI 美化设计方案｜LMS Production System

> 适用范围：`LMS_Production_System`（Qt 6.11.1 / C++17 / CMake / QSS 令牌化双主题样式系统）
> 风格基准：**LDS 上位机 v1.3.1 的「工业风 · 令牌化」视觉体系**——同一套令牌（名 + 值）、同一套组件形态、同一套字体字号与圆角阶；LDS 有对应页面的，逐页照 LDS 对应页的 QSS 复刻；LMS 独有页面（图像显示、更改数据）按同一语言补齐
> 硬约束：只改 UI 层（QSS / 令牌 / 控件样式、字体、间距、圆角、布局常数与纯展示文案），**不改业务逻辑、不改信号槽与交互流程、不改数据结构、不引入新依赖**
> 状态：**v2.2（2026-12-25）——在 v2.1 基础上补 §2.9「视觉源稿统一约束」并完成 9 份 HTML 源稿统一整改**；v2.0 重写版取代 v1.1，v1.1 的 LG 方法论路线不再执行
> 代码基线：`faeture/LZL-重构UI` @ `db0e77b`（2026-12-24 14:04）。该分支已含 v1.1 路线的阶段 0 与第 1–7 页提交（`348d831`、`057296b`、`ab8e8e4`、`0c4328a`、`afc8326`、`9cfa8cf`、`6984ab4`、`db0e77b`）；工作区另有未提交改动（`aui_select_*dialog.cpp`、`aui_status_bar.*`、`app_communication.*`、`global_settings.json` 等，含业务改动与 UI 侧残留）→ 这些已落地样式均已列入本方案 §3、§5 的「回正」对象
> 参考基线：LDS v1.3.1 @ `56d7c65`（detached HEAD；登录页最新重构 `528a109`，2026-11-02）
> 配套文档：《LMS 上位机 UI 美化设计方案 可行性分析》v1.0 对应 v1.1，作历史归档；其中仍有效的技术结论（主题切换边界、QSS 落点、Qt 6 属性限制）已并入 §3.4 / §7 / §8
> 编制日期：2026-12-24

---

## 修订记录

### v2.2（2026-12-25）· 视觉源稿统一整改

**为什么补**：对 8 份已归档 HTML 源稿做统一性审查，统一骨架成立（同 43 令牌 dark 子集、同 38 标题栏 / 96 主导航 / 16 内边距 / 44 页头横条 / 392 右栏 / 60 底栏 / 24 状态栏、同 8px 圆角卡片、同语义色、两档尺寸 + 标注 + 状态演示），但存在三类偏差：**P0** ① 8 份稿合计 25 种字号、<12px 约 180 处；② UI 本体硬编码非令牌色每稿 13–24 处（合计约 136 处）；③ 次要文字 `#7C8794` 对比度 4.48:1 偏低；**P1** 输入框高 29/30/31/36、下拉 29/30/31、输入字号 12.5/13.5/14、pill 22/24、page gap 10/12、spec gap 12/16/18、seg 控件 29/31 不统一；**缺口** 缺「用户登录」页源稿。

**v2.2 做法**：新增 §2.9 视觉源稿统一约束；8 份源稿按约束整改（字号归并 12 档白名单、UI 硬编码色改令牌 + 5 个派生状态变量、控件高度统一 32px、间距 12 / 18px、对比度改 `fg2`）；补写第 9 份 `用户登录界面重设计.html`（4 态演示）；Edge 无头 + CDP 两档审计 9 份 `minFont=12`、零文字裁切；20 张截图归档 `视觉稿/全页重设计_20261225/`。Qt 侧不改：工作量口径与可行性结论沿用 v2.1 / 可行性分析 v2.0（8.5–13 人天）。

| v2.2 变更点 | 位置 |
| --- | --- |
| 新增 §2.9 视觉源稿统一约束（字号 12 档白名单 / 5 个派生状态变量 / 控件 32px / 间距 / 对比度） | §2.9 |
| 8 份 HTML 源稿按 §2.9 整改（字号、令牌色、控件参数、间距） | `../HTML源稿/` |
| 新增第 9 份源稿 `用户登录界面重设计.html`（未登录 / 已填表 / 登录失败 / 已登录 4 态） | `../HTML源稿/`、`../视觉稿/全页重设计_20261225/` |

### v2.1（2026-12-24）· 按键按下反馈补充

**为什么补**：实测反馈「按键按下要有显示反应，有的按键按下不知道」。核查（LMS `db0e77b` / LDS `56d7c65` 源码）确认不是个别样式，而是三类系统性缺口：

1. **LDS 基准自身就没把「按下」当独立状态**：电机页使能三态 `:pressed` 色值 = 常态色值；登录页 `#logoutButton:pressed` = `@error@`（= 常态）；标题栏关闭按钮 hover / pressed 同为 `@close-hover@`；侧栏 `bui_tool_button.qss`、图表工具条 `bui_custom_plot_view_toolbar.qss` 无 `:pressed`。v2.0 逐值照搬会把「按下没反应」原样带进 LMS。
2. **LMS v1.1 按页面选择器写出的按钮缺 `:pressed`**：41 个 QSS 只有 15 个写过 `:pressed`（36 条规则），`bui_custom_plot_view_toolbar` / `bui_settings_item` / `bui_settings_widget` / `bui_info_list_item` / `bui_tool_bar` 为 0；`page_motor_control.qss` 的方向 / 回零 / 复位 / 舵机微调按钮用 `[objectName*="..."]` 属性选择器（特异性高于页面通用的 `AuiPageMotorControl QPushButton:pressed`），没有同前缀 `:pressed`，按下无变化；数据库头部类别导航、数据库详情预览 / 导出按钮、报告弹窗 `startButton/returnButton`、`ImageCtrlDailog QRadioButton`、`AuiPageDataModify QRadioButton`、设备信息 `.cancelBtn` 同样缺 pressed。
3. **校准页 `#buttonMotorEN` 用 widget 级 `setStyleSheet` 上三态色**（`aui_page_calibration.cpp:2544-2573` 的 `ERROR_STYLE / WARNING_STYLE / ENABLED_STYLE`）：widget 级样式表优先级高于全局 QSS，`:hover` / `:pressed` 全部失效——按下去完全没反应。

**v2.1 做法**：新增 §2.8「按键按下反馈规范」（原则 P1–P6 + 24 类按钮 / 可点控件 pressed 值表），并在 §4.2 / §4.3 / §4.4 / §5 逐页补 pressed 落点、§7.1 补 pressed 截图、§7.2 加门禁 G9 / G10、§7.3 补运行期核对、§8 补风险、§9 补待确认。**不新增令牌**：按下色全部复用现有 43 个令牌（`@accent-pressed@`、`@selection@`、`@*-bg@` 等）。**§9 全部 8 项已确认（2026-12-24）：第 8 条按 §2.8 在 LDS 之上统一增强，第 1–7 项按推荐拍板。**

| v2.1 变更点 | 位置 |
| --- | --- |
| 新增 §2.8 按键按下反馈规范（P1–P6 + 24 类可点控件 pressed 值表） | §2.8 |
| `bui_common.qss` 四类按钮 pressed + 1px 下沉；复选框 / 单选框 / 下拉箭头 / 表头按下态 | §4.2 |
| 标题栏窗口按钮 / 关闭按钮 / 侧栏 `BuiToolButton` pressed 值（修正 LDS 按下同色） | §4.3 |
| 弹窗 / 图表工具条 / 设置项 / 信息列表的 pressed 值 | §4.4、§5 第 9 页 |
| 第 1–8 页逐页 pressed 落点（含 motor 属性选择器、数据库导航 / 导出 / 报告、登录页、设备信息） | §5 |
| 禁用状态按钮内联 `setStyleSheet`（改动态属性 + QSS）；加 G9 / G10 门禁与 pressed 截图 | §1.2、§7.1–7.3、§8、§9 |
| 工作量：0R 1.5–2 → 2–2.5 天，合计 7.5–12 → 8–12.5 人天 | §0、§6 |

### v2.0（2026-12-24）· 重写

**为什么重写**：v1.1 只取了 LDS 的**调色板**，方法体系用的是 LG（五级字号阶梯、对比度门禁、「每页唯一主按钮」、去实底横幅、统一 4px 圆角 / 32px 控件 / bg-elevated 卡片）。按 v1.1 落地的阶段 0 与第 1–7 页（`348d831`…`db0e77b`）实际观感多数是「现代扁平卡片」，已明显偏离 LDS 的「工业风 · 令牌化」：型号名横幅从 LDS 的 26px 实底大横幅变成了浅底左色条卡片；连接状态从 20px 块变成 13px 胶囊；启动/停止从同为 accent 实底变成「主 + 描边次」32px 小按钮；分组标题统一成 16px/600；数据字号整体变小；圆角、字重、控件高度全部走 LG 五级体系。**v2.0 以 LDS 源码为唯一风格基准重写**：回到「同一套令牌 + 同一套组件形态 + 同一套字体字号圆角」。

| 项 | v1.1（已废弃） | v2.0（本版） |
| --- | --- | --- |
| 风格基准 | LDS 配色 + LG 方法（五级字号、对比度门禁、现代扁平组件） | **LDS 全套视觉体系**：令牌 33 个原样照搬 + 组件形态 / 字号 / 字体 / 圆角 / 状态色用法逐项照 LDS QSS |
| 令牌 | 45 → 56 个（保留全部旧名，新增 `hover-row` `chart-*` `*-text` 4 个） | 收敛为 **LDS 33 个（含 4 图标）+ LMS 10 个扩展 = 43 个**：旧名批量改名/删除（§4.1） |
| 按钮 | 默认 secondary（`bg-elevated` + 边框）、32px、4px 圆角；每页最多 1 个主按钮 | **默认即 LDS 主按钮**：`accent` 实底 + 1px `accent` 边、padding 8px 16px、圆角 6px、14px；`btnType="secondary"` 为描边次按钮（4px）；同页允许多个 accent 按钮（LDS 就是这样：启动/停止/电机/选择型号同为 accent） |
| 型号名横幅 | 浅底 + 左侧 3px 色条 + 16px/600 `fg` | **恢复 LDS 实底横幅**：`accent` / `success` 实底 + 26px/700 + `letter-spacing:1px` + 圆角 10px + `min-height 42–44px` 居中（校准页 / 测试页 / 登录卡片 / 数据库详情照 LDS 各自对应页） |
| 连接 / 状态 | 13px 胶囊（淡底 + 语义字 + 语义边） | 连接块 **20px**（10px 圆角；校准页 `success-bg/error-bg` 淡底描边，测试页实底、`border-radius:8px`，逐页照 LDS）；拟合状态条 22px/600 圆角 4px、`min-height 42px` |
| 卡片 / 分组 | `bg-elevated` + 1px border + 8px，标题 16px/600，无 QGroupBox 标题样式 | LDS 三层：`QGroupBox` = `bg-panel` + 1px `border` + 6px + `padding:15px`，标题 14px bold；模块容器 `bg-panel` / `bg-elevated` + 8px；统计瓦片 `bg-input` + 1px `border` + 8px；图表容器 `bg-panel` + 1px `border` + 8px + `padding:10px` |
| 字体 | Microsoft YaHei UI / Bahnschrift / Cascadia Mono | **LDS 三栈**：中文/UI `"Microsoft YaHei", "Segoe UI", sans-serif`；数据/标签 `"Consolas", "Microsoft YaHei Mono", "Monaco", monospace`（仅 ASCII/数字，`letter-spacing:1–2px`）；数值 `"Roboto", "Microsoft YaHei UI", sans-serif` |
| 字号 | LG 五级 12–28px（含 Bahnschrift 数字三级） | LDS 实测档位：**26/22/20/18/16/14/13/12/11px**（必要时 15/17/24/28px，与 LDS 同场景）；删 `pt` 单位 |
| 圆角 | 0 / 4 / 8 + 胶囊 | LDS 实际阶梯：**0 / 4 / 5 / 6 / 8 / 10 / 22px**（按组件取值见 §2.5） |
| 分类色 | `cat-calib/cat-module/cat-test` 保留为色条 / 徽标 | **删除分类色**；数据库类别按钮照 LDS `aui_page_database.qss`：透明底 + `fg-secondary`，hover `fg` + 左 10px `accent`，checked `bg-hover` + 左 10px `accent` |
| 状态色 | 四态（含 `info` 仪表青）+ `glow` | **三态**：`success / warning / error`；删除 `info` / `glow` / `*-tint` 旧名，信息与强调统一用 `accent` |
| 对比度 | WCAG 门禁 + AA 例外登记 | 保留 3 个 `*-text` 浅色可读性扩展（深色 = 同名语义色，浅色加深），作为底线要求而非门禁体系 |
| 已落地 8 个 commit | — | 视为「待回正」：**保留**基础设施（`addThemeListener`、`applyThemeTokens`、`bui_common.qss` 落点）与布局改善（空态、列宽、边距、数据区不裁切），**视觉层按本方案改回 LDS** |

> 说明：v1.1 路线实施与本文档编制并行发生（14:00–14:04 连续提交第 4–7 页，编制完成时最新为 `db0e77b`）。本方案对「已落地」的描述以编制时 `git log` 为准；**无论 v1.1 后续把哪个页面做完，都统一按 §5 对应页回正**，页序与工作量不受影响。

---

## 0. 摘要

**结论：LMS 不缺色板，缺的是「LDS 那套组件形态 + 字体字号 + 圆角」的同风格复刻。**

- LMS 与 LDS 代码同源、令牌机制相同、色值大半同值；v1.1 用 LG 方法论「改良」出来的现代扁平样式，恰恰是与 LDS 风格相差最远的部分（§3）。
- v2.0 / v2.1 分三步（共 10 个 commit，**8–12.5 人天**；含 v2.1 按键按下反馈补齐）：
  1. **阶段 0R｜令牌与公共样式回正**：令牌收敛到 LDS 33 + 10 扩展 = 43 个；重写 `bui_common.qss` 为 LDS 默认（主按钮 accent、输入 14px / `bg-input` / 4px、表格 `bg-panel` / 13px / radius 6）；外壳（标题栏 / 侧栏 / 状态栏）、弹窗 / 菜单 / 输入框 / 图表预览照 LDS 值。
  2. **第 1R–4R 页｜已落地页回正**：曲线校准、图像显示、精度测试、数据库按 LDS 对应页恢复实底横幅、20px 连接块、LDS 字号 / 字体 / 圆角 / 按钮；保留空态、布局与图表主题刷新设施。
  3. **第 5R–7R 页｜已落地页回正 + 第 8–9 页｜未动页按 LDS 做**：更改数据、电机控制、用户登录按 LDS 对应页回正；设备信息、设置按 LDS 重做（+ 公共弹窗收尾）。

- **v2.1 补充｜按键按下反馈**：所有可点按钮（主 / 次 / ghost / danger / 语义实底 / 淡底三态 / 侧栏 / 标题栏 / 图表工具条 / 分段 / 复选框）必须有肉眼可辨的 `:pressed` 反馈（§2.8，原则 P1–P6）；LDS 自身「按下同色」的按钮（使能三态、`#logoutButton`、关闭按钮、侧栏、工具条）按 §2.8 统一增强；`#buttonMotorEN` 等状态按钮禁用 widget 级 `setStyleSheet`，改用动态属性 + QSS（否则 `:hover/:pressed` 永久失效）。

| 阶段 | 页面 | LDS 基准 | 预估 |
| --- | --- | --- | --- |
| 0R | 令牌收敛 + 公共 QSS + 外壳 + 弹窗 / 图表控件 + 按下反馈（§2.8） | `bui_style_file.cpp`、`page_data_modify.qss`、`aui_page_calibration/test/motor_control`、`bui/title_bar`、`bui/tool_bar`、`bui/message`、`aui/status_bar`、`bui/plot` | 2–2.5 天 |
| 1R | 曲线校准 `AuiPageCalibration` | `aui/page/page_calibration/aui_page_calibration.qss` | 0.5–1 天 |
| 2R | 图像显示 `AuiPageImage` | `aui/page/page_image/aui_page_image.qss`（LDS 已登记未加载，作风格参考） | 0.5 天 |
| 3R | 精度测试 `AuiPageTest` | `aui/page/page_accuracy_test/aui_page_test.qss` + `aui_page_test_table.qss` | 0.5–1 天 |
| 4R | 数据库 `AuiPageDatabase` | `aui/page/page_database/*.qss`（5 个文件） | 0.5–1 天 |
| 5R | 更改数据 `AuiPageDataModify` | `aui/page/page_data_modify/page_data_modify.qss` | 0.5–1 天 |
| 6R | 电机控制 `AuiPageMotorControl` | `aui/page/page_motor_control/aui_page_motor_control.qss` | 1 天 |
| 7R | 用户登录 `AuiPageUserLogin` | `aui/page/page_user_login/aui_page_user_login.qss`（LDS 最新版） | 0.5 天 |
| 8 | 设备信息 `AuiPageDeviceInfo` | `aui/page/page_device_info/aui_page_device_info.qss` | 1–1.5 天（含补基线） |
| 9 | 设置 `AuiPageGlobalSettings` + 公共弹窗收尾 | `bui/settings/*.qss` + `bui/message/*.qss` | 0.5–1 天 |
| 合计 | | | **8–12.5 人天** |

---

## 1. 目标与约束

### 1.1 设计目标（LDS 同风格）

1. **同一套令牌**：全界面只用 §2.2 + §4.1 的 43 个令牌，名字、色值与 LDS 一致（扩展令牌单独列出，不混入基础集）。
2. **同一套组件形态**：按钮、输入、分组、表格、弹窗、状态块、登录页的圆角 / 字号 / 字重 / 内边距 / 状态规则逐项照 LDS（§2.3、§4）。
3. **同一套字体字号**：微软雅黑 UI + Consolas 数据（`letter-spacing:1–2px`）+ Roboto 数值；字号走 LDS 实测档位（§2.4），不再走 LG 五级阶梯。
4. **同一套用色习惯**：钢青蓝 `accent` = 主操作 / 强调 / 当前页 / 选中条；成功绿 = 已连接 / 已使能 / 合格 / 数据读数；警告琥珀 = 未就绪 / 相对运动 / 过渡；错误红 = 断开 / 报警 / 不合格；**没有** `info` / `glow` / 分类色。
5. **保留 LDS 的标志性元素**：实底型号名横幅（26px/700、10px 圆角）、20px 连接块、22px 状态条、QGroupBox 面板、淡底+描边三态按钮、Consolas 数据标签——这些是 LDS 的「工业终端」观感来源，**不再以「降噪」为由去掉**。
6. **可读、不拖慢、只改 UI**：双主题（dark / light）下文字可读（§3.4 的 `*-text` 扩展）；不在 20Hz 刷新槽内做样式/取色/repolish；不改业务逻辑、信号槽、数据结构与依赖。

### 1.2 允许改 / 不允许改

| 类别 | 允许改（UI 层） | 不允许改 |
| --- | --- | --- |
| QSS | `code/ui/meteral/qss/**/*.qss` 全部可改（含 v1.1 新加的 `bui/common/bui_common.qss`）；合并选择器、删除 v1.1 自建规则（`role` / `btnSize` 死规则） | 不改 `objectName` 里的业务对象名；不删控件 |
| 令牌 | `code/ui/base_ui/style_cfg/bui_style_file.cpp` 的 `s_darkPalette / s_lightPalette`：按 §4.1 改名 / 删除 / 调整值 / 新增 LDS 图标令牌；保留 Stage 0 已加的 `addThemeListener` / `notifyThemeChanged` | 不改 `resolveTokens` / `loadStyleFile` 原有语义与 `refreshStyleFile` 链路；不新增通知机制（复用现有） |
| UI 控件代码 | `code/ui/app_ui/**`、`code/ui/base_ui/**` 中仅限：颜色（`QColor`/`QPen`/`QBrush`）、字体、尺寸 / 间距 / 圆角 / 拉伸常数、`btnType` / `stateColor` / `isEnabled` / `isReady` / `motorState` 等动态属性、纯展示文案与空态 `QLabel`、新增纯展示容器（如 `#loginCard`）；复用现有 `BuiCustomPlot::applyThemeTokens()`（Stage 0 已加，`bui_custom_plot.cpp:929`） | **不改** `code/app/**`、`code/drv/**`、`code/cfg/**`、`code/lib/**`；不改信号槽连接、业务判断、数据结构、数据库与通信；不改 `code/app/main.cpp`；**不得用 widget 级 `setStyleSheet` 给按钮 / 状态控件上色**（优先级高于全局 QSS，会屏蔽 `:hover/:pressed`；状态色改用动态属性 + `unpolish/polish`，纯展示 `QLabel` 例外，§2.8 P5） |
| 布局 | 允许页内新增仅作展示的容器、调整控件父子归属、`stretch` / `setSpacing` / `setContentsMargins` / 列宽上下限等常数与纯展示文案；**优先复用现有容器 objectName**，确需新增容器时在「实施记录」写明新增容器与父级 | **不删控件 / 功能按钮**、不改交互流程、不改变页面入口位置 |
| 运行期属性 | 动态属性赋值变化后必须 `style()->unpolish(q)` + `style()->polish(q)`（现有写法：`aui_page_motor_control.cpp`、`aui_status_bar.cpp`）；仅状态变化时触发 | 不在 20Hz 刷新槽内 `setStyleSheet` / `resolveTokens` / repolish |
| 依赖 | 无 | 不新增第三方库、不改 CMake 依赖 |

> ⚠️ 工作区（2026-12-24 14:05）有未提交改动（`app_communication.*`、`aui_select_*dialog.cpp`、`aui_status_bar.*`、`global_settings.json`、`bin/config/settings/sync_id.ini` 等，含业务改动与 UI 侧未提交改动）。**每个 commit 只 `git add` 本页 / 本阶段 UI 文件**，不得混入业务改动；不要 `git stash` / 还原用户改动。

### 1.3 验收口径（每页）

1. `cmake --build build-qt -j 16` 0 错；运行 `bin/LMS_Production_System.exe` 无新增启动报错。
2. 实际查看该页**深色 + 浅色**两套主题的真实界面截图（2560×1600 @125% DPI），不只凭编译通过 / 进程存活。
3. 该页主要状态逐一截图：默认 / hover / 选中 / 禁用 / 已连接或未连接 / 空态 / 弹窗（按页面适用项）。
4. **LDS 对照**：打开云主机 / 同机 LDS 上位机对应页（或直接对照 LDS 对应 QSS 的关键数值），同主题同尺寸并排截图 — 令牌色、组件形态（横幅 / 连接块 / 按钮 / 分组 / 表格 / 圆角）、字号档位与 LDS 一致；**不出现「浅底左色条卡片代替实底横幅」「13px 胶囊代替 20px 连接块」「全站 4px + 32px」等 v1.1 残留**。
5. **不重启切换深浅主题**：在存在图表 / HTML / 内联 `QColor` 的页面，从设置切换主题后图表 / 文字 / 状态块颜色同步刷新；再重启复核一次（排除只靠重启生效）。
6. **性能回归**：改动页的周期刷新（曲线 / 精度测试页 20Hz）间隔与 CPU 占用对比改动前无明显劣化；刷新槽内无 `setStyleSheet` / `resolveTokens` / repolish。
7. 按 §7 验收清单逐条勾选，截图归档 `视觉稿/验收/<页面>_<日期>/`。
8. 每页一个 commit，message：`style(ui): <页面名>页面对齐 LDS 风格（不改业务逻辑）`；回正页写 `style(ui): <页面名>页面回正为 LDS 风格`。
9. **按键反馈**：该页每个可见可点按钮在「常态 → hover → 按住 pressed → 松开」下都有可辨变化（§2.8）；重点按钮按住截图归档，**不允许任何按钮「按下无反应」**。

---

## 2. LDS 风格基准（唯一风格来源）

> 本节引用的文件均位于 `D:\Mine_File\Work\QT_Project\LDS_Production_System\code\ui\` 下（LDS v1.3.1 @ `56d7c65`）。数值为逐文件实测；LDS 自身同类控件在个别页之间不一致时，**逐页照 LMS 对应页的 LDS QSS**，不强行统一。

### 2.0 LMS 页面 ↔ LDS 基准文件

| LMS 页面 | LDS 基准文件 | LDS 中的状态 |
| --- | --- | --- |
| 曲线校准 `AuiPageCalibration` | `meteral/qss/aui/page/page_calibration/aui_page_calibration.qss` | 在用（548 行，2026-09-29 最新打磨） |
| 图像显示 `AuiPageImage` | `meteral/qss/aui/page/page_image/aui_page_image.qss` | 已登记 qrc、当前未被页面加载（128 行）——作风格参考 |
| 精度测试 `AuiPageTest` | `meteral/qss/aui/page/page_accuracy_test/aui_page_test.qss` + `aui_page_test_table.qss` | 在用（449 + 112 行） |
| 数据库 `AuiPageDatabase` | `meteral/qss/aui/page/page_database/aui_page_database.qss`（+ `head / view / info / report`） | 在用（163 + 253 + 86 + 84 + 84 行） |
| 更改数据 `AuiPageDataModify` | `meteral/qss/aui/page/page_data_modify/page_data_modify.qss` | 已登记 qrc、当前未被加载（210 行）——同时是 LDS 通用控件规范样板（标签 14px / 输入 14px 4px / 按钮 4px / 表格 13px radius 6） |
| 电机控制 `AuiPageMotorControl` | `meteral/qss/aui/page/page_motor_control/aui_page_motor_control.qss` | 在用（247 行） |
| 用户登录 `AuiPageUserLogin` | `meteral/qss/aui/page/page_user_login/aui_page_user_login.qss` | 在用（261 行，2026-11-02 最新重构） |
| 设备信息 `AuiPageDeviceInfo` | `meteral/qss/aui/page/page_device_info/aui_page_device_info.qss` | 在用（314 行） |
| 设置 `AuiPageGlobalSettings` | `meteral/qss/bui/settings/*.qss`（5 个文件 217 行） | 在用 |
| 公共 / 外壳 | `meteral/qss/bui/title_bar/`、`tool_bar/`、`aui/status_bar/`、`bui/message/`、`bui/plot/`、`bui/file/`、`bui/info_list/`、`aui/dialog/select_model_dialog.qss` | 在用 |

### 2.1 LDS 视觉语言一句话

**板岩金属灰三层底（`#14171B / #1C2026 / #242931`）+ 钢青蓝 `#2F81D6` 强调 + 工业终端绿 `#34B364` 数据 + 语义色淡底描边块 + 实底型号横幅 + 微软雅黑 / Consolas + 4/6/8/10/22 圆角。** LDS 源码注释自称「工业风 · 令牌化」。

### 2.2 LDS 令牌清单（33 个，LMS 原样照搬）

#### 深色（默认，dark）

| 分组 | 令牌 | 色值 |
| --- | --- | --- |
| 背景 | `@bg-base@` | `#14171B` |
| | `@bg-panel@` | `#1C2026` |
| | `@bg-elevated@` | `#242931` |
| | `@bg-input@` | `#101317` |
| | `@bg-titlebar@` | `#101318` |
| | `@bg-hover@` | `#2A3038` |
| 边框 | `@border@` | `#2E353E` |
| | `@border-strong@` | `#3E4650` |
| 文本 | `@fg@` | `#E8EBEF` |
| | `@fg-secondary@` | `#9AA4AF` |
| | `@fg-disabled@` | `#626B76` |
| | `@fg-inverse@` | `#14171B` |
| 强调 | `@accent@` | `#2F81D6` |
| | `@accent-hover@` | `#4593E4` |
| | `@accent-pressed@` | `#2668AE` |
| | `@accent-fg@` | `#FFFFFF` |
| 表格 / 滚动 | `@selection@` | `rgba(47,129,214,0.32)` |
| | `@hover-row@` | `rgba(255,255,255,0.045)` |
| | `@grid-line@` | `#262C34` |
| | `@scrollbar@` | `#333A44` |
| | `@scrollbar-hover@` | `#414A56` |
| 状态 | `@success@` | `#34B364` |
| | `@warning@` | `#D9A036` |
| | `@warning-fg@` | `#14171B` |
| | `@error@` | `#F0564E` |
| | `@success-bg@` | `rgba(52,179,100,0.16)` |
| | `@warning-bg@` | `rgba(217,160,54,0.16)` |
| | `@error-bg@` | `rgba(240,86,78,0.16)` |
| 窗口 | `@close-hover@` | `#E81123` |
| 图标 | `@icon-arrow-up@` | `url(:/icon/SiExpandLessDuotoneWhite.png)` |
| | `@icon-arrow-down@` | `url(:/icon/SiExpandMoreDuotoneWhite.png)` |
| | `@icon-expand-right@` | `url(:/icon/LetsIconsExpandRightWhite.png)` |
| | `@icon-expand-more@` | `url(:/icon/MaterialSymbolsExpandMoreWhite.png)` |

#### 浅色（light）

| 分组 | 令牌 | 色值 |
| --- | --- | --- |
| 背景 | `@bg-base@` `@bg-panel@` `@bg-elevated@` `@bg-input@` `@bg-titlebar@` `@bg-hover@` | `#ECEFF2` `#F7F9FB` `#FFFFFF` `#FFFFFF` `#DEE4EA` `#E4E9EE` |
| 边框 | `@border@` `@border-strong@` | `#CBD4DC` `#AEB9C4` |
| 文本 | `@fg@` `@fg-secondary@` `@fg-disabled@` `@fg-inverse@` | `#1F2733` `#57606A` `#9AA3AC` `#FFFFFF` |
| 强调 | `@accent@` `@accent-hover@` `@accent-pressed@` `@accent-fg@` | `#2E7DD1` `#3D8EE0` `#2568B0` `#FFFFFF` |
| 表格 / 滚动 | `@selection@` `@hover-row@` `@grid-line@` `@scrollbar@` `@scrollbar-hover@` | `rgba(46,125,209,0.22)` `rgba(0,0,0,0.03)` `#E1E5EA` `#C4CCD4` `#AEB7C0` |
| 状态 | `@success@` `@warning@` `@warning-fg@` `@error@` | `#2EA043` `#BF8700` `#1B1E23` `#D1242F` |
| | `@success-bg@` `@warning-bg@` `@error-bg@` | `rgba(46,160,67,0.12)` `rgba(191,135,0,0.12)` `rgba(209,36,47,0.10)` |
| 窗口 | `@close-hover@` | `#E81123` |
| 图标 | `@icon-arrow-up@` → `SiExpandLessDuotoneBlack.png`；`@icon-arrow-down@` → `SiExpandMoreDuotoneBlack.png`；`@icon-expand-right@` → `LetsIconsExpandRightBlack.png`；`@icon-expand-more@` → `MaterialSymbolsExpandMoreBlack.png` | |

> 33 = 29 个颜色令牌 + 4 个图标令牌。LMS 的 `code/ui/meteral/icon/` 已有同款 PNG 资源（文件名一致），可直接引用。

### 2.3 组件形态基准（LDS 原样）

| 组件 | LDS 形态（值 / 出处） |
| --- | --- |
| **标题栏**（`bui_title_bar.qss`） | 背景 `@bg-titlebar@`、底边 1px `@border@`；标题 13px/600 `@fg@`；窗口按钮透明、`border-radius:4px`、hover `@bg-hover@`、pressed `@border@`；关闭按钮 hover / pressed = `@close-hover@` + `@accent-fg@` |
| **侧栏导航**（`bui_tool_button.qss`、`bui_mtool_bar.qss`） | 常态透明 `@fg-secondary@`、图标 `qproperty-offIconColor:@fg-secondary@`；hover `@bg-hover@` + 左 3px `@border-strong@` + `@fg@`；checked `@selection@` + 左 3px `@accent@` + `@fg@`；disabled `@fg-disabled@`；侧栏背景 `@bg-panel@`（`bui_mtool_bar`） |
| **状态栏**（`aui_status_bar.qss`） | `@bg-titlebar@` + 上边 1px `@border@`、文字 `@fg-secondary@`（LMS 保留 12px / 24px 高） |
| **默认按钮**（大多数 LDS 页） | `@accent@` 实底 + 1px `@accent@` 边 + `@accent-fg@`；hover `@accent-hover@`；pressed `@accent-pressed@`；disabled `@bg-hover@` + `@fg-disabled@` + `@border@`；圆角 6px（通用）/ 8px（校准、测试页主操作）；padding 8px 16px，14px；校准/测试页 `#buttonStart/#buttonStop`：14px/600、`min-height:32px`、`border-radius:8px`、`padding:8px 20px`，**启动与停止同为 accent 实底** |
| **次按钮**（`page_data_modify.qss` `btnType="secondary"`） | `@bg-elevated@` + `@fg@` + 1px `@border@`；radius 4px；padding 6px 16px；min-height 24px；14px/500；hover `@bg-hover@` + `border-color:@accent@`；pressed `@selection@` |
| **语义实底按钮**（`aui_page_motor_control.qss`） | 使能三态：`[isEnabled=false][isReady=true]`=`@warning@`；`[isEnabled=true][isReady=true]`=`@success@`；`[isReady=false]`=`@error@`；hover/pressed 保持原色；文字 `@accent-fg@` / `@warning-fg@`（黄底用 `warning-fg`） |
| **淡底描边三态**（`aui_page_calibration.qss` `motorState`） | `enabled`：`@success-bg@` + `@success@` + 1px `@success@` 边；`warning`：`@warning-bg@` + `@warning@` + 1px 边；`error`：`@error-bg@` + `@error@` + 1px 边；hover → 语义实底 + `@accent-fg@` / `@warning-fg@`；radius 8px；12px/800、`min-height:25px` |
| **输入 / 下拉**（`page_data_modify.qss`） | `@bg-input@` + 1px `@border@`；radius 4px；padding 6px 12px；min-height 24px；14px `@fg@`；placeholder `@fg-disabled@`；hover `@bg-hover@` + `border-color:@accent@`；focus `border-color:@accent@`；禁用 `@bg-hover@` + `@fg-disabled@`；弹出列表 `@bg-elevated@` + 1px `@border@` + radius 4px，hover `@bg-hover@`，选中 `@selection@` |
| **分组框 / 面板**（`aui_page_image/device_info .qss`） | `QGroupBox`：`@bg-panel@` + 1px `@border@` + radius 6px + `padding:15px` + `margin-top:10px`；`QGroupBox::title` 14px bold `@fg@`、`padding:0 15px`、`background-color:@bg-panel@`、`border-radius:4px 4px 0 0`；分类左边框 3px：控制器 `@success@` / 软件 `@accent@` / 历史 `@warning@` |
| **模块容器 / 统计瓦片**（`motor_control`、`calibration`、`test`） | 模块 `@bg-panel@` / `@bg-elevated@` + radius 8px（hover 时 border `@accent@` 或 bg 不变）；统计瓦片 `#fittingStatTile/#testStatTile` = `@bg-input@` + 1px `@border@` + radius 8px；图表容器 = `@bg-panel@` + 1px `@border@` + radius 8px + `padding:10px` |
| **表格**（`page_data_modify.qss`、`aui_page_database_view.qss`） | `@bg-panel@` + 1px `@border@` + radius 6px；`alternate-background-color:@bg-base@`；`gridline-color:@grid-line@`；13px `@fg@`；表头 `@bg-elevated@` + 13px/500 + `padding:8px` + 右 / 下 1px 边（`@grid-line@` / `@border@`）；表头 hover `@bg-hover@`、checked `@selection@`；单元格 `padding:8px`，hover `@hover-row@`，选中 `@selection@` + `@fg@` |
| **消息框**（`bui_message_box.qss`） | `@bg-elevated@` + 1px `@border@` + radius 8px；文本 14px，`margin:30px 20px 10px 15px`；按钮 = `@accent@` 实底 + radius 5px + `padding:8px 16px` + 12px + `min-width:60px`，hover `@accent-hover@`，pressed `@accent-pressed@`；`[level="critical"]`：2px `@error@` 边 + 文本 `@error@` bold；阴影 `qproperty-BGColor: rgb(14,14,14)`（`BuiShadowEffect`） |
| **菜单**（`bui_menu.qss`） | 容器 `@bg-elevated@` + 1px `@border@` + radius 6px；菜单项 radius 4px、选中 `@accent@` + `@accent-fg@` |
| **输入对话框**（`bui_input_dialog.qss`） | 输入框 `border:none; border-bottom:1px solid @border-strong@`（下划线式），按钮 `@accent@` 实底；卡片 `@bg-elevated@` |
| **登录页**（`aui_page_user_login.qss`） | 页面对角渐变 `qlineargradient(stop:0 @bg-base@, stop:0.55 @bg-elevated@, stop:1 @bg-base@)` + 1px `@border@` + radius 8px；`#loginCard` 透明定位容器；`#titleLabel` 26px bold、`letter-spacing:3px`、微软雅黑；`QLabel` 15px；`QLineEdit` 胶囊 radius 22px、`padding:11px 20px`、15px、`@bg-input@`，focus `@accent@` 边；`QPushButton` 胶囊 radius 22px、`@bg-elevated@` + `@border@`、`padding:10px 20px`、15px；`#loginButton` 横向渐变 `@accent@ → @accent-hover@`、`letter-spacing:8px`、17px bold、`border-radius:22px`；`#logoutButton` `@error@` 实底；`#userInfoButton/#saveInfoButton/#changePasswordButton` `@accent@` 实底；`#statusLabel` 13px、`padding:9px 14px`、`border-radius:10px`、`@bg-input@` + `@border@` + `@fg-secondary@`；开关 indicator 40×22 径向渐变（on：`@accent@` 槽 + `@accent-fg@` 钮）；`QDialog` `@bg-elevated@` + radius 8px，其输入 radius 6px、按钮 radius 6px |
| **图表**（`bui_custom_plot_preview.qss` + `aui_page_database_info` 等） | `qproperty-BGColor: transparent`；轴 / 刻度 `@border-strong@`；刻度标签 `@fg-secondary@`；网格 `@grid-line@` 实线；零线 `@border@` 实线；图例 `@fg-secondary@` 无边框 |
| **滚动条**（`page_data_modify.qss` 等） | 轨道透明、宽 / 高 8px；滑块 `@scrollbar@` radius 4px，`min-width/min-height:20px`；hover `@scrollbar-hover@`；无箭头按钮 |

> **v2.1 说明**：上表是 LDS 原样值。LDS 自身有一批按钮 `:pressed` 与常态 / hover 同色（语义实底三态、`#logoutButton`、标题栏关闭按钮、侧栏 `BuiToolButton`、图表工具条按钮），照搬会「按下没反应」；**v2.1 在 §2.8 对按下反馈做统一增强**，除 §2.8 明确列出的偏离外，其余值仍照 LDS。

### 2.4 字体与字号（LDS 档位）

**字体栈（3 套，全项目只许这 3 套）**

| 角色 | 字体栈 | 适用范围（LDS 用法） |
| --- | --- | --- |
| 中文 / UI | `"Microsoft YaHei", "Segoe UI", sans-serif`（部分页用 `"Microsoft YaHei", "Arial", sans-serif`，等价，归并为前者） | 所有中文标签、标题、按钮、表格、输入框 |
| 数据 / 标签 | `"Consolas", "Microsoft YaHei Mono", "Monaco", monospace` | 纯 ASCII / 数字：分区标题（如「型号信息」的英文式标签）、距离读数、序列号、日志；`letter-spacing:1–2px`；**中文标签不套 Consolas**（按 03 偏好「禁止用等宽字体渲染中文」，LDS 里套了 Consolas 的中文标签在 LMS 一律改回微软雅黑） |
| 数值 | `"Roboto", "Microsoft YaHei UI", sans-serif`（缺失回退 YaHei UI） | 数值输入 / 显示框（LDS `#fittingInfoShowNowDistance` 等读数） |

**字号档位（LDS 实测，px）**

| 档位 | 字号 / 字重 | 典型用途（LDS 出处） |
| --- | --- | --- |
| 展示 | 26px / 700 | 型号名横幅 `#modelInfoShowName`（letter-spacing 1px）、登录标题 `#titleLabel`（letter-spacing 3px） |
| 大读数 | 28px / 700 | 测试页主距离读数 `#testInfoShowNowProductDistance`；`24px bold` 用于登录个人信息标题 |
| 状态 / 大数值 | 22px / 600–700 | 拟合状态 `#fittingInfoShowStatus`（600）、截距 `#qlIntercept` / 测试结果 `#qlTestResult`（700） |
| 主读数 / 型号 | 20px / 600–700 | `#testInfoShowNowDistance` 类读数（600）、连接块 / 型号名（20px bold）、序列号（20px） |
| 次级值 / 序列号 | 18px / 400–600 | `#modelInfoShowSerialNumber` / `#modelInfoShowModelName`（18px）、报告标题 18px bold |
| 分区标题 / 按钮 | 16px / 400–700 | `#modelInfoDescriptionTitle` 16px（400、`fg-secondary`、letter-spacing 2px）、部分按钮 / 标签 16px |
| 正文 / 控件 | 14px / 400–600 | 输入、按钮、表格标签、`#buttonStart/#buttonStop` 14px/600、`#buttonSelectModel` 14px |
| 标签 / 数据 | 13px / 400–500 | 字段标签、表格（13px）、`#modelInfoShowDescription` 13px、状态标签 13px |
| 注释 / 表头 | 12px / 400–500 | `#fittingStatTitle` 12px、表头 12px、说明文字、提示框按钮 12px |
| 极小 | 11px | 序列号校验提示等少量场景 |

**落地约定**：`font-size` 一律用 `px`（禁止 `pt`）；同层级跨页同值；LDS 里少量 15px / 17px / 24px / 28px 保留在同场景（登录页 15/17px、报告 24px、测试读数 28px），不强行压档；5 个核心档位是 **26 / 20 / 14 / 13 / 12px**。

### 2.5 圆角与尺寸（LDS 用法）

| 圆角 | LDS 用途 |
| --- | --- |
| `0` | 无边框自绘标题栏窗口（`MotorControlDialog`、`SelectorDialog`、`VersionSelectorDialog`） |
| `4px` | 小控件：输入 / 下拉 / 菜单项 / `page_data_modify` 的按钮 / 表头 / 对话框按钮 / 复选框（6px）/ 拟合状态条 `#fittingInfoShowStatus`（4） / 校准页 `QPushButton`（4）/ 通用 dialog 输入 |
| `5px` | 消息框 / 报告弹窗按钮、数据库刷新 / 导出按钮、进度条（chunk） |
| `6px` | 通用按钮（`#buttonSelectModel`、image 页按钮、motor 页 QPushButton、select-model 对话框按钮 / 表格）、输入（motor / 登录对话框）、`QGroupBox`、`QTableView`、`QMenu` 容器、序号 / 序列号框（6） |
| `8px` | 主操作按钮（校准 / 测试 `#buttonStart/#buttonStop`、电机按钮、报警复位）、状态块 / 三态按钮、模块容器、统计瓦片、图表容器、消息框、登录页页面框 / QDialog |
| `10px` | 型号名横幅（校准 / 测试 `#modelInfoShowName`）、校准页连接块、登录页 `#statusLabel`、电机限位指示点（10） |
| `22px` | 登录页胶囊（输入 / 按钮 / 开关） |

**尺寸**：LDS 的控件高度由 `padding + min-height` 自然形成（按钮约 30–36px；主操作 `min-height:32px`；工具条 / 对话框按钮 25px；统计瓦片 20px 读数）。**不再全局强制 32px / 44px 固定高度**：按钮默认 `padding:8px 16px`（data-modify 4px 系用 `padding:6px 16px; min-height:24px`）；登录胶囊按 LDS `padding:11px 20px`。间距栅格仍按 LDS 的 4 / 8 / 10 / 12 / 15 / 16 / 20：页面边距 16px，卡片内 `padding:15px`，块间距 10–12px，按钮行间距 8px。侧栏 132px、标题栏 40px、状态栏 24px 保持 LMS 现状（LDS 同构）。

### 2.6 用色规则（LDS 版，取代 v1.1 §3.2）

| 规则 | 内容 |
| --- | --- |
| C1 强调蓝 | `accent` 用于：默认按钮 / 主操作、选中左边条 3–10px、当前页 / 当前类别、关键数值与重点名称、标题图标；**同页允许多个 accent 实底按钮**（LDS 校准 / 测试 / 电机页均如此），不再限制「每页一个主按钮」 |
| C2 成功绿 | 已连接、已使能、合格 / 通过、接收端型号名、序列号等数据读数、成功状态文字 |
| C3 警告琥珀 | 未使能但就绪、相对运动、过渡状态、超差提醒；黄底文字用 `@warning-fg@` |
| C4 错误红 | 断开 / 未连接、报警、不合格、危险操作（退出登录）；红底文字用 `@accent-fg@` |
| C5 没有 info / glow | 删除 `info`、`glow`、`*-tint` 旧语义；提示 / 信息 / 强调用 `accent`，成功 / 警告 / 错误按 C2–C4 |
| C6 没有分类色 | 删除 `cat-*`；数据库类别用 LDS 文字导航（`fg-secondary` → hover `fg` + 左 10px `accent` → checked `bg-hover` + 左 10px `accent`） |
| C7 状态块两种形态 | ① 淡底描边：`@success-bg@` / `@warning-bg@` / `@error-bg@` + 同色字 + 1px 同色边（校准页连接块 / `motorState`）；② 实底：语义实底 + `@accent-fg@` / `@warning-fg@`（测试页连接块 / 型号横幅 / 电机使能）。**逐页照 LDS 对应页**，不跨页强行统一 |
| C8 背景层级 | 页面 `bg-base` → 面板 / 分组 / 表格 / 图表容器 `bg-panel` → 弹层 / 输入弹层 / 表头 / 次按钮 `bg-elevated` → 输入框 / 统计瓦片 `bg-input` |
| C9 文字层级 | `fg` 主 → `fg-secondary` 次（字段标签 / 说明）→ `fg-disabled` 仅禁用态；浅色主题下小字号状态文字用 `*-text`（§4.1.2）；不用 alpha 给文字上透明度 |
| C10 状态语义 | 状态色只表状态（文字 / 图标 / 状态块 / 三态按钮 / 进度条）；可作实底横幅的主色（LDS 型号横幅就是这样），但**不做普通按钮的装饰性填充**（登录页注册按钮不得是绿底、个人信息按钮不得五彩实底） |

### 2.7 图表规范（LDS 口径）

| 元素 | 取值 |
| --- | --- |
| 背景 | `qproperty-BGColor: transparent`（容器底 `bg-panel`） |
| 轴 / 刻度 | `axisColor/border-strong`；`tickColor @border-strong@`；`tickLabelColor @fg-secondary@` |
| 网格 / 零线 | `grid-line` 实线；零线 `@border@` 实线；`showSubTick:false` |
| 图例 | `@fg-secondary@`、无边框 |
| 曲线序列色 | `chart-1..6` = LDS 精度测试页的 MATLAB 六色：`#0072BD` `#D95319` `#EDB120` `#7E2F8E` `#77AC30` `#4DBEEE`（深 / 浅同值，与 LDS 一致） |
| 单曲线（校准 / 图像 / 数据库迷你图） | `chart-1`（= LDS 校准页 `Qt::blue` 同观感工业蓝）；阈值 / 参考线 `@error@` |
| 柱状图 | 柱 `chart-1`，底槽 `@bg-hover@`（替换 `QColor(100,100,100)`） |
| 异常 / 高亮行 | `@warning-bg@` 底 + `@fg@` 文字（废除纯黄 `#FFFF00`）；选中行 `@selection@` + `@fg@` |
| 空态 | 居中 13px `@fg-secondary@`，如「暂无数据，点击右侧「读取图像」」 |
| 落点 | 轴 / 刻度 / 网格 / 图例统一由 `BuiCustomPlot::applyThemeTokens()`（Stage 0 已加）设置；页面只负责数据曲线 / 柱 / 阈值线的 `QColor`（从 `chart-*` / `error` 用 `BuiStyleFile::resolveTokens` 取色，注册 `BuiStyleFile::addThemeListener` 在主题切换时重设） |

### 2.8 按键按下反馈规范（v2.1 新增，LDS 之上的统一补充）

**问题实测**（LMS `db0e77b` / LDS `56d7c65`）：

- **LDS 基准自身**没有把「按下」当独立状态：`aui_page_motor_control.qss` 的 `Enable` 三态 `:pressed` 色值 = 常态色值；`aui_page_user_login.qss` 的 `#logoutButton:pressed` = `@error@`（= 常态）；`bui_title_bar.qss` 关闭按钮 hover / pressed 同为 `@close-hover@`；`bui/tool_bar/bui_tool_button.qss`、`bui/plot/bui_custom_plot_view_toolbar.qss` 无 `:pressed`。
- **LMS v1.1 现状**：41 个 QSS 只有 15 个写过 `:pressed`（36 条规则）；`bui_custom_plot_view_toolbar` / `bui_settings_item` / `bui_settings_widget` / `bui_info_list_item` / `bui_tool_bar` 为 0。`page_motor_control.qss` 的方向 / 回零 / 复位 / 舵机微调按钮用 `[objectName*="..."]` 属性选择器（特异性高于页面通用 `AuiPageMotorControl QPushButton:pressed`）而没有同前缀 `:pressed` → 按下无变化；`page_database_head` 类别导航、`page_database_info` 预览 / 导出按钮、`page_database_report` 的 `startButton / returnButton`、`ImageCtrlDailog QRadioButton`、`AuiPageDataModify QRadioButton`、设备信息 `.cancelBtn` 同样缺 pressed；`bui_common.qss` 的 `primary` 常态 `accent-pressed` → hover `accent-hover` → pressed `accent`（按下反而变亮，反色序）、`danger` pressed `error-hover` 比 hover `error` 更亮。
- **最隐蔽的一类**：`aui_page_calibration.cpp:2544-2573` 用 `setStyleSheet(ERROR_STYLE / WARNING_STYLE / ENABLED_STYLE)` 给 `#buttonMotorEN` 上三态色。widget 级样式表优先级高于全局 QSS，`:hover` / `:pressed` 全部失效 → 按下完全没反应。

**硬规则（P1–P6）**

- **P1 可点即反馈**：凡可点击控件（`QPushButton`、`QToolButton`、`BuiToolButton`、`QCheckBox / QRadioButton` 及其 `::indicator`、分段按钮、`QComboBox::drop-down`、`QHeaderView::section`、图表工具条按钮）都必须有 `:pressed` 规则。`pressed` 相对**常态**必须有可见变化（背景 / 边框 / 文字色至少一项），相对 **hover** 必须再有变化（色阶 / 填充形态 / 1px 下沉至少一项）。
- **P2 反色序**：按下只能「更暗 / 更实 / 凹下去」；禁止按下比 hover 更亮，禁止 pressed 与 hover 或常态同色。
- **P3 只用现有 43 个令牌**：按下色只允许 §2.2 + §4.1.2 的令牌，**不新增 pressed 专属令牌**——accent 实底用 `@accent-pressed@`；浅底 / 透明按钮用 `@selection@`；语义实底按下复用 `@*-bg@` 淡底描边三件套（§2.6 C7 ①）。
- **P4 1px 下沉**：尺寸由 padding 自然撑开的按钮，`pressed` 时 `padding-top +1px、padding-bottom -1px`（如 `padding:8px 16px` → `padding:9px 16px 7px 16px`），总高不变、内容下移 1px、不推动布局。**固定尺寸按钮不做位移**（标题栏窗口按钮 40×30、图表工具条 25×25、侧栏项、`#BuiSettingsWidget_returnButton` 80×25、报告 / 选择型号弹窗 25 高按钮）——只做颜色变化。
- **P5 状态按钮禁止内联 `setStyleSheet`**：随状态变色的按钮（使能三态、相对 / 绝对、`motorState`、danger 等）一律用**动态属性 + QSS 选择器**（现有 `isEnabled` / `isReady` / `isRelative` 写法即标准；`#buttonMotorEN` 改用 LDS 的 `motorState`），属性变化后 `style()->unpolish(q)` + `style()->polish(q)`。`setStyleSheet` 只允许用于纯展示 `QLabel`（如拟合状态 `#fittingInfoShowStatus`）。
- **P6 特异性对齐**：`:pressed` 必须与常态 / hover 规则**同前缀、同特异性**（常态写 `AuiPageMotorControl QPushButton[objectName*="Back"]`，pressed 也要写同前缀 `:pressed`；只写页面级 `QPushButton:pressed` 会被属性选择器压掉），且放在同文件 hover 规则**之后**。

**按按钮家族的 pressed 值（24 类；下沉 = P4 的 1px 下沉）**

| # | 按钮家族 | 常态 | hover | pressed（v2.1 目标值） | 下沉 |
| --- | --- | --- | --- | --- | --- |
| 1 | 默认 `QPushButton` / `btnType="primary"`（accent 实底：§4.2、校准 / 测试 `#buttonStart/#buttonStop`、图像页按钮、数据库刷新 / 导入 / 导出、报告按钮、登录 `#loginButton` / `#userInfoButton/#saveInfoButton/#changePasswordButton`、设置返回按钮、弹窗按钮） | `@accent@` 实底 + `@accent-fg@` | `@accent-hover@` | **`@accent-pressed@` + 同色边 + `@accent-fg@`** | 是 |
| 2 | `btnType="secondary"`（含 `.cancelBtn`、保留为次按钮的方向 / 回零 / 复位 / 舵机按钮） | `@bg-elevated@` + 1px `@border@` + `@fg@` | `@bg-hover@` + `@accent@` 边 | **`@selection@` + `@accent@` 边 + `@fg@`** | 是 |
| 3 | `btnType="ghost"` / 侧栏底部调试按钮 / `#showPasswordButton`（透明文字按钮） | 透明 + `@fg-secondary@` | `@bg-hover@` + `@fg@` | **`@selection@` + `@fg@`** | 是 |
| 4 | `btnType="danger"` / 登录 `#logoutButton` / 消息框 critical 按钮（`@error@` 实底） | `@error@` + `@accent-fg@` | 保持 `@error@`（LDS） | **`@error-bg@` + `@error@` 字 + 1px `@error@` 边**（淡底描边回弹） | 是 |
| 5 | 语义实底 `warning`（电机使能「未使能但就绪」、`RelativeAbsolute` 相对态） | `@warning@` + `@warning-fg@` | 保持原色（LDS） | **`@warning-bg@` + `@warning@` 字 + 1px `@warning@` 边** | 是 |
| 6 | 语义实底 `success`（电机使能「已使能」、`RelativeAbsolute` 绝对态） | `@success@` + `@accent-fg@` | 保持原色（LDS） | **`@success-bg@` + `@success@` 字 + 1px `@success@` 边** | 是 |
| 7 | 语义实底 `error`（电机使能「未就绪」） | `@error@` + `@accent-fg@` | 保持原色（LDS） | **`@error-bg@` + `@error@` 字 + 1px `@error@` 边** | 是 |
| 8 | 淡底描边三态 `#buttonMotorEN[motorState=...]`（校准页，LDS 写法） | `@success-bg@` / `@warning-bg@` / `@error-bg@` + 语义字 + 1px 语义边 | 语义实底 + `@fg-inverse@` / `@warning-fg@` / `@accent-fg@`（LDS） | **保持 hover 的实底与文字色**（颜色不再变，靠 1px 下沉）；`[motorState="error"]` 兼作未连接禁用态，特写 `[motorState="error"]:disabled` 同值 | 是 |
| 9 | 标题栏窗口按钮（最小化 / 最大化） | 透明 + `@fg-secondary@` | `@bg-hover@` + `@fg@` | **`@border-strong@` + `@fg@`**（LDS 原值 `@border@` 与 `@bg-hover@` 只差 4 阶，肉眼难辨，提亮一阶） | 否 |
| 10 | 标题栏关闭按钮 `#closeBtn` | 透明 | `@close-hover@` + `@accent-fg@` | **`@error@` + `@accent-fg@`**（LDS 原值 pressed = hover 同色 → 无反应） | 否 |
| 11 | 侧栏 `BuiToolButton`（未选中） | 透明 + `@fg-secondary@` | `@bg-hover@` + 左 3px `@border-strong@` + `@fg@` | **`@selection@` + 左 3px `@accent@` + `@fg@`** | 否 |
| 12 | 侧栏 `BuiToolButton:checked`（当前页被按住） | `@selection@` + 左 3px `@accent@` + `@fg@` | 同常态 | **`@accent-pressed@` + 左 3px `@accent-fg@` + `@accent-fg@`** | 否 |
| 13 | 图表工具条按钮（`#BuiCustomPlotViewToolBar_*` 13 个可点控件，未选中） | `@bg-elevated@` radius 5px 25×25 | `@bg-hover@` | **`@selection@`** | 否 |
| 14 | 图表工具条按钮 `:checked` | `@accent@` + `@accent-fg@` | 同常态 | **`@accent-pressed@` + `@accent-fg@`** | 否 |
| 15 | `QCheckBox::indicator` / `QRadioButton::indicator`（公共 QSS、设置项、信息列表、数据库头部、`MotorControlDialog`、`ImageCtrlDailog`、`AuiPageDataModify` 分段） | 未选 `@bg-input@` + `@border-strong@`；选中 `@accent@` 实底 | `border-color:@accent@` | 未选：**`@selection@` 底 + `@accent@` 边**；选中：**`@accent-pressed@` 底 + `@accent-pressed@` 边** | 否 |
| 16 | 登录页开关 `#rememberCheck` / `#showPasswordSwitch` indicator | 40×22 径向渐变（LDS） | 边 `@accent@` | 照 LDS `::indicator:pressed` / `:checked:pressed` 径向渐变（未选钮 `@fg@` + 槽 `@bg-hover@`；选中钮 `@accent-fg@` + 槽 `@accent@`） | 否 |
| 17 | 数据库头部类别导航（`#AuiPageDatabaseHead_button_*`） | 透明 + `@fg-secondary@` | `@fg@` + 左 10px `@accent@` | **`@selection@` + 左 10px `@accent@` + `@fg@`** | 否 |
| 18 | 数据库预览文字按钮 `#buttonXLSX/#buttonPDF` | 透明 + `@fg@` + 下划线 | `@accent@` | **`@selection@` + `@fg@`** | 是 |
| 19 | `QComboBox::drop-down` | 透明 | — | **`@selection@`** | 否 |
| 20 | 可排序表头 `QHeaderView::section`（数据库 / 更改数据 / 测试表格） | `@bg-elevated@` | `@bg-hover@` | **`@selection@`** | 否 |
| 21 | 登录页默认胶囊按钮（`#registerButton` 等） | `@bg-elevated@` + `@border@` | `@bg-hover@` + `@border-strong@` | **`@bg-panel@` + `@border@`**（LDS 原值）+ 下沉 | 是 |
| 22 | 设置项内按钮 `BuiSettingsItem QPushButton` | `@accent@` + `@accent-fg@` radius 4 | `@accent-hover@` | **`@accent-pressed@`**（LDS 原值；v1.1 LMS 缺 hover / pressed） | 是 |
| 23 | 设备信息 `.deviceImageButton` | 透明 | `@bg-hover@` radius 8 | **`@selection@`**（LDS 原值） | 否 |
| 24 | 菜单项 `QMenu::item` | 透明 | `:selected` = `@accent@` + `@accent-fg@` | 按住即触发，沿用 `:selected`（**G9 豁免**） | 否 |

**落地示例（QSS 片段，值全部是 43 令牌）**

```css
/* 主按钮：色阶下压 + 1px 下沉 */
QPushButton:pressed {
    background-color: @accent-pressed@;
    border-color: @accent-pressed@;
    padding: 9px 16px 7px 16px;   /* 常态 padding:8px 16px，总高不变 */
}
/* 次按钮 / ghost */
QPushButton[btnType="secondary"]:pressed {
    background-color: @selection@;
    border-color: @accent@;
    padding: 7px 16px 5px 16px;   /* 常态 6px 16px */
}
QPushButton[btnType="ghost"]:pressed {
    background-color: @selection@;
    color: @fg@;
    padding: 7px 12px 5px 12px;
}
/* 语义实底：按下切淡底描边（§2.6 C7 ①） */
QPushButton[objectName*="Enable"][isEnabled="true"][isReady="true"]:pressed {
    background-color: @success-bg@;
    color: @success@;
    border: 1px solid @success@;
    padding: 9px 16px 7px 16px;
}
/* 侧栏 */
BuiToolButton:pressed { background: @selection@; color: @fg@; border-left: 3px solid @accent@; }
BuiToolButton:checked:pressed { background: @accent-pressed@; color: @accent-fg@; border-left: 3px solid @accent-fg@; }
```

**校准页 `#buttonMotorEN` 的最小改法（P5）**：删 `aui_page_calibration.cpp:2544-2547` 的 4 条内联样式与 3 处 `setStyleSheet(...)`，改：

```cpp
QString state = !isConnected ? "error" : (!isEnabled ? "warning" : "enabled");
if (buttonMotorEN->property("motorState").toString() != state) {
    buttonMotorEN->setProperty("motorState", state);
    buttonMotorEN->style()->unpolish(buttonMotorEN);
    buttonMotorEN->style()->polish(buttonMotorEN);
}
```

QSS 按 LDS 写 `ElementCalibrationInfo #buttonMotorEN[motorState="enabled|warning|error"]` 的常态 / `:hover` / `:pressed` 三组规则（值见第 8 行），`setEnabled(...)` / `setChecked(...)` 保留不动。

---

### 2.9 视觉源稿统一约束（v2.2 新增，LDS 之上的源稿级约束）

**适用范围**：`Docs/UI设计规范/HTML源稿/` 全部 9 份布局改版 HTML（8 页 + 用户登录）。源稿是 Qt 落地的对照基准，源稿内一致即实机一致。

| 约束 | 内容 |
| --- | --- |
| S1 字号白名单 | 源稿只用 12 档：**12 / 13 / 14 / 15 / 16 / 18 / 20 / 22 / 24 / 30 / 38 / 46px**。不出现 <12px（≈9pt 最小可读线），不出现 12.5 / 13.5 / 14.5 / 15.5 / 17 / 19 / 23 / 27 / 36 / 42 / 50 等半档或空档（源稿内 8.5–11.5→12、12.5→13、13.5→14、14.5→14、15.5→16、17→16、19→20、23→22、27→24、36/42→38、50→46）；§2.4 的 11px 在源稿场景统一并入 12px（最小可读线） |
| S2 派生状态变量 | 源稿 `:root` 在 43 令牌之外只允许多出 5 个**派生状态变量**（不属于 43 令牌、Qt 调色板不登记）：`--error-pressed #C6433C`、`--warning-pressed #B98626`、`--success-fg #0E1410`（success 实底上的文字 = `accent-fg` 深色值）、`--bg-focus #12161B`、`--close-hover #E81123`。另有 3 组预览域变量：设备信息稿 `--plate-*`（浅色品牌铭牌底，保 SENPUM LOGO 原色对比 6.9:1 / 黑字 14.8:1）、`--brand-logo-*`；设置稿与登录稿 `--light-*`（浅色主题预览卡）。派生变量只用于 `:pressed` / 聚焦 / 关闭 / 预览，**Qt 落地按 §2.8 P3 仍只用 43 令牌**（`accent-pressed` / `selection` / `*-bg`） |
| S3 UI 本体零硬编码色 | 源稿 CSS 里所有 UI 规则一律写 `var(--token)` / `var(--派生变量)`；允许残留：`#fff`（无 token 对应的白字，仅 accent 实底上）与演示外壳样式（`#0a0c0f` 等页面外说明条，不入实现） |
| S4 控件高度 | 输入框 / 下拉 / 分段控件统一 **32px**（电机控制轴卡内紧凑输入 28px、nudge 32px；登录页输入 40px 为表单场景特例）；小按钮 `.btn-sm` 32px；状态胶囊 `.pill` 22px 高 / 12px 字（数据库筛选条 `.sel-pill` 24px 为筛选 chip，属有意差异） |
| S5 间距 | `.page` 纵向 gap 12px；规格列表（spec）gap 18px；卡片内边距沿用各页现状（不强行拉平） |
| S6 对比度 | 次要文字统一 `fg2`（`#8D97A3`，bg-base 5.52:1）；原 `#7C8794`（4.48:1）不再使用；`fg-disabled`（3.03:1）仅用于禁用态（WCAG 豁免） |
| S7 可保留的页间有意差异 | 数据库右栏 420px + 表格内 44px 批量条；设置页 68px 摘要条 + 220px 左分类 + 内容限宽 1220px；设备信息浅色品牌铭牌；电机控制调试按钮入底栏；登录页 40px 表单输入与注册卡 |

**审计基线（2026-12-25，Edge 无头 + CDP `audit_sources.mjs`）**：9 份 × 1366×768 / 1920×1080 两档 `minFont = 12`、`clipped = []`；仅数据库 / 更改数据表格内可滚动行超出 stage 可视区（表格自身滚动，预期行为）。截图归档 `视觉稿/全页重设计_20261225/`（9 页 × 2 档 18 张 + 登录稿「登录失败」「已登录」2 张 = 20 张）。

**第 9 页「用户登录」源稿（v2.2 新增）**：现状 `AuiPageUserLogin` 为单列居中表单；改版稿沿用同款外壳（标题栏 38 / 主导航 96 / 内边距 16 / 间距 12 / 44 页头横条 / 24 状态栏 / 392 右栏 / 60 底栏）——主区 = 账号登录卡（用户名 / 密码 40px 输入、显示密码、记住密码 Switch）+ 注册入口卡（用户名 / 昵称 / 邮箱 / 密码 / 确认密码 5 字段网格预览）；右栏 392px = 当前会话 / 账户安全 / 服务连通 3 卡；4 个演示态 `login / filled / error / logged`（`?state=0..3` 或「状态演示」按钮）：未登录 → 已填表 → 登录失败（错误条 + error 描边）→ 已登录（当前用户卡 + 最近登录记录 5 行 + 底栏主按钮变「退出登录」）。待确认 5 条：失败文案与失败次数 / 锁定策略、记住密码是否改 Switch + 本地加密配置、注册入口位置与字段顺序、已登录个人信息 / 修改密码 / 退出登录的集中位置、「服务连通」卡展示口径（API 地址 / 型号库 / 同步状态）。

---

## 3. LMS 现状与差距（2026-12-24 14:05 代码实测，基线 `db0e77b`）

### 3.1 现状数字（实测）

| 项目 | 现状 | 说明 |
| --- | --- | --- |
| 调色板 | `s_darkPalette` / `s_lightPalette` 各 **56 个令牌**（v1.1 前 45 个 + Stage 0 新增 `hover-row`、`chart-1..6`、`*-text` 4 个） | 与 LDS 33 个的差异见 §3.2 / §4.1 |
| QSS 规模 | **41 个文件 / 5218 行 / 1171 处令牌引用 / 0 处硬编码 `#RRGGBB`**（含 Stage 0 新增 `bui_common.qss` 437 行；编制时实测） | 令牌机制与「0 硬编码」保持 |
| 基础设施（Stage 0 已落） | `BuiStyleFile::addThemeListener` / `notifyThemeChanged`（`bui_style_file.cpp`，`setTheme()` 末尾通知）；`BuiCustomPlot::applyThemeTokens()`（`bui_custom_plot.cpp:929`）；`bui_common.qss` 挂 `BuiToolPage` 并登记 `meteral.qrc` | **保留**，v2.0 不重做 |
| 已落地页面（v1.1 路线） | 阶段 0 + 第 1–7 页：`348d831`（阶段 0）、`057296b`（曲线校准）、`ab8e8e4`（图像显示）、`0c4328a`（精度测试）、`afc8326`（数据库）、`9cfa8cf`（更改数据）、`6984ab4`（电机控制）、`db0e77b`（用户登录） | 全部列入回正对象（§3.3 / §5） |
| 未动页面 | 设备信息、设置（仍是原始基线 QSS） | 按 §5 第 8、9 页做 |

### 3.2 令牌层差距（LMS 56 → LDS 33 + 10 扩展）

- **同名同值**（直接保留）：`bg-base` `bg-panel` `bg-elevated` `bg-input` `bg-hover` `border` `border-strong` `fg` `fg-inverse` `fg-disabled` `accent` `accent-hover` `accent-pressed` `accent-fg` `grid-line` `scrollbar` `scrollbar-hover` `success` `warning` `warning-fg` `error`。
- **同义不同名**（改名）：`fg-muted`→`fg-secondary`（88 处）、`status-bg`→`bg-titlebar`（5 处）、`success-tint`→`success-bg`（9 处）、`warning-tint`→`warning-bg`（3 处）、`error-tint`→`error-bg`（4 处）。
- **值不同需改**：`selection`（LMS 实色 `#2A4A6B`/`#CFE3F7` → LDS `rgba(47,129,214,0.32)` / `rgba(46,125,209,0.22)`）；`hover-row`（`#0CFFFFFF` → `rgba(255,255,255,0.045)`，浅 `rgba(0,0,0,0.03)`，等价）；状态淡底透明度对齐 LDS（16% / 12%–10%）。
- **LMS 独有、LDS 没有**（删除 + 映射，见 §4.1.3）：`bg-active`(24) `bg-disabled`(26) `border-focus`(12) `status-sep`(0) `info`(3) `info-tint`(2) `info-text`(3) `glow`(0) `success-hover`(2) `warning-hover`(1) `error-hover`(3) `success-fg`(2) `error-fg`(5) `accent-tint`(8) `hover-tint`(7) `cat-calib/cat-module/cat-test`(各 1)。（括号内为编制时 QSS 引用数，随页面提交变化，以实施前 grep 为准。）
- **LDS 有、LMS 缺**（新增）：`bg-titlebar` `fg-secondary` `*-bg` 3 个、`close-hover`、4 个图标令牌（`@icon-arrow-up@` `@icon-arrow-down@` `@icon-expand-right@` `@icon-expand-more@`）。

### 3.3 组件层差距：v1.1 已落地样式 vs LDS 基准

| 项 | LDS 基准 | LMS 当前（v1.1 产物，截至 `db0e77b`） | v2.0 目标（回正） |
| --- | --- | --- | --- |
| 默认按钮 | `accent` 实底 + 1px accent 边，radius 6 / 8，padding 8px 16px，14px | `bui_common.qss`：`bg-elevated` + `border-strong` + radius 4px + 固定 32px 高，14px/500（默认成「次按钮」）；页面再叠 primary/secondary/ghost/btnSize（`btnSize` 6 处、`role` 4 处为**死规则**：cpp 里 0 处 `setProperty`） | 默认 = LDS 主按钮（accent 实底 radius 6px，padding 8px 16px，14px）；`btnType=secondary` = LDS 次按钮（bg-elevated + border + radius 4px + padding 6px 16px + min-height 24px）；删除 `btnSize`、`role` 规则 |
| 页面主操作 | 校准 / 测试页启动、停止**同为** accent 实底 8px 圆角、min-height 32、14px/600、padding 8px 20px | 启动 = primary 44px 圆角 8，停止 = secondary 32px 圆角 4；高度 32/44 固定 | 启动 / 停止照 LDS：同为 accent 实底 8px 圆角、14px/600、min-height 32px、padding 8px 20px；`btnSize=lg` 删除（登录按钮按 LDS 登录页自己的样式） |
| 型号名横幅 | 26px/700 + letter-spacing 1px + 圆角 10px + min-height 42–44 + 实底（`accent`；测试页未连接 `border-strong`/`error`） | 浅底卡 + 左侧 3px 色条 + 16px/600 `fg`（v1.1 的「去横幅化」） | **改回 LDS 实底横幅**：校准 T=`accent` / R=`success` 实底 + `accent-fg` 白字；测试页同款；未连接按 LDS 用 `bg-hover`/`border-strong`（校准）/ `error`（测试） |
| 连接状态块 | 20px 粗体；校准页：`bg-elevated` + `fg-secondary` + border-strong（未连接）/ `success-bg` + `success` + 1px success 边（已连接）/ `error-bg` + `error` + error 边（断开）；radius 10；测试页：`bg-elevated` + `accent-fg` 20px radius 8 / 实底 `success` / `error` | 13px 胶囊（淡底 + 语义字 + 语义边，radius 4–6） | 恢复 20px 状态块（校准页淡底描边 10px 圆角；测试页实底 8px 圆角——逐页照 LDS） |
| 统计瓦片 / 读数 | `bg-input` + 1px border + radius 8；标题 12px `fg-secondary` letter-spacing 2px；数值 20px/600（Roboto 栈） | KPI 网格 12px 标签 + 18px/600 数值 + 部分 22px | 保留瓦片形态与布局（与 LDS 同构），字号回 20px/600（主读数可 22–28px 按 LDS 场景） |
| 卡片 / 分组 | `QGroupBox` `bg-panel` + border + radius 6 + padding 15 + title 14px bold；模块 `bg-panel` + radius 8 | 无边框卡片（`bg-elevated` + border + 8px）+ 16px/600 标题；部分页面 `QGroupBox` 改成「无标题浮框卡片」 | 恢复 LDS `QGroupBox` 形态与 14px bold 标题；模块容器 `bg-panel`/`bg-elevated` + radius 8 |
| 标签 / 说明 | 14px `fg-secondary`（data-modify）/ 13px `fg-secondary`；`letter-spacing` 仅数据标签 | 13px/500 `fg-muted` / 12px caption / 16px/600 title（role 体系） | 按 LDS 对应页：正文标签 14px `fg-secondary`（500），说明 13px，不使用 16px/600 卡片标题 |
| 标题 / 字体 | Microsoft YaHei；数据 Consolas + letter-spacing；数值 Roboto | `Microsoft YaHei UI`、`Bahnschrift`（数字）、`Consolas/Cascadia`；无 letter-spacing | 改 LDS 三栈；数据标签加 letter-spacing；中文不使用 Consolas |
| 圆角 | 0 / 4 / 5 / 6 / 8 / 10 / 22 | 4 为主（占比最高），8 卡片，胶囊按高度对半（10/16/22） | 按 §2.5 组件取值；去掉「一律 4px 非胶囊 / 8px 卡片」的硬规则 |
| 状态色 | 三态（success / warning / error）；无 info / glow | 四态 + `info` 仪表青 + `glow` + `*-tint` 旧名 | 删除 info / glow；三态；`selection` / 淡底改 LDS 值 |
| 数据库类别 | 文字导航：透明底 + `fg-secondary`；hover `fg` + 左 10px accent；checked `bg-hover` + 左 10px accent；刷新 accent 实底 radius 5 | 分段胶囊 / 3px 类别色条（`cat-*`） | 改回 LDS 文字导航 + 10px accent 左条；删除 `cat-*` |
| 输入框 | 14px，`bg-input`，1px `border`，radius 4（data-modify / dialogs）或 6（motor），padding 6px 12px，min-height 24；hover `bg-hover` + border accent；focus border accent | radius 4 / 8px、固定 32px 高、hover 只变 border-strong、focus 用 `border-focus` | 按 LDS：去掉固定 32px 高，改 padding + min-height；hover `bg-hover` + border accent；focus border accent |
| 表格 | `bg-panel` + radius 6 + 13px；表头 `bg-elevated` 13px/500 padding 8；行 padding 8；selected `selection`；hover `hover-row` | 已接近（v1.1 规范）但字号 / 表头 12px、行高固定 32 | 按 LDS `page_data_modify.qss` / `aui_page_database_view.qss` 值回正（13px、padding 8） |

### 3.4 仍有效的技术结论（来自 v1.1 可行性分析）

- **实时主题切换**：`BuiStyleFile::setTheme()` 只重载已登记控件的 QSS，不会重算 C++ 里已建好的 `QPen/QColor/HTML`。Stage 0 已加 `BuiStyleFile::addThemeListener(QObject* context, std::function<void()> callback)` + `notifyThemeChanged()`（`setTheme()` 末尾发出，`bui_style_file.cpp`）；图表 / HTML / 内联色所在页注册回调重设。`resolveTokens()` 只是取色字符串，不是刷新机制。
- **QSS 落点**：`loadStyleFile` 的 `m_stylefileNames` 是 `QMap<QWidget*, QString>` 单值，一个控件只能登记 1 份 QSS。`bui_common.qss` 挂在 centralWidget `BuiToolPage`（未登记 QSS），**不要挂主窗体**（主窗体已登记 `bui_title_bar.qss`，重复 load 会在主题刷新时覆盖标题栏样式）。
- **Qt 6.11.1 QSS 限制**：不支持 `box-shadow`（弹窗阴影走现有 `BuiShadowEffect` / `QGraphicsDropShadowEffect`）；支持 `letter-spacing`、`font-weight`、`outline`；`QSS` 里 `border-radius: 10` 无单位也能解析，但本方案统一写 `px`。
- **动态属性**：运行期改 `btnType` / `stateColor` / `isEnabled` / `isReady` / `motorState` 后必须 `style()->unpolish(q)` + `style()->polish(q)`（只在状态变化时，禁止进 20Hz 槽）。
- **性能**：20Hz 刷新槽内禁止 `setStyleSheet` / `resolveTokens` / repolish；颜色在构造或主题回调时缓存为成员 `QPen/QColor`。
- **第 8 / 9 页实机基线**：v1.1 编制时未采集到（原因未证实，非已确认的页面缺陷），实施前按 §7.3 复现清单补拍；v2.0 沿用该结论。

### 3.5 页面进度表

| 页 | LDS 基准 | 当前状态（2026-12-24 14:05） | v2.0 动作 |
| --- | --- | --- | --- |
| 1 曲线校准 | LDS `aui_page_calibration.qss` | v1.1 已改（`057296b`）：三卡重组、浅底横幅、胶囊连接、KPI 瓦片、主/次按钮 44/32px | **回正** 为 LDS：实底 26px 横幅、20px 连接块、LDS 按钮 / 圆角 / 字体字号；保留空态、布局、图表主题刷新 |
| 2 图像显示 | LDS `aui_page_image.qss`（参考） | v1.1 已改（`ab8e8e4`）：图表卡 + 信息卡 + 操作列 | **回正** 为 LDS `QGroupBox` + 键值盒 + accent 6px 圆角按钮；保留空态、操作列收敛 |
| 3 精度测试 | LDS `aui_page_test.qss` + `test_table` | v1.1 已改（`0c4328a`）：同曲线校准风格 + KPI 网格 + 表格规范 | **回正** 为 LDS：实底横幅 / 连接块、20–28px 读数、原表样式、chart 六色、表格 13px |
| 4 数据库 | LDS `page_database/*.qss` | v1.1 已改（`afc8326`）：工具条卡、分段切换、3px 类别条、三段卡片、迷你图 | **回正** 为 LDS：`bg-panel` 头部 / 类别文字导航 + 10px accent、详情三块面板（20px 型号名 + 10px 左条）、导出按钮；保留迷你图不裁切 |
| 5 更改数据 | LDS `page_data_modify.qss` | v1.1 已改（`9cfa8cf`）：筛选卡、分段胶囊、按钮层级 | **回正** 为 LDS data-modify 形态：4px 控件 / 按钮、14px label `fg-secondary`、表格 13px radius 6、数据表分段按 LDS（可保留 LDS 风格内的 secondary/primary 选择） |
| 6 电机控制 | LDS `aui_page_motor_control.qss` | v1.1 已改（`6984ab4`）：轴卡统一、使能三态、调试区弱化 | **回正** 为 LDS：模块 `bg-panel` / `bg-elevated` + radius 8、默认 accent 按钮 6px / 14px、使能实底三态（warning/success/error）、相对/绝对实底 |
| 7 用户登录 | LDS `aui_page_user_login.qss` | v1.1 已改（`db0e77b`，14:04）：渐变底 + 胶囊表单 + 主次按钮 + 状态胶囊（`stateColor` 5 态）；`QLabel` 14px、`#userInfoLabel` 18px/600、`#loginButton` `letter-spacing:4px`、登录/注册按钮固定 40–44px 高、`logoutButton` 透明描边、`changePasswordButton/userInfoButton` 描边次按钮、`statusLabel` radius 16 / 高 32、`QDialog` 输入仍 22px 胶囊、`QCheckBox` 16px 方形；无 `#loginCard` | **回正** 为 LDS 登录页：按钮层级（`saveInfoButton` / `userInfoButton` / `changePasswordButton` 同为 accent 实底，`logoutButton` error 实底）、字号（QLabel 15px、userInfoLabel 24px/700、title letter-spacing 3px、loginButton letter-spacing 8px）、胶囊改 padding 驱动（去掉固定 40/44px 高）、状态条 radius 10 / padding 9 14、对话框输入改 6px 圆角、开关 indicator；可补 `#loginCard` 容器 |
| 8 设备信息 | LDS `aui_page_device_info.qss` | 原始基线（未动） | 按 LDS 重做（`bg-panel` 分组 6px + 3px 类别左条 + `bg-input` 键值盒 + 历史样式）；令牌化 HTML / QColor |
| 9 设置 | LDS `bui/settings/*.qss` + 弹窗 | 原始基线（未动） | 按 LDS 值回正（标题 12px bold / 描述 12px；`bg-panel` 列表；返回按钮等） |

---

## 4. 令牌与公共样式改造（阶段 0R）

### 4.1 令牌改造（最终 43 个）

#### 4.1.1 基础集：§2.2 的 LDS 33 个令牌原样照搬（名字 + 色值，不做改动）

#### 4.1.2 LMS 扩增 10 个令牌

| 令牌 | dark | light | 用途 |
| --- | --- | --- | --- |
| `chart-1` | `#0072BD` | `#0072BD` | 曲线序列 1（LDS 精度测试页 MATLAB 蓝） |
| `chart-2` | `#D95319` | `#D95319` | 曲线序列 2（橙） |
| `chart-3` | `#EDB120` | `#EDB120` | 曲线序列 3（黄） |
| `chart-4` | `#7E2F8E` | `#7E2F8E` | 曲线序列 4（紫） |
| `chart-5` | `#77AC30` | `#77AC30` | 曲线序列 5（绿） |
| `chart-6` | `#4DBEEE` | `#4DBEEE` | 曲线序列 6（浅蓝） |
| `shadow` | `#000000` | `#C4C9CE` | 弹窗阴影 `qproperty-BGColor`（LDS 对应 `rgb(14,14,14)`） |
| `success-text` | `#34B364` | `#197A33` | 浅色小字成功文字（bg-base 4.70:1） |
| `warning-text` | `#D9A036` | `#8A6200` | 浅色小字警告文字（5.20:1） |
| `error-text` | `#F0564E` | `#D1242F` | 浅色小字错误文字（4.97:1） |

> 说明：`*-text` 只用于**文字 / 细描边**；实底、进度条、图表、状态块底仍用 `success/warning/error`。深色下 `*-text` 与同名语义色等值，观感与 LDS 完全一致；浅色下仅小字号文字加深以保证可读。状态块里的文字（如连接块 20px、`#fittingInfoShowStatus` 22px）属大字号，直接用 `success/warning/error` 即可（与 LDS 同）。

#### 4.1.3 LMS 旧令牌处置（改名 / 删除映射）

| 旧令牌 | 处置 | 新令牌 / 规则 |
| --- | --- | --- |
| `fg-muted` | 改名 | `fg-secondary` |
| `status-bg` | 改名 | `bg-titlebar` |
| `success-tint` `warning-tint` `error-tint` | 改名 + 改值 | `success-bg` `warning-bg` `error-bg`（LDS 16% / 12%–10% 值） |
| `status-sep` | 删 | 分隔线 → `@border@` |
| `border-focus` | 删 | focus 描边 → `@accent@` |
| `bg-active` | 删 | 按下 / 选中 → `@selection@`（次要按钮 pressed 照 data-modify 用 `selection`）；其余按语境用 `@bg-hover@` |
| `bg-disabled` | 删 | 禁用底 → `@bg-hover@` |
| `info` / `info-tint` / `info-text` | 删 | 信息 / 提示 → `@accent@`（淡底 → `@selection@` 或 `@bg-input@` 按语境） |
| `glow` | 删 | `@accent@` |
| `success-hover` / `warning-hover` / `error-hover` | 删 | hover 保持 `@success@` / `@warning@` / `@error@` 原色（LDS 语义按钮 hover 不变色） |
| `success-fg` / `error-fg` | 删 | 白字 → `@accent-fg@`（`warning-fg` 保留，LDS 有） |
| `accent-tint` | 删 | 卡片 / 面板底 → `@bg-input@` / `@bg-elevated@`；强调底 / 表头 → `@selection@`（逐处按语境确认） |
| `hover-tint` | 删 | `@hover-row@` |
| `cat-calib` / `cat-module` / `cat-test` | 删 | 数据库类别改 LDS 文字导航（§2.6 C6），不再用分类色 |

#### 4.1.4 落地步骤

1. 先把 `bui_style_file.cpp` 两个调色板重写为 §2.2 + §4.1.2 的 43 个令牌（顺带把图标令牌的 `url(...)` 值照 LDS 写上；LMS 图标资源同名可用）。
2. 全量 QSS + cpp 字符串做**干跑**替换（先输出「文件 : 命中数」清单再改）：`@fg-muted@`→`@fg-secondary@`、`@status-bg@`→`@bg-titlebar@`、`@success-tint@`→`@success-bg@`、`@warning-tint@`→`@warning-bg@`、`@error-tint@`→`@error-bg@`。
3. 逐处处理删除映射（§4.1.3）：`@border-focus@`→`@accent@`、`@hover-tint@`→`@hover-row@`、`@bg-disabled@`→`@bg-hover@`、`@bg-active@`→`@selection@`/`@bg-hover@`、`@success-fg@`/`@error-fg@`→`@accent-fg@`、`@info@`/`@info-tint@`/`@info-text@`/`@glow@`/`@cat-*@`/`@*-hover@` 按语义改到 `@accent@`/`@success@` 等；正则注意 `@info@` 与 `@info-...@` 的 Word 边界。
4. `@selection@` 与 `@hover-row@` 值改成 LDS 的 `rgba(...)`；确认 QSS 里 `selection-background-color` 等位置解析正常（截图核对）。
5. 清掉调色板里已无引用的旧键；确认 `s_darkPalette` / `s_lightPalette` 键集合完全一致；grep `@` 引用 0 未定义。
6. 编译 + 全页冒烟截图（深浅主题各一轮）确认没有因改名造成的样式掉落。

### 4.2 公共 QSS `bui_common.qss` 重写为 LDS 默认

参考 LDS `page_data_modify.qss`（通用控件样板）+ `aui_page_calibration.qss` / `aui_page_motor_control.qss`（按钮 / 输入）+ `select_model_dialog.qss`（按钮）。要点：

| 规则 | 目标值 |
| --- | --- |
| `BuiToolPage` | `background:@bg-base@; color:@fg@; font-family:"Microsoft YaHei","Segoe UI",sans-serif; font-size:14px;` |
| `QLabel` | 默认 `color:@fg@; background:transparent;`；无 `role` 规则（删除 4 处死规则） |
| `QPushButton`（默认） | `background:@accent@; color:@accent-fg@; border:1px solid @accent@; border-radius:6px; padding:8px 16px; min-height:24px; font-size:14px; font-family:"Microsoft YaHei","Segoe UI",sans-serif;` hover `@accent-hover@`+同色边；pressed `@accent-pressed@`+同色边 + `padding:9px 16px 7px 16px`（1px 下沉，§2.8）；disabled `@bg-hover@` + `@fg-disabled@` + `@border@` |
| `QPushButton[btnType="secondary"]` | `background:@bg-elevated@; color:@fg@; border:1px solid @border@; border-radius:4px; padding:6px 16px; min-height:24px; font-weight:500;` hover `bg-hover` + `border-color:@accent@`；pressed `@selection@` + 保持 `@accent@` 边 + `padding:7px 16px 5px 16px`；disabled 同上 |
| `QPushButton[btnType="danger"]` | `@error@` 实底 + `@accent-fg@` + 1px `@error@` 边（参照 LDS 登录页 `#logoutButton` / 消息框 critical 按钮）；hover 保持 `@error@`（LDS）；pressed `@error-bg@` + `@error@` 字 + 1px `@error@` 边 + `padding:9px 16px 7px 16px`（§2.8 第 4 行）；radius 6px |
| `QPushButton[btnType="ghost"]` | 透明底、`@fg-secondary@`、无边框；hover `@bg-hover@` + `@fg@`（参照 LDS 数据库头部透明文字按钮 / 工具条按钮）；pressed `@selection@` + `@fg@` + `padding:7px 12px 5px 12px`；用小号 padding 保留工具条用途即可 |
| 其余可点控件 pressed（v2.1 补，§2.8） | `QCheckBox::indicator` / `QRadioButton::indicator`：hover `border-color:@accent@`；`:pressed` 未选 `@selection@` 底 + `@accent@` 边，选中 `@accent-pressed@` 底 + 同色边；`QComboBox::drop-down:pressed` `@selection@`；`QHeaderView::section:hover` `@bg-hover@`、`:pressed` `@selection@`（§2.8 第 15 / 19 / 20 行） |
| 删除 | `btnSize`（sm/lg 6 处规则）与 `role`（4 处规则）——零 cpp 使用；各页需要的大按钮（校准 / 测试）在页面 QSS 内按 LDS 写 |
| 输入类（`QLineEdit/QComboBox/QSpinBox/QDoubleSpinBox/QDateEdit/QDateTimeEdit`） | `background:@bg-input@; color:@fg@; border:1px solid @border@; border-radius:4px; padding:6px 12px; min-height:24px; font-size:14px; font-family:"Microsoft YaHei","Segoe UI",sans-serif; selection-background-color:@selection@; selection-color:@fg@;` placeholder `@fg-disabled@`；hover `bg-hover` + `border-color:@accent@`；focus `border-color:@accent@`；disabled `bg-hover` + `fg-disabled@`；下拉列表 `bg-elevated` + border + radius 4，item hover `bg-hover`，selected `selection@` |
| `QCheckBox/QRadioButton` | indicator 16px；未选 `bg-input` + 2px `border-strong`（radio 圆形 radius 8）；选中 `@accent@` 实底 / `accent` 边；hover `border-color:@accent@`；disabled `border` + `bg-hover`（参照 `MotorControlDialog QRadioButton`） |
| `QGroupBox` | `background:@bg-panel@; border:1px solid @border@; border-radius:6px; margin-top:10px; padding:15px;`；`::title` 14px bold `@fg@`、`padding:0 15px`、`background-color:@bg-panel@`、`border-radius:4px 4px 0 0` |
| `QTableView`（默认） | `background:@bg-panel@; color:@fg@; border:1px solid @border@; border-radius:6px; alternate-background-color:@bg-base@; gridline-color:@grid-line@; font-size:13px;`；表头 `bg-elevated` 13px/500 `padding:8px`；item `padding:8px`，hover `hover-row`，selected `selection` + `fg` |
| `QScrollBar`（全局） | 轨道透明、8px、滑块 `scrollbar` radius 4、hover `scrollbar-hover`、无箭头；`min-width/min-height:20px` |
| `QToolTip` | `background:@bg-elevated@; color:@fg@; border:1px solid @border@; padding:5px;`（LDS plot toolbar 已用） |
| `QMenu` | 见 §4.4（拷贝 LDS `bui_menu.qss`） |

> 页面级 QSS 特异性更高，可覆盖公共默认；公共 QSS 只负责「LDS 默认长相」。**页面内禁止再写 `QPushButton { background:@success@ }` 这类泛规则**；`QMessageBox` 覆盖删掉，交公共 / LDS 消息框。**页面一旦用自己的选择器改了按钮的背景 / 边框 / 文字色，就必须在同文件补同前缀的 `:hover` 与 `:pressed`（§2.8 P1/P6）——否则公共 `QPushButton:pressed` 被页面规则压掉，按下无反应。**

### 4.3 外壳对齐 LDS

- **标题栏** `bui_title_bar.qss`：背景 `@bg-titlebar@`；`border-bottom:1px solid @border@`；标题 `13px/600`（LDS `BuiTitleBar_title`）；窗口按钮 `QToolButton` 透明、`@fg-secondary@`、`border-radius:4px`、hover `@bg-hover@` + `@fg@`、pressed `@border-strong@` + `@fg@`（§2.8 第 9 行，比 LDS 原值 `@border@` 提亮一阶）；关闭按钮 hover `@close-hover@` + `@accent-fg@`，pressed `@error@` + `@accent-fg@`（§2.8 第 10 行）。LMS 现有 `#closeBtn`/`QPushButton` 写法按 `bui_title_bar.qss` 的值改（不必改名 objectName）。
- **侧栏** `bui_mtool_bar.qss` + `bui_tool_button.qss`：拷贝 LDS 值（`@bg-panel@` 底；`BuiToolButton` 常态 `@fg-secondary@`，hover `@bg-hover@` + 左 3px `@border-strong@`，checked `@selection@` + 左 3px `@accent@`，disabled `@fg-disabled@`；图标 `qproperty-*IconColor` 四色令牌）。**v2.1 补 pressed（LDS 缺）**：未选中按下 `@selection@` + 左 3px `@accent@` + `@fg@`；`:checked:pressed` `@accent-pressed@` + 左 3px `@accent-fg@` + `@accent-fg@`（替换 v1.1 的 `@bg-active@`，该令牌 v2.0 已删，不补会掉样式）。
- **状态栏** `aui_status_bar.qss`：`@bg-titlebar@`、上边 1px `@border@`、文字 `@fg-secondary@`；保留 LMS 的 12px / 24px 高；`stateColor` 状态色用 `@success-text@` / `@warning-text@` / `@error-text@` / `@accent@`（info 类 → accent）；`default` → `@fg-secondary@`。

### 4.4 弹窗 / 菜单 / 输入对话框 / 图表控件（照 LDS 值）

| 文件 | 目标 |
| --- | --- |
| `bui/message/bui_message_box.qss` | 拷贝 LDS 值：`@bg-elevated@` + 1px `@border@` + radius 8px；label 14px、`margin:30px 20px 10px 15px`；按钮 `@accent@` 实底 + `@accent-fg@` + radius 5px + `padding:8px 16px` + 12px + `min-width:60px`，hover `accent-hover`，pressed `accent-pressed`；`[level="critical"]` 2px `@error@` 边 + label `@error@` bold；阴影 `qproperty-BGColor:@shadow@`（值 `#000000`/`#C4C9CE` 与 LDS `rgb(14,14,14)` 观感一致；保留 `shadow` 扩展）；critical 级别按钮按 §2.8 第 4 行（pressed `@error-bg@` + `@error@` 字 + 1px `@error@` 边） |
| `bui/message/bui_input_dialog.qss` | 对齐 LDS：卡片 `@bg-elevated@` + border + radius 8；输入下划线式 `border:none; border-bottom:1px solid @border-strong@`（或 LDS 对话框输入 6px 圆角，保持 LDS 写法）；按钮 accent 实底，hover `@accent-hover@`、pressed `@accent-pressed@` + 1px 下沉（§2.8 第 1 行） |
| `bui/message/bui_menu.qss` | 容器 `@bg-elevated@` + 1px `@border@` + radius 6px；项 radius 4px、hover `bg-hover`（或 `hover-row`）、选中 `@accent@` + `@accent-fg@` |
| `bui/plot/bui_custom_plot_preview.qss` | 拷贝 LDS qproperties：`BGColor transparent`、`axisColor_x/y @border-strong@`、`tickColor_x/y @border-strong@`、`tickLabelColor_x/y @fg-secondary@`、`showTick true`、`showTickLabels true`、`showSubTick false`、`gridPen` 见 LDS 文件（`@grid-line@` 实线）、`zeroLinePen @border@`、`legendColor @fg-secondary@` 无边框；`BuiCustomPlotViewToolbar` 拷 LDS：按钮 `bg-elevated` radius 5px 25×25，hover `bg-hover`，checked `accent` + `accent-fg`；**v2.1 补 pressed**：未选中 `@selection@`，`:checked:pressed` `@accent-pressed@` + `@accent-fg@`（固定 25×25 不做位移，§2.8 第 13 / 14 行） |
| 选择型号弹窗 `aui_select_model_dialog.cpp` / `aui_select_test_model_dialog.cpp` | 若已有独立 QSS（v1.1 在页面 QSS 内写的 `AuiSelectModelDialog` / `AuiSelectTestModelDialog` 规则）按 LDS `select_model_dialog.qss` 值（表格 `bg-base` / 斑马 `bg-panel` / 13px Consolas 选中 `accent` 白字加粗 / 表头 `bg-elevated` 13 bold、`border-bottom:2px solid @accent@` / 按钮 `16px bold` radius 4 `min-height:40px` accent 实底 / `QMessageBox QPushButton` 用 `@error@` 实底）**或**直接改回统一 QSS 引用；LDS 该文件在 qrc 中已登记 |
| `bui/file/bui_file_tree.qss`、`bui/info_list/*.qss` | 按 LDS 同名文件对齐令牌名（删旧名后跑 `fg-muted`→`fg-secondary`、`hover-tint`→`hover-row` 等替换即可，不重设计）；`bui_info_list_item.qss` 的 `QCheckBox::indicator` 补 hover `border-color:@accent@` 与 `:pressed`（未选 `@selection@` 底 + `@accent@` 边 / 选中 `@accent-pressed@`，§2.8 第 15 行）；顺带修 `QCheckBox:indicator:checked` 少一个冒号导致永不适配的写法（应为 `::indicator:checked`） |

### 4.5 提交

1 个 commit：`style(ui): 令牌与公共样式对齐 LDS 风格（阶段 0R）`，包含「令牌 43 个 + `bui_common.qss` 重写 + 外壳 + 弹窗 / 菜单 / 输入 / 图表控件 + 全量改名替换」。提交前 `git diff --stat` 复核只含 UI 文件 + `aui_page.cpp`（若有）。

---

## 5. 逐页面美化方案（以 LDS 对应页为准）

> 每页结构：**LDS 基准 → 目标形态（照 LDS）→ 与当前实现的差异 / 回正清单 → 验收**。页序即侧栏顺序；第 1–7 页已有 v1.1 实现（截至 `db0e77b`），做「回正」；第 8–9 页按 LDS 重做。

### 第 1 页 曲线校准 `AuiPageCalibration`

**LDS 基准**：`aui/page/page_calibration/aui_page_calibration.qss`

**目标形态（照 LDS）**
- 页面 `bg-base`；`AuiPageCalibration { color:@fg@ }`（删掉 `AuiPageCalibration *` 泛规则，按 LDS 仅根节点设色，必要时给子控件显式规则）。
- 左侧两张图：无卡片外壳（LDS 校准页图区直接铺在 `bg-base` 上），`BuiCustomPlotPreview` 透明底 + LDS qproperty 令牌；偏差曲线 `chart-1`、阈值线 `error`（LDS 为蓝/红，同观感）；空态 `chartEmptyHint` 13px `fg-secondary` 居中（保留）。
- 右侧 `ElementCalibrationInfo`：透明容器；`#modelInfo`、`#fittingInfo` 两块 **`bg-panel`** 面板（LDS 原样，无边框 / 无圆角——面板与页面同为深底但差一阶）。
- 型号名横幅 `#modelInfoShowNameT/R`：**实底 26px/700、`letter-spacing:1px`、`border-radius:10px`、`min-height:42px`、`border:2px solid` 同色、`AlignCenter`**；T = `@accent@` + `@accent-fg@`；R = `@success@` + `@accent-fg@`；未连接（`connected="false"`）= `@bg-hover@` + `@fg-secondary@`（参照 LDS 校准页未连接处理；若 LDS 用 `border-strong`，照 LDS）。
- 型号信息说明：`#modelInfoDescriptionTitle` 16px `fg-secondary`、`letter-spacing:2px`（**中文标签用微软雅黑，不套 Consolas**；LDS 此处是 Consolas，按 03 偏好改回雅黑并保留 16px/字距观感）；`#modelInfoShowDescription` 13px `@fg@`、`letter-spacing:1px`；`#buttonSelectModel` 6px 圆角 `@accent@` 实底 14px/450 `padding:8px 20px`。
- 连接状态块 `#modelInfoShowConnect`：**20px、`border-radius:10px`、`AlignCenter`**；默认 `bg-elevated` + `fg-secondary` + 1px `border-strong`；`[connected="true"]` = `success-bg` + `success` + 1px `success`；`[connected="false"]` = `error-bg` + `error` + 1px `error`；`partial`（T/R 只连一侧）按 LDS 无此态 → 用 `warning-bg` + `warning` + `warning` 边（或沿用当前逻辑但用 LDS 警告三件套）。
- 感测头信息：分区标题 16px `fg-secondary`；序列号 / 型号显示框 `bg-input` + 1px border + 6px 圆角；`#modelInfoShowSerialNumberR` 18px `@accent@`；`#modelInfoShowModelName` 18px `@success@`；序列号 title 14px；录入框 13px `bg-input` 6px 圆角。
- 拟合信息：瓦片 `#fittingStatTile` = `bg-input` + 1px `border` + **8px 圆角**；`#fittingStatTitle` 12px `fg-secondary`、`letter-spacing:2px`、居中；数值 20px/600 居中（LDS 的 `#fittingInfoShowNowDistance` 等 20px/600）；`#fittingInfoShowResult` 13px/600 `bg-input` + border + 8px 圆角 + `padding:6px 10px` 居中；`#fittingInfoShowStatus` **22px/600、Consolas、`border-radius:4px`、`padding:4px 12px`、`min-height:42px`、居中**（四色由 `resolveTokens` 内联，保留现有逻辑）。
- 操作区：`#buttonStart/#buttonStop` = **同为 `@accent@` 实底**、1px accent 边、**8px 圆角**、14px/600、`min-height:32px`、`padding:8px 20px`、`min-width:80px`；hover `accent-hover`、pressed `accent-pressed` + 同色边 + 1px 下沉（`padding:9px 20px 7px 20px`）、disabled `bg-hover` + `fg-disabled` + `border`。电机控制 / 使能 / 报警复位：**12px/800、`min-height:25px`、radius 8px、`@accent@` 实底**，pressed `@accent-pressed@` + 同色边 + 同高 padding 下沉；`#buttonMotorEN` 三态按 LDS `motorState`：`enabled` = `success-bg` + `success` + 1px success 边；`warning` = `warning-bg` + `warning` + 1px warning 边；`error` = `error-bg` + `error` + 1px error 边（`[motorState="error"]:disabled` 同值）；hover → 语义实底 + `fg-inverse` / `warning-fg` / `accent-fg`（LDS 原值）；**pressed → 保持 hover 的实底与文字色 + 1px 下沉（§2.8 第 8 行）**。**v2.1 必改**：删 `aui_page_calibration.cpp:2544-2573` 的内联 `setStyleSheet(ERROR_STYLE / WARNING_STYLE / ENABLED_STYLE)`，改 `setProperty("motorState", ...)` + `unpolish/polish`（§2.8 P5 示例）——内联样式优先级高于全局 QSS，会把 hover / pressed 全部屏蔽。
- `MotorControlDialog` / `AuiSelectModelDialog`（本页内已有规则）：按 LDS `MotorControlDialog`（无边框窗口 radius 0、`bg-elevated`、输入 4px 圆角 15px、按钮 4px 圆角 16px accent、radio 16px 2px 边）与 LDS `select_model_dialog.qss` 改写；`QMessageBox` 页面覆盖删除（公共 QSS 负责）。pressed：`MotorControlDialog QPushButton` / `AuiSelectModelDialog QPushButton` 均 `@accent-pressed@`（LDS 原值）；`MotorControlDialog QRadioButton::indicator:pressed` `@accent-pressed@`（LDS 原值）。

**回正清单（相对当前 `057296b` 实现）**
1. 浅底左色条横幅 → 实底 26px/700 10px 圆角横幅（含未连接态）。
2. 13px 胶囊连接 → 20px 状态块（10px 圆角淡底描边）。
3. 分区标题 16px/600 无字距 → LDS 16px + `letter-spacing:2px` `fg-secondary`；底部标签 13/12px 统一 LDS。
4. KPI 数值 / 标题字号回 20px 与 12px；瓦片保留 8px 圆角 `bg-input`。
5. `#buttonStart` 44px / radius 8 primary + `#buttonStop` 32px secondary → 同为 8px 圆角 32px accent 实底 14px/600；电机按钮 32px 高 13px → 12px/800 min-height 25px radius 8px。
6. 字体：`Microsoft YaHei UI` / `Bahnschrift` → LDS 三栈；中文标签不用 Consolas。
7. 圆角：4px 控件 → LDS 4/6/8/10（按选择器）；删除 `border-focus` / `fg-muted` / `*-tint` 旧令牌名。
8. **保留**：空态、右侧三卡布局、`applyThemeTokens`、theme listener；`resolveTokens` 内联状态样式**只保留纯展示控件**（`#fittingInfoShowStatus` 状态读数），`#buttonMotorEN` 三态改 `motorState` 动态属性 + QSS（v2.1，§2.8 P5）。

**验收**：已连接 / 未连接 / 单侧连接三态；启动 / 停止 / 使能三态 / 报警复位；`MotorControlDialog` 与选择型号弹窗；`QMessageBox(level=critical)`；深浅主题；不重启切主题后曲线与状态块同步换色；与 LDS 校准页并排对照（横幅 / 连接块 / 按钮 / 字体）；**按下态：启动 / 停止 / 电机控制 / 使能三态 / 报警复位 / 弹窗按钮逐一按住截图**（使能三态按下应切对应 `@*-bg@` 淡底描边，不能无变化）。

---

### 第 2 页 图像显示 `AuiPageImage`

**LDS 基准**：`aui/page/page_image/aui_page_image.qss`（LDS 已登记未加载，作风格参考）

**目标形态（照 LDS）**
- 页面 `bg-base`（无全局 `QWidget {}` 裸规则）。
- 图表容器：LDS `#ImageElementCalibrationPlots` = `@bg-panel@` + 1px `@border@` + **radius 8px** + `padding:10px`；图区透明底 + LDS qproperty；空态 13px `fg-secondary` 居中（保留）。
- 右侧操作列（180–200px，保留 v1.1 收敛）：LDS image 页的按钮 = **`@accent@` 实底、6px 圆角、13px/500、`padding:8px 16px`**；hover `accent-hover`，pressed `accent-pressed` + 同色边 + 1px 下沉（`padding:9px 16px 7px 16px`），disabled `bg-hover` + `fg-disabled`。四个按钮（读取图像 / 一键对准 / 保存图像 / 图像设置）在 LDS 原 QSS 里同为 accent —— 可按 LDS 原样全用默认按钮；若需区分，仅「读取图像」可保留 `btnType=primary`（等价）其余 `secondary`（4px 圆角，pressed 改 `@selection@` + accent 边），**默认按 LDS 原样**。
- 信息区：恢复 **`QGroupBox#infoGroup`**：`bg-panel` + 1px border + **6px 圆角** + `padding:15px` + `margin-top:10px`；`#infoGroup { border-left:3px solid @accent@; }`；`QGroupBox::title` 14px bold、`padding:0 15px`、`background-color:@bg-panel@`、`border-radius:4px 4px 0 0`（删除 v1.1 的 `#infoTitle` 独立卡片标题样式或保留标题 label 但走 title 样式）。
- 键值行：`QLabel` 13px；`#infoValue` = `@bg-input@` + 1px `@border@` + **4px 圆角** + `padding:6px 12px` + 13px；`:hover` `bg-hover` + `border-color:@accent@`；`#statusValue`：13px bold、`padding:6px 12px`、**6px 圆角**、`bg-input` + 1px border + `@success@` 文字（成功）/ `@warning@` / `@error@`（按 `state` 属性）。
- `ImageCtrlDailog`：按 LDS 的对话框写法（`bg-elevated`、6px 圆角输入 / 按钮、14px）；`ImageCtrlDailog QPushButton` pressed `@accent-pressed@` + 1px 下沉，`ImageCtrlDailog QRadioButton::indicator` 补 hover `border-color:@accent@` 与 `:pressed`（未选 `@selection@` 底 + `@accent@` 边 / 选中 `@accent-pressed@`，§2.8 第 1 / 15 行）。
- 曲线颜色（`aur_page_image.cpp` 1 处 `QColor(217,83,25)` 等）：→ `chart-1` / `error`，走 theme listener（保留）。
- 删除 v1.1 的 `AuiPageImage QLabel` 泛规则与 `role` 相关样式；`infoTitle` / `infoRow` 等 objectName 可保留，但样式改 LDS `QGroupBox` 形态。

**回正清单（相对当前 `ab8e8e4`）**：信息卡从「无边框卡片 + 16px/600 标题 + 13px 胶囊」→ LDS `QGroupBox` 6px + 键值盒 4px + 6px 状态块；按钮 14px 4px 描边次按钮 → LDS 13px 6px accent 实底（按 LDS 原样）；图表容器 `bg-elevated` → `bg-panel` + 8px + padding 10。

**验收**：无图空态 / 有图态 / 禁用态 / 信息卡 hover；深浅主题；切主题后曲线色刷新；与 LDS image QSS 关键值对照；**按下态**：四个操作按钮 + `ImageCtrlDailog` 按钮 / 单选项按住截图（pressed 应为 `@accent-pressed@` 变深 + 1px 下沉）。

---

### 第 3 页 精度测试 `AuiPageTest`

**LDS 基准**：`aui/page/page_accuracy_test/aui_page_test.qss` + `aui_page_test_table.qss`

**目标形态（照 LDS）**
- 页面 `bg-base`；`ElementTestInfo #testInfo { background:@bg-panel@; }`。
- 型号横幅 `#modelInfoShowName_T/_R`：**26px/700、radius 10px、`min-height:44px`、`AlignCenter`、实底**；`[connected="true"]`：T = `@accent@`；R = `@success@`（或按 LDS 单横幅统一 accent——LMS 双横幅保留蓝/绿语义，均 `accent-fg` 白字）；`[connected="false"]` = `@error@`（LDS 测试页原样）；默认 `@border-strong@`。
- 连接块 `#modelInfoShowConnect`：**20px bold、radius 8px、`bg-elevated` + `accent-fg`（未连接默认）→ `[connected="true"]` `@success@` 实底 → `[connected="false"]` `@error@` 实底**（照 LDS 测试页实底口径）。
- `#modelInfoDescriptionTitle` 16px `fg-secondary`；`#modelInfoShowDescription` / `#modelInfoShowIdentity` 13px `fg`；`#modelInfoIdentityTitle` 16px `fg-secondary`；`#modelInfoSerialNumberTitle` 14px；`#modelInfoShowSerialNumber` 20px `@success@` + `bg-input`；`#modelInfoShowWorkpieceDistance` 13px `@accent@` + `bg-input` radius 6；`#modelInfoShowSensorDistance` 13px `@success@` + `bg-input` radius 6；`#CollectionPosBox/#DynamicStaticAccBox` 12px radius 4 + `bg-input` + 1px border（或 LDS 的 4px 下拉，见 LDS `aui_page_test.qss`）。
- 操作按钮：`#buttonStart/#buttonStop` 照 LDS 测试页 = 14px/600、`min-height:32px`、radius 8px、`padding:8px 20px`、同为 `@accent@` 实底，hover `accent-hover`、pressed `accent-pressed` + 同色边 + 1px 下沉（`padding:9px 20px 7px 20px`）；`#buttonMotorControl` = 12px/800、`min-height:25px`、radius 8px accent 实底，pressed `accent-pressed` + 同高 padding 下沉；`#buttonOneKeyAlignment` 等同理（LDS 校验页按钮参数一致），pressed 同值；`#buttonSelectModel` / `#buttonDistanceShortcut` pressed `@accent-pressed@`（LDS 原值）；disabled `bg-hover` + `fg-disabled`。
- 结果 / 读数区：回 LDS 的大字号 bold 读数 → `#testInfoShowNowProductDistance` 类主读数 **28px/700 `@accent@`**；`#testInfoShowNowDistance` 类 20px/600；`#qlIntercept` / `#qlTestResult` 22px/700（`#qlTestResult[pass=true] @success@` / `[pass=false] @error@`）；`#qlMeasureRange` 16px/700；`#fittingStatTile`→`#testStatTile` 形态：`bg-input` + border + radius 8，`#testStatTitle` 12px/500 `fg-secondary`。KPI 栅格布局可保留（LDS 是同一组控件，视觉达标即可），但字号 / 颜色回 LDS。
- `#testInfoShowStatus`：14px/600、`bg-input`、radius 8、`padding:6px 10px`、min-height 20；`[status="true"]` `@accent@` 实底 + `accent-fg`；`[status="false"]` `@error@` 实底 + `accent-fg`（LDS 原样；也可换 `success/error` 淡底，但默认照 LDS）。
- 表格 `tableWidgetRunInfo`（`aui_page_test_table.qss`）：`border:1px solid @border@; background:@bg-panel@; gridline-color:@grid-line@; color:@fg@; font-size:10pt`（本方案统一为 **13px**，不用 pt）；alternate `bg-base`；item `padding:5px`、右 / 下 1px `grid-line`、`min-width:100px; max-width:200px`；表头 `bg-elevated` bold 12px `padding:5px` + 1px border；selected `selection` + `fg`；滚动条 12px 圆角 6（或统一全局 8px 圆角 4）；**纯黄 `#FFFF00` 行高亮 → `@warning-bg@` 底 + `@fg@` 文字**。
- 图表 6 条曲线：`chart-1..6`（正好是 LDS 的 MATLAB 六色）；图例 / 轴 / 网格按 §2.7。
- `AuiSelectTestModelDialog` 弹窗按 LDS `select_model_dialog.qss`（同第 1 页）；删除页内 `QMessageBox` 覆盖；弹窗按钮 pressed `@accent-pressed@` + 1px 下沉（§2.8 第 1 行）。

**回正清单（相对 `0c4328a`）**：浅底横幅 / 胶囊连接 → LDS 实底横幅 26px + 实底 20px 连接块（radius 8）；KPI 18px 数值 → LDS 20/22/28px 读数；按钮 44/32 主次 → LDS 同款 accent 8px 圆角 14px/600；表格 12px 表头/固定行高 → LDS test_table 值（13px，padding 5/8）；`#testInfoShowStatus` 胶囊 → LDS 14px/600 radius 8 实底条；`chart-*` 已改保持；`QMessageBox` 页内规则删除。

**验收**：有数据 / 无数据、表格选中行 + 高亮行（warning 淡底）、6 条曲线区分度、下拉展开、报告相关按钮不变、深浅主题、切主题 6 条曲线 + 坐标轴同步换色、与 LDS 测试页并排；**按下态**：启动 / 停止 / 电机控制 / 一键对准 / 距离快捷键 / 选择型号逐一按住截图（pressed 均为 `@accent-pressed@` 变深 + 1px 下沉）。

---

### 第 4 页 数据库 `AuiPageDatabase`（Head / View / Info / Report）

**LDS 基准**：`page_database/aui_page_database.qss` + `head` + `view` + `info` + `report` + `aui_page_database_info.qss`（LDS 另有 `aui_page_database_info.qss` 对应卡片组件）

**目标形态（照 LDS）**
- 页面 `bg-base`。
- 头部 `ElementDatabaseHead` → LMS `AuiPageDatabaseHead`：`background:@bg-elevated@; color:@fg@;` 内部 `QLabel` 透明 + `fg`；`QLineEdit/QComboBox/QDateEdit` = `bg-input` + 1px border + **4px 圆角** + `padding:2px 6px`（或统一 6px 12px，取 LDS database head 的值 4px/2px 6px）；类别导航 `#buttonCalibarion/#buttonModule/#buttonTest`（LMS 对应 `AuiPageDatabaseHead_page_calibration` 等）= 透明底 + `fg-secondary`；`:hover { color:@fg@; border-left:10px solid @accent@; }`；`:checked { color:@fg@; background:@bg-hover@; border-left:10px solid @accent@; }`；`#buttonRefresh` / 导入 = `@accent@` 实底 + radius 5 + `accent-fg`，hover `accent-hover`——**删除 v1.1 的分段胶囊与 `cat-*` 色条**。**v2.1 补 pressed**：类别导航 `:pressed { color:@fg@; background:@selection@; border-left:10px solid @accent@; }`（未选中 / 选中都适用，§2.8 第 17 行）；`#buttonRefresh` / 导入 pressed `@accent-pressed@` + 1px 下沉；头部 `QCheckBox::indicator` / `QComboBox::drop-down` 按 §2.8 第 15 / 19 行。
- 详情 `ElementDatabaseInfo`：`#modelInfoShowName` → LMS `AuiPDIC_infoShow_name`：`background:transparent; color:@fg@; font-size:20px; font-weight:bold; border-left:10px solid @accent@; padding-left:10px;`（即 LDS 的 20px 模型名 + 10px 左条，不再用实底横幅 / 16px）；`#productInfoDescriptionTitle/#modelInfoDescriptionTitle` 14px `fg`；描述 13px `fg-secondary`；`#adjInfoShowResultVal` 13px `fg-secondary`；`#adjInfoShowResult` = `border-radius:6px; color:@accent-fg@; background:@success@; AlignCenter`（合格 = 成功实底）；`#adjInfo { background:@bg-panel@; }`（三块信息面板 `bg-panel`）；`#labelSelect` 右 1px `border`；预览按钮 `#buttonXLSX/#buttonPDF` 透明 + `fg` + 下划线，hover `accent`，pressed `@selection@` + `@fg@` + 1px 下沉；导出按钮 `#buttonOutXLSX/#buttonOutPDF` accent 实底 radius 5 + `accent-fg`，hover `accent-hover`，pressed `@accent-pressed@` + 1px 下沉（§2.8 第 1 / 18 行）。
- 表格 `AuiPageDatabaseView`：LDS `aui_page_database_view.qss`：`QTableView` `bg-panel`、alternate `bg-base`、gridline `grid-line`、selection `selection` + `fg`、item hover `hover-row`；表头 `bg-elevated`、`padding:4px`、右 / 下 1px `border`、hover `bg-hover`、checked `selection`；滚动条 10px radius 5（可统一全局 8px）；保留空态。
- 迷你图（6 个）：容器背景 `bg-transparent` / 卡片 `bg-panel`；轴 / 刻度 / 网格走 `applyThemeTokens`；柱 `chart-1`（`#0072BD` 或 LDS database 的 `QColor(0,125,253)` 观感）、底槽 `bg-hover`（替换 `QColor(100,100,100)`）；分类色表 `g_baseColor` 8 色（含 `#30FF00` 霓虹）→ 删除，柱统一 `chart-1` 或 `chart-1..6` 循环但**不用霓虹**；Y 轴刻度不裁切（保留 v1.1 最小图高 / 左边距改善，`axis tick 数≤4` 可保留）。
- 导出 / 报告弹窗 `AuiPageDatabaseReport`：`baseBox` = `bg-panel` + radius 8；`title` 18px bold；字段 / 值 12px（`fg` / `fg-secondary`）；进度条 `bg-input` radius 5 + chunk `success`；`startButton` / `returnButton` = accent 实底 radius 5 `min-height:25px` `max-width:80px`（LDS 原样），hover `accent-hover`，pressed `@accent-pressed@`（固定 25 高，不做位移，§2.8 第 1 行）。
- 头部工具条卡片（v1.1 新加）→ 按 LDS database head 是**平铺头部条**（`bg-elevated`），不需要外圈卡片边框 + padding；可保留内部间距，但外框 / 圆角 / 类别色条要回 LDS。

**回正清单（相对 `afc8326`）**：类别分段胶囊 + `cat-*` 色条 → LDS 文字导航 + 10px accent 左条；详情模型名 16px/600 → LDS 20px bold + 10px 左条；`bg-elevated` 卡片三段 → LDS `bg-panel` 信息块（`ElementDatabaseInfo` 结构）；导出按钮 14px 4px → LDS radius 5 accent；表格 / 头部控件改 4px；迷你图柱色改 chart-1；保留 v1.1 的迷你图不裁切与空态。

**验收**：两个库切换、筛选、选中行加载详情、迷你图无裁切、导出按钮禁用 / 可用、报告弹窗、深浅主题、切主题迷你图换色、与 LDS 数据库页并排；**按下态**：类别导航（未选 / 已选各一）、刷新 / 导入、导出、预览文字按钮、报告弹窗按钮逐一按住截图。

---

### 第 5 页 更改数据 `AuiPageDataModify`

**LDS 基准**：`aui/page/page_data_modify/page_data_modify.qss`（同时是全项目通用控件样板）

**目标形态（照 LDS）**
- 页面 `bg-base`；`QWidget` 规则限 `AuiPageDataModify` 前缀（不要裸 `QWidget {}` 污染全局）。
- 标签 `QLabel`：14px、`fg-secondary`、`font-weight:500`、微软雅黑 / Arial 栈。
- 输入 / 下拉：14px、`bg-input`、1px `border`、**radius 4px**、`padding:6px 12px`、`min-height:24px`；hover `bg-hover` + `border-color:@accent@`；focus `border-color:@accent@`；placeholder `fg-disabled`；下拉列表 `bg-elevated` + border + radius 4，selected `selection`。
- 按钮：14px/500、**radius 4px**、`padding:6px 16px`、`min-height:24px`；primary = accent 实底（LDS），hover `@accent-hover@`、pressed `@accent-pressed@` + 同色边 + 1px 下沉（`padding:7px 16px 5px 16px`）；secondary = `bg-elevated` + 1px `border@` + `fg`，hover `bg-hover` + accent 边，pressed `selection` + 保持 accent 边 + 同上 1px 下沉；disabled `bg-hover` + `fg-disabled`；`QComboBox::drop-down:pressed` `@selection@`（§2.8 第 1 / 2 / 19 行）。
- 表格：13px、`bg-panel` + 1px border + **radius 6px**、alternate `bg-base`、gridline `grid-line`；表头 `bg-elevated` 13px/500 `padding:8px`；item `padding:8px`，hover `hover-row`，selected `selection` + `fg`；补空态「暂无数据」。
- 布局：保留 v1.1 的两卡结构 / 输入列最大宽 360 / 分段选择（数据表切换用 LDS 风格的分段或 secondary 按钮组，不要原生 radio 圆点）——若 v1.1 的分段胶囊已做，按 LDS 圆角 4 / accent 实底选中态保留；「更新数据」按钮位置保留在表格上方右侧，按 LDS primary 样式。**v2.1 按下反馈**：分段若保留原生 `QRadioButton`，`::indicator` 补 hover `border-color:@accent@` 与 `:pressed`（未选 `@selection@` 底 + `@accent@` 边 / 选中 `@accent-pressed@`，§2.8 第 15 行）；若用分段胶囊（accent 实底选中态），未选 pressed `@selection@` + `@fg@`（同 secondary），选中 pressed `@accent-pressed@`。
- 删除 `QWidget` 裸选择器，改 `AuiPageDataModify` 前缀。

**说明**：LDS 页面类不在当前 LDS 源码中，但有完整 `page_data_modify.qss`（qrc 登记），故按该文件逐值实现。

**验收**：库切换、搜索、无数据 / 有数据、更新按钮 disabled / enabled、下拉展开、深浅主题、与 LDS data-modify QSS 数值对照；**按下态**：primary / secondary（更新按钮、取消等）、分段选项、下拉箭头逐一按住截图。

---

### 第 6 页 电机控制 `AuiPageMotorControl`

**LDS 基准**：`aui/page/page_motor_control/aui_page_motor_control.qss`

**目标形态（照 LDS）**
- 页面 `bg-base`；去掉页面外框（LDS `AuiPageMotorControl` 只设 `background:@bg-base@`）。
- 按钮 `QPushButton`：14px、`padding:8px 16px`、radius 6px、**`@accent@` 实底** + `accent-fg`；hover `accent-hover`；pressed `accent-pressed` + 同色边 + 1px 下沉（`padding:9px 16px 7px 16px`）；disabled `bg-hover` + `fg-disabled`（LDS motor 页默认就是 accent，方向键 / 回零 / 复位等不再区分 secondary 描边——如保留方向键为 secondary 则须统一 4px 次按钮，但默认照 LDS 全部 accent）。**v2.1**：v1.1 用 `[objectName*="Back"]` 等属性选择器单独写了常态 / hover，若回正后仍保留任何属性组常态覆盖，必须在同前缀补 `:pressed`（次按钮 `@selection@` + accent 边 / accent 实底 `@accent-pressed@`）——否则其特异性压掉页面通用 `QPushButton:pressed`，按下无反应（§2.8 P6）。
- 输入 `QLineEdit`：radius 6px、`padding:10px 12px`、14px、`bg-input` + 1px border + focus `@accent@`；`QComboBox`：radius 6px、`padding:8px`、14px、`min-width:180px`；`QProgressBar`：radius 6px、`bg-input`、chunk `accent` radius 5。
- 标签 `QLabel`：13px、无 padding、透明底。
- 模块容器：`#BottomModule` 等大模块 `bg-panel` + 1px border + radius 8px；`#leftTopModule5` / `#rightTopModule3` 等子模块 `bg-elevated` + radius 8px（hover border `accent` 或 bg 不变）；**取消多色左边框**（v1.1 改法保留：统一 accent 或白板）——LDS 本身无彩色左条，按 LDS 的 `bg-panel` / `bg-elevated` 层级即可。
- 使能按钮三态（LDS 实底口径，保留现有 `objectName*="Enable"` + `isEnabled`/`isReady` 属性选择器与 `unpolish/polish`）：`[isEnabled=false][isReady=true]` → `@warning@` 实底 + `@warning-fg@`；`[isEnabled=true][isReady=true]` → `@success@` 实底 + `@accent-fg@`；`[isReady=false]` → `@error@` 实底 + `@accent-fg@`；hover 保持原色（LDS）；**pressed 按 §2.8 第 5–7 行切淡底描边**：warning → `@warning-bg@` + `@warning@` 字 + 1px `@warning@` 边；success → `@success-bg@` + `@success@` 字 + 1px `@success@` 边；error → `@error-bg@` + `@error@` 字 + 1px `@error@` 边，三者都 + 1px 下沉；`:pressed` 选择器必须重复 `[objectName*="Enable"]` 全部属性条件（P6）。
- `RelativeAbsolute`：`isRelative=true` → `@warning@` 实底（`@warning-fg@`）；`isRelative=false` → `@success@` 实底（`@accent-fg@`）；pressed → 对应 `@warning-bg@` / `@success-bg@` + 语义字 + 1px 语义边 + 1px 下沉（§2.8 第 5 / 6 行），选择器重复属性条件。
- 状态输入 `StepValue` / `Position` / `ErrorCode`：`bg-input` + 1px border；限位指示 `QLabel[objectName*="Image"]`：20×20、radius 10px、`@border-strong@`；`[enabled=true]` → `@error@`；`[enabled=false]` → `@border-strong@`。
- 底部调试按钮「测试按钮1-4」：保留功能与位置，按 v1.1 已降级为 ghost（透明、`fg-secondary`、hover `bg-hover`）——LDS 无此区，按 LDS 的透明工具按钮语言即可；不删除；pressed `@selection@` + `@fg@` + 1px 下沉（§2.8 第 3 行）。
- 6 轴标题 / 状态读数：按 LDS 的 14px bold 标题、13px 标签、20px 状态读数。

**回正清单（相对 `6984ab4`）**：默认按钮从 secondary 描边 / 32px / 4px → LDS accent 实底 6px / padding 8 16；使能三态从「淡底描边」→ LDS motor 页实底 warning/success/error（hover 不变色；**pressed 切 `@*-bg@` 淡底描边**，§2.8）；模块容器统一 `bg-panel` / `bg-elevated` + radius 8；输入回到 6px 圆角（LDS motor 页的值）；去掉 v1.1 加的彩色边框/分类色；保留属性选择器与状态逻辑；**所有 `[objectName*=...]` 属性组按钮补同前缀 `:pressed`（P6）**。

**验收**：6 轴卡 + 5 状态卡；运行 / 停止 / 限位 / 报警、使能三态、相对 / 绝对；调试按钮弱化不误触；深浅主题；与 LDS motor 页并排；**按下态**：使能三态（各按一次，应切 `@warning-bg@` / `@success-bg@` / `@error-bg@` 淡底）、相对 / 绝对、方向 / 回零 / 复位、舵机微调、测试按钮 1–4 逐一按住截图。

---

### 第 7 页 用户登录 `AuiPageUserLogin`

**LDS 基准**：`aui/page/page_user_login/aui_page_user_login.qss`（LDS 最新 2026-11-02 重构版）；LDS `aui_page_user_login.cpp:867` 创建 `#loginCard` 容器

**目标形态（照 LDS 登录页）**
- `AuiPageUserLogin`：对角渐变 `qlineargradient(x1:0,y1:0,x2:1,y2:1, stop:0 @bg-base@, stop:0.55 @bg-elevated@, stop:1 @bg-base@)` + 1px `@border@` + radius 8px。
- 在 `aui_page_user_login.cpp` 用一层纯布局容器 `#loginCard`（透明，宽 420px）包住现有表单控件（**不删改控件与信号槽**；新增展示容器按 §1.2 布局边界）。
- `#titleLabel` 26px bold、`letter-spacing:3px`、微软雅黑、居中、`margin-bottom:8px`；`QLabel` 15px `fg`。
- `QLineEdit`：胶囊 radius 22px、`padding:11px 20px`、15px、`bg-input`、1px `border`、`min-height:22px`、`selection-background-color:@accent@` + `accent-fg`；focus 1px `@accent@` 边。
- `QPushButton`（默认 / 注册）：胶囊 radius 22px、`bg-elevated` + 1px `border`、`padding:10px 20px`、15px；hover `bg-hover` + `border-strong`；pressed `bg-panel` + 1px 下沉（`padding:11px 20px 9px 20px`，§2.8 第 21 行）；disabled `bg-panel` + `fg-disabled`。
- `#loginButton`：横向渐变 `@accent@ → @accent-hover@`、`border:none`、radius 22px、`accent-fg`、bold、`letter-spacing:8px`、17px、`min-height:24px`；hover 渐变反向；pressed `accent-pressed` + `padding:12px 20px 10px 20px`（1px 下沉）；disabled `bg-hover` + `fg-disabled`。
- `#logoutButton`：`@error@` 实底、radius 22px、15px；hover 保持 `@error@`（LDS）；**pressed `@error-bg@` + `@error@` 字 + 1px `@error@` 边 + 1px 下沉（§2.8 第 4 行）**。
- `#userInfoButton/#saveInfoButton/#changePasswordButton`：`@accent@` 实底、radius 22px、15px；hover `accent-hover`；pressed `accent-pressed` + 1px 下沉；`#changePasswordButton:disabled` `bg-hover` + `fg-disabled` + border。
- `#userInfoLabel`：24px bold、`letter-spacing:4px` 居中。
- `#statusLabel`：13px、`padding:9px 14px`、**radius 10px**、`bg-input` + 1px `border` + `fg-secondary`、居中、`margin-top:4px`；**状态色复用 `AuiStatusBar::updateStateColor` 写入的 `stateColor` 属性**（`ok/err/warn/info/default`）：QSS 写 `#statusLabel[stateColor="ok"] { color:@success-text@; border-color:@success@; background:@success-bg@; }` 等；`err` → error 系列；`warn` → warning 系列；`info`/`default` → `fg-secondary`（无需新增 setText 改动）。
- `#showPasswordButton` / `#rememberCheck`：按 LDS `#showPasswordSwitch, #rememberCheck` 开关形态（若 LMS 控件是 `QPushButton` 显示密码，可按 LDS 默认胶囊按钮样式或开关；选项：显示密码按钮 = 透明文字按钮 `fg-secondary` 13px，hover `bg-hover` + `fg`，pressed `@selection@` + `@fg@` + 1px 下沉（§2.8 第 3 行）；记住密码 checkbox 用 LDS 的 40×22 径向渐变 indicator，含 LDS 的 `::indicator:pressed` / `:checked:pressed` 径向渐变（§2.8 第 16 行），QSS 选择器按 LMS 实际类名适配）。
- `QDialog`（注册 / 修改密码）：`bg-elevated` + 1px `border@` + radius 8px；`QLabel` 14px；`QLineEdit` 1px border + radius 6px + `padding:8px 12px` + 14px + `bg-input`（focus accent 边）；`QPushButton` `padding:8px 16px`、14px、`min-height:36px`、radius 6px（primary accent / secondary bg-elevated，pressed 分别为 `@accent-pressed@` / `@selection@` + 1px 下沉）。
- 密码要求提示 已统一为 `#passwordHint`（主页面 + 注册对话框）→ 12px `fg-secondary` 斜体（已符合，改令牌名时保留）。
- 注册按钮按 LDS：默认 `QPushButton` 胶囊样式（不是绿色实底）。

**回正清单（相对 `db0e77b`）**
1. `AuiPageUserLogin` 根节点加 1px `@border@` + radius 8px（LDS `AuiPageUserLogin` 有边框 / 圆角；当前只有渐变）。
2. `QLabel` 14px → 15px；`#titleLabel` 加 `letter-spacing:3px`；`#userInfoLabel` 18px/600 → 24px/700 + `letter-spacing:4px`。
3. `QLineEdit`：去掉 `min-height:44px; max-height:44px; padding:0 18px` → `padding:11px 20px; min-height:22px`；focus `border-focus` → `@accent@`；disabled `bg-disabled` → `@bg-panel@` + `@fg-disabled@`。
4. `QPushButton`（默认 / `#registerButton`）：去掉固定 40 / 44px 高度与 `font-weight:600` → `padding:10px 20px`、15px、radius 22px、`border` 1px；hover `bg-hover` + `border-strong`；pressed `bg-panel`；disabled `bg-panel` + `fg-disabled`。`#registerButton` 与默认一致（非强调）。
5. `#loginButton`：`border:none`（当前 1px accent 边）、`letter-spacing:8px`（当前 4px）、`min-height:24px; padding:11px 20px`（当前固定 44px）。
6. `#saveInfoButton` 保持 accent 实底；`#userInfoButton` / `#changePasswordButton` 描边次按钮 → **accent 实底胶囊**（hover `accent-hover`，pressed `accent-pressed` + 1px 下沉，disabled `bg-hover` + `fg-disabled` + border）；`#logoutButton` 透明描边 + 红字 → **`@error@` 实底 + `@accent-fg@`**（hover 保持 `@error@`；press 切 `@error-bg@` 淡底红字 + 1px 下沉，§2.8 第 4 行）。
7. `#statusLabel`：固定 32px 高 + radius 16 + `padding:0 16px` → `padding:9px 14px`、radius 10px、`bg-input@` + 1px `@border@`；`[stateColor="ok"]` → `success-bg` + `success` 边 + `fg`（或 `success-text`）；`err` / `warn` 同理换 `error-bg/error`、`warning-bg/warning`；`info` 按 §2.6 C5 归并到 `accent` 或 `fg-secondary`（LDS 无 info 态）；`default` → `fg-secondary`。
8. `#showPasswordButton` 保留透明文字按钮（`fg-secondary` 13px，hover `bg-hover` + `fg`，pressed `@selection@` + `@fg@` + 1px 下沉，去掉边框 / 固定 44px 高）；`#rememberCheck` indicator 16px 方形 → 照 LDS `#showPasswordSwitch, #rememberCheck` 原 QSS：40×22、radius 11px、1px `border-strong` 槽 + 径向渐变旋钮（未选 `bg-input` 槽 + `fg` 钮；checked `accent` 槽 + `accent-fg` 钮；hover 边 `accent`；`:pressed` / `:checked:pressed` 径向渐变照 LDS 原值；disabled 灰槽灰钮），标签 13px `fg-secondary`、`spacing:8px`。
9. `QDialog`：输入 `border-radius:22px; min-height:40px` → radius 6px、`padding:8px 12px`、`min-height:24px`；按钮 `border-radius:20px; min-height:36px` → radius 6px、`padding:8px 16px`（primary accent 实底 / secondary `bg-elevated` + border）；`QDialog` 本身保留 `bg-elevated` + 补 1px border + radius 8px。
10. 可选：在 `aui_page_user_login.cpp` 增加透明容器 `#loginCard`（宽 420px）包住表单，对齐 LDS 结构；不改控件与信号槽。

**验收**：登录页 / 登录后个人中心 / 注册对话框 / 修改密码对话框 4 态；错误提示态（`stateColor=err`）；Tab 顺序 & 回车登录不变；深浅主题；不重启切主题后渐变底、胶囊、状态条正常；与 LDS 登录页并排；**按下态**：登录按钮 / 注册 / 退出登录（应切 `@error-bg@` 淡底红字）/ 个人信息三按钮 / 开关 / 显示密码 / 对话框按钮逐一按住截图。

---

### 第 8 页 设备信息 `AuiPageDeviceInfo`

**LDS 基准**：`aui/page/page_device_info/aui_page_device_info.qss`（LDS 314 行）

**目标形态（照 LDS）**
- 页面 `bg-base`（`QWidget { background:@bg-base@; color:@fg@; font-family:"Microsoft YaHei","Arial",sans-serif; }` 放页面 QSS 且限定作用域；避免裸 `QWidget` 污染——LDS 原文件是裸的，LMS 按「只用页面前缀」落地亦可，视觉同）。
- `QGroupBox`：`bg-panel` + 1px `border` + **radius 6px** + `margin-top:10px` + `padding:15px`；`::title` 14px bold `fg`、`padding:0 15px`、`background-color:@bg-panel@`、`border-radius:4px 4px 0 0`。
- 类别左边框：控制器 `3px @success@`；软件 `3px @accent@`（LDS 原为 info，已删 info → accent）；历史 `3px @warning@`；**取消整组 hover 变底色**（LDS 文件里 `QGroupBox:hover` 只变 border-strong；照它只变 border 即可）。
- `.infoLabel` 13px/500 `fg-secondary`、`min-width:90px`、`padding-right:10px`；`.infoValue` 13px `fg`、`bg-input` + 1px border + **radius 4px** + `padding:6px 12px`；hover `bg-hover` + `border-color:@accent@`。
- `.statusValue`：bold、`padding:6px 12px`、**radius 6px**、`min-width:80px`、居中、1px border（成功 / 警告 / 错误用对应三件套）。
- `.deviceImage`：radius 8px、`bg-elevated` + 1px border + `padding:15px`；hover `border-color:@accent@`；`.defaultDeviceImage`：`fg-secondary` 14px、1px dashed `border-strong`、radius 8px、`padding:40px`、`bg-input`；`.deviceImageButton` 透明无边框，hover `bg-hover` radius 8，pressed `selection`。
- `.updateHint`：`@success@` 12px `padding-left:8px`；`.historyValue`：12px `fg`、`bg-input` + 1px border + **radius 8px** + `padding:15px`；`span`（日期）`@accent@` bold；hover `bg-hover` + border-strong。
- `QProgressDialog`：`bg-elevated` + 1px border + radius 0（无边框窗口）；label 14px；progress bar `bg-input` + border radius 4 + 12px + height 18；chunk `@accent@` radius 3；按钮 accent 实底 radius 4 `padding:6px 20px` min-width 72 14px，hover `@accent-hover@`、pressed `@accent-pressed@` + 1px 下沉（`padding:7px 20px 5px 20px`）。
- 版本选择对话框：`.VersionSelectorDialog` `bg-elevated` + 1px border + **radius 0**（无边框自绘标题栏去圆角）；label 13px；`.infoLabel` 14px bold；`QListWidget` `bg-input` + border + radius 6 + 13px + selection `selection`；item `padding:8px 12px` + 底 1px `border`，hover `bg-hover`；`.changelogArea` `bg-input` + border + radius 6 + padding 12 + 13px `fg-secondary`；按钮 radius 6 `padding:8px 20px` 13px/500：`:default` accent 实底、pressed `@accent-pressed@`（LDS 原值）；`.cancelBtn` `bg-hover` + border，hover `@accent@` 边、**pressed `@selection@` + `@accent@` 边 + 1px 下沉（`padding:9px 20px 7px 20px`）**（v1.1 无 pressed，§2.8 第 2 行）；`.deviceImageButton` pressed `@selection@`（LDS 原值，§2.8 第 23 行）；标签 `.versionTag/.latestTag` → `success-text`（或 `@success@`，按 LDS）；`.typeTag` → `warning-text`；`.currentTag` → `accent`。
- 令牌化 HTML / `QColor`：`aui_device_info.cpp` 23 处硬编码色（`#4CAF50 #2196F3 #e0e0e0 #1a3a5c #8BC34A` + `text-shadow`）→ 用 `BuiStyleFile::resolveTokens` 取 §4.1 令牌并注册 `addThemeListener` 在主题切换时重生成 HTML / 列表项；**去掉 `text-shadow` 发光**。

**当前状态**：未动（原始基线），无实机截图 → 阶段 0R 后按 §7.3 补拍基线（浅色主题下历史 HTML 可读性重点检查）。

**验收**：三卡 + 版本对话框 + 滚动条；设备图加载 / 默认图两态；浅色主题历史文本可读；不重启切主题后历史 HTML / 列表色同步换色；与 LDS 设备信息页并排；**按下态**：设备图按钮、版本选择「确定 / 取消」、进度对话框取消按钮逐一按住截图。

---

### 第 9 页 设置 `AuiPageGlobalSettings`（`BuiSettingsWidget`）

**LDS 基准**：`bui/settings/bui_settings_item.qss`（94）`bui_settings_items.qss`（10）`bui_settings_list.qss`（53）`bui_settings_widget.qss`（23）`bui_settings_dialog.qss`（7）+ `bui_file/bui_file_tree.qss`（如需）

**目标形态（照 LDS）**
- 先比对 LMS 与 LDS 的 `bui/settings/*.qss` 差异（v1.1 之前两者同源、后 LMS 改过令牌名）：按 LDS 原值恢复——列表容器透明；`BuiSettingsWidget` `bg-panel`；设置项 `BuiSettingsItem`：标题 12px bold、描述 12px `fg-secondary`、`padding:10px` + `padding-right:20px`、hover `bg-hover`（LDS 是 `@bg-hover@`，不是 `hover-row`）；项内 `QWidget` 背景 `bg-elevated`、`QLineEdit` 下划线式 `border-bottom:1px solid @border-strong@`；`QCheckBox` indicator 选中 `@success@` / 未选 `@border-strong@`；返回按钮照 LDS（`bui_settings_widget.qss` 中定义：`#BuiSettingsWidget_returnButton` accent 实底、80×25、5px 圆角、`margin-right:30px`，hover `accent-hover`、pressed `accent-pressed`——按 LDS 原样，不改成 32px secondary）。**v2.1 补 pressed**：设置项内 `BuiSettingsItem QPushButton` 按 LDS 补齐 hover `@accent-hover@`、pressed `@accent-pressed@` + 1px 下沉（v1.1 LMS 两个状态都缺，§2.8 第 22 行）；`BuiSettingsItem QCheckBox::indicator` 补 hover `border-color:@accent@` 与 `:pressed`（§2.8 第 15 行）；`QComboBox::drop-down:pressed` `@selection@`；返回按钮 80×25 为固定尺寸，pressed 只变色不位移。
- `BuiSettingsDialog`：`bg-elevated` + `padding-top:10px` + **radius 10px** + `min-width:500px; min-height:400px`（LDS 原值）。
- 不改 `BuiSettingsItem` / `BuiSettingsWidget` 的取值、保存逻辑；如调间距只加 `setSpacing` / `setContentsMargins` 常数。
- 设置页是主题切换入口：切主题经 `DrvSettings::signalSettingsChanged` → `BuiStyleFile::setTheme()` 实时生效（无需重启）；验收时停留 1 秒截图再切回。

**当前状态**：未动（原始基线）→ 阶段 0R 后按 §7.3 补拍基线。

**验收**：设置列表（下拉展开 / 输入聚焦 / 返回按钮 hover）；深浅主题实时切换；只读点开确认保存行为无异常；与 LDS 设置页对照；**按下态**：返回按钮、设置项内按钮、复选框、下拉箭头逐一按住截图。

---

### 5.10 公共弹窗与全局收尾（并入第 9 页提交）

- `bui_message_box.qss`、`bui_input_dialog.qss`、`bui_menu.qss`、`bui_file_tree.qss`、`bui_info_list*.qss`、`bui_custom_plot_view_toolbar.qss`、`bui_custom_plot_preview*.qss` 已在 §4.4 对齐 LDS；本阶段再核对一次（删页面级 `QMessageBox` 覆盖残留、`QDialog` 覆盖统一）。
- 删除 LMS 自定义且 LDS 没有的 QSS 规则：`role=`、`btnSize`、QSS 里的 `#passwordHint` 等按新 objectName 统一。
- v2.1：按 §2.8 的 24 类逐项复核 pressed 覆盖与 G9 / G10 0 违例；`bui_tool_bar.qss` 只有背景 / 内边距、没有可点控件，不算 pressed 缺口。

---

## 6. 实施顺序与工作量

| 阶段 | 内容 | 交付物 | 预估 |
| --- | --- | --- | --- |
| 0R | 令牌收敛 43 个（§4.1）+ `bui_common.qss` 重写 + 外壳 + 弹窗 / 菜单 / 输入 / 图表控件 + **按下反馈（§2.8，含 G9 / G10）** + 全量改名替换 | 1 commit + 深浅主题壳层截图 + 不重启切主题验证 + pressed 截图 | 2–2.5 天 |
| 1R | 曲线校准回正（体量最大，定调页） | 1 commit + 截图 | 0.5–1 天 |
| 2R | 图像显示回正 | 1 commit + 截图 | 0.5 天 |
| 3R | 精度测试回正 | 1 commit + 截图 | 0.5–1 天 |
| 4R | 数据库回正（5 个 QSS + 迷你图） | 1 commit + 截图 | 0.5–1 天 |
| 5R | 更改数据回正（按 LDS data-modify） | 1 commit + 截图 | 0.5–1 天 |
| 6R | 电机控制回正（按 LDS motor） | 1 commit + 截图 | 1 天 |
| 7R | 用户登录回正（按 LDS 登录页） | 1 commit + 截图 | 0.5 天 |
| 8 | 设备信息（含补拍基线 0.5 天） | 1 commit + 截图 | 1–1.5 天 |
| 9 | 设置 + 公共弹窗收尾 | 1 commit + 截图 | 0.5–1 天 |
| 合计 | | 10 个 commit | **8–12.5 人天** |

**每页实施循环（固定 6 步）**

1. 读该页 QSS + cpp 中样式相关代码，对照 §5 本页「目标形态 / 回正清单」列出差异。
2. 只改本页 UI 文件（QSS 为主，cpp 仅样式 / 属性 / 布局常数）。
3. `cmake --build build-qt -j 16` → 0 错。
4. 启动 `bin\LMS_Production_System.exe`，逐状态实机截图（深色 + 浅色，2560×1600 @125% DPI）；**逐页把每个可点按钮从 hover 按住到松开过一遍，确认 pressed 有可见变化（§2.8 P1/P2）并留存重点按钮 pressed 截图**。
5. 对照 §7 清单 + LDS 对应页并排核对（必要时修一轮）。
6. 只 `git add` 本页文件 → commit（`style(ui): <页面名>页面回正为 LDS 风格（不改业务逻辑）`）→ 截图归档 `视觉稿/验收/<页面>_<日期>/`。

---

## 7. 验收标准与方法

### 7.1 每页截图清单

| 页面 | 必拍状态 |
| --- | --- |
| 外壳（0R） | 主窗体默认、侧栏 hover / 选中、标题栏按钮 hover / 关闭 hover、状态栏（含 stateColor 4 态）；**v2.1 加拍**：侧栏 pressed（未选 / 已选各一）、标题栏最小化 / 最大化 pressed、关闭按钮 pressed、图表工具条按钮 pressed / checked+pressed |
| 曲线校准 | 已连接、未连接、单侧连接（partial）、启动 hover、停止 disabled / enabled、使能三态、`MotorControlDialog`、选择型号弹窗、`QMessageBox(critical)`；**v2.1 加拍**：启动 / 停止 / 电机控制 / 报警复位 pressed、使能三态 pressed（各一，应为对应 `*-bg@` 淡底描边）、`MotorControlDialog` 按钮 / 单选项 pressed、`QMessageBox` 按钮 pressed |
| 图像显示 | 无图空态、有图态、按钮禁用态、信息卡 hover、图像设置弹窗；**v2.1 加拍**：四个操作按钮 pressed、`ImageCtrlDailog` 按钮 / 单选项 pressed |
| 精度测试 | 有数据、无数据、表格选中行、高亮行（warning 淡底）、下拉展开、选择测试型号弹窗；**v2.1 加拍**：启动 / 停止 / 电机控制 / 一键对准 / 距离快捷键 / 选择型号 pressed、表头 pressed、弹窗按钮 pressed |
| 数据库 | 两个库切换、筛选聚焦、类别导航 checked / hover、选中行、迷你图无裁切、导出按钮禁用 / 可用、报告弹窗；**v2.1 加拍**：类别导航（未选 / 已选）pressed、刷新 / 导入 / 导出 / 预览文字按钮 pressed、表头 pressed、报告弹窗 start / return pressed、头部复选 / 下拉箭头 pressed |
| 更改数据 | 库切换、无数据空态、有数据、更新按钮 disabled / enabled；**v2.1 加拍**：更新 / 取消 pressed（primary / secondary）、分段选项 pressed、下拉箭头 pressed |
| 电机控制 | 使能三态、运行 / 停止 / 限位 / 报警、相对 / 绝对、调试区；**v2.1 加拍**：使能三态 pressed（各一，应切对应 `*-bg@` 淡底）、相对 / 绝对 pressed、方向 / 回零 / 复位 pressed、舵机微调 pressed、测试按钮 1–4 pressed |
| 用户登录 | 登录页、错误提示态、登录后个人中心、注册对话框、修改密码对话框；**v2.1 加拍**：登录 / 注册 / 退出登录（应切 `@error-bg@` 淡底红字）/ 个人信息三按钮 pressed、记住密码 / 显示密码开关 pressed、显示密码文字按钮 pressed、对话框按钮 pressed |
| 设备信息 | 三卡、设备图默认态、版本选择对话框、滚动条；**v2.1 加拍**：设备图按钮 pressed、版本对话框确定 / 取消 pressed、进度对话框按钮 pressed |
| 设置 | 列表、下拉展开、输入聚焦、返回按钮 hover；**v2.1 加拍**：返回按钮 pressed、设置项按钮 pressed、复选框 pressed、下拉箭头 pressed |
| 公共弹窗 | `BuiMessageBox` 信息 / 警告 / 错误（critical）、`BuiInputDialog`、`BuiMenu`；**v2.1 加拍**：消息框按钮 pressed（含 critical 按钮 `@error-bg@` 回弹）、输入框按钮 pressed |

**v2.1 追加（每页必拍）**：每页至少 3 张 pressed 截图——① 该页主按钮 / 语义实底按钮；② 侧栏或图表工具条按钮；③ 分段 / 复选框 / 下拉箭头；并与该按钮常态并排对比，**看不出差异即不通过**。

归档路径：`视觉稿/验收/<页面>_<YYYYMMDD>/<状态>_<dark|light>.png`。

### 7.2 静态门禁（可机检，P1 可选）

对 `code/ui/meteral/qss/**/*.qss` 与 `code/ui/app_ui/**`（G7 / G10）运行检查脚本（PowerShell / Python 一次脚本）：

| 门禁 | 规则 |
| --- | --- |
| G1 无字面量色 | 0 处 `#RRGGBB` / `rgb(` / `rgba(`（剔除注释；令牌值在 `bui_style_file.cpp`，不在 QSS） |
| G2 令牌全覆盖 | 所有 `@token@` 都在 `s_darkPalette` 与 `s_lightPalette` 定义；双主题键集合一致；`@token@` 未定义 0；令牌总数 = 43（`33 + 10`） |
| G3 字号白名单 | `font-size` 仅允许 `{11,12,13,14,15,16,17,18,20,22,24,26,28}px`；禁止 `pt` 单位（LDS 的 10pt 表统一改 13px） |
| G4 圆角白名单 | `border-radius` 仅 `{0,4px,5px,6px,8px,10px,22px}`（以及 `4px 4px 0 0` 组合）；禁止无单位半径（LDS 历史遗留的 `border-radius: 10` 统一补 `px`） |
| G5 字体族白名单 | 仅 §2.4 的 3 套字体栈；`Consolas` 只允许出现在纯 ASCII 数据选择器（人工复核清单）；中文标签不得使用 Consolas |
| G6 裸选择器 | 页面级 QSS 不得出现顶层无前缀 `QWidget/QLabel/QPushButton/QLineEdit/QMessageBox {` 与 `AuiPage* *` 选择器（`AuiPageCalibration/Test` 保留根节点设色即可）；不得出现页内 `QMessageBox` 覆盖（LDS 风格统一走公共 `BuiMessageBox`/`QMessageBox` 规则） |
| G7 硬编码色扫描 | 页面相关 cpp 硬编码色清零（v1.1 实测 6 文件 50 处：`aui_device_info.cpp` 23、`aui_page_database_info.cpp` 10、`aui_page_database.cpp` 8、`aui_page_test.cpp` 8、`aui_page_image.cpp` 1，另 `aui_page_database_report.cpp` 1 处阴影可留可改）；基础层 170 处白名单豁免（`bui_style_file.cpp`、`bui_base_color.h`、`bui_device_schematic_p1.cpp`、`bui_custom_plot*.cpp` 等） |
| G8 旧令牌清零 | 已删除的旧令牌名（`fg-muted` `status-bg` `*-tint` `border-focus` `bg-active` `bg-disabled` `info*` `glow` `*-hover`（语义悬停）`success-fg` `error-fg` `accent-tint` `hover-tint` `cat-*` `status-sep`）在 QSS / cpp 中出现 0 次 |
| G9 按下反馈覆盖（v2.1） | 对每个设置了 `background-color` / `border-color` / `color` 的按钮类基选择器（`QPushButton` / `QToolButton` / `BuiToolButton` / `QRadioButton` / `QCheckBox` / `::indicator` / `::drop-down` / `QHeaderView::section` 以及 `#objectName` / `[attr]` 属性组），同文件（或公共 QSS）必须存在**同前缀** `:pressed` 规则；且 `:pressed` 的 `background-color` / `color` / `border-color` / `padding` 不得与常态规则全部同值（否则视为无反馈）。豁免：`QMenu::item`（用 `:selected`）、`QScrollBar`、纯展示控件。0 违例才进页面阶段 |
| G10 禁内联状态样式（v2.1） | `code/ui/app_ui/**` 不得对按钮 / 可点控件调用 `setStyleSheet(`（`#buttonMotorEN` 三态改 `motorState` 属性 + QSS）；白名单：纯展示 `QLabel` 状态读数（`#fittingInfoShowStatus`、`#testInfoShowNowProductDistance` 等）。grep `setStyleSheet` 在按钮变量上命中 0 |

> 门禁基线由实施者在阶段 0R 脚本里先打印再清零；G1–G10 对在用 QSS 执行（未挂载遗留 `page_scope*` / `page_optical_module` 不纳入本轮）。G3 / G4 / G5 / G8 / G9 / G10 允许 0 违例后再进入页面阶段。

### 7.3 运行期验收

- `cmake --build build-qt -j 16` 0 错；启动后无新增 `qCritical` 日志。
- 实机截图查看（不只看构建）：无裁切、无重叠、无「现代扁平」v1.1 残留（浅底横幅 / 13px 胶囊 / 全站 4px / 32px 固定高）、无纯黄 / 霓虹色块、实底横幅 / 连接块 / 按钮与 LDS 对应页观感一致。
- **按键按下核对（v2.1）**：逐页逐按钮实按（深色 + 浅色各一轮）——主按钮按下应比 hover 更深（`@accent-pressed@`）且内容下沉 1px；次按钮 / ghost 按下切 `@selection@`；语义实底（使能三态、相对 / 绝对、退出登录）按下切 `@*-bg@` 淡底描边；侧栏 / 标题栏 / 图表工具条按下换色；分段 / 复选框 / 下拉箭头按下有变化；松开后恢复常态。**任何按钮按下无变化即打回**。
- 切浅色主题复查：无深色专用硬编码导致的低对比（设备信息历史记录、状态块、表格选中行重点）；**不重启切主题完成一次**，再重启复核一次。
- **性能回归**：对比改动前后曲线 / 精度测试页 20Hz 刷新日志间隔与 CPU 占用无明显卡顿；刷新槽内无 `setStyleSheet` / `resolveTokens` / `unpolish/polish`。
- 不回归业务：登录 / 退出、库切换、筛选、启动 / 停止按钮禁用逻辑、设置保存等只做只读点开核对（不改代码路径）。

**第 8 / 9 页基线补拍与复现清单（阶段 0R 后、第 8 页前，5 步）**

1. 关闭现有 `LMS_Production_System.exe`，在 `bin/` 目录启动 `bin/LMS_Production_System.exe`，等待主窗体标题出现且日志不再循环 `QSqlQuery::exec: database not open`（或确认数据库连接状态）。
2. 若 10 秒内无窗口：先看日志与任务管理器里进程是否有窗口 / 是否卡在启动初始化，不连续重启。
3. 依次点击侧栏底部「设备信息」「设置」，每步等 1 秒截图（2560×1600 @125% DPI）；记录进程是否仍在、日志有无 `AuiPageDeviceInfo::showEvent` / `AuiPageGlobalSettings` 相关记录。
4. 若某步进程退出：记录最后 30 行日志与 Windows 事件查看器（Application / Application Error）对应时间条目，再判断是否可复现为代码缺陷。
5. 基线截图归档 `视觉稿/现状基线_20261224/08_设备信息.png`、`09_设置.png`，并在本方案 §3.5 / README 补上实机观察。

---

## 8. 风险与回滚

| 风险 | 对策 |
| --- | --- |
| 批量改令牌名 / 删旧令牌漏改，导致某页某控件样式掉落（变黑 / 无边框） | 先干跑输出「文件 : 命中数」，再按文件替换；G2/G8 门禁 0 违例；每批改完编译 + 全页冒烟截图；`@info@` 用精确匹配避免误伤 |
| 已落地 5–7 个 commit 的 v1.1 页面回正改动量大、易混入业务改动 | 逐页独立 commit，只 add 本页 UI 文件；回正顺序 0R → 1R → …；回正前 `git status` 截图工作区业务改动不动 |
| 删除 `fg-muted` 等旧名后，C++ 里 `resolveTokens("@fg-muted@")` 等字符串没改 → 返回空串 | grep 全库 `@fg-muted@` / 旧令牌名（含 cpp / h / qss）；G8 门禁覆盖 cpp；`resolveTokens` 返回空时日志/崩溃检查（若现有实现处理空串，编译后冒烟） |
| 删除 `info` 后图标 / 状态色语义丢失 | 按 §4.1.3 映射：信息 → `@accent@`；数据库软件组左条 → `@accent@`；登录页 info 态 → `accent` 或 `fg-secondary`；逐页截图核对 |
| `selection` 从实色改 `rgba` 后，在某些透明/深色底上变淡或叠加异常 | LDS 同款 `rgba(47,129,214,0.32)` 已验证；截图核对表格选中行、侧栏选中、`QLineEdit` 选区；浅色 `rgba(46,125,209,0.22)` |
| 页面级泛选择器删掉后，未显式设色的子控件文字变默认黑 / 低对比 | 先给页面根节点 / 关键容器设 `color:@fg@`，再删 `*`；逐控件截图核对 |
| 图表 / HTML / 内联色在实时主题切换后仍旧色 | 继续用 Stage 0 的 `BuiStyleFile::addThemeListener` + `applyThemeTokens()`；验收必做不重启切主题截图 |
| `bui_common.qss` 误挂主窗体导致标题栏主题刷新失效 | 只挂 `BuiToolPage`（阶段 0 已如此）；不得对主窗体重复 `loadStyleFile` |
| 动态属性切换后不重算（`btnType` / `stateColor` / `isEnabled` / `isReady` / `motorState`） | 改动后 `style()->unpolish/polish`；只在状态变化时；不进 20Hz 槽 |
| 美化拖慢实时刷新 | 不在刷新槽内 `setStyleSheet` / `resolveTokens` / repolish；颜色构造 / 主题回调时缓存；验收对比刷新间隔与 CPU |
| 登录页已按 v1.1 落地（`db0e77b`），与 LDS 登录页细节有偏差 | 以 LDS 登录页 QSS 为目标逐条回正（§5 第 7 页 10 条清单），保留其已做的渐变底 / 胶囊 / `#passwordHint` / `stateColor` 结构；只改 QSS 与纯展示容器，不碰业务 |
| 第 8 / 9 页基线缺失、异常退出未证实 | 按 §7.3 复现清单补拍；若确为崩溃，只记录证据，不在美化 commit 修 |
| v2.1 按下反馈：语义实底按钮按下切淡底描边后，与常态淡底块在浅色主题下观感接近 | 按下同时换语义字色 + 1px 语义边 + 1px 下沉，三项叠加；按 §2.8 表逐族核对；浅色主题 pressed 截图必拍（§7.1）；`@warning@` 字在 `@warning-bg@` 上沿用现有 `warning-text` 可读性验证 |
| 1px 下沉在固定高度按钮上引起布局抖动 | §2.8 P4：只对 padding 自然撑开的按钮做位移；固定尺寸按钮（标题栏 40×30、图表工具条 25×25、返回按钮 80×25、报告 / 选择弹窗 25 高）只变色；验收时逐页看按下是否推动相邻控件 |
| 页面属性选择器（`[objectName*="..."]`）压掉通用 `QPushButton:pressed`，补的 pressed 不生效 | §2.8 P6 同前缀同特异性；G9 门禁扫描同前缀 `:pressed`；实机按住核对（电机页方向 / 复位 / 舵机、使能三态、相对 / 绝对） |
| 状态按钮仍用 widget 级 `setStyleSheet`（`#buttonMotorEN`）→ `:hover/:pressed` 永久失效 | §2.8 P5；G10 门禁；校准页按 §2.8 最小改法改 `motorState` 属性 + `unpolish/polish`；只允许纯展示 `QLabel` 用内联状态色 |
| 回滚 | 每页独立 commit，`git revert <hash>` 单页回退；阶段 0R 的 token 重命名涉及全库，回滚需整体 revert 该 commit 及其后页面 commit（或先 `git branch` 备份）；改名前在分支上操作 |

---

## 9. 不做清单 / 待确认

**不做**

- 不改业务逻辑、不改信号槽与流程、不改数据库 / 通信 / 算法、不新增依赖。
- 不重做页面结构、不删任何功能按钮（电机控制底部调试按钮「测试按钮1-4」只降级，不删除）。
- 不换品牌 Logo / 图标资源（仅用 LDS 同名图标令牌；新增图标令牌只做 QSS 着色）。
- 不做动画 / 阴影特效（弹窗阴影沿用 `BuiShadowEffect`）。
- 不引入新主题体系（继续 `BuiStyleFile` dark / light 两套令牌）。
- 不新增 pressed 专属令牌（按下色复用现有 43 个令牌，§2.8 P3）。
- 不再以 LG 五级字号 / 对比度门禁 / 「每页唯一主按钮」作为硬约束（保留 3 个 `*-text` 可读性扩展为底线）。

**已确认（2026-12-24，用户同意 / 第 1–7 项按推荐拍板）**

1. **回正范围**：v1.1 已落地 8 个 commit（阶段 0 + 第 1–7 页，最新 `db0e77b`）**全部按 v2.1 逐页回正**（工作量已含在 8–12.5 天），不保留「半 LDS 半扁平」的中间态。
2. **令牌收敛**：**删除 16 个 LMS 独有旧令牌**（§4.1.3）并全量改名（约 1200 处 `@token@` 引用，脚本 + 门禁可查）；不保留过渡别名。
3. **保留扩展令牌**：保留 `chart-1..6`（LDS MATLAB 六色）、`shadow`、`success-text/warning-text/error-text`（浅色可读性）共 10 个；其余 9 个扩展删完。
4. **LDS 的页间不一致**：**LMS 逐页照 LDS 对应页**（校准页连接块 / 状态条淡底描边 20px、测试页实底 20px），不在全站强行统一。
5. **主操作按钮同色**：校准 / 测试页「启动 / 停止」**照 LDS 同为 accent 实底**，不把停止改次按钮。
6. **数据库页头部**：按 LDS 回正为「`bg-elevated` 头部条 + 文字导航 + 10px accent 左条」。
7. **第 8 / 9 页实机基线**：按 §7.3 补拍基线并复现「异常退出」（0.5 天，含在第 8 页预估内）。
8. **按下反馈 vs LDS 原样（v2.1）**：同意按 §2.8 在 LDS 之上统一增强。LDS 自身 5 类按钮 `:pressed` 与常态 / hover 同色（使能三态、`#logoutButton`、关闭按钮、侧栏 `BuiToolButton`、图表工具条），照搬会「按下没反应」；按下色只用现有 43 个令牌，观感仍是 LDS 一系。

---

## 10. 关联文档

- 配套文档：《LMS 上位机 UI 美化设计方案 可行性分析｜LMS Production System.md》v2.0（2026-12-24，对应方案 v2.0 / v2.1；含 S1–S10 可行性结论与 §4 LMS 独有功能清单）；v1.0 为 v1.1（LG 方法论路线）时代的归档
- 资料库索引：`../README.md`
- LDS 风格来源（逐文件数值出处）：
  - 令牌：`LDS_Production_System/code/ui/base_ui/style_cfg/bui_style_file.cpp`
  - 通用控件：`code/ui/meteral/qss/aui/page/page_data_modify/page_data_modify.qss`
  - 校准：`.../page_calibration/aui_page_calibration.qss`；测试：`.../page_accuracy_test/aui_page_test.qss` + `aui_page_test_table.qss`；电机：`.../page_motor_control/aui_page_motor_control.qss`；数据库：`.../page_database/*.qss`；登录：`.../page_user_login/aui_page_user_login.qss`；设备信息：`.../page_device_info/aui_page_device_info.qss`；图像：`.../page_image/aui_page_image.qss`
  - 外壳 / 弹窗：`.../bui/title_bar/`、`.../bui/tool_bar/`、`.../aui/status_bar/`、`.../bui/message/`、`.../bui/plot/`、`.../bui/settings/`、`.../aui/dialog/select_model_dialog.qss`
- LMS 工程内：`doc/架构与安全评估报告.md`、`.qoder/repowiki/knowledge/zh/基于 Qt QSS + BuiStyleFile 令牌化的双主题样式系统/`、`doc/页面.drawio`
- LMS 现状基线截图：`../视觉稿/现状基线_20261224/`（v1.1 时代采集的「美化前」基线，仍可作对照；v1.1 后的页面观感以实机为准）