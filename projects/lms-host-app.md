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
- **仓库**：`D:\Mine_File\Work\QT_Project\LMS_Production_System`（origin: gitcode.com/senpumCMOS/LMS_Production_System；工作分支 `faeture/LZL-重构UI`，最新提交 `fd6d5a3` 2026-12-24「型号信息按行数自动撑高不裁切，精度测试选型号弹窗整行单选」；UI 美化 v2.1 已提交 `f803163`→`724c02f`→`96f080c`→`edc5ae0`→`e1d10a2`→`7e2ae56`→`fd6d5a3` 共 7 个 commit，本地领先 `origin/faeture/LZL-重构UI`；工作区另有用户业务改动（`app_communication.*`、`aui_select_*dialog.cpp`、`aui_page_database_view.h`、`aui_status_bar.*`、`global_settings.json`、`sync_id.ini`），UI 提交时均已避开不混入）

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

- **精度测试页布局改版 HTML 视觉源稿（2026-12-25，仅归档 AI 档案 `projects/lms-host-app/Docs/UI设计规范/HTML源稿/精度测试界面重设计.html`，不入项目目录）**：与曲线校准改版**同一骨架 / 同令牌 / 同组件**——顶部 44px 型号参数横条（7 项：代号 / 量程 / 步长 / 盲区 / 速度 / 设备类型 / 对光像素）+ 左列「偏差曲线」（标题栏含 运行1/2/3 × 方向 ± 分组图例 + 真值 / 读值实时读数，量程 54–82mm、偏差 μm、零位虚线）与「运行信息」表（5 行卡片化：第#次运行 / 第#个目标 / 方向 / 目标(mm) / XTX(μm)，首列行标题固定、等宽数位、对齐整列滚动并高亮最新列目标值 warning 淡底）+ 右侧 392px 三卡（身份条含感测头三行等宽只读 / 测试结果 2×2 数值卡（峰峰值 / 最大偏差 / 线性精度 / 重复精度）+ 头尾距离页脚 + 结果徽标 / 测试设置：检测模式整行 + 动态·静态二段 + 双距离输入带 mm）+ 底部 60px 常驻操作栏（状态 + 当前测点上下文 + 进度条 + 电机控制 / 一键对准 / 停止 / 启动）；1366×768 实测右栏三卡 183 + 203 + 140 = 526px + 20px 间距 = 546px = 可用高，零滚动；6 个演示状态（待机 / 运行中·第 1 次 / 运行中·第 2 次 / 已完成 / 读值超量程 / 连接异常），状态条红色只留给超量程 · 故障；与曲线校准源稿并排对比后已对齐卡片内边距 11/14/10、图例色块 16px、字段高度 29 / 31、分隔线 8/7 等细项；在线稿已发布（`app_17mnjymw4fm`）；尚未改 Qt 工程代码

- **数据库页布局改版 HTML 视觉源稿（2026-12-25，仅归档 AI 档案 `projects/lms-host-app/Docs/UI设计规范/HTML源稿/数据库界面重设计.html`，不入项目目录）**：与曲线校准 / 精度测试改版**同一骨架 / 同令牌 / 同组件**；针对现状「4 行筛选占页头约 184px（1366×768 页面可用高 674px 的 27%、主体只剩 ~478px）、24 列宽表横向滚动无冻结列、详情 2×3 迷你图只画 2 格且未选行时露出硬编码占位假数据（`LA2-ZB500NA-AC2` / `合格` / `0`）、齿轮与 4 个导出按钮和详情预览混在底部」——改为：① 44px 页头条（类别分段页签「拟合校准数据库 / 精度测试数据库」+ 数据源段控「本地数据库·已连接 / 远程数据库·未连接」替代「仅查看本地数据库」复选框）；② 46px 单行筛选条（产品名称 / 代号 / 序列号 / 品质 / 日期范围 + 「更多筛选 6 项」可展开）+ 29px 生效条件 chips（可单删 / 清除全部）+ 重置 / 刷新；③ 左侧记录列表卡：冻结 勾选 / 产品型号（144）/ 产品代号（76）/ 品质（72）= 328px，表头可排序（⇅/▲/▼），数值右对齐带单位，品质 success/error 描边徽标 + 文字，不合格行偏差值转 error 色，右缘渐隐 + 翻列按钮 + 「N 列」chip，空态 / 加载态；表尾 44px 上下文批量条「已选 N 条 → 导出 EXCEL (N) / PDF (N)」，0 选禁用并提示；④ 右侧 420px 固定详情面板：实底 accent 型号横幅（20px/700）、2 列 × 5 行身份键值、2 张带标题 / 单位 / 图例的曲线（距离曲线 / 偏差曲线，拟合校准为拟合曲线 / 拟合偏差）、判定结果区（徽标 + 23px 偏差pp值 + 时间 + 参数 / 合格标准）、34px 固定底栏（报告模板 + 预览 EXCEL/PDF）；未选记录 / 空结果 / 读库中均为对应空态，不显示占位假数据；1366×768 实测主体 533px（+55px）、详情 531px = 可用高、零溢出，1920×1080 主体 845px / 详情 843px / 曲线区 579px；6 状态演示（默认已选 2 条 / 未选择 / 查看不合格 / 筛选无结果 / 读取数据库 / 拟合校准库），筛选 / 排序 / 勾选 / 翻列真实交互；已用 Edge 无头渲染 9 张截图归档 `视觉稿/数据库重设计_20261225/`，`__audit` 零溢出，30 项交互自测通过、无 JS 报错；**尚未改 Qt 工程代码**；待现场确认：`*` 默认「全部」、数据源段控等价映射「仅查看本地数据库」、预览只读当前查看记录 / 导出按勾选行批量、列顺序 / 冻结列 / 更多筛选收纳、示例数据为造数、`optical_module` 未配置（若启用需单独一版详情卡）

- **图像显示页布局改版 HTML 视觉源稿（2026-12-25，仅归档 AI 档案 `projects/lms-host-app/Docs/UI设计规范/HTML源稿/图像显示界面重设计.html`，不入项目目录）**：与曲线校准 / 精度测试 / 数据库改版**同一骨架 / 同令牌 / 同组件**；针对现状「主图是 1D CMOS 曲线但空图只有 0–5 坐标网格无空态、底部 4 个 180–200px 全宽按钮同 accent 实底无主次、信息卡写死 1920×1080 / JPEG / 2.5MB、全零帧仍提示“获取图像成功”且不覆盖 `g_CMOS_Data`、`m_btn_align` 只创建未 connect」——改为：① 44px 型号参数横条（代号 / 量程 / 像素点 / 数值范围 / 合并模式 / 数据大小 / 对光像素）；② 左侧单卡「CMOS 曲线」：标题栏图例 + 悬停光标 px / 强度读数，图内对光参考线 1537 与峰值标注，空态 / 读取中（1740 / 2048 点 + 部分曲线）/ 全零 / 断线覆盖态居中卡片；③ 右侧 392px 三卡：设备与型号（连接胶囊 + 切换型号 + 发射 / 接收双芯片 + 三行参数）、波形读数（峰值像素 / 峰值强度 / 基线均值 / 饱和像素 2×2 + 对光偏差页脚，峰值偏移 319 px 时转 warning 并推荐一键对准）、图像信息（像素点 2048 px / 合并模式 / 数值范围 0–255 / 数据大小 2.0 KB + 保存内容 CSV + 波形 PNG）；④ 底部 60px 常驻操作栏：状态 + 接收上下文 + 进度条 + 图像设置 / 一键对准 / 保存图像次按钮 + 读取图像唯一 accent 主按钮；⑤ 图像设置弹窗 2×2 合并模式卡（原生 / 二合并 / 四合并 / 八合并，模式值 0–3），确认后同步顶部横条与图像信息卡；1366×768 实测绘图区 800×497px、右栏三卡 165 + 208 + 153 + 20 = 546px = 可用高、零溢出；1920×1080 绘图区 1354×809px、读数卡 / 信息卡 416 / 257px；6 状态演示（待机 / 读取中 / 已获取·已对准 / 峰值偏移 / 数据全零 / 连接异常），Edge 无头渲染 9 张截图、交互自测零 JS 报错与零溢出；在线稿已发布（`app_17mnp3e1851`）；**尚未改 Qt 工程代码**；待业务确认：一键对准补槽函数、新增读数口径（峰值强度 / 基线均值 / 饱和像素 / 对光偏差）、全零帧覆盖 `g_CMOS_Data` 策略、空图初始坐标与空态层级

- **更改数据页布局改版 HTML 视觉源稿（2026-12-25，仅归档 AI 档案 `projects/lms-host-app/Docs/UI设计规范/HTML源稿/更改数据界面重设计.html`，不入项目目录）**：与曲线校准 / 精度测试 / 数据库 / 图像显示改版**同一骨架 / 同令牌 / 同组件**；针对现状「四层纵向堆叠（单选 + 设备序列号 / 搜索 / 表单 / 表格）占掉上方近 40% 高度、表格只剩约 430px；更新按钮是表单内普通一行且通栏发灰、危险范围只在点击后才出现；搜索无持续可见条件；`SerialNumberCopyButton` 只 enabled 未 connect、`currentSerialNumber_T/R` 从未赋值；`accuracy_test` 的 `soft_version/soft_compile_time` 列在表结构不存在导致实际只显示 9 列」——改为：① 44px 数据条（数据表二段切换 + 记录数 + 当前设备 T/R 连接胶囊 / 只读序列号 + 拷贝到搜索）；② 左侧记录列表卡：40px 卡头（标题 / 筛选后计数 / 生效筛选 chip / N 列 chip）+ 44px 单行搜索条 + 表头吸顶 + 冻结 产品型号 / 产品代号 + 横向翻列 / 渐隐 + 空态「清除筛选」；精度测试按 11 列、拟合校准 13 列；③ 右侧 392px 三卡：选中记录（ID 徽标 + 产品名称 / 代号 + 发射 / 接收双芯片 + 日期 / 人员）、修改内容（产品名称 / 产品序列号，原值对比行 + amber 描边 + 联动 2 库不可撤销警示；1920 档展开变更预览）、更新校验（设备连接 / 记录定位 / 联动范围）；④ 60px 常驻操作栏（状态 + 修改范围 + 刷新数据 / 恢复原值 / 更新数据主按钮，仅已选 + T/R 已连接 + 有实际改动 + 输入合法时启用）+ 确认弹窗（变更前后对比 + 两库联动不可撤销）；1366×768 左表 834px（可视约 11 行）、右栏 546px 零溢出；1920×1080 左表 1388px 完整显示精度测试 11 列并展开变更预览；6 状态演示（已选中 / 已修改 1 项 / 未选择 / 更新成功 / 设备未连接 / 筛选无结果）+ 表切换 / 搜索 / 清除筛选 / 行选中 / 编辑 / 恢复原值 / 确认更新 / 按硬件 ID 跨库联动 / 拷贝到搜索 / 刷新共 31 项交互自测通过，Edge 无头渲染核对零 JS 报错；在线稿已发布（`app_17mnpys5gg6`）；**尚未改 Qt 工程代码**；待业务确认：拷贝按钮语义（填入搜索或复制到剪贴板）、T/R 序列号是否允许分别编辑、精度测试 11 列映射、序列号搜索是否同时匹配 T/R、列顺序与示例造数

- **设置页布局改版 HTML 视觉源稿（2026-12-25，仅归档 AI 档案 `projects/lms-host-app/Docs/UI设计规范/HTML源稿/设置界面重设计.html`，不入项目目录）**：与曲线校准 / 精度测试 / 数据库 / 图像显示 / 更改数据改版**同一骨架 / 同令牌 / 同组件**；先盘点现状：`AuiPageGlobalSettings : BuiSettingsWidget` 由 `global_settings.json` 动态生成 4 组 19 项（通用 4 / 数据库 11 / API 1 / 温湿度 3），`BuiSettingsList` 按 `index` 串成一条纵向列表，5 个布尔项（全屏显示 / 隐藏页面 / 序列号检查 / 远程同步 / 环境报警）全走 `combo_box` 的 `true/false`，`sync_enable` 关闭后 `sync_sql_*` 4 项仍可编辑，`signalSaveFinish` 未连接导致保存结果无反馈，远程连接参数与 `ApiBaseUrl` 无生效时机提示。改版：① 44px 概览条（分组 4 / 配置项 19 / 修改即保存 / 配置文件 + 4 态保存胶囊与时间）；② 220px 分类栏（全局搜索 + 4 组项数 + 保存说明，切换只渲染当前分组，搜索跨 4 组实时过滤并带分组徽标 / 空态清空）；③ 内容区限宽 1220px 居中：数据库拆「型号库 6 项 / 远程同步 5 项」双卡并排（1366 下双卡 430px、型号库行高 64px、远程行高 70px），布尔项统一 Switch，远程同步 / 环境报警作主开关（关闭后从属 4 项 / 2 阈值整行禁用置灰、卡头「N 项已停用」），主题改深 / 浅双预览卡，端口 / 温度 / 湿度用带单位数字输入，密码沿用 `BuiPasswordEdit` 固定 8 圆点（聚焦清空输入新密码、留空失焦不改、非空写回），修正行左侧 accent 色条 + 分组圆点；④ 68px 底部摘要条（当前生效值 + 本次修改 N 项）；保存状态演示（已保存 → 保存中 → 校验错误自动切数据库 → 保存失败 → 已保存）+ 真实端口 / 温湿度 / URL 校验（建议规则，待落地补进 `BuiSettingsItem`）；按代码订阅关系标注生效时机——主题 `BuiStyleFile`、`model_*` 触发 `AppModelConfig::refresh`、`sync_enable` 由 `AppSqlInit` 热更新、`up_limit_temper_humi` 由 `AppFittingControl` 热更新（旁有 `// BUG :`），`sync_sql_*` 4 项与 `ApiBaseUrl`（`AuiPageUserLogin` 构造时读一次）为下次启动生效；1366×768 内容区 1006px、零溢出，1920×1080 内容区 1220px 居中；Edge 无头渲染 + 36 项交互与布局自测通过；在线稿已发布（`app_17mnpb9hn7b`）；**尚未改 Qt 工程代码**；待业务确认：`auto_hide / full_screen / serial_detect` 全仓无消费点（仅 JSON / 旧设置页），保留、接入或下线需拍板；校验规则与提示文案为设计建议；保存中状态需异步或下一帧回显；型号库缓存切换后能否立即重连需现场网络验证；稿内地址 / 库名 / 账号均为演示值，不取自实际配置

## 下一步

- **【进行中 · 2026-12-24】** UI 美化 v2.1 已提交 5 个 commit：`f803163` 阶段 0R（43 令牌、`bui_common.qss`、外壳/弹窗/图表/设置对齐 LDS）；`724c02f` 第 1/3/4/6/7/8 页对齐 LDS 并补按下反馈；`96f080c` 第 2 页图像、第 5 页更改数据、第 4 页详情卡与 `level` 属性；`edc5ae0` 补表格/选型号弹窗/输入弹窗/设置项/设备信息 `:pressed`，并修复模态选型号弹窗上警告框被遮挡；`e1d10a2` 修复 7 条实机反馈：①精度测试连接胶囊对齐校准页 ②数据库日期框加宽（140px×2、容器 330px）+ 独立中文日历弹窗 ③校准页右栏包 `QScrollArea`（小窗可滚动） ④电机弹窗 5 键排一排 ⑤周期刷新只读框加 `hasFocus()/hasSelectedText()` 保护可选中 ⑥设置密码固定 8 圆点、聚焦输新密码留空不改原值 ⑦设备 logo 用 QSS min/max-size 固定 650×132 完整显示。已实机启动截图核对深色全部 7 项（含日期弹窗打开并选日、密码聚焦/失焦、电机弹窗文本选中保持、1366×768 校准右栏滚动条），并切浅色核对数据库/日历弹窗/精度测试/设备信息后还原 `theme=dark`。**剩余**：浅色主题 `criticalAsync` 消息框 repolish 效果未实机触发、每页 pressed 截图与剩余公共弹窗（输入框/菜单/图表工具条）实开验收；`bui_date_range.cpp` 改动属 UI 层已随 `e1d10a2` 提交，业务未提交改动保持原样。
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
- 数据库日期选择（2026-12-24 实机踩坑）：① `QDateEdit` 加了 QSS padding + `::drop-down` 箭头后，箭头 20px 与左右 padding 都从控件宽度里扣，`yyyy/MM/dd` 13px 文本需约 140px 宽才不截断（原 130 仍显示成 `2026/12/`），且 `BuiDateRange` 外层容器若被 `#id { max-width:200px }` 写死会把两个日期框挤到 ~72px；最终每只 140px、容器 330px。② 日历弹窗内部 `QTableView/QHeaderView` 会继承全局 `padding:8px`，星期/日期全变省略号——给每个 `QDateEdit` 挂 `setCalendarWidget()` 的独立 `QCalendarWidget#buiDateCalendar`（中文、周一起始、无竖表头、320×260），并在 `bui_common.qss` 单独覆盖其单元格/表头 padding；`QDateEdit` 的 `::drop-down: hover/pressed` 也需单独写。③ 调试点击日期箭头时坐标要按放大截图找实际箭头像素，否则误判「弹窗打不开」
- **型号/连接信息区对齐教训（2026-12-24，commit `7e2ae56`）**：用户说「精度测量连接界面跟拟合界面一样」指的是右侧整个型号+感测头信息区，不只是连接胶囊——初版只复制了胶囊 QSS，仍被指出「为什么没改」。真正对齐需要四件套同步：① 对象名与选择器一致（精度测试原 `modelInfoShowName_T/_R`，校准页是 `modelInfoShowNameT/modelInfoShowNameR`，改名才能命中动态属性样式）；② 对应 `connected` 动态属性样式（T 连接实底 accent、R 连接实底 success、未连接 `bg-hover` 灰底，42px/26px bold/10px 圆角）；③ 组件拓扑一致（`modelInfo` 透明容器 + `modelInfoCard`/`sensorInfoCard` 双卡、margins 16/14、spacing 8/6）；④ 分区标题 16px/字距 2、说明 13px、`暂无型号信息` 兜底、`切换型号` accent 实底 6px 圆角按钮。深/浅色分别截图并与校准页并排核对
- **型号信息显示不全根因（2026-12-24，commit `fd6d5a3`）**：拟合页/精度测试页 `#modelInfoShowDescription` QSS 只有 `min-height:72px`，而型号库选中后 `g_modelInfo.qsDescription` 有 8 行（代号/量程/盲区/起始/终止/步进/速度/对光像素），QLabel 默认不增大、布局把卡片压回 72px 只露 4–5 行；不能只加外层 `QScrollArea`（那只解决右栏高度不足）。修法：两页 `slotsUpdateModelInfo` 用 `updateModelInfoDescriptionLabel()`——设 wordWrap、按当前可用宽度用 `fontMetrics().boundingRect(QRect(0,0,w,10000), TextWordWrap, text)` 算高度、`minHeight = max(72, height+8)`，用 `_fittedMinHeight` 动态属性避免定时刷新反复触发布局；实机选 EA02 后两页 8 行全部可见
- **选型号弹窗整行选中（2026-12-24，commit `fd6d5a3`）**：精度测试 `AuiSelectTestModelDialog::initTableWidget` 原来只有列数/列宽，默认按单元格选中；对齐校准弹窗需补 `NoEditTriggers`、`setSelectionBehavior(SelectRows)`、`SelectionMode(SingleSelection)`、`setMouseTracking(true)`、`setAlternatingRowColors(true)`、`setShowGrid(true)`、`setWordWrap(false)`，以及表头 Interactive+stretchLastSection、行号列显示/28px 行高/44px 宽。该文件含用户未提交的设备类型过滤回退改动，提交时用「改动前副本 → 改动后」生成 patch 只 `git apply --cached` 本 hunk，保留用户改动未提交
- 周期刷新只读 `QLineEdit` 会在 `setText()` 时清掉选区，表现「输入框不能选中」：所有周期刷新点（电机控制弹窗 4 框、电机控制页位置/舵机角度、校准页序列号）刷新前判断 `!hasFocus() && !hasSelectedText()` 才更新，或聚焦/有选区时跳过；实测双击选中后系统 AI 工具条出现且 800ms 后选区保持
- 设置页型号库密码显示成 336 个圆点：`BuiSettingsWidget` 走 `DrvJson::staticLoad` 读原始 JSON，`model_sql_user_password` 是 `ENC:` 开头 336 字符密文；`BuiSettingsItem` 密码分支新增 `BuiPasswordEdit`——有已保存值时用 `EchoMode Normal` 固定显示 8 个 `•`（blockSignals），聚焦清空切 `Password` + placeholder「输入新密码，留空则不修改」，失焦恢复 8 点，仅输入非空才把明文写回 `jsonObj["value"]` 并发出信号，留空保持原密文
- 设备信息页 650×132 的 logo 只露一条蓝边：`.deviceImageButton` 只覆盖 `padding:0;border:none` 却未覆盖全局 `QPushButton { min-height:24px }`，按钮被压成 ~32px 高导致内部 `QSvgWidget` 被裁；QSS 显式补 `min-width/max-width:650px; min-height/max-height:132px` 后深/浅色 logo 均完整
- **1D 图像显示页不能照搬 2D 图像元数据（2026-12-25）**：图像显示页实际画的是 `pixCount` 个 `uint8_t` 的一维 CMOS 曲线（不是 2D 图片），现状信息卡的 1920×1080 / JPEG / 2.5MB 是占位假数据；改版应换成像素点 / 合并模式 / 数值范围 / 数据大小（按 `pixCount × 1 byte` 估算），并把全零帧从成功态拆成告警态。视觉稿自检时先查 `chartEmptyHint` 是否被 QCustomPlot 盖住、全零分支是否仍提示成功、占位按钮是否未 connect

## 已否决方案（不要再提）

（暂无）

## 参考资料

- 2026 年度述职报告（第 3 条成绩）；2026 全年工作日报（邮件）
- 工程内 `README.md`、`update_history.md`、`待修改.md`、`doc/架构与安全评估报告.md`、`doc/页面.drawio`、`doc/帮助文档/开发者文档/设置系统/设置系统说明.md`
- UI 设计规范资料库：`projects/lms-host-app/Docs/UI设计规范/README.md`（设计方案 v2.1 对齐 LDS 同风格 + 按键按下反馈 + 可行性分析 v2.0 + 现状基线截图 `视觉稿/现状基线_20261224/` + 改版源稿截图 `视觉稿/数据库重设计_20261225/` + 改版 HTML 视觉源稿 `HTML源稿/曲线校准界面重设计.html`、`HTML源稿/精度测试界面重设计.html`、`HTML源稿/数据库界面重设计.html`、`HTML源稿/图像显示界面重设计.html`、`HTML源稿/更改数据界面重设计.html`、`HTML源稿/设置界面重设计.html`）
- 代码规范：`projects/lms-host-app/CODE_STYLE.md`（v1.0，2026-12-24；仅归档 AI 档案，不入项目仓库）

## 反馈记录

- 同一产品重复拟合生成多条数据库档案 → 增加拟合波形重复写入判断；保存前按序列号 / 硬件 ID 查重、存在则追加，不新建重复记录（2026-12-22 第 2 条单曲线落地：同曲线重复拟合覆盖原记录该曲线槽位，其余曲线与原 `sync` 不动）
- 感测头信息无显示 → `TR_ModleCode` 字节序解析反了（高字节为系列代码），对调后实机两页恢复显示（2026-12-22）
- UI 美化落地后观感「不像 LDS」（只取配色 + LG 方法论做成扁平卡片）→ 方案重写 v2.0，以 LDS 源码为唯一风格基准逐页复刻，v1.1 已落地页按回正清单改回（2026-12-24）
- 按键按下无显示反馈（「有的按键按下都不知道」）→ 方案 v2.1 新增 §2.8 按下反馈规范 + 24 类控件 pressed 值表 + 门禁 G9/G10 + 每页 pressed 截图验收；用户 2026-12-24 同意按 §2.8 在 LDS 之上统一增强（§9-8 已确认）
- 7 条 UI 实机反馈（2026-12-24，commit `e1d10a2`）→ 精度测试连接胶囊与校准页一致（20px/10px、同 connected/partial 状态色）、日期范围改两个独立 140px 日期框 + 中文日历弹窗、曲线校准右栏加滚动区、电机弹窗 5 键横排、周期刷新只读框保护选区、设置密码固定 8 圆点、设备 logo QSS 固定 650×132；深色逐项截图核对、浅色数据库/日历/测试/设备页核对并还原配置