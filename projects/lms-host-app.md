---
type: project
title: LMS 上位机（LMS 纠偏上位机）
description: LMS 纠偏上位机的日常维护、功能更新与数据问题修复档案（含仓库、技术栈与提交状态）；涉及该项目时读
status: maintaining
updated: 2026-12-24
---

# LMS 上位机（LMS 纠偏上位机）

## 概览

- **项目说明**：LMS 纠偏上位机，用于激光纠偏拟合的数据采集与管理（工程名 `LMS_Production_System`，README 称「激光测微仪生产系统」：电机控制页面、数据库修改页面、设备历史更新记录查询、设备状态监控 / 报警 / 日志）；由我负责日常维护和功能更新
- **我的角色**：日常维护、功能更新、调试环境搭建与数据问题修复
- **技术栈**：Qt 6.11.1 / C++17 / CMake（Ninja 预设）/ VS Code 调试；SQLite + MySQL 驱动（libmysql / qsqlmysql）；QCustomPlot 波形、QXlsx 报表；DrvLogQ 日志、DrvCrashMonitor 崩溃监测；源码目录 `code/{app,cfg,dbg,drv,lib,ui}`
- **仓库**：`D:\Mine_File\Work\QT_Project\LMS_Production_System`（origin: gitcode.com/senpumCMOS/LMS_Production_System；工作分支 `faeture/LZL-重构UI`，最新提交 `73b3d57` 2026-12-24 对光舵机与对光像素通信；`origin/faeture/LZL-重构UI` @ `e9ea24c`，本地 ahead 1；工作区另有未提交改动（`app_communication.*`、`aui_select_*dialog.cpp`、`global_settings.json` 等），UI 落地时不得混入）

## 当前状态

- 已搭建 Qt 6.11.1 与 VS Code 调试环境；v1.0.0 首发 2026-05-15（update_history）
- 排查同一产品重复拟合生成多条数据库档案的问题，增加拟合波形重复写入判断，保证拟合记录不重复
- **单条曲线拟合查重（2026-12-22 代码已完成，待上机实测）**：新增 `code/app/sql/app_sql_calibration.h/.cpp`（`AppSqlCalibration::saveRecord / mergeCurveRecord / mergeFittingResultText`），`AuiPageCalibration::AppSqlDataSave()` 改调 `saveRecord(temp, isAllandAlone==false, CurrentFittingCurveNumber, this)`：单曲线按 serial_number_T/R → hard_id_T/R 依次查已有记录，命中则替换该曲线的 `sampling_data`（第 2*idx、2*idx+1 组）/ `test_data`（第 idx 组）/ `fitting_result`（`曲线:N` 行）后按 ID `updateData`，未命中 / 全部拟合 / 标识全空直接 `saveData`；`sync` 保留原值（远程同步只 insert）
- **感测头信息无显示修复（2026-12-22，未提交）**：`ElementCalibrationInfo::slotsUpdateInfoTrans()` 解析 `TR_ModleCode` 的字节序反了（原按低字节=系列、高字节=型号），改成**高字节=系列代码、低字节=型号代码**，并同步修正 `onPacketReceived` 里产品校验用的 `TempSeriesCode`；实机（EB03）验证「曲线校准」「精度测试」两页感测头信息均正常显示
- **UI 美化设计方案 v1.1 + 可行性分析（2026-12-24，已归档）**：v1.0 方案经可行性分析（F1–F16 事实核验、S1–S12 修订）后升级为 v1.1——补上实时主题切换 `themeChanged` 通知（`resolveTokens` 不会刷新已建 `QPen/QColor/HTML`）、`bui_common.qss` 挂 `BuiToolPage` 落点（`loadStyleFile` 单控件只能登记 1 份 QSS）、`BuiCustomPlot::applyThemeTokens()`、`success-text` 浅色改 `#197A33`（`bg-base` 4.40→4.70）、WCAG 大字口径、圆角/门禁 G3–G7 修订、工作量 8.5–13 人天；第 8/9 页未截图原因改为「未证实，阶段 0 前按 §7.3 清单补拍/复现」。资料库：`projects/lms-host-app/Docs/UI设计规范/README.md`（含 7 张实机现状基线截图）

## 下一步

