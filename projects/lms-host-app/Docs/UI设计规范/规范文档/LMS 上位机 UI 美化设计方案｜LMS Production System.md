# LMS 上位机 UI 美化设计方案｜LMS Production System

> 适用范围：`LMS_Production_System`（Qt 6.11.1 / C++17 / CMake / QSS 令牌化样式系统）
> 目标：参考 **LDS 上位机 UI 设计配色**（蓝灰板岩底 + 钢青蓝 `#2F81D6` + 仪表青 `#2dd4bf`）与 **LG 上位机 UI 美化方法**（五级字号阶梯、对比度红线、实机截图验收），把 LMS 上位机**逐页面**美化到位
> 硬约束：只改 UI 层（QSS / 样式令牌 / UI 控件代码里的颜色、字体、间距、圆角、布局常数与文案），**不改业务逻辑代码、不改信号槽连接与交互流程、不改数据结构、不引入新依赖**
> 状态：**v1.1 修订版（2026-12-24，已按可行性分析修订 S1–S12），待确认后按「一页一版」逐页落地**
> 代码基线：`faeture/LZL-重构UI` @ `73b3d57`（2026-12-24 09:20）
> 编制日期：2026-12-24　修订日期：2026-12-24　参考基线：LDS v1.3.1 @ `56d7c65`（detached HEAD）、LG UI 设计规范资料库
> 配套文档：`LMS 上位机 UI 美化设计方案 可行性分析｜LMS Production System.md`（逐条证据、复算数据与修订依据）

---

## 修订记录（v1.1 · 2026-12-24）

> 依据《LMS 上位机 UI 美化设计方案 可行性分析｜LMS Production System》S1–S12 逐条修订，编号一一对应。

| 编号 | 位置 | 修订内容 |
| --- | --- | --- |
| R1（S1） | §3.3 / §3.8 / §8 | 明确 `resolveTokens` 不是刷新机制：`BuiStyleFile::setTheme()` 实时切换时只重载已登记控件的 QSS，不会重算 C++ 里已建好的 `QPen/QColor/HTML`；新增 `themeChanged` 通知方案（UI 基础设施，只追加通知、不替代 `refreshStyleFile`），要求图表/HTML/内联色在主题回调里重设，验收加「不重启切主题」 |
| R2（S2） | §1.2 / §4.2 / §6 | 补「全局公共 QSS」落点：`loadStyleFile` 对同一控件只能登记 1 份 QSS（`m_stylefileNames` 为单值 `QMap`，主窗体已登记 `bui_title_bar.qss`），改为把新增 `qss/bui/common/bui_common.qss` 挂到 centralWidget `BuiToolPage`（未登记 QSS）并加入 `meteral.qrc`；阶段 0 估算 0.5–1 天 → 1.5–2.5 天 |
| R3（S3） | §1.2 / §5 | 把「不重排控件归属」改为可执行边界：允许页内新增纯展示容器、调整父子归属/布局常数与纯展示文案；不删控件、不改信号槽、不改业务判断；优先复用现有容器 objectName/动态属性走 QSS |
| R4（S4） | §3.5 | `success-text` 浅色 `#1B7F35` 在 `bg-base #ECEFF2` 仅 4.40 → 改 `#197A33`（4.70 / 5.14 / 5.42）；小号强调文字改用 `accent-hover #4593E4`（深，bg-elevated 4.56）/ `accent-pressed #2568B0`（浅，white 5.70）；WCAG 大字口径改为「24px 常规或 18.66px 粗体」，16px/600 主按钮明文登记为 AA 例外（备选底 `#2A74C2` 白字 4.80） |
| R5（S5） | §3.7 / §7.2 G4 | 圆角白名单与胶囊高度对齐：非胶囊仅 `0 / 4px / 8px`；胶囊按高度查表（20→10、22→11、26→13、32→16、40→20、44→22px）；`BuiMenu` 统一 4px |
| R6（S6） | §7.2 | 静态门禁收紧：G3 字号白名单对齐阶梯并集并禁 `pt`；G4 见 R5；G5 改「字体栈白名单 + Consolas 选择器清单」；G6 纳入 `页面 *` 与页内 `QMessageBox` 覆盖；G7 改为「9 页相关 5 文件 50 处 → 0 + 基础层 170 处白名单」；G1/G2 跳过注释并校双主题键集合一致 |
| R7（S7） | §3.8 / §4.7 / §5 | 补 QCustomPlot 样式落点：轴/刻度/网格笔在 `base_ui/plot/bui_custom_plot_style.cpp`，默认色表在 `BuiBaseColor`（`bui_base_color.h`）；在 `BuiCustomPlot` 加 `applyThemeTokens()` 公共 helper 并进主题回调，写进文件清单与允许改范围 |
| R8（S8） | §5 第 7 页 | `#statusLabel` 复用现有 `AuiStatusBar::updateStateColor`（已设 `stateColor=ok/err/warn/info/default` 且自带 unpolish/polish，32 处 `setText` 无需改）；QSS 写 `#statusLabel[stateColor="ok"]` 等；密码提示 label 有两处（cpp:187 / :1195）；两个 `QDialog` 均 `new QDialog(this)`，页面 QSS 可级联 |
| R9（S9） | §2.1 / §2.2 | 拆分在用/遗留 QSS：在用 9 页 34 文件 / 4873 行 / 1027 令牌 / 122 处字号；未挂载遗留 6 文件 / 557 行（不改、门禁排除）；各页 QSS 行数改为「总行 / 非空行」双口径（v1.0 的 764/624 等是「非空行」口径）；第 8/9 页未截图原因改为「未证实，实施前按 §7.3 复现清单补拍」 |
| R10（S10） | §2.2 / §5 | 修正计数：calibration `resolveTokens` 6 处（非 3）；device_info 23 处（17 hex + 6 QColor，非 15）；database_info 10 处（非 9）；补 image `aui_page_image.cpp:492` 橙色曲线、database_report 阴影 1 处 |
| R11（S11） | §4.6 | 明确弹窗阴影走 `BuiShadowEffect`（`QGraphicsDropShadowEffect`，bui_message_box.cpp:231 / bui_dialog.cpp:76），QSS 无 `box-shadow`；`letter-spacing` 已有 13 处 QSS 在用，登录页字距以截图核对 |
| R12（S12） | §1.3 / §7.3 / §8 | 新增性能门禁：禁止在 20Hz 刷新槽内 `setStyleSheet` / `resolveTokens` / repolish，颜色在构造或主题回调时缓存；验收增加不重启双主题切换、第 8/9 页基线补拍与刷新耗时对比 |

---

## 0. 摘要

**结论：LMS 不缺色板，缺的是「统一用色规则 + 页面级组件形态」。**

- LMS 的样式令牌与 LDS 的调色板**色值基本同源**：深色 `bg-base #14171B / bg-panel #1C2026 / bg-elevated #242931 / accent #2F81D6`，浅色 `bg-base #ECEFF2 / bg-panel #F7F9FB / accent #2E7DD1`。40 个 QSS、5430 行（wc 口径；在用 9 页 34 个 / 4873 行，未挂载遗留 6 个 / 557 行）、1114 处令牌引用、**0 处硬编码十六进制色**——底子是好的。
- 差距在页面层：语义色被当装饰色用（登录页 6 个按钮 5 色实底（强调蓝 + 4 种语义色）、曲线页停止/启动同为蓝色、页面级 `QPushButton` 默认绿色）；页面 CSS 用裸选择器互相污染；13 种字号、12 套字体栈混用（中文用 Consolas）；3px/8px 圆角混用；设备信息/数据库/精度测试页仍有硬编码颜色（`#4CAF50`、`#30FF00`、纯黄 `#FFFF00` 高亮）。
- 方案分两条线：
  1. **全局一次性准备（阶段 0）**：补齐 LDS 已有令牌（`hover-row`、图表 6 色、状态淡底透明度对齐 LDS），统一按钮/输入/卡片/表格/弹窗 5 类公共组件形态，统一外壳色（标题栏 + 侧栏 + 状态栏 = `@status-bg@`）。
  2. **9 个页面逐页美化（阶段 1–9）**：每页独立改动、独立编译、实机截图（深色 + 浅色）验收、独立 commit；上一页验收通过后再动下一页。

| 序 | 页面 | 主要现状问题 | 美化重点 | 预估 |
| --- | --- | --- | --- | --- |
| 0 | 全局令牌 + 公共组件 + 外壳 | 裸选择器、圆角/字号混用、无 `hover-row`/图表色、状态淡底 8% 过弱 | 令牌补齐、4 类按钮、32px 控件、卡片/表格/弹窗规范 | 1.5–2.5 天（含公共 QSS 落点、主题通知、外壳与双主题截图） |
| 1 | 曲线校准 `AuiPageCalibration` | 页面底色不一致、满饱和横幅、停止/启动无区分、泛 `QPushButton` 绿底 | 右侧三卡重组、主/次按钮分离、状态胶囊、图表令牌 | 1–1.5 天 |
| 2 | 图像显示 `AuiPageImage` | 空图区无空态、4 个全宽蓝色按钮、信息卡 accent-tint 大底 | 图表卡 + 空态、按钮列收敛 200px、键值信息卡 | 0.5 天 |
| 3 | 精度测试 `AuiPageTest` | 6 条 MATLAB 默认色曲线、纯黄行高亮、底部表格过窄、泛 `*` 选择器 | 复用控制面板三卡、KPI 网格、表格规范、chart 令牌 | 1–1.5 天 |
| 4 | 数据库 `AuiPageDatabase` | 整块类别色头、白边透明输入、迷你图 Y 轴刻度裁切、8 色含霓虹 `#30FF00` | 类别色降为色条/徽标、筛选卡、详情三卡、迷你图边距 | 1–1.5 天 |
| 5 | 更改数据 `AuiPageDataModify` | 输入框通栏 1900px、「更新数据」成一条暗色长条、原生 radio | 两行筛选卡、按钮层级、分段选择、表格规范 | 0.5–1 天 |
| 6 | 电机控制 `AuiPageMotorControl` | 6 轴卡多色左边框、状态色语义过载、调试按钮「测试按钮1-4」常驻 | 轴卡统一卡面、三态按钮、状态面板、调试按钮降级 | 1 天 |
| 7 | 用户登录 `AuiPageUserLogin` | 裸表单、登录/注册/退出等 5 色实底按钮、无卡片容器 | 直接对齐 LDS 登录页（渐变底 + 胶囊 + 卡片） | 0.5–1 天 |
| 8 | 设备信息 `AuiPageDeviceInfo` | HTML/列表硬编码色只适配深色、发光文字、整卡 hover 变色 | 三卡规范、键值行、历史时间线令牌化、版本弹窗 | 1–1.5 天（含补基线 0.5 天） |
| 9 | 设置 `AuiPageGlobalSettings` | 项标题/描述同为 12px、行距过紧、25px 下拉箭头、返回按钮偏小 | 设置行卡片化、14/12 层级、32px 控件、返回按钮次级 | 0.5–1 天 |

合计约 **8.5–13 人天**（v1.1 修订：阶段 0 1.5–2.5 天、第 8 页含补基线 1–1.5 天，见 §6；单人，含深浅双主题实机截图回归）。建议先做阶段 0 + 第 1 页试点确认风格，再按序推进；若想先小后大，可把「第 7 页 用户登录」提前作试点（体量最小、LDS 参照最直接）。

---

## 1. 目标与约束

### 1.1 设计目标

1. **配色统一**：全界面只用 §3 调色板令牌；强调色（钢青蓝）只给主操作与关键数据，语义色只表状态。
2. **层级清晰**：每页最多一个实底主按钮；卡片 / 输入 / 辅助文字按 `bg-base → bg-elevated → bg-input` 三级底色与 `fg / fg-muted / fg-disabled` 三级文字分层。
3. **去噪**：删除页面级裸选择器、满饱和色块、发光文字与纯黄高亮；同一屏彩色不超过 3 类（强调蓝 + 1 个状态色 + 中性灰）。
4. **可读性**：文字对比度满足 §3.5 门禁；中文不用等宽字体；数字用统一数字字体与字号阶梯。
5. **状态一致**：成功 / 警告 / 错误 / 信息四态在 9 个页面、弹窗、状态栏中使用同一组「淡底 + 语义字 + 语义边」胶囊形态。
6. **工业科技感**：保留 LDS 同源的「板岩底 + 钢青蓝 + 仪表青」工业仪器气质，不引入花哨动效与额外装饰。

### 1.2 允许改 / 不允许改

| 类别 | 允许改（UI 层） | 不允许改 |
| --- | --- | --- |
| QSS | `code/ui/meteral/qss/**/*.qss` 全部可改；新增 `qss/bui/common/bui_common.qss`（挂 `BuiToolPage`）并登记 `code/ui/meteral/meteral.qrc`；合并选择器 | 不改 QSS 引用的 `objectName` 以外的业务对象名；不删控件 |
| 令牌 | `code/ui/base_ui/style_cfg/bui_style_file.cpp` 的 `s_darkPalette / s_lightPalette` 新增/调整值；允许新增轻量 `themeChanged` 通知（S1：静态回调列表或信号，只在 `setTheme()` 末尾追加发出） | 不改 `resolveTokens` / `loadStyleFile` 原有语义与 `refreshStyleFile` 刷新链路；`themeChanged` 只是追加通知，不替代 `refreshStyleFile` |
| UI 控件代码 | `code/ui/app_ui/**`、`code/ui/base_ui/**` 中仅限：颜色（`QColor`/`QPen`/`QBrush`）、字体、尺寸/间距/圆角/拉伸常数、`btnType` 等动态属性、少量纯展示文案与空态 `QLabel`；`BuiCustomPlot` 新增 `applyThemeTokens()` 公共 helper（S7）；`aui_page.cpp` 增加 `common.qss` 加载；复用 `AuiStatusBar::updateStateColor` 现有 `stateColor` 属性（S8） | **不改** `code/app/**`、`code/drv/**`、`code/cfg/**`、`code/lib/**`；不改信号槽连接、业务判断、数据结构、数据库与通信；不改 `code/app/main.cpp` 启动流程 |
| 布局 | 允许页内新增仅作展示的容器（QWidget / QFrame / QGroupBox）、调整控件父子归属、`stretch` / `setSpacing` / `setContentsMargins` / 列宽上下限等常数与纯展示文案；**优先复用现有容器的 objectName/动态属性走 QSS**，确需新增容器时在「实施记录」里写明新增容器与父级（R3） | **不删控件/功能按钮**、不改信号槽连接与交互流程、不改变页面入口位置 |
| 运行期属性 | 动态属性（`btnType` / `stateColor` / `isEnabled` / `isReady`）赋值后，若值在运行期变化，必须按现有写法 `style()->unpolish()` + `style()->polish()`（参考 `aui_page_motor_control.cpp:3821-3826`、`aui_status_bar.cpp:152-157`）；仅状态变化时触发，禁止放进高频刷新槽（R12） | 不在 20Hz 刷新槽内调用 `setStyleSheet` / `resolveTokens` / repolish |
| 依赖 | 无 | 不新增第三方库、不改 CMake 依赖 |

> ⚠️ 当前工作区（2026-12-24）已有未提交改动：`code/app/communication/app_communication.*`、`aui_select_test_model_dialog.cpp`、`aui_select_model_dialog.cpp`、`bin/config/settings/global_settings.json` 等。界面落地的每个 commit 只暂存本页 UI 文件，**不得混入**这些改动。

### 1.3 验收口径（每页）

1. `cmake --build build-qt -j 16` 0 错；运行 `bin/LMS_Production_System.exe` 无新增启动报错。
2. 实际查看该页**深色 + 浅色**两套主题的真实界面截图（2560×1600 @125% DPI），不只凭编译通过。
3. 该页主要状态逐一截图：默认 / hover / 选中 / 禁用 / 连接或未连接 / 空态（按页面适用项）。
4. **不重启切换深浅主题**：在该页存在图表/内联 HTML / `QColor` 时，从设置切换主题后图表与文字颜色同步更新（S1）；再重启复核一次（排除只靠重启生效）。
5. **性能回归**：改动页的周期刷新（如曲线/精度测试页 20Hz 日志）间隔与 CPU 占用与改动前对比无肉眼可见劣化；刷新槽内无 `setStyleSheet` / `resolveTokens`（S12）。
6. 按 §7 验收清单逐条勾选，并归档截图到 `视觉稿/验收/<页面>_<日期>/`。
7. 每页一个 commit，commit message：`style(ui): 美化<页面名>页面（不改业务逻辑）`。

---

## 2. 现状盘点（2026-12-24 实机 + 代码）

### 2.1 实机现状基线

以下为 2026-12-24 实机运行 `bin/LMS_Production_System.exe`（`HEAD 73b3d57`，深色主题，2560×1600 @125% DPI）逐页截取的现状基线，归档于 `../视觉稿/现状基线_20261224/`：

| 页 | 截图 | 实机观察 |
| --- | --- | --- |
| 1 曲线校准 | `01_曲线校准.png` | 左两张图，右侧蓝色/绿色型号名大横幅 + 密集控制面板；停止/启动同为蓝色实底；底部状态条为满饱和绿色 |
| 2 图像显示 | `02_图像显示.png` | 左侧大片空坐标图（0–5），右侧 4 个全宽蓝色实底按钮；底部信息卡大面积 accent 淡蓝底 |
| 3 精度测试 | `03_精度测试.png` | 右侧控制面板与曲线页同构；左下表格高度被压扁；结果项 label 与值全是 accent 蓝 |
| 4 数据库 | `04_数据库.png` | 顶部蓝色类别块 + 透明白边输入；右侧 6 个迷你图 Y 轴刻度「4 3 2 1 0」被裁切 |
| 5 更改数据 | `05_更改数据.png` | 输入框通栏拉伸；「更新数据」是一条几乎看不见的暗色长条；数据表 radio 为原生圆点 |
| 6 电机控制 | `06_电机控制.png` | 6 张轴卡多色左边框；状态区红/绿/青读数混排；底部「测试按钮1-4」常驻 |
| 7 用户登录 | `07_用户登录.png` | 裸表单，无卡片容器；登录（蓝）/注册（绿）双大按钮；底部一个灰色「就绪」小盒 |
| 8 设备信息 | 本轮未采集到实机图（原因未证实，见下） | 依据 `aui_page_device_info.qss`（311 行 / 非空行 262）与 `aui_device_info.cpp` 盘点 |
| 9 设置 | 本轮未采集到实机图（同上） | 依据 `bui_settings_*.qss`（5 个文件 / 187 行）与 `AuiPageGlobalSettings` 盘点 |

> 说明：第 8、9 页的实机基线留到阶段 0 前补拍（约 0.5 天）。v1.0 写的「页面构造后主窗体异常退出」与代码不符：`BuiToolPage::addPage` 默认 `deleteWhenHidden=false`，设备信息页在启动时即已构造（`aui_page.cpp:118`），若其构造崩溃则前 7 页截图不可能；设置页为 `deleteWhenHidden=true`，点击时才构造。10:30–10:43 运行日志停留在曲线校准页，未见 `AuiPageDeviceInfo::showEvent`；上次采集记录显示重启后进程存在但窗口 0×0 / 标题为空并伴随 `QSqlQuery::exec: database not open` 循环，更像采集会话的启动/窗口时序问题。**实施前按 §5 复现清单 5 步复核并补拍基线**，不要把它当作已确认的页面缺陷。

### 2.2 样式系统现状（实测数字）

| 项目 | 现状 | 说明 |
| --- | --- | --- |
| 调色板 | `bui_style_file.cpp` 内 `s_darkPalette` / `s_lightPalette` 各 **45 个令牌** | 与 LDS 调色板色值同源（§3.1） |
| 令牌使用 | 全 QSS 共 41 个令牌被引用、**0 个未定义**、4 个已定义未用（`error-tint` `info-tint` `warning-tint` `status-sep`） | 令牌机制健康 |
| QSS 规模 | **全量 40 个文件 / 5430 行（wc 口径）/ 1114 处令牌引用 / 0 处硬编码 `#RRGGBB`**；其中**在用 9 页 34 个 / 4873 行 / 1027 处令牌 / 122 处字号**，未挂载遗留 6 个 / 557 行（`page_optical_module` 1 + `page_scope` 3 + `page_scope_decoder` 2，门禁排除、本轮不改） | 无颜色字面量残留；遗留 QSS 与在用口径分开统计 |
| 字号 | `font-size` 共 **141 处、13 种取值**（在用 122 处 / 13 种；遗留 19 处 / 4 种）：11/12/13/14/15/16/17/18/20/22/24/28px + 10pt | 无阶梯，同层级跨页不一致 |
| 字体族 | **12 套字体栈**：`Consolas → Microsoft YaHei Mono → Monaco`（13 处，含中文标签）、`Microsoft YaHei/Arial`、`Microsoft YaHei/Segoe UI`、`Roboto → Microsoft YaHei UI`、`微软雅黑`、`Segoe UI` 等 | 中文被 Consolas/Roboto 渲染；数字字体不统一 |
| 圆角 | `border-radius: 3px` **137 处**为主，另有 4px/8px/10（无单位）零星混用 | 工业小圆角，但层级未区分 |
| 图标/品牌 | 侧栏图标通过 `BuiToolButton` 的 `qproperty-*IconColor` 令牌化着色；标题栏使用品牌图标 | 机制良好，本轮只调选中态配色 |
| 内联样式与字面量 | `aui_page_calibration.cpp` **6 处** `resolveTokens` 调用（4 个状态样式常量 + 2 处 `setStyleSheet`，非 3 处）；`aui_page_device_info.cpp` **23 处**硬编码色（17 hex + 6 `QColor`）；`aui_page_database_info.cpp` **10 处**（8 hex + 2 `QColor`）；`aui_page_database.cpp` 8 处；`aui_page_test.cpp` 8 处（MATLAB 曲线色 + 纯黄行高亮）；`aui_page_image.cpp:492` 1 处（橙色曲线，v1.0 漏列）；`aui_page_database_report.cpp:69` 1 处（阴影色） | 需在对应页面令牌化；`code/ui` 全量 221 处 / 14 文件，基础层 170 处列入 G7 白名单（见 §7.2） |

### 2.3 主要问题清单（按影响排序）

| 编号 | 问题 | 证据（文件 / 实机） |
| --- | --- | --- |
| I1 | **语义色滥用**：成功绿/错误红/警告琥珀被当成普通按钮填充色，主次不分 | 登录页 QSS：`#loginButton @accent@`、`#registerButton @success@`、`#logoutButton @error@`、`#userInfoButton/#changePasswordButton @info@`、`#saveInfoButton @warning@` 均为 45px 高实底、17px 粗体；曲线页 `#buttonStart/#buttonStop` 同为 `@accent@` 实底；`AuiPageCalibration QPushButton { background: @success@ }` 把页内未命名按钮全部染绿；`QMessageBox QPushButton { background: @error@ }` 把弹窗确认键全部染红 |
| I2 | **页面级裸选择器互相污染** | `aui_page_calibration.qss:7` `AuiPageCalibration * { color:@fg@ }`；`aui_page_test.qss:6` 同上；`aui_page_image.qss` / `aui_page_device_info.qss` / `page_data_modify.qss` 顶部 `QWidget { background:@bg-panel@ }`；`aui_page_user_login.qss` 内 `QDialog`、`QLabel`、`QLineEdit`、`QPushButton` 无前缀 |
| I3 | **字号与字体族不统一** | 141 处 `font-size` / 13 种取值 / 12 套字体栈；`ElementCalibrationInfo #modelInfoDescriptionTitle` 等中文标签用 Consolas；同页出现 12/13/14/16/18/20/22px 七级混排 |
| I4 | **硬编码颜色（破坏浅色主题）** | `aui_device_info.cpp:477-720`（`#4CAF50/#2196F3/#e0e0e0/#1a3a5c/#8BC34A` + `text-shadow`）；`aui_page_database_info.cpp:50-57`（`#30FF00` 等 8 色）与 `:1047`（`QColor(100,100,100)/(0,125,253)`）；`aui_page_test.cpp:372-377`（MATLAB 6 色）与 `:597`（`QColor(255,255,0)` 纯黄行高亮） |
| I5 | **控件形态不统一** | 3px 与 8px 圆角混用；按钮字号 12/13/14/16/17/18px、高度 24–45px 跨页漂移；输入框圆角/内边距各页不同 |
| I6 | **信息密度与裁切** | 数据库详情 6 个迷你图 Y 轴刻度被裁；精度测试底部表格被压到 5 列极窄；更改数据输入框通栏 1900px；图像页空图无空态 |
| I7 | **状态与占位** | 登录页「就绪」灰盒漂浮；图像页空图只显示 0–5 坐标；表头/空表无空态文案；侧栏选中态 `@hover-tint@`（8% 白）对比不足 |
| I8 | **浅色主题对比度不达标** | `success #2EA043` on `#F7F9FB` = 3.20:1、`warning #BF8700` = 2.98:1、`info #0d9488` = 3.55:1，作小字均低于 AA 4.5:1；`accent #2F81D6` on `@bg-elevated@ #242931` = 3.64:1（小字不达标） |
| I9 | **图表配色未令牌化** | 曲线/柱状/阈值线颜色写死在页面 cpp；QCustomPlot 默认蓝与红阈值线未纳入调色板；纯黄高亮在深色底刺眼 |
| I10 | **调试入口与文案形态** | 电机控制底部「测试按钮1-4」与正式功能同权重露出；登录页注册按钮=绿色实底（语义误导） |

### 2.4 与 LDS / LG 的差距

| 对照 | 已有 | 缺口 |
| --- | --- | --- |
| LDS 配色 | 同源调色板（§3.1） | LDS 有的 `hover-row`、`*-bg` 淡底强度（16%/12%）、`close-hover`、图标令牌，LMS 缺或过弱；LDS 已完成的登录页渐变胶囊设计，LMS 未跟进 |
| LDS 组件用法 | 主操作=钢青蓝、状态=描边+淡底、选中=selection + 左侧 accent 3px | LMS 页面层仍在用满饱和实底与多色填充按钮 |
| LG UI 方法 | 五级文字阶梯、对比度红线、实机截图回归、只缩不放、最小窗口 | LMS 无字号阶梯与对比度门禁；本方案直接沿用 LG 的方法论（§3.5–§3.6、§7） |

---

## 3. 配色体系（参考 LDS 上位机）

### 3.1 调色板令牌总表（LMS 现状，保持色值不变）

#### 深色主题（默认，dark）

| 分组 | 令牌 | 色值 | 用途 |
| --- | --- | --- | --- |
| 背景 | `bg-base` | `#14171B` | 页面主底 |
| | `bg-panel` | `#1C2026` | 面板 / 侧栏内容区 |
| | `bg-elevated` | `#242931` | 卡片 / 输入弹层 / 对话框 |
| | `bg-input` | `#101317` | 输入框 / 文本域 |
| | `bg-hover` | `#2A3038` | 悬停底 |
| | `bg-active` | `#333B45` | 按下 / 激活底 |
| | `bg-disabled` | `#1A1E24` | 禁用底 |
| 文本 | `fg` | `#E8EBEF` | 主文字 |
| | `fg-muted` | `#9AA4AF` | 次要文字 / 字段标签（= LDS `fg-secondary`） |
| | `fg-inverse` | `#FFFFFF` | 彩色底上的文字 |
| | `fg-disabled` | `#626B76` | 禁用文字 |
| 边框 | `border` | `#2E353E` | 默认描边 / 分隔线 |
| | `border-strong` | `#3E4650` | 卡片描边 / 强分隔 |
| | `border-focus` | `#2F81D6` | 聚焦描边 |
| 强调 | `accent` | `#2F81D6` | 主操作 / 关键数据 / 选中条（钢青蓝） |
| | `accent-hover` | `#4593E4` | 主操作悬停 |
| | `accent-pressed` | `#2668AE` | 主操作按下 |
| | `accent-fg` | `#FFFFFF` | 强调底上的文字 |
| 表格 | `selection` | `#2A4A6B` | 选中行 / 选中项（≈ LDS rgba(47,129,214,.32)） |
| | `grid-line` | `#262C34` | 网格线 |
| | `scrollbar` | `#333A44` | 滚动条滑块 |
| | `scrollbar-hover` | `#414A56` | 滚动条滑块悬停 |
| 外壳 | `status-bg` | `#101318` | 标题栏 / 侧栏 / 状态栏统一外壳色（= LDS `bg-titlebar`） |
| | `status-sep` | `#2E353E` | 状态栏分组竖线（已定义未用） |
| 状态 | `success` | `#34B364` | 成功 / 已连接 / 运行 |
| | `warning` | `#D9A036` | 警告 / 未连接 / 过渡态 |
| | `error` | `#F0564E` | 错误 / 报警 / 断开 |
| | `info` | `#2DD4BF` | 信息 / 仪表青 |
| | `glow` | `#2DD4BF` | 电机 / 示波器仪表青 |
| | `shadow` | `#000000` | 阴影 |
| 悬停变体 | `success-hover` `warning-hover` `error-hover` | `#46C577` `#E3B04B` `#F2726B` | 语义色悬停 |
| 状态文字 | `success-fg` `warning-fg` `error-fg` | `#FFFFFF` `#14171B` `#FFFFFF` | 语义实底上的文字 |
| 分类色 | `cat-calib` `cat-module` `cat-test` | `#156839` `#34495E` `#256794` | 数据库三类档案标识色（配白字） |
| 淡底 | `accent-tint` | `#332F81D6`（20% α） | 强调淡底 |
| | `success-tint` `warning-tint` `error-tint` `info-tint` | `#1434B364` `#14D9A036` `#14F0564E` `#142DD4BF`（8% α） | 状态淡底（**建议提到 16%，见 §3.3**） |
| | `hover-tint` | `#14FFFFFF`（8% α） | 控件悬停淡底 |

#### 浅色主题（light）

| 分组 | 令牌 | 色值 |
| --- | --- | --- |
| 背景 | `bg-base` `bg-panel` `bg-elevated` `bg-input` `bg-hover` `bg-active` `bg-disabled` | `#ECEFF2` `#F7F9FB` `#FFFFFF` `#FFFFFF` `#E4E9EE` `#D6E4F5` `#E9EDF1` |
| 文本 | `fg` `fg-muted` `fg-inverse` `fg-disabled` | `#1F2733` `#57606A` `#FFFFFF` `#9AA3AC` |
| 边框 | `border` `border-strong` `border-focus` | `#CBD4DC` `#AEB9C4` `#2E7DD1` |
| 强调 | `accent` `accent-hover` `accent-pressed` `accent-fg` | `#2E7DD1` `#3D8EE0` `#2568B0` `#FFFFFF` |
| 表格 | `selection` `grid-line` `scrollbar` `scrollbar-hover` | `#CFE3F7` `#E1E5EA` `#C4CCD4` `#AEB7C0` |
| 外壳 | `status-bg` `status-sep` | `#DEE4EA` `#CBD4DC` |
| 状态 | `success` `warning` `error` `info` `glow` `shadow` | `#2EA043` `#BF8700` `#D1242F` `#0D9488` `#0D9488` `#C4C9CE` |
| 悬停变体 | `success-hover` `warning-hover` `error-hover` | `#39B24E` `#CC9400` `#E05A63` |
| 状态文字 | `success-fg` `warning-fg` `error-fg` | `#FFFFFF` `#1B1E23` `#FFFFFF` |
| 分类色 | `cat-calib` `cat-module` `cat-test` | `#156839` `#34495E` `#256794` |
| 淡底 | `accent-tint` | `#1A2E7DD1`（10% α） |
| | `success-tint` `warning-tint` `error-tint` `info-tint` | `#142EA043` `#14BF8700` `#14D1242F` `#140D9488`（8% α） |
| | `hover-tint` | `#0A000000`（4% α） |

> 以上 45 个令牌即 `bui_style_file.cpp` 现状，**色值不改**；本方案只新增 §3.3 的少量令牌并调整 4 个淡底透明度。

### 3.2 用色规则（来自 LDS 的用色习惯）

| 规则 | 内容 |
| --- | --- |
| R1 60-30-10 | 60% 板岩底（`bg-base/bg-panel`）+ 30% 卡片/输入阶（`bg-elevated/bg-input`）+ 10% 强调蓝与状态色 |
| R2 一屏一主操作 | 每页只允许 **1 个** `accent` 实底主按钮（开始 / 登录 / 搜索 / 导出）；其余为 secondary（`bg-elevated` + 边框）或 ghost |
| R3 语义色只表状态 | `success/warning/error/info` 仅用于状态指示、徽标、状态按钮三态；**不做**普通按钮填充、不做装饰性色块、不做大面积背景 |
| R4 状态三件套 | 状态徽标/状态条 = `*-tint` 淡底 + 语义色文字 + 语义色 1px 描边，圆角 = 胶囊（高度一半）；不再整块满饱和实底 |
| R5 选中态 | 列表/表格/侧栏选中 = `selection` 底；侧栏再加左侧 3px `accent` 竖条 |
| R6 外壳三面同色 | 标题栏 + 侧栏 + 状态栏统一 `status-bg`（`#101318` / `#DEE4EA`），内容区 `bg-base`，上下左右形成「暗框包内容」 |
| R7 卡片规则 | 卡片 = `bg-elevated` + 1px `border` + 8px 圆角 + 16px 内边距；**禁止整卡 hover 变色**（hover 只允许描边变 `border-strong` 或行底 `hover-row`） |
| R8 输入规则 | 输入框/下拉 = `bg-input` + 1px `border`，聚焦 `border-focus`；hover 只变 `border-strong`，背景不变（避免输入时跳色） |
| R9 分类色克制 | `cat-calib/cat-module/cat-test` 只做 3px 色条、小徽标或分段控件选中项；不再整条头部铺满 |
| R10 不透明度约束 | 文字不用 alpha 透明叠色（占位符用 `fg-muted` 实色）；淡底仅用于非文字背景 |

### 3.3 令牌增量与调整（阶段 0 一次改完）

| 动作 | 令牌 | dark | light | 说明 |
| --- | --- | --- | --- | --- |
| 新增 | `hover-row` | `#0CFFFFFF`（≈4.7% 白） | `#08000000`（≈3% 黑） | LDS `@hover-row@` 同义；表格行 / 列表项悬停底 |
| 新增 | `chart-1` | `#4593E4` | `#2E7DD1` | 曲线/柱主序列 1（钢青蓝） |
| 新增 | `chart-2` | `#2DD4BF` | `#0D9488` | 序列 2（仪表青） |
| 新增 | `chart-3` | `#E3B04B` | `#BF8700` | 序列 3（琥珀） |
| 新增 | `chart-4` | `#A78BFA` | `#6D56D6` | 序列 4（紫） |
| 新增 | `chart-5` | `#34B364` | `#2EA043` | 序列 5（绿） |
| 新增 | `chart-6` | `#F2726B` | `#D1242F` | 序列 6（浅红） |
| 调整 | `success-tint` `warning-tint` `error-tint` `info-tint` | α 8% → **16%**（`#2934B364` 等） | α 8% → **12%**（`#1F2EA043` 等） | 对齐 LDS `*-bg@ 16%/12%`；4 个令牌现仅 1 处使用，回归风险极低 |
| 复用 | `status-bg` | `#101318` | `#DEE4EA` | 不新增 `bg-titlebar`，直接作标题栏/侧栏/状态栏统一外壳色（与 LDS `@bg-titlebar@` 等值） |
| 保留 | `status-sep` | `#2E353E` | `#CBD4DC` | 状态栏分组竖线可用可不用；如不用保持原样 |

> `chart-*` 令牌供 `QColor` 使用：在 UI 代码里通过 `BuiStyleFile::resolveTokens("@chart-1@")` 取色后构造 `QColor`。**注意（R1/S1）：`resolveTokens` 只负责取字符串，不会随实时主题切换自动刷新已构造好的 `QPen/QColor/HTML`**——`BuiStyleFile::setTheme()` 只重载已登记控件的 QSS 并 `applyPalette()`。阶段 0 需在 `BuiStyleFile` 增加轻量 `themeChanged` 通知（信号或静态回调，在 `setTheme()` 末尾发出），图表/HTML/内联色所在页面注册回调，在回调里重新取令牌并重设画笔/文字；禁止在 20Hz 刷新槽里做这件事。
> 加上 §3.5 的 4 个 `*-text` 令牌，阶段 0 完成后调色板共 **56 个令牌**（45 现状 + `hover-row` 1 + `chart-*` 6 + `*-text` 4）；不新增 `accent-text`，小号强调文字复用现有 `accent-hover` / `accent-pressed`。

### 3.4 背景与文字层级速查

| 场景 | 底色 | 文字 | 描边 |
| --- | --- | --- | --- |
| 页面 | `bg-base` | `fg` | — |
| 卡片 / 面板 | `bg-elevated` | `fg`（标签 `fg-muted`） | `border` 1px |
| 输入 / 下拉 | `bg-input` | `fg`（占位 `fg-muted`） | `border` → focus `border-focus` |
| 主按钮 | `accent` | `accent-fg` | 无 |
| 次按钮 | `bg-elevated` | `fg` | `border-strong`，hover `border-accent` |
| 幽灵按钮 | 透明 | `fg-muted` → hover `fg` | 无，hover 底 `hover-row` |
| 危险按钮 | `error-tint` | `error` | `error`；确认弹窗可用 `error` 实底 + `error-fg` |
| 状态胶囊 | `*-tint` | `success/warning/error/info` | 同色 1px |
| 表格表头 | `bg-elevated` | `fg-muted` | 下边框 `border` |
| 表格行 | 透明 / `bg-base` 斑马 | `fg` | 行分隔 `grid-line` |
| 表格选中行 | `selection` | `fg` | 左侧 2px `accent`（可选） |
| 表格悬停行 | `hover-row` | `fg` | — |
| 侧栏 | `status-bg` | 常态 `fg-muted`，选中 `fg` | 右侧 `border`；选中左 3px `accent` + `selection` 底 |
| 标题栏 / 状态栏 | `status-bg` | 标题 `fg` / 状态文字按语义 | 下/上 1px `border` |

### 3.5 对比度门禁（WCAG 2.1 实算）

| 前景 / 背景 | 深色 | 浅色 | 门槛与用法 |
| --- | --- | --- | --- |
| `fg` / `bg-base`·`bg-panel`·`bg-elevated` | 15.03 / 13.68 / 12.22 | 13.03 / 14.25 / 15.04 | ≥ 4.5（大字 ≥3）→ 全部通过 |
| `fg-muted` / `bg-base`·`bg-panel`·`bg-elevated` | 7.11 / 6.47 / 5.78 | 5.54 / 6.05 / 6.39 | ≥ 4.5 → 通过，可作 12–13px 标签 |
| `fg-muted` / `selection`（深）·`cfe3f7`（浅） | 3.63 | 4.86 | **深色选中行内不要用 `fg-muted`**（改 `fg` 7.67） |
| `fg` / `selection` | 7.67 | 11.45 | 通过 |
| `accent-fg` / `accent` | 4.01 | 4.23 | 小号文字不达 AA（4.5）；≥3.0 仅够「大字」门槛，而 WCAG 大字 = 24px 常规或 18.66px 粗体 → 仅 16px/600 主按钮按已登记例外使用，其余小字主按钮改 `#2A74C2`（白字 4.80）或 `accent-pressed`（5.72） |
| `accent` / `bg-panel`·`bg-elevated` | 4.07 / 3.64 | 4.00 / 4.23 | 小字不达标 → 小号强调文字改用 `accent-hover #4593E4`（深，bg-elevated 4.56 / bg-panel 5.10）或 `accent-pressed #2568B0`（浅，white 5.70 / panel 5.40 / base 4.94）；`accent` 仅用于实底、描边、图标与 ≥19px/600 大字 |
| `success` / `bg-panel` | 6.06 | 3.20 | 浅色不达标 → 浅色小字用 `success-text` `#197A33`（bg-panel 5.14 / bg-base 4.70 / bg-elevated 5.42） |
| `warning` / `bg-panel` | 7.03 | 2.98 | 浅色不达标 → 小字用 `#8A6200`（5.20:1） |
| `error` / `bg-panel` | 4.79 | 4.97 | 通过 |
| `info` / `bg-panel` | 8.79 | 3.55 | 浅色不达标 → 小字用 `#0B7A70`（4.94:1） |
| `fg-disabled` / `bg-elevated` | 2.70 | 2.56 | 禁用态豁免（不作可读信息） |

**派生规则（不改 45 个基础令牌，只在令牌表增加 4 个 `*-text` 令牌）**：
- 新增 `success-text`（dark `#34B364` / light **`#197A33`**）、`warning-text`（dark `#D9A036` / light `#8A6200`）、`error-text`（dark `#F0564E` / light `#D1242F`）、`info-text`（dark `#2DD4BF` / light `#0B7A70`），用于**文字与细描边**；原 `success/warning/error/info` 继续用于实心填充、进度条、图表与边框。状态胶囊文字用 `*-text`，淡底与边框用原色。v1.0 的 `success-text` 浅色 `#1B7F35` 在 `bg-base #ECEFF2` 上只有 4.40（<4.5），故改 `#197A33`（bg-base 4.70 / bg-panel 5.14 / bg-elevated 5.42）。
- 小号强调文字：不用 `accent`（深 3.64 / 浅 4.00–4.23 均 <4.5），统一用现有 `accent-hover`（dark `#4593E4`，bg-elevated 4.56 / bg-panel 5.10）或 `accent-pressed`（light `#2568B0`，white 5.70 / panel 5.40 / bg-base 4.94）；不新增令牌，仍为 56 个。
- 主按钮文字 15–17px 时：把按钮底改为 `accent-pressed`（`#2668AE`，白字 5.72:1）或加深 `#2A74C2`（白字 4.80:1）。**WCAG 2.1 大字门槛 = 24px 常规或 18.66px 粗体（14pt bold）**，16px/600 不是大字；统一取「**登录/开始类主按钮 16px/600，使用 `accent` 底 + `accent-fg`**」作为**已登记的 AA 例外**（4.01 / 4.23，与 LDS 现网一致），其余小字主按钮必须用 `#2A74C2` / `accent-pressed`。
- 占位符：`fg-muted` 实色（不再用 `opacity: 0.7`）。

### 3.6 字体族与字号阶梯（沿用 LG 五级阶梯方法）

**字体族（3 套，禁止再增）**

| 角色 | 字体栈 | 适用范围 |
| --- | --- | --- |
| 中文 / UI | `"Microsoft YaHei UI", "Microsoft YaHei", "Segoe UI", sans-serif` | 所有中文标签、标题、按钮、表格、输入框 |
| 数字 / 西文 | `"Bahnschrift", "Segoe UI", "Microsoft YaHei UI", sans-serif` | 读数、坐标轴刻度、表格数值（`Bahnschrift` 缺失时回退 Segoe UI） |
| 等宽 | `"Consolas", "Cascadia Mono", monospace` | **仅**序列号、型号代号、日志等纯 ASCII；**禁止给中文标签使用**（现状 13 处 Consolas 栈需迁走） |

**文字阶梯（6 级，替换现有 13 种字号）**

| 层级 | 字号 / 字重 | 行高 | 用途 | 现状归并 |
| --- | --- | --- | --- | --- |
| D 展示 | 28px / 700 | 36px | 登录页品牌标题（全项目仅 1 处） | 28px |
| H1 页面/区块标题 | 20px / 600 | 28px | 区块主标题、大号型号名 | 20 / 22 / 24px |
| H2 卡片/分组标题 | 16px / 600 | 24px | 卡片标题、型号名横幅、「用户登录」等 | 16 / 17 / 18px |
| Body 正文 | 14px / 400–500 | 22px | 输入、按钮、表格正文、正文标签 | 13 / 14 / 15px |
| Label 辅助标签 | 13px / 500 | 20px | 字段标签、次要说明（`fg-muted`） | 12 / 13px |
| Caption 注释 | 12px / 400 | 18px | 单位、角标、状态栏、表头 | 10pt / 11 / 12px |

**数字阶梯（3 级，全部用 `Bahnschrift`）**

| 级别 | 字号 / 字重 | 用途 |
| --- | --- | --- |
| L 大读数 | 22px / 600 | 当前值、真值、核心测量值（曲线页 / 电机状态主读数） |
| M 中读数 | 18px / 600 | 结果指标、精度值、电机次级读数（含单位 12px `fg-muted`） |
| S 小读数 | 15px / 600 | 表格数值、小型状态项 |

**字号落地约定**：`font-size` 一律用 `px`；同一层级跨页必须同值；QSS 不能表达行高时用 `min-height` / `padding` 控制盒高。

### 3.7 圆角 / 间距 / 尺寸

| 项目 | 规范 | 现状归并 |
| --- | --- | --- |
| 圆角 | 非胶囊控件 **4px**（按钮/输入/下拉/小标签）；卡片/面板/弹窗 **8px**；胶囊 = 高度一半（按高度查表：20px→10px、22px→11px、26px→13px、32px→16px、40px→20px、44px→22px）；**0 允许用于无圆角容器/表头** | 137 处 3px（含 2 处 `3px 3px 0 0`）→ 4px；零星 8px/10 统一 8px；G4 白名单见 §7.2 |
| 间距栅格 | 4 / 8 / 12 / 16 / 24 / 32 | 页面边距 16px；卡片间距 12px；卡片内边距 16px；表单行距 8px；标签→控件 8px |
| 控件高度 | 标准 **32px**（输入/下拉/按钮）；大 **40px**（登录/主操作 44px）；小 **26px**（表格内、工具条） | 24–45px 漂移统一 |
| 描边 | 1px；聚焦 1px `border-focus`；卡片 1px `border` | 取消 2px 边框（弹窗按钮除外） |
| 侧栏 | 132px 宽不变；图标 20–24px；文字 12px | 仅调色 |
| 标题栏 | 高 40px；标题 14px/600；窗口按钮 40×30，圆角 4px | 标题 13→14px |
| 状态栏 | 高 24px 不变；文字 12px；`fg-muted` + 状态色 | 10pt → 12px |

### 3.8 图表配色规范

| 元素 | 令牌 / 取值 |
| --- | --- |
| 背景 | 透明（卡片底 `bg-elevated`） |
| 坐标轴 / 刻度文字 | `fg-muted`，11px 数字字体 |
| 网格线 | `grid-line`，1px 实线；0 线同色 |
| 主曲线 | `chart-1`（钢青蓝），2px |
| 对比曲线 | `chart-2`（仪表青）…`chart-6` 顺序取色 |
| 阈值线 / 限值线 | `error`，1.5px 虚线（不占图例色） |
| 选中点 / 异常强调 | `warning` 圆点；异常行高亮 = `warning-tint` 底 + `fg` 文字（**废除纯黄 `#FFFF00`**） |
| 柱状图 | 柱 `chart-1`，底槽 `bg-hover`（替换 `QColor(100,100,100)`） |
| 图例 | `fg-muted` 11px，无边框，置于图区左上或右上 |
| 空态 | 居中 13px `fg-muted` + 图标（可选），如「暂无数据，点击右侧「读取图像」」 |

> 落点（R7/S7）：曲线色在各页 cpp（`aui_page_calibration.cpp:965-985`、`aui_page_test.cpp:372-377/597`、`aui_page_image.cpp:492`、`aui_page_database_info.cpp:1047/1051/1063`）；轴/刻度/网格笔与默认色表在 base_ui：`code/ui/base_ui/plot/bui_custom_plot_style.cpp`（`setBasePen/setTickPen/setSubTickPen` 等）与 `bui_base_color.h`（40 个基础色，`BuiCustomPlot::plot()` 未传色时按序取色，`bui_custom_plot.cpp:193/455`）。阶段 0 在 `BuiCustomPlot` 增加 `applyThemeTokens()` 公共 helper（统一 axis/tick/grid/legend 与字体），由各页构造时与 `themeChanged` 回调各调用一次；页面只负责数据曲线/柱/阈值线取 `chart-*` / `error` / `warning`。`bui_custom_plot*.cpp` 写进 §5 文件清单。

---

## 4. 公共组件与外壳规范

### 4.1 窗体外壳

- **标题栏**（`bui_title_bar.qss`）：背景 `@bg-base@` → `@status-bg@`；标题 13px → **14px/600**；窗口按钮 40×30、圆角 4px；`#closeBtn:hover` 保留 `@error@` + `@error-fg@`。
- **侧栏**（`bui_mtool_bar.qss`、`bui_tool_button.qss`）：背景 `@bg-panel@` → `@status-bg@`，右边线 `@border-strong@` → `@border@`；`BuiToolButton` 常态 `fg-muted`；hover 底 `@hover-row@` + 左 3px `@accent@`；选中（`:checked`）底 **`@selection@`**（现为 `@hover-tint@`）+ 左 3px `@accent@` + 文字/图标 `@fg@`；禁用 `fg-disabled`。与 LDS `bui_tool_button.qss` 一致。
- **状态栏**（`aui_status_bar.qss`）：保持现状结构；font-size 10pt → 12px；状态文字按 `*-text` 令牌（浅色达标）；可用 `status-sep` 1px 竖线给状态项分组。
- **主窗口**（`aui_mainwindow.cpp`）：不改结构。

### 4.2 按钮体系（复用 `page_data_modify.qss` 已有的 `btnType` 属性范式）

| 类型 | 用途 | 深/浅 底色 | 文字 | 描边 | hover | pressed |
| --- | --- | --- | --- | --- | --- | --- |
| `primary` | 每页唯一主操作（开始 / 登录 / 搜索 / 读取 / 导出 EXCEL） | `accent`（小字号用 `accent-pressed`） | `accent-fg` | 无 | `accent-hover` | `accent-pressed` |
| `secondary` | 次操作（停止 / 刷新 / 切换型号 / 保存 / 回零 / 方向键） | `bg-elevated` | `fg` | `border-strong` | `bg-hover` + `border-accent` | `bg-active` |
| `ghost` | 工具条 / 图标按钮 / 调试入口 | 透明 | `fg-muted` → hover `fg` | 无 | 底 `hover-row` | `bg-active` |
| `danger` | 退出登录 / 删除 / 危险确认 | `error-tint` | `error-text` | `error` | `error` 底 + `error-fg` | 加深 |
| `toggle`（三态） | 电机使能等带状态按钮（用 `isEnabled/isReady` 属性） | 淡底 + 描边 | 语义 `*-text` | 语义色 | 亮度 hover 变体 | — |

尺寸：`btn-lg` 44px（登录/主操作）、`btn-md` 32px（默认）、`btn-sm` 26px（表格内/工具条）；字体 Body 14px/500（主按钮 16px/600 可例外）；圆角 4px；padding 0 16px。**页面内禁止再写 `QPushButton { background: @success@ }` 这类泛规则**。默认策略集中在新增的 `qss/bui/common/bui_common.qss`（已登记 `code/ui/meteral/meteral.qrc`）：阶段 0 由 `AuiPage::AuiPage` 执行 `BuiStyleFile::loadStyleFile(":/qss/bui/common/bui_common.qss", toolPage)` 挂到 centralWidget `BuiToolPage`（`bui_tool_page.cpp:66` `setCentralWidget`，当前未登记任何 QSS；**不要挂在主窗体**——主窗体已登记 `bui_title_bar.qss`，`m_stylefileNames` 是单值 `QMap`，重复 load 会覆盖，主题刷新时标题栏 QSS 会失效）。页面 QSS 的 `btnType` 规则特异性更高，可覆盖默认。运行期改 `btnType` / `isEnabled` / `isReady` / `stateColor` 后必须 `unpolish()+polish()`（见 §1.2 运行期属性行）。

### 4.3 输入控件

- `QLineEdit` / `QComboBox` / `QSpinBox` / `QDateEdit`：高 32px（行内 28px）、圆角 4px、底 `bg-input`、1px `border`、文字 14px `fg`、placeholder `fg-muted` 实色；`:focus` 描边 `border-focus`；hover 描边 `border-strong`；`:disabled` 底 `bg-disabled` 文字 `fg-disabled`。
- 下拉弹出列表：底 `bg-elevated`、描边 `border`、项高 28px、hover `hover-row`、选中 `selection`；箭头用 16px 主题图标（不再 25px）。
- `QCheckBox` / `QRadioButton`：16px 自绘 indicator（选中 `accent` 实底/圆点，未选 `bg-input` + `border-strong`）；「数据表切换」这类 2 选 1 改为分段胶囊（选中 `accent` 底白字 / 未选透明 `fg-muted`）。
- 参数开关：登录页「记住密码」用统一 checkbox，不引入新控件类。

### 4.4 卡片 / 分组

- `Card` = `QFrame`/`QWidget`（objectName 以 `card` 结尾或用 `[card="true"]` 属性）：`bg-elevated` + 1px `border` + 8px 圆角 + 16px 内边距；标题行 16px/600 `fg`，副标题 12px `fg-muted`。
- 分组左侧 3px 色条只作分类标识（`accent` / `cat-*`），**每页最多 3 类**；默认全部用 `accent`，仅数据库三类档案用 `cat-*`。
- 禁用整卡 hover 背景变化；hover 仅描边 → `border-strong`。
- `QGroupBox` 现有 `margin-top:10px + title 浮在边框上` 的写法在 `aui_page_device_info.qss`、`aui_page_image.qss` 中统一改为「无边框卡片 + 顶部标题行」，避免 `QGroupBox::title` 背景/圆角错位。

### 4.5 表格 / 列表

- 表头：`bg-elevated`，12px/600 `fg-muted`，高 32px，无竖线，下边框 `border`。
- 行：高 32px（紧凑 28px），正文 13px `fg`，斑马 `bg-base`/`bg-panel`，行分隔 `grid-line`；数值列右对齐、用数字字体。
- hover `hover-row`；选中 `selection` + `fg`（**选中行内不用 `fg-muted`**）；焦点描边 `border-focus`。
- 空表：居中 13px `fg-muted`「暂无记录」。
- 列宽：禁止把 5+ 列表格压到 <480px；列最小宽 64px，文本列 `Stretch`，数值列 `ResizeToContents`。

### 4.6 弹窗 / 提示

| 组件 | 现状 | 目标 |
| --- | --- | --- |
| `BuiMessageBox`（`bui_message_box.qss` 39 行） | 3px 圆角、14px 文本、12px 按钮 `bg-hover` 底 | 8px 圆角、20px 内边距、文本 14px、按钮 32px 高 13px；确认=primary、取消=secondary（危险确认=danger 实底）；阴影走现有 `BuiShadowEffect`（`bui_message_box.cpp:231` / `bui_dialog.cpp:76`，`QGraphicsDropShadowEffect`；radius 12 是构造参数，**QSS 不支持 `box-shadow`**） |
| `QMessageBox`（各页内有覆盖规则） | 校准页红底按钮、测试页/选择型号对话框各自覆盖 | 统一收口到全局公共 QSS（`bui_common.qss` 挂在 `BuiToolPage` 后，页内 `QMessageBox` 作为页面子对象可级联）；删除页面级 `QMessageBox` 覆盖 |
| `BuiInputDialog`（168 行） | 令牌化但 3px 圆角 | 输入 32px、按钮 32px、圆角 8px，与主弹窗一致 |
| `BuiMenu`（38 行） | padding 2px、3px 圆角 | 项高 30px、圆角 4px（容器与菜单项统一 4px，不再写 6px）、hover `hover-row` / 选中 `selection` |
| 版本选择 / 选择型号对话框 | 各自 QSS | 统一卡片 8px、表格沿用 §4.5、按钮 primary/secondary |

### 4.7 图表（QCustomPlot）

- 统一由 §3.8 令牌控制：轴/刻度 `fg-muted` 11px、网格 `grid-line`、曲线 `chart-1..6`。
- 图区外边距：左侧 ≥ 40px、下 ≥ 28px（按刻度宽度自适应），确保 Y 轴标签不被裁切（数据库迷你图最小图高 110px）。
- 图区工具栏（`bui_custom_plot_view_toolbar.qss`）：按钮改 ghost，26px，hover `hover-row`。
- 截图验收时逐图确认：无裁切、无默认蓝、无纯黄。

### 4.8 滚动条 / 菜单

- 滚动条宽 8–10px、滑块 `scrollbar` 圆角 4px、hover `scrollbar-hover`、无箭头按钮（现状已基本符合，统一宽度 8px）。
- 菜单项高 30px、左右 12px、圆角 4px。

---

## 5. 逐页面美化方案

> 每页结构统一：**现状 → 目标 → 改动点（仅 UI）→ 验收**。页面顺序与侧栏一致；每页完成并截图验收后再进行下一页。

### 第 1 页 曲线校准 `AuiPageCalibration`

**文件**：`aui_page_calibration.qss`（884 行 / 非空行 764）、`aui_page_calibration.cpp/.h`、`aui_select_model_dialog.cpp/.h`；截图 `../视觉稿/现状基线_20261224/01_曲线校准.png`

**现状**
- 页面底色 `@bg-panel@`（其它页 `@bg-base@`）；`AuiPageCalibration * { color:@fg@ }` 覆盖所有子控件文字色。
- 型号名横幅 `#modelInfoShowNameT/#modelInfoShowNameR`：连接后为满饱和 `@accent@` / `@success@` 实底（未连接 `@bg-active@`），字号在 20–26px 之间漂移，视觉权重压过主操作。
- 右侧 `ElementCalibrationInfo` 面板 `bg-elevated` 无边框；标题用 Consolas 渲染中文；字段值全用 `@accent@` 蓝。
- 主操作 `#buttonStart/#buttonStop` 共用 `@accent@` 实底 18px；`#fittingInfoShowStatus` 22px 实底 `@success@`；三个电机小按钮 12px/800。
- 泛选择器 `AuiPageCalibration QPushButton { background:@success@ }`（16px/2px 边框）导致页内弹窗按钮全绿；`QMessageBox QPushButton` 全红。
- 内联 `ENABLED_STYLE/WARNING_STYLE/ERROR_STYLE`（`aui_page_calibration.cpp:2388-2416`）用 `resolveTokens` 组合，方向正确，但圆角/字号未统一。

**目标**
- 页面 `bg-base`。左侧两张图各一张「图表卡」（`bg-elevated` + 1px `border` + 8px + padding 12–16px）；节标题 16px/600。
- 右侧重组为 3 张卡（优先给现有 group 容器设 objectName/动态属性走 QSS；确需新增纯展示容器时按 §1.2 布局边界，不动信号槽）：
  1. **型号信息卡**：型号名横幅改「`bg-elevated` + 1px `border` + 左侧 3px `accent`/`success` 色条 + 16px/600 `fg`」，去掉整条实底；连接徽标改 13px 胶囊（已连接 `success-tint` + `success-text` + `success` 边；未连接 `bg-elevated` + `fg-muted` + `border`；发射/接收未连接 `warning-tint`）。
  2. **感测头信息卡**：键值行（label 13px `fg-muted`，value 14px `fg`；序列号/型号代号用数字或等宽字体）。
  3. **拟合结果 / 状态卡**：`#fittingInfoShowStatus` 改状态胶囊条（20px/600，`*-tint` 底 + `*-text` 字）；`result` 16px/600。
- 操作区：**启动 = primary**（仍用 `#buttonStart` 蓝色实底）；**停止 = secondary**（`bg-elevated` + 边框，hover `border-accent`）；电机控制 / 报警复位 = secondary 小号 32px 高 14px/500；`#buttonMotorEN` 三态沿用 `resolveTokens` 逻辑但统一为 §4.2 toggle 形态（圆角 4px、1px 边框、字号 13px/600）。
- 删除 `AuiPageCalibration *`、`AuiPageCalibration QPushButton`、`QMessageBox` 三处泛规则；空 `QMessageBox` 交给全局。
- 图表：偏差曲线 `chart-1`、拟合曲线 `chart-2`、阈值线 `error` 虚线、网格 `grid-line`、轴 `fg-muted` 11px；空态提示「暂无数据，点击「启动」开始采集」（13px `fg-muted` 居中）。

**改动点**：`aui_page_calibration.qss` 重写为分节规则（按 `#modelInfo*` / `#fittingInfo*` / `#button*` / 图表卡分组）；`aui_page_calibration.cpp` 只改 `setStyleSheet` 常量（6 处 `resolveTokens` 调用）、`QPen` 颜色（`:965-985` 两张图共 10 条 `QPen(Qt::blue/cyan/green/red/red)` → `chart-1..chart-5` 等）、调用 `BuiCustomPlot::applyThemeTokens()`、注册 `themeChanged` 回调重设画笔、空态 QLabel 与布局边距；不动任何槽函数与状态机。

**验收**：已连接 / 未连接两态截图；启动/停止/使能三态截图；`QMessageBox` 弹窗截图；深/浅主题；**不重启切主题后图表曲线与坐标轴同步换色**；确认无 3px 圆角残留（本页）。

---

### 第 2 页 图像显示 `AuiPageImage`

**文件**：`aui_page_image.qss`（144 行 / 非空行 124）、`aui_page_image.cpp/.h`；截图 `02_图像显示.png`

**现状**
- 顶部 `QWidget { background:@bg-panel@; }` 泛规则污染全部子控件；`QLabel { min-width:80px; padding-right:10px; }` 误伤标题与按钮。
- 左侧空坐标图（0–5）无空态；右侧 4 个全宽（~620px）蓝色实底按钮：一键对准 / 读取图像 / 保存图像 / 图像设置；底部 `#infoGroup` accent 左边框 + `#infoValue` accent-tint 底；`#statusValue` 绿描边。

**目标**
- 图表卡：`bg-elevated` + 1px `border` + 8px + padding 16px；无图时在图区居中显示 13px `fg-muted`「暂无图像 · 点击右侧「读取图像」」（仅在无图/未连接时显示，不改读取逻辑）。
- 右侧操作列宽收敛到 180–200px（改布局 `stretch` 与 `maximumWidth` 常数）：**读取图像 = primary**；一键对准 / 保存图像 / 图像设置 = secondary；高 36px、14px、圆角 4px、间距 8px；禁用态 `bg-disabled`。
- 信息卡：键值行（label 13px `fg-muted`，value 14px `fg`，行高 36px + 底部分隔线 `border`）；状态「就绪」= `success-tint` 胶囊；删除 accent-tint 大面积铺底。
- 删除 `QWidget/QLabel/QPushButton` 裸选择器，改 `AuiPageImage` 前缀与 objectName 规则。

**改动点**：`aui_page_image.qss`、`aui_page_image.cpp`（布局比例、空态 QLabel、按钮 `setProperty("btnType", ...)`、`:492` 曲线色 `QColor(217,83,25)` → `chart-1`、`BuiCustomPlot::applyThemeTokens()` 与 `themeChanged` 回调重设画笔）。

**验收**：无图态 / 有图态（如有测试图）；禁用态；深浅主题；**不重启切主题后曲线色刷新**。

---

### 第 3 页 精度测试 `AuiPageTest`

**文件**：`aui_page_test.qss`（718 行 / 非空行 624）、`aui_page_test_table.qss`（52 行 / 非空行 45）、`aui_page_test.cpp/.h`、`aui_select_test_model_dialog.cpp/.h`；截图 `03_精度测试.png`

**现状**
- `AuiPageTest * { color:@fg@ }`；`ElementTestInfo` 用 `bg-base` + 10px 渐变左边框；型号名横幅 20px（connected=true 时左 `accent` / 右 `success` 实底）。
- 偏差曲线 6 条序列写死 MATLAB 默认色（`aui_page_test.cpp:372-377`：`QColor(0,114,189)` 等），深色底上黄/紫/浅蓝区分弱；表格选中行 `QColor(255,255,0)` 纯黄高亮（`:597-598`）。
- 底部表格 5 列被压到很矮；右侧结果 8 项 label 与值全为 `accent` 蓝；两个下拉为原生样式；一键对准 / 电机控制为 12px 小按钮，停止 / 启动同为蓝色实底。

**目标**
- 与第 1 页共用「控制面板三卡」规范（型号信息 / 感测头信息 / 结果卡）；型号横幅 16px/600 + 胶囊描边；下拉/输入统一 32px、4px 圆角、`border-focus` 聚焦。
- 结果指标改 2 列 KPI 网格（布局重组按 §1.2 边界，不改信号槽）：label 12px `fg-muted` 在上、值 18px/600 数字字体在下（值用 `fg`，偏差/峰峰值等关键值用 `accent` 且 ≥19px/600，小号强调值用 `accent-hover`/`accent-pressed`）；「正在运行」= `success-tint` 胶囊；停止 = secondary、启动 = primary；一键对准 = secondary、电机控制 = ghost。
- 图表：6 条序列改用 `chart-1..chart-6`；阈值线 `error` 虚线；图例 11px `fg-muted`；空态提示「暂无测试数据」。
- 表格：按 §4.5 重做表头/行高/斑马/选中；**纯黄高亮改 `warning-tint` 底 + `fg` 文字**；底部表格最小高度由布局常数保证 ≥ 220px（或 3 行可见）。
- 清理 `AuiPageTest *` 与页面内 `QMessageBox` 覆盖；`AuiSelectTestModelDialog` 复用公共弹窗样式。

**改动点**：两个 QSS + `aui_page_test.cpp`（仅 `QPen`/`QBrush` 颜色（`:372-377` 6 色 → `chart-1..chart-6`、`:597` 纯黄 → `warning-tint`）、KPI 布局常数、`btnType` 属性、空态、`BuiCustomPlot::applyThemeTokens()` 与 `themeChanged` 回调）；`aui_select_test_model_dialog.cpp` 只改样式/属性。

**验收**：有数据 / 无数据；表格选中行 + 高亮行；6 条图例区分度；生成报告相关按钮不变；深浅主题；**不重启切主题后 6 条曲线与坐标轴同步换色**。

---

### 第 4 页 数据库 `AuiPageDatabase`（含 Head / View / Info / Report）

**文件**：`aui_page_database.qss`、`aui_page_database_head.qss`、`aui_page_database_view.qss`、`aui_page_database_info.qss`、`aui_page_database_report.qss`；`aui_page_database*.cpp/.h`；截图 `04_数据库.png`

**现状**
- `ElementDatabaseHead` 整块铺类别色（`@cat-calib@ #156839` / `@cat-test@ #256794`），输入/下拉透明底 + 1px 白边，与页面其余输入框风格冲突；库切换按钮局部蓝底。
- 详情面板型号名横幅为 `accent` 实底白字；评分/偏差值 accent 蓝；6 个迷你柱图（`QColor(100,100,100)` 底 + `QColor(0,125,253)` 柱，`aui_page_database_info.cpp:1047`）；分类色表 `g_baseColor` 含霓虹 `#30FF00` 等 8 色（`:50-57`）；`aui_page_database_info.cpp` 共 10 处硬编码色（8 hex + 2 `QColor`），`aui_page_database.cpp` 8 处。
- 实机可见 6 个迷你图 Y 轴刻度「4 3 2 1 0」被裁切；4 个导出按钮同权；「已选: 0 组数据」弱文字。

**目标**
- 页面 `bg-base`；头部改「工具条卡片」：`bg-elevated` + 8px + padding 12–16px；类别标识降级为**左侧 3px `cat-*` 色条 + 13px 类别徽标**（淡底用 `cat-*` 10–14% 或 `bg-active` 底 + `fg` 字）；库切换做成分段胶囊（选中 `accent` 底 `accent-fg` 字，未选透明 `fg-muted`）；筛选输入/下拉纳入 §4.3 规范；「刷新」secondary；复选框统一 indicator。
- 表格：§4.5；空态「暂无记录」。
- 详情面板拆 3 卡：① 型号信息卡（型号名 16px/600，去掉蓝实底）；② 评分与判定卡（`合格` = `success-tint` 胶囊；评分/偏差值 18px/600 数字字体；`fg-muted` 说明 12px）；③ 6 迷你图 2×3 网格卡（最小图高 110px、左外边距 ≥ 28px、刻度 11px `fg-muted`、Y 轴 tick 数 ≤ 4、柱 `chart-1` + 底槽 `bg-hover`）；分类高亮 8 色改 `chart-1..6` 循环。
- 导出按钮：`导出 EXCEL` = primary，`预览 EXCEL` / `预览 PDF` / `导出 PDF` = secondary；齿轮 = ghost 32×32；「已选 N 组」12px `fg-muted`。
- 删除 `aui_page_database.cpp` / `aui_page_database_info.cpp` 中硬编码 `QColor` / 色表，改 `resolveTokens` 取 `chart-*`。

**改动点**：5 个 QSS + `aui_page_database.cpp/.h`、`aui_page_database_info.cpp/.h`、`aui_page_database_head.cpp/.h`（仅颜色、图表样式、坐标轴边距、按钮属性）；图表的轴/刻度/网格统一调 `BuiCustomPlot::applyThemeTokens()`，`themeChanged` 回调重设柱/线颜色与坐标轴。

**验收**：两个库切换、筛选、选中行加载详情、6 迷你图无裁切、导出按钮态；深浅主题；**不重启切主题后迷你图与曲线换色**。

---

### 第 5 页 更改数据 `AuiPageDataModify`

**文件**：`page_data_modify.qss`（241 行 / 非空行 206）、`aui_page_data_modify.cpp/.h`；截图 `05_更改数据.png`

**现状**
- 顶部 `QWidget { background:@bg-panel@ }` 泛规则；数据表 radio 为原生圆点；两行筛选输入 + 两列产品信息输入全部通栏拉伸（~1900px）；「更新数据」是整行宽的暗色条，disabled 时几乎看不出是按钮；表格底部无空态。

**目标**
- 布局改「筛选卡 + 数据表格卡」两卡结构（同一父布局内调整，不改控件逻辑；按 §1.2 布局边界）：行 1 数据表分段胶囊（拟合校准数据库 / 精度测试数据库）+ 发射/接收序列号输入 + 「拷贝到搜索」secondary；行 2 搜索输入 + 下拉 + 搜索 primary + 刷新 secondary；行 3 产品名称 / 产品序列号（列最大宽 360px，不再通栏）。
- 「更新数据」= primary，固定宽 160px，放在表格上方右侧；disabled 用 `bg-disabled` + `fg-disabled` + `border` 清晰可见。
- 输入 32px / 圆角 4px / 聚焦 `border-focus`；label 12px `fg-muted`；表格按 §4.5；补空态「暂无数据」。
- 删除 `QWidget` 裸选择器；`page_data_modify.qss` 的 `btnType` 写法原样保留并成为全项目范式。

**改动点**：`page_data_modify.qss`、`aui_page_data_modify.cpp`（仅布局列宽上限、按钮 `btnType` 属性（运行期若改值需 `unpolish/polish`）、空态）。

**验收**：库切换、搜索、无数据/有数据、更新按钮禁用/可用；深浅主题。

---

### 第 6 页 电机控制 `AuiPageMotorControl`

**文件**：`aui_page_motor_control.qss`（394 行 / 非空行 345）、`aui_page_motor_control.cpp/.h`；截图 `06_电机控制.png`

**现状**
- `AuiPageMotorControl` 自带 1px 边框 + `bg-base`（页面内嵌框）；6 张轴卡（左Y轴 / 主轴 / 右Y轴 / X轴 / Z轴 / 舵机）标题与 3px 左边框按组多色；卡内 2×2 按钮（使能 / 回零 绿描边，X-/X+ 蓝描边，相对运动绿描边）+ 速度/步进输入。
- 状态区 5 张卡（主轴 / 左Y轴右Y轴 / X轴Z轴 / 舵机）+ 复位 + 绿/青读数 + 红/白圆形状态点；底部 `#BottomModule`「测试按钮1-4」为调试入口却常驻且与正式按钮同权重。

**目标**
- 去掉页面 1px 外框；页面 `bg-base` 满铺；6 轴卡统一为 `bg-elevated` + 1px `border` + 8px + 16px；标题 14px/600 `fg`；左边框统一为 3px `accent`（如需区分运动组/轴组，用标题小徽标而非多色边框）。
- 按钮：使能（`isEnabled/isReady` 三态）按 §4.2 toggle：未使能 `error` 描边、过渡 `warning`、已使能 `success` 淡底；**保留现有 `[isEnabled=".."][isReady=".."]` 属性选择器与 `unpolish()/polish()` 调用（`aui_page_motor_control.cpp:3821-3826`、`3896-3897`）**，语义文字用 `*-text` 令牌；回零 / 相对运动 / 方向键 = secondary 32px 高 14px/500；复位 = secondary。
- 状态区：卡片同轴卡规范；主读数 22px/600、次级 18px/600 数字字体 + 单位 12px `fg-muted`；状态点 10px（`success`/`warning`/`error`）+ 状态文字 13px `*-text`。
- 底部调试按钮：保留功能与位置，降级为 `ghost` 26px 高、12px `fg-muted`，左侧加「调试」小标签（12px `fg-muted`）；**不删除**（如需隐藏请另行确认）。
- 输入/标签按 §4.3。

**改动点**：`aui_page_motor_control.qss`、`aui_page_motor_control.cpp`（仅颜色/属性/布局常数，不动电机指令与状态判断）。

**验收**：6 轴卡 + 5 状态卡；运行 / 停止 / 限位 / 报警 4 态截图；使能三态；调试按钮弱化后不误触；深浅主题。

---

### 第 7 页 用户登录 `AuiPageUserLogin`

**文件**：`aui_page_user_login.qss`（269 行 / 非空行 232）、`aui_page_user_login.cpp/.h`；截图 `07_用户登录.png`；**参考 LDS `aui_page_user_login.qss`**

**现状**
- 裸表单：28px 标题、16px 标签、16px 输入、3px 圆角；登录（`accent` 实底 17px bold 45px 高）+ 注册（`success` 绿实底 17px）双大按钮；记住密码为原生 checkbox；「就绪」灰盒居中。
- 同一 QSS 里还有退出登录（`error` 红）、个人信息（`info` 青）、保存信息（`warning` 琥珀）、修改密码（`info` 青）四个 45px 高实底彩色按钮——登录后个人中心 5 色实底（`accent` + 4 种语义色）、没有主次。
- `QDialog`、`QLabel`、`QLineEdit`、`QPushButton` 均为页面级裸选择器；`QLabel[text*="密码要求"]` 依赖文案匹配。

**目标（对齐 LDS 登录页重构后的形态）**
- 页面背景：`bg-base` 对角渐变（`stop:0 @bg-base@, stop:0.55 @bg-elevated@, stop:1 @bg-base@`，`qlineargradient` 与本文件/ LDS 一致）；在 `aui_page_user_login.cpp` 用一层纯布局容器 `#loginCard`（宽 420px，透明）包住现有表单控件（**不删改任何控件与信号槽**；新增展示容器按 §1.2 布局边界）。
- 标题 24–26px/700，副标题 13px `fg-muted`；标签 14px `fg`；输入框高 44px、胶囊圆角 22px、`bg-input`、1px `border`、聚焦 `border-focus`；「显示」= ghost（或 eye 图标按钮）。
- **登录 = primary 渐变胶囊**（`stop:0 @accent@ → stop:1 @accent-hover@`，44px、17px/700、字距 4px）；**注册 = secondary 胶囊**（`bg-elevated` + `border`）；登录后个人中心：保存信息 = primary、修改密码 / 个人信息 = secondary、退出登录 = danger 描边；删除 4 个 45px 实底语义色按钮规则。
- `记住密码`：16px 统一 indicator（选中 `accent` 底 + 白勾），参考 LDS 的 QSS checkbox 写法。
- `#statusLabel` 改为状态胶囊条（默认 `bg-elevated` + `fg-muted`；成功 `success-tint` + `success-text`；失败 `error-tint` + `error-text`；警告 `warning-tint` + `warning-text`；信息 `info-tint` + `info-text`），13px，高 32px；不再用灰色小块。**复用现有 `AuiStatusBar::updateStateColor` 写入的 `stateColor` 属性（值：`ok/err/warn/info/default`，且自带 `unpolish/polish`，`aui_status_bar.cpp:152-157`；登录页 32 处 `setText` 无需改）**：QSS 写 `#statusLabel[stateColor="ok"]` / `["err"]` / `["warn"]` / `["info"]` / `["default"]`。
- 注册 / 修改密码对话框 `QDialog` 均为 `new QDialog(this)`（`aui_page_user_login.cpp:1118`、`:127`），页面 QSS 的 `QDialog` 规则可正常级联；两个 `QDialog` 规则提到公共弹窗层。`密码要求` 改 objectName `#passwordHint`（12px `fg-muted` 斜体）——**密码提示 label 有两处（`:187` 主页面、`:1195` 注册对话框），两处都要设 objectName**。

**改动点**：`aui_page_user_login.qss` 重写；`aui_page_user_login.cpp` 仅新增 `loginCard` 容器、两处 `#passwordHint` objectName、按钮 `btnType` 属性、空态文案；状态色复用现有 `stateColor`（不改 32 处 `setText`，不改登录流程）。

**验收**：登录页 / 登录后个人中心 / 注册对话框 3 态截图；错误提示态（`stateColor="err"`）；Tab 顺序 & 回车登录不变；深浅主题；**不重启切主题后状态胶囊与渐变底正常**。

---

### 第 8 页 设备信息 `AuiPageDeviceInfo`

**文件**：`aui_page_device_info.qss`（311 行 / 非空行 262）、`aui_device_info.cpp/.h`（另 `aui_device_info` 相关版本选择弹窗）；**本轮无截图，阶段 0 前按 §7.3 复现清单补拍基线**

**现状（代码盘点）**
- `QWidget { background:@bg-panel@ }` 裸规则；3 个 `QGroupBox`（控制器信息 / 软件信息 / 历史信息）分别用 `success/info/warning` 3px 左边框，且整组 hover 变 `@bg-hover@`；`infoValue` 每个值套 13px 盒子。
- `aui_device_info.cpp:477-720` 用 HTML/`QListWidget` 硬编码 `#4CAF50 #2196F3 #e0e0e0 #d0d0d0 #1a3a5c #8BC34A`，`text-shadow` 发光只适配深色；共 23 处硬编码色（17 hex + 6 `QColor`）；默认设备图用虚线 `success` 边框；设备图 hover 变 `accent`。

**目标**
- 页面 `bg-base`；3 张卡片（`bg-elevated` + 1px `border` + 8px + 16px），左侧 3px 色条保留「控制器=`info` / 软件=`accent` / 历史=`warning`」三类但只作色条；取消整卡 hover 变色（只描边 → `border-strong`）。
- 键值行：label 13px `fg-muted`（min-width 96px）、value 14px `fg`、行高 36px + 底部分隔线 `border`，去掉逐值盒子；状态值 `success-tint` 胶囊；设备图容器 `bg-panel` + `border`（不做虚线成功色），hover 只加 `border-accent`。
- 历史记录：去掉 HTML 硬编码与 `text-shadow`；日期 13px `fg-muted`、标题/版本 14px/600、正文 13px `fg-muted`；用 `resolveTokens` 取色并**在 `themeChanged` 回调里重新生成 HTML/列表颜色（S1：HTML 字符串不会随主题自动刷新）**；卡片最大高度 240px 可滚动。
- 版本选择对话框：`bg-elevated` + 8px + 14px 字体；列表 hover `hover-row`、选中 `selection`；`versionTag/typeTag/latestTag` 用 `success-text` / `warning-text` / `accent`；按钮 primary/secondary。

**改动点**：`aui_page_device_info.qss`、`aui_device_info.cpp`（仅 HTML 颜色字符串 → `resolveTokens` 值、`QColor` → 令牌、`QListWidget` 颜色改主题感知、`themeChanged` 回调重生成历史 HTML/列表色、布局常数）。

**验收**：3 张卡 + 版本对话框 + 滚动条；**浅色主题下历史文本可读（重点）**；**不重启切主题后历史 HTML/列表颜色同步换色**；设备图加载/默认图两态；深浅主题。

---

### 第 9 页 设置 `AuiPageGlobalSettings`（`BuiSettingsWidget`）

**文件**：`bui_settings_widget.qss`、`bui_settings_items.qss`、`bui_settings_item.qss`、`bui_settings_list.qss`、`bui_settings_dialog.qss`（5 个文件共 187 行）、`bui_settings_dialog`/`bui_settings_item` 相关 UI 类；**本轮无截图，阶段 0 前按 §7.3 复现清单补拍基线**

**现状（代码盘点）**
- 分组标题 18px bold；每项标题 12px bold、描述 12px `fg-muted`（同号无层次），项上下 padding 2px 过紧；输入/下拉 3px 圆角、内边距 5px；下拉箭头 `25px` PNG；返回按钮 80×25px `accent` 实底；项 `max-width:800px`；hover 用 `@hover-tint@`。

**目标**
- 列表容器透明；分组标题 18px/600 + 右侧说明 13px `fg-muted`；设置项行：padding 12px 16px、最小高度 52px、行间 1px `border` 分隔、hover `hover-row`（不再整行 `hover-tint`）；项标题 14px/500 `fg`，描述 12px `fg-muted`（上下两行 2px 间距）；控件右对齐、最小宽 220px、高 32px、4px 圆角；下拉箭头改 16px 图标（`theme` 选择器保留）；返回按钮 = secondary，80×32px，圆角 4px，位置不变。
- `BuiSettingsDialog` 卡片 8px 圆角、`bg-elevated`。
- 不改 `BuiSettingsItem` / `BuiSettingsWidget` 的取值、保存逻辑；若需调整布局间距，只加 `setSpacing/setContentsMargins` 常数。

**改动点**：`bui/settings/*.qss` 5 个文件 + 必要时 `base_ui/settings/*.cpp` 的布局常数。

**验收**：设置列表（含下拉展开、输入聚焦、返回按钮 hover）截图；深浅主题（设置页即主题切换入口：改 theme 会经 `DrvSettings::signalSettingsChanged` 实时 `setTheme()`，**无需重启**，切完停留 1 秒截图再切回）；设置值保存行为回归（点开不改值，确认无异常）。

---

### 5.10 公共弹窗与全局收尾（并入第 9 页提交）

- `bui_message_box.qss`、`bui_input_dialog.qss`、`bui_menu.qss`、`bui_file_tree.qss`、`bui_info_list*.qss`、`bui_custom_plot_view_toolbar.qss`、`bui_custom_plot_preview*.qss` 按 §4 统一圆角/字号/按钮层级。
- 删除各页遗留的 `QMessageBox` 覆盖规则，统一由公共 QSS 处理。

---

## 6. 实施顺序与工作量

| 阶段 | 内容 | 交付物 | 预估 |
| --- | --- | --- | --- |
| 0 | 令牌增量（§3.3 + `*-text` 4 个）+ `themeChanged` 通知（S1）+ `BuiCustomPlot::applyThemeTokens()`（S7）+ 公共组件基样式（`qss/bui/common/bui_common.qss` 挂 `BuiToolPage` + 登记 `meteral.qrc`，S2）+ 外壳（标题栏/侧栏/状态栏） | 1 个 commit（`style(ui): 补齐配色令牌与公共组件样式`）+ 深/浅主题壳层截图 + **不重启切主题**验证 | 1.5–2.5 天 |
| 1 | 曲线校准（试点，体量最大、最能定调） | 1 commit + 截图 | 1–1.5 天 |
| 2 | 图像显示 | 1 commit + 截图 | 0.5 天 |
| 3 | 精度测试 | 1 commit + 截图 | 1–1.5 天 |
| 4 | 数据库（5 个 QSS + 图表） | 1 commit + 截图 | 1–1.5 天 |
| 5 | 更改数据 | 1 commit + 截图 | 0.5–1 天 |
| 6 | 电机控制 | 1 commit + 截图 | 1 天 |
| 7 | 用户登录 | 1 commit + 截图 | 0.5 天 |
| 8 | 设备信息（含阶段 0 前补拍第 8/9 页基线 + 复现 0.5 天） | 1 commit + 截图 | 1–1.5 天 |
| 9 | 设置 + 公共弹窗收尾 | 1 commit + 截图 | 0.5–1 天 |
| 合计 | | 10 个 commit | **8.5–13 人天** |

**每页实施循环（固定 6 步）**
1. 读该页 QSS + cpp 中样式相关代码，列出本页问题（对照 §5 目标）。
2. 只改本页 UI 文件（QSS 为主，cpp 仅样式/属性/布局常数）。
3. `cmake --build build-qt -j 16` → 0 错。
4. 启动 `bin\LMS_Production_System.exe`，逐状态实机截图（深色 + 浅色，2560×1600 @125% DPI）。
5. 对照 §7 清单逐条核对（必要时修一轮）。
6. 只 `git add` 本页文件 → commit（消息 `style(ui): 美化<页面名>页面（不改业务逻辑）`）→ 归档截图到 `视觉稿/验收/<页面>_<日期>/`。

**换主题验证**：设置页修改主题会经 `DrvSettings::signalSettingsChanged` → `BuiStyleFile::setTheme()` **实时生效**（`bui_style_file.cpp` `initFromSettings` 已订阅，无需重启）；每页验收在「不重启」情况下切深/浅主题并截图，再重启复核一次，排除只靠重启生效。C++ 颜色 / HTML 需靠 `themeChanged` 回调刷新（§3.3 注意）。

---

## 7. 验收标准与方法

### 7.1 每页截图清单

| 页面 | 必拍状态 |
| --- | --- |
| 外壳（阶段 0） | 主窗体默认、侧栏 hover / 选中、标题栏按钮 hover、状态栏 |
| 曲线校准 | 已连接、未连接、启动 hover、停止 hover、使能三态、消息弹窗 |
| 图像显示 | 无图空态、有图态、按钮禁用态 |
| 精度测试 | 有数据、无数据、表格选中行、高亮行、下拉展开 |
| 数据库 | 两个库切换、筛选聚焦、选中行、迷你图无裁切、导出按钮禁用/可用 |
| 更改数据 | 库切换、无数据空态、有数据、更新按钮 disabled / enabled |
| 电机控制 | 使能三态、运行/停止/限位/报警、调试按钮弱化 |
| 用户登录 | 登录页、错误提示态、登录后个人中心、注册对话框 |
| 设备信息 | 三卡、设备图默认态、版本选择对话框、滚动条 |
| 设置 | 列表、下拉展开、输入聚焦、返回按钮 hover |
| 公共弹窗 | `BuiMessageBox` 信息/警告/错误、`BuiInputDialog`、`BuiMenu` |

每张截图归档路径：`视觉稿/验收/<页面>_<YYYYMMDD>/<状态>_<dark|light>.png`。

### 7.2 静态门禁（可机检，P1 可选）

对 `code/ui/meteral/qss/**/*.qss` 运行检查脚本（PowerShell 或 Python，一次脚本）：

| 门禁 | 规则 |
| --- | --- |
| G1 无字面量色 | 0 处 `#RRGGBB` / `rgb(` / `rgba(`（与现状持平；先剔除注释行） |
| G2 令牌全覆盖 | 所有 `@token@` 都在 `s_darkPalette` 与 `s_lightPalette` 中定义；双主题键集合一致；剔除注释；未定义令牌 0 |
| G3 字号白名单 | `font-size` 仅允许 §3.6 阶梯并集 `{12,13,14,15,16,18,20,22,28}px`；禁止 `pt` 单位（现状 `10pt` 2 处需清零） |
| G4 圆角白名单 | 非胶囊 `border-radius` 仅 `{0,4px,8px}`；胶囊按高度查表 `{10,11,13,16,20,22}px`（对应 20/22/26/32/40/44px 高）；禁止无单位半径 |
| G5 字体族白名单 | 仅 3 套字体栈（§3.6）；`Consolas` 只允许出现在白名单选择器（型号代号/序列号/日志，列清单人工复核）；中文标签不得用 Consolas |
| G6 裸选择器 | 页面级 QSS 不得出现顶层无前缀 `QWidget/QLabel/QPushButton/QLineEdit {`、通用 `AuiPage* *` 选择器；不得出现页内 `QMessageBox` 覆盖（`Bui*`/公共文件除外） |
| G7 硬编码色扫描 | 9 页相关 5 个 cpp 目标清零（`aui_device_info.cpp` 23、`aui_page_database_info.cpp` 10、`aui_page_database.cpp` 8、`aui_page_test.cpp` 8、`aui_page_image.cpp` 1，合计 50 处）；`aui_page_database_report.cpp` 1 处阴影色可留可改；**基础层 170 处白名单豁免**（`bui_style_file.cpp` 83、`bui_base_color.h` 40、`bui_device_schematic_p1.cpp` 28、`bui_custom_plot*.cpp` 16、`bui_shadow_effect.cpp` 2、`bui_dialog.cpp` 1）；扫描排除 `meteral/`、`build-qt/`，区分 hex 与 `QColor(` 计数 |

> G7 口径说明：全量 `code/ui`（不含 `meteral/`）实测 221 处 / 14 个文件；页面相关 6 文件 51 处（含 database_report 1），基础层 8 文件 170 处。G1–G6 对**在用 34 个 QSS**执行，未挂载遗留 6 个 QSS 不纳入本轮门禁。G3/G4/G5 的“当前违例数”由实施者在阶段 0 脚本里先打印基线再清零。

### 7.3 运行期验收

- `cmake --build build-qt -j 16` 0 错；启动后无新增 `qCritical` 日志。
- 实机截图查看（不只看构建）：无裁切、无重叠、无 3px 残留、无纯黄/霓虹色块、主操作一眼可辨。
- 切浅色主题复查：无深色专用硬编码导致的低对比（特别是设备信息页历史记录、状态胶囊、表格选中行）；**在「不重启」情况下切主题完成一次**，再重启复核一次。
- **性能回归**：对比改动前后曲线/精度测试页 20Hz 刷新日志间隔与任务管理器 CPU 占用，无肉眼可见卡顿；刷新槽内无 `setStyleSheet` / `resolveTokens` / `unpolish/polish` 调用。
- 不回归业务：登录/退出、库切换、筛选、启动/停止按钮的禁用逻辑、设置保存等只做只读点开核对（不改代码路径）。

**第 8/9 页基线补拍与复现清单（阶段 0 前，5 步）**

1. 关闭现有 `LMS_Production_System.exe`，在 `bin/` 目录启动 `bin/LMS_Production_System.exe`，等待主窗体标题出现且日志不再循环 `QSqlQuery::exec: database not open`（或确认数据库连接状态）。
2. 若 10 秒内无窗口：先看日志与任务管理器里进程是否有窗口 / 是否卡在启动初始化，不要连续重启。
3. 依次点击侧栏底部「设备信息」「设置」，每步等 1 秒截图（2560×1600 @125% DPI）；记录进程是否仍在、日志有无 `AuiPageDeviceInfo::showEvent` / `AuiPageGlobalSettings` 相关记录。
4. 若某步进程退出：记录最后 30 行日志与 Windows 事件查看器（Application / Application Error）对应时间条目，再判断是否可复现为代码缺陷。
5. 基线截图归档到 `视觉稿/现状基线_20261224/08_设备信息.png`、`09_设置.png`，并在 §2.1 表补上实机观察。

---

## 8. 风险与回滚

| 风险 | 对策 |
| --- | --- |
| 页面级 QSS 选择器作用域广，改一个规则影响整页其他控件 | 每页改完立即实机截图核对（必拍状态表）；优先用 objectName 精确匹配；删除裸选择器前先 grep 类名/属性用法 |
| 删除 `AuiPageCalibration * { color:@fg@ }` 等全局色后，某些未显式设色的子控件文字变默认黑/低对比 | 先补 `AuiPageCalibration { color:@fg@ }`（仅根节点）+ 显式规则，再删 `*`；逐控件检查截图 |
| 调整 `*-tint` 透明度影响全局淡底 | 只有 1 处使用 `success-tint`，其余 3 个未用；改后全页截图核对 |
| 图表 / 历史 HTML / 内联色在实时主题切换后仍是旧主题色（`resolveTokens` 不刷新对象，S1） | 阶段 0 加 `BuiStyleFile::themeChanged` 通知（只追加、不替代 `refreshStyleFile`）；各页注册回调重设 `QPen`/`QBrush`/HTML/`QColor`；`BuiCustomPlot::applyThemeTokens()` 统一轴/网格；验收必做「不重启切主题」截图 |
| 全局公共 QSS 误挂主窗体导致标题栏主题刷新失效（S2） | `common.qss` 只挂 centralWidget `BuiToolPage`（未登记 QSS）；不得对已登记 `bui_title_bar.qss` 的主窗体重复 `loadStyleFile` |
| 动态属性切换后样式不重算（`btnType`/`stateColor`/`isEnabled`/`isReady`） | 运行期改属性后必须 `style()->unpolish()/polish()`（现有写法：motor 3821-3826、status_bar 152-157）；只在状态变化时调用，禁止进 20Hz 槽 |
| 美化拖慢实时刷新（S12） | 不在刷新槽内 `setStyleSheet`/`resolveTokens`/repolish；颜色在构造或主题回调时缓存为成员 `QPen/QColor`；验收对比刷新日志间隔与 CPU |
| 改动范围扩大到 base_ui 绘图层（S7） | 只加 `BuiCustomPlot::applyThemeTokens()` 与 §1.2 允许文件；`bui_base_color.h` 色表不改，默认取色仅作兜底 |
| 调整布局（列宽/拉伸）导致最小窗口挤压 | 保持 `MinimumSize` 不变；125% DPI 实机 + 窗口最小化尺寸各拍一张 |
| 与工作区未提交的业务改动混在一起 | 每页只 `git add` 本页 UI 文件；`git status` 复核；不 `git stash`/不重置用户改动 |
| 第 8/9 页实机基线缺失、v1.0 的「异常退出」未证实（S9） | 阶段 0 前按 §7.3 复现清单 5 步补拍基线；若确为崩溃，只记录证据与日志并单列问题，不在美化 commit 里顺手修 |
| 回滚 | 每页独立 commit，`git revert <hash>` 即可回退单页；阶段 0 令牌只增不删 |

---

## 9. 不做清单 / 待确认

**不做**
- 不改业务逻辑、不改信号槽与流程、不改数据库/通信/算法、不新增依赖。
- 不重做页面结构、不删任何功能按钮（包括电机控制底部测试按钮 1-4——只降级视觉，是否隐藏请确认）。
- 不换品牌 Logo、不改图标资源（仅调着色令牌）。
- 不做动画/阴影特效（除弹窗阴影外）。
- 不引入新的主题体系（继续用 `BuiStyleFile` 的 dark/light 两套令牌）。

**待确认（开始实施前请拍板）**
1. 实施顺序：按侧栏顺序从「曲线校准」试点，还是先把「用户登录」提前作小试点？
2. 电机控制底部「测试按钮1-4」：保留但弱化（默认方案） / 还是隐藏？
3. 按钮圆角统一 4px + 卡片 8px + 登录胶囊 22px，是否接受？（如想全站更圆润可统一 6/8/22）
4. 数据库三类档案的 `cat-*` 分类色：保留为色条/徽标（默认方案）还是全部并入 `accent`？
5. 第 8、9 页实机基线补拍与第 8/9 页「异常退出」复现，v1.1 已定为阶段 0 前置（§7.3 清单，0.5 天，含在第 8 页预估内），是否同意？
6. v1.1 新增的 3 项 UI 基础设施改动是否允许：① `BuiStyleFile::themeChanged` 轻量通知（S1）；② `BuiCustomPlot::applyThemeTokens()` 公共 helper + 改 `base_ui/plot`（S7）；③ 新增 `qss/bui/common/bui_common.qss` 挂 `BuiToolPage` 并登记 `meteral.qrc`（S2）？

---

## 10. 关联文档

- 可行性分析（本版依据）：`LMS 上位机 UI 美化设计方案 可行性分析｜LMS Production System.md`（F1–F16 事实核验、S1–S12 修订、逐项可行性、工作量和验收清单）
- 资料库索引：`../README.md`

- LG 上位机 UI 设计规范资料库：`projects/lg-production-system/Docs/UI设计规范/README.md`（逐窗体规范、五级字号阶梯、暗光对比度门禁、实机截图回归方法，本方案的方法论来源）
- LG《项目文字显示美化方案｜LG Production System》：字号阶梯、盒高公式、对比度红线与门禁
- LG《主题与窗口外壳统一优化方案｜LG Production System》：令牌单一数据源、外壳统一
- LMS 工程内：`doc/架构与安全评估报告.md`（§3.2 目录职责、§4.1 关键类）、`.qoder/repowiki/knowledge/zh/基于 Qt QSS + BuiStyleFile 令牌化的双主题样式系统/`、`doc/页面.drawio`
- LDS 参考：`LDS_Production_System/code/ui/base_ui/style_cfg/bui_style_file.cpp`（调色板）、`code/ui/meteral/qss/aui/page/page_user_login/aui_page_user_login.qss`（登录页渐变胶囊）、`bui/tool_bar/bui_tool_button.qss`（侧栏选中态）
- LMS 现状基线截图：`../视觉稿/现状基线_20261224/`