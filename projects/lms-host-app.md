---
type: project
title: LMS 上位机（LMS 纠偏上位机）
description: LMS 纠偏上位机的日常维护、功能更新与数据问题修复档案（含仓库、技术栈与提交状态）；涉及该项目时读
status: maintaining
updated: 2026-12-25
---

# LMS 上位机（LMS 纠偏上位机）

## 概览

- **项目说明**：LMS 纠偏上位机，用于激光纠偏拟合的数据采集与管理（工程名 `LMS_Production_System`，README 称「激光测微仪生产系统」：电机控制页面、数据库修改页面、设备历史更新记录查询、设备状态监控 / 报警 / 日志）；由我负责日常维护和功能更新
- **我的角色**：日常维护、功能更新、调试环境搭建与数据问题修复
- **技术栈**：Qt 6.11.1 / C++17 / CMake（Ninja 预设）/ VS Code 调试；SQLite + MySQL 驱动（libmysql / qsqlmysql）；QCustomPlot 波形、QXlsx 报表；DrvLogQ 日志、DrvCrashMonitor 崩溃监测；源码目录 `code/{app,cfg,dbg,drv,lib,ui}`
- **仓库**：`D:\Mine_File\Work\QT_Project\LMS_Production_System`（origin: gitcode.com/senpumCMOS/LMS_Production_System；工作分支 `faeture/LZL-重构UI`，最新提交 `db0e77b` 2026-12-24 14:04「美化用户登录页面」——v1.1 路线已提交阶段 0 + 第 1–7 页共 8 个 commit；`origin/faeture/LZL-重构UI` @ `e9ea24c`，本地领先；工作区另有未提交改动（`app_communication.*`、`aui_select_*dialog.cpp`、`aui_status_bar.*`、`global_settings.json` 等），UI 落地时不得混入）

## 当前状态

- 已搭建 Qt 6.11.1 与 VS Code 调试环境；v1.0.0 首发 2026-05-15（update_history）
- 排查同一产品重复拟合生成多条数据库档案的问题，增加拟合波形重复写入判断，保证拟合记录不重复
- **单条曲线拟合查重（2026-12-22 代码已完成，待上机实测）**：新增 `code/app/sql/app_sql_calibration.h/.cpp`（`AppSqlCalibration::saveRecord / mergeCurveRecord / mergeFittingResultText`），`AuiPageCalibration::AppSqlDataSave()` 改调 `saveRecord(temp, isAllandAlone==false, CurrentFittingCurveNumber, this)`：单曲线按 serial_number_T/R → hard_id_T/R 依次查已有记录，命中则替换该曲线的 `sampling_data`（第 2*idx、2*idx+1 组）/ `test_data`（第 idx 组）/ `fitting_result`（`曲线:N` 行）后按 ID `updateData`，未命中 / 全部拟合 / 标识全空直接 `saveData`；`sync` 保留原值（远程同步只 insert）
- **感测头信息无显示修复（2026-12-22，未提交）**：`ElementCalibrationInfo::slotsUpdateInfoTrans()` 解析 `TR_ModleCode` 的字节序反了（原按低字节=系列、高字节=型号），改成**高字节=系列代码、低字节=型号代码**，并同步修正 `onPacketReceived` 里产品校验用的 `TempSeriesCode`；实机（EB03）验证「曲线校准」「精度测试」两页感测头信息均正常显示
- **UI 美化设计方案 v1.1 + 可行性分析（2026-12-24，已归档）**：v1.0 方案经可行性分析（F1–F16 事实核验、S1–S12 修订）后升级为 v1.1——补上实时主题切换 `themeChanged` 通知（`resolveTokens` 不会刷新已建 `QPen/QColor/HTML`）、`bui_common.qss` 挂 `BuiToolPage` 落点（`loadStyleFile` 单控件只能登记 1 份 QSS）、`BuiCustomPlot::applyThemeTokens()`、`success-text` 浅色改 `#197A33`（`bg-base` 4.40→4.70）、WCAG 大字口径、圆角/门禁 G3–G7 修订、工作量 8.5–13 人天；第 8/9 页未截图原因改为「未证实，阶段 0 前按 §7.3 清单补拍/复现」。资料库：`projects/lms-host-app/Docs/UI设计规范/README.md`（含 7 张实机现状基线截图）

- **UI 美化设计方案 v2.0（2026-12-24 重写，取代 v1.1）**：要求「跟 LDS 上位机同一个风格」，改为以 LDS v1.3.1「工业风 · 令牌化」为唯一风格基准——令牌收敛 LDS 33 + 10 扩展 = 43 个（§4.1）、`bui_common.qss`/外壳/弹窗照 LDS、9 页逐页对照 LDS 对应页 QSS；v1.1 已落地 8 个 commit（阶段 0 + 第 1–7 页：曲线校准、图像显示、精度测试、数据库、更改数据、电机控制、用户登录）全部列入回正清单，第 8–9 页（设备信息、设置）按 LDS 重做；10 个 commit、7.5–12 人天；可行性分析 v1.0 加归档说明；资料库 `projects/lms-host-app/Docs/UI设计规范/README.md` 已更新

- **UI 美化设计方案 v2.1 + 可行性分析 v2.0（2026-12-24，已确认 §9-8）**：用户反馈「按键按下要有显示反应，有的按键按下都不知道」，v2.1 在 v2.0 正文上新增 §2.8「按键按下反馈规范」——实测三类根因（① LDS 自身 5 类按钮 `:pressed` 与常态/hover 同色；② LMS 41 个 QSS 仅 15 个有 `:pressed`/36 条，页面 `#id` 属性选择器特异性压掉 `bui_common.qss` 通用 `:pressed`；③ 校准页 `#buttonMotorEN` 内联 `setStyleSheet` 屏蔽 `:hover/:pressed`）+ 硬规则 P1–P6（可点即反馈 / 反色序 / 只用 43 令牌 / 1px 下沉（固定尺寸不做）/ 禁状态按钮内联 setStyleSheet / 同前缀同特异性）+ 24 类可点控件 pressed 值表 + `#buttonMotorEN` 最小改法（`motorState` 动态属性 + unpolish/polish）；同步逐节 pressed 落点、§7.1 每页拍 pressed 截图 ≥3 张、§7.2 门禁 G9/G10、§7.3 实按核对、§8 风险 4 条、工作量 7.5–12 → **8–12.5 人天**；可行性分析重写 v2.0（261 行：S1–S10 结论、§4 LMS 独有功能清单、T0–T9 技术方案、8.5–13 人天）；**2026-12-24 用户确认：§9 全部 8 项已拍板**——第 1–7 项按推荐（① v1.1 已落地 8 commit 全部回正；② 删 16 个 LMS 旧令牌并全量改名；③ 保留 10 个扩展令牌；④ LDS 页间不一致逐页照对应页；⑤ 启动/停止同为 accent 实底；⑥ 数据库页头部按 LDS 回正；⑦ 第 8/9 页基线补拍 + 异常退出复现），第 8 条按 §2.8 在 LDS 之上统一增强按下反馈；尚未改 LMS 工程代码

- **代码规范 v1.0（2026-12-24，仅归档 AI 档案 `projects/lms-host-app/CODE_STYLE.md`，不入项目仓库）**：参照 LG_Production_System 规范 v2.7 按 Qt 6 / C++17 改写（10 章 + 附录 A/B/C）——文件头 / 命名 / 注释 / 语句 / 类型 / 数值 / 日志（`DrvLogQ` → glog）/ 界面（43 令牌、`:pressed` P1–P6、G1–G10、信息暴露边界）/ 自动校验；含实测基线（`f803163`：235 个手写源文件、43 令牌、41 个 QSS、`NULL` 43 处、`SIGNAL/SLOT` 0 处）与存量整改清单

- **曲线校准页布局改版 HTML 视觉源稿（2026-12-25，仅归档 AI 档案 `projects/lms-host-app/Docs/UI设计规范/HTML源稿/曲线校准界面重设计.html`，不入项目目录）**：针对「右边显示不全、要滚轮上下翻」——代码定位：右栏 `calibrationInfoScroll` 定宽 340–420px + 内容 `minimumHeight 860`，默认 1366×768 窗口可用高约 640px 必出滚动条；停止/启动与状态「光轴对准中…」在滚动区最底部被挤出视口，18px+1px 字距的型号名输入框被滚动条占位裁切。改版为「左图右控 + 顶部 44px 型号参数横条 + 右侧 392px 固定三卡（身份条 / 感测头与序列号名称 / 2×2 拟合数值卡）+ 底部 60px 常驻操作栏（状态 + 进度 + 电机控制 / 使能 / 复位 + 停止 / 启动）」；1366×768 实测右栏三卡 546px = 可用高、零溢出，1920×1080 弹性拉伸；源稿支持 1366/1920 切换、布局标注、状态演示；在线稿已发布（`app_17mmta4v0pe`）；尚未改 Qt 工程代码

## 下一步

- **【进行中 · 2026-12-24 已开工】** 已提交 2 个 commit：`f803163` 阶段 0R（43 令牌、`bui_common.qss`、标题栏/侧栏/状态栏/消息框/输入框/菜单/图表/设置项对齐 LDS，全量令牌改名）；`724c02f` 第 1/3/4/6/7/8 页对齐 LDS 并补按下反馈（校准页 `buttonMotorEN` 改 `motorState` 动态属性、测试页实底状态块、数据库头部 10px accent 条、电机页 Enable/RelativeAbsolute/回零 pressed、登录页按下反馈与开关、设备页照 LDS）。已实机启动截图核对：深色主题、校准/测试/数据库/更改数据/电机/设置页与按下反馈（启动键按下变深）。**剩余**：第 2 页图像、第 5 页更改数据细化、第 4 页库内详情卡按 LDS 重做、第 9 页设置与公共弹窗逐页核对、浅色主题与全页 pressed 截图验收；业务未提交改动未混入。
- 上机实测单曲线拟合入库并勾掉 `待修改.md` 第 2 条（改动未 commit，分支 `faeture/LZL-重构UI`）
- `待修改.md` 余项：3 多曲线同类需求（注释中）；4 拟合完成后型号保存与免断电显示（需上机验证）；1 电机控制已完成
- 2027：数据库一致性优化与拟合数据追溯，配合生产系统的数据导出需求

## 偏好与约束

- UI 逻辑与功能代码分离；高端工业仪器科技感；改动后必须实际运行核对界面；数据写入做幂等判断
- UI 美化以 LDS 上位机为同风格基准（令牌名 + 值、组件形态、字体字号、圆角、状态色用法逐项照 LDS QSS；验收与 LDS 对应页并排截图），按页面逐个推进；只改 UI 层（QSS / 令牌 / 控件样式与布局常数），不改业务逻辑代码
- 修改代码一律按《LMS_Production_System 代码规范》v1.0 执行（`projects/lms-host-app/CODE_STYLE.md`）：函数 Doxygen 注释与 `@author`、`m_`/`s_` 命名、`nullptr`/`override`/`enum class`、日志 `【类别】对象：内容`、界面只走 QSS + 43 令牌 + `:pressed` P1–P6；提交前跑规范第 10 节校验
- UI 设计稿一律归档 AI 档案（`projects/lms-host-app/Docs/UI设计规范/`，HTML 源稿放 `HTML源稿/`），不放进 LMS 项目目录

## 经验与踩坑

- 感测头型号代号 `TR_ModleCode`（`uint16_t[2]`，[0] 发射 / [1] 接收）：**高字节 = 系列代码，低字节 = 型号代码**。实测 EB03 上报 `0x4303`（系列 0x43 / 型号 0x03）；字节序取反会匹配不到型号库，表现为「感测头信息」整块空白且无报错日志。排查这类"无显示"先在 `onPacketReceived` 临时打印一次各 `data.name / type / value` 实测值，再对照型号库「系列代码 / 型号代码」字段
- QSS 已全量令牌化（40 个 QSS / 1114 处令牌 / 0 处硬编码 hex），但页面层仍有裸选择器（`AuiPageCalibration *`、页面级 `QWidget {}` / `QLabel {}`）与 cpp 内硬编码色（设备信息 HTML、数据库迷你图与 8 色表、精度测试 MATLAB 曲线色与纯黄行高亮 `#FFFF00`）——改某页 QSS 前先查选择器作用域与 cpp 内联色，否则颜色改了不生效或污染整页
- 主题是实时切换的：`BuiStyleFile::initFromSettings` 订阅 `DrvSettings::signalSettingsChanged` → `setTheme()`（`bui_style_file.cpp:393/523`），但 `setTheme()` 只重载已登记控件的 QSS、无页面回调，C++ 里的 `QPen/QColor`、内联 `setStyleSheet` 常量与设备信息页 HTML 不会跟着变（`resolveTokens` 只是解析器）；`loadStyleFile` 的 `m_stylefileNames` 是 `QMap<QWidget*,QString>` 单值，主窗体已登记 `bui_title_bar.qss`，公共 QSS 不能挂主窗体，落点是未登记 QSS 的 `BuiToolPage`（centralWidget）。UI 美化落地前先看方案 v2.0 的 §3.4 与 §1.2 边界
- 「跟 LDS 同风格」≠ 换 LDS 色板：v1.1 用 LG 方法（五级字号、去实底横幅、每页唯一主按钮、统一 4px/32px）落地到第 1–7 页后被判定不像 LDS（浅底左色条横幅、13px 连接胶囊、描边次按钮）；v2.0 回正时保留 Stage 0 基础设施（`addThemeListener`、`applyThemeTokens`、`bui_common.qss` 落点）与空态/布局改善，只把视觉层改回 LDS 形态（实底 26px 横幅、20px 状态块、accent 实底按钮、QGroupBox 6px + 14px bold 标题、LDS 三套字体栈）
- 按键「按下没反应」三类根因（v2.1 §2.8，改/查 QSS 前先核对）：① 基准 LDS 自身就有 5 类按钮 `:pressed` 与常态/hover 同色（使能三态、`#logoutButton`、关闭按钮、侧栏 `BuiToolButton`、图表工具条），不能盲目照抄，按下必须与 hover 拉开；② LMS 41 个 QSS 仅 15 个有 `:pressed`（36 条），且页面 `#id[prop=...]` 属性选择器特异性高于 `bui_common.qss` 的 `QPushButton:pressed`，把通用按下态压掉，同前缀控件需同特异性补 `[prop=...]:pressed`；③ 校准页 `slotsUpdateButtonStates` 对 `#buttonMotorEN` 内联 `setStyleSheet` 会整个屏蔽 QSS 的 `:hover/:pressed`，状态色改用动态属性 `motorState`（改属性后 `unpolish/polish`）。规范：可点即有按下反馈、按下色反色序（primary 常态 accent-pressed → 按下 accent；默认态 → `@bg-active@` / accent 类 `@accent-pressed@`）、只用 43 令牌、禁状态按钮内联 setStyleSheet、固定尺寸控件不做 1px 下沉

## 已否决方案（不要再提）

（暂无）

## 参考资料

- 2026 年度述职报告（第 3 条成绩）；2026 全年工作日报（邮件）
- 工程内 `README.md`、`update_history.md`、`待修改.md`、`doc/架构与安全评估报告.md`、`doc/页面.drawio`、`doc/帮助文档/开发者文档/设置系统/设置系统说明.md`
- UI 设计规范资料库：`projects/lms-host-app/Docs/UI设计规范/README.md`（设计方案 v2.1 对齐 LDS 同风格 + 按键按下反馈 + 可行性分析 v2.0 + 现状基线截图 `视觉稿/现状基线_20261224/` + 曲线校准页改版 HTML 视觉源稿 `HTML源稿/曲线校准界面重设计.html`）
- 代码规范：`projects/lms-host-app/CODE_STYLE.md`（v1.0，2026-12-24；仅归档 AI 档案，不入项目仓库）

## 反馈记录

- 同一产品重复拟合生成多条数据库档案 → 增加拟合波形重复写入判断；保存前按序列号 / 硬件 ID 查重、存在则追加，不新建重复记录（2026-12-22 第 2 条单曲线落地：同曲线重复拟合覆盖原记录该曲线槽位，其余曲线与原 `sync` 不动）
- 感测头信息无显示 → `TR_ModleCode` 字节序解析反了（高字节为系列代码），对调后实机两页恢复显示（2026-12-22）
- UI 美化落地后观感「不像 LDS」（只取配色 + LG 方法论做成扁平卡片）→ 方案重写 v2.0，以 LDS 源码为唯一风格基准逐页复刻，v1.1 已落地页按回正清单改回（2026-12-24）
- 按键按下无显示反馈（「有的按键按下都不知道」）→ 方案 v2.1 新增 §2.8 按下反馈规范 + 24 类控件 pressed 值表 + 门禁 G9/G10 + 每页 pressed 截图验收；用户 2026-12-24 同意按 §2.8 在 LDS 之上统一增强（§9-8 已确认）