- 按《LMS 上位机 UI 美化设计方案》v1.1 逐页落地：先确认方案 §9 的 6 个待确认项（实施顺序、调试按钮保留方式、圆角规范、数据库分类色、第 8/9 页基线补拍/复现、3 项 UI 基础设施改动）→ 阶段 0 前补拍第 8/9 页基线并复核「异常退出」（§7.3 清单）→ 阶段 0 令牌/`themeChanged`/`applyThemeTokens`/`bui_common.qss`/外壳 → 第 1 页曲线校准试点 → 图像显示 → 精度测试 → 数据库 → 更改数据 → 电机控制 → 用户登录 → 设备信息 → 设置 + 公共弹窗
- 上机实测单曲线拟合入库并勾掉 `待修改.md` 第 2 条（改动未 commit，分支 `faeture/LZL-重构UI`）
- `待修改.md` 余项：3 多曲线同类需求（注释中）；4 拟合完成后型号保存与免断电显示（需上机验证）；1 电机控制已完成
- 2027：数据库一致性优化与拟合数据追溯，配合生产系统的数据导出需求

## 偏好与约束

- UI 逻辑与功能代码分离；高端工业仪器科技感；改动后必须实际运行核对界面；数据写入做幂等判断
- UI 美化参考 LDS 配色、按页面逐个推进（先出方案、再一页一页落地，每页实机核对）；只改 UI 层（QSS / 令牌 / 控件样式与布局常数），不改业务逻辑代码

## 经验与踩坑

- 感测头型号代号 `TR_ModleCode`（`uint16_t[2]`，[0] 发射 / [1] 接收）：**高字节 = 系列代码，低字节 = 型号代码**。实测 EB03 上报 `0x4303`（系列 0x43 / 型号 0x03）；字节序取反会匹配不到型号库，表现为「感测头信息」整块空白且无报错日志。排查这类"无显示"先在 `onPacketReceived` 临时打印一次各 `data.name / type / value` 实测值，再对照型号库「系列代码 / 型号代码」字段
- QSS 已全量令牌化（40 个 QSS / 1114 处令牌 / 0 处硬编码 hex），但页面层仍有裸选择器（`AuiPageCalibration *`、页面级 `QWidget {}` / `QLabel {}`）与 cpp 内硬编码色（设备信息 HTML、数据库迷你图与 8 色表、精度测试 MATLAB 曲线色与纯黄行高亮 `#FFFF00`）——改某页 QSS 前先查选择器作用域与 cpp 内联色，否则颜色改了不生效或污染整页
- 主题是实时切换的：`BuiStyleFile::initFromSettings` 订阅 `DrvSettings::signalSettingsChanged` → `setTheme()`（`bui_style_file.cpp:393/523`），但 `setTheme()` 只重载已登记控件的 QSS、无页面回调，C++ 里的 `QPen/QColor`、内联 `setStyleSheet` 常量与设备信息页 HTML 不会跟着变（`resolveTokens` 只是解析器）；`loadStyleFile` 的 `m_stylefileNames` 是 `QMap<QWidget*,QString>` 单值，主窗体已登记 `bui_title_bar.qss`，公共 QSS 不能挂主窗体，落点是未登记 QSS 的 `BuiToolPage`（centralWidget）。UI 美化落地前先看方案 v1.1 的 S1/S2/S7 与 §1.2 边界

## 已否决方案（不要再提）

（暂无）

## 参考资料

- 2026 年度述职报告（第 3 条成绩）；2026 全年工作日报（邮件）
- 工程内 `README.md`、`update_history.md`、`待修改.md`、`doc/架构与安全评估报告.md`、`doc/页面.drawio`、`doc/帮助文档/开发者文档/设置系统/设置系统说明.md`
- UI 设计规范资料库：`projects/lms-host-app/Docs/UI设计规范/README.md`（设计方案 v1.1 + 可行性分析 + 现状基线截图 `视觉稿/现状基线_20261224/`）

## 反馈记录

- 同一产品重复拟合生成多条数据库档案 → 增加拟合波形重复写入判断；保存前按序列号 / 硬件 ID 查重、存在则追加，不新建重复记录（2026-12-22 第 2 条单曲线落地：同曲线重复拟合覆盖原记录该曲线槽位，其余曲线与原 `sync` 不动）
- 感测头信息无显示 → `TR_ModleCode` 字节序解析反了（高字节为系列代码），对调后实机两页恢复显示（2026-12-22）