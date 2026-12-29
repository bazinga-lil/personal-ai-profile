---
type: knowledge
title: 可复用经验
description: 索引 + 跨项目通用经验：调试套路、验收清单、设计检查表；技术方案、排错、规范类问题时读
updated: 2026-12-29
---

# 05 · 可复用经验

> 这里只放「跨项目通用、反复能用」的做法；只对单个项目成立的细节写进 `projects/`。一条经验被反复验证、且每次都用得上时，升级成 02 的原则。

## 目录

- AI 画原理图：必读规范与提示词（画原理图 / 生成原理图前必读）
- 上位机 UI：重构检查清单 / 文字与排版规范 / 自定义主题的浅色分支与原生控件 / Qt QSS 主题化刷新边界 / UI 同风格复刻基准 / HTML 视觉源稿跨页统一并排核对 / 自绘控件整图缓存 / WinForms SystemAware 自绘控件 DPI 防双重放大 / VS WinForms 设计器 150% 高 DPI 显示与零污染 / 桌面锁屏时 UI 自动化核对与隔离副本
- 装备交付与版本发布检查清单
- 技术调试套路 / 硬件与嵌入式排错实例
- 上位机已知缺陷实例（发布回归对照）
- 机械结构（CAD）设计检查表
- 日报邮件（.eml）去重
- 常用技术栈速查

## AI 画原理图：必读规范与提示词（画原理图 / 生成原理图前必读）

> 用户要求画原理图 / 生成原理图 / 设计原理图（含让 AI 直接操作 EDA）时，先读完本节再动手。

**总原则**

- 提示词写成「可验收的工程规格」，不是「画一张图」；首选让 AI Agent 用嘉立创EDA专业版内置 `lceda-pro` CLI（或 MCP）直接生成可编辑 `.eprj3` 工程（桌面版 4.1.70+，半离线 + 本地工程）；纯聊天模型直接出 SVG / PNG 只能当草图，转不了 PCB / BOM。
- 器件优先选立创商城基础库（Basic Part），基础库无合适器件再用扩展库并说明；指定料号必须使用其自带官方符号与封装。

**提示词必须写清的 7 项要求**

- [ ] 交付物与边界：只要可编辑工程（原理图、BOM、原生网表），不要只给图片；不需要的（Gerber / 贴装文件等）明确排除。
- [ ] 工具与操作规范：指定 `lceda-pro`；先读 `https://prodocs.lceda.cn/docs/cli-for-ai.md`；`doctor` 确认 `connected=true`；接口用 `doc api` 查、不凭记忆；每条命令检查 `ok`，invoke 还要检查 `value`；不直接读写 `.eprj3`；关键结果存日志。
- [ ] 供电与电路规格：输入电压范围、电源树、每路电压 / 最大电流 / 裕量、关键阻容值与耐压 / 功率、保护策略。
- [ ] 器件与库：主器件给型号或立创 C 号；其余优先立创商城基础库并给 C 号；按 C 号精确查询（`getByLcscIds`，不靠模糊名称搜索）；核对符号引脚与封装焊盘编号（同封装不同引脚排列很常见）。
- [ ] 引脚级连接：MCU 引脚分配表、关键网络名、上拉 / 下拉 / 去耦、连接器针序、未用脚标 NC。
- [ ] 先冻结设计表再画：先出模块划分、设计 BOM、逐物理引脚连接表（网络名：器件位号.引脚号 / 引脚名）、NC 清单，确认后再绘图；同页普通信号用连续导线，跨页用同名网络标签，电源 / 地用标准符号。
- [ ] 自检与证据：回读原生网表，与冻结连接表逐网络核对；跑 ERC / DRC；导出截图供目视检查器件重叠、网络标签压线、悬空脚；交付时报告工程路径、网表核对结果、ERC 结果、截图路径、遗留问题。

**可直接复制的提示词模板（嘉立创EDA专业版 CLI）**

```text
请通过嘉立创EDA专业版客户端内置 CLI（lceda-pro）从零完成【项目名】的原理图，最终交付一个可编辑的 .eprj3 工程（含原理图、BOM、原生网表）。

【执行约束】
1. 先完整阅读 https://prodocs.lceda.cn/docs/cli-for-ai.md 并按其流程执行；接口以本机 lceda-pro --help 和 doc api 的返回为准，不要凭记忆猜 API。
2. 开始前运行 lceda-pro doctor 确认 connected=true，并先向我确认工程目录和项目名。
3. 只通过 CLI/invoke 操作，不直接读写 .eprj3 工程文件；每条关键命令检查 ok 字段，invoke 还要检查 value，并把 JSON 结果存日志。

【电路规格】
1. 功能与模块：……
2. 供电：输入…… → 稳压……；电源轨……，最大电流……，按……核算功耗与裕量。
3. 必选器件：……（型号/立创 C 号）；其余器件优先立创商城基础库，给出 C 号、封装、参数与数量。
4. 引脚约束：MCU 引脚分配……；网络名……；上拉/下拉/去耦……；连接器针序……；未用引脚标 NC。
5. 保护与其他要求：……

【先出表，确认后再画】
先输出：模块划分、设计 BOM、逐物理引脚连接表（网络名：器件位号.引脚号/引脚名）、NC 清单。我确认冻结后再绘制原理图。

【绘图规则】
1. 分模块/分页，页名和网络标签命名一致；同页普通信号用连续导线，跨页用同名标签，电源和地用标准符号。
2. 器件使用官方符号和封装；接线坐标一律从 SCH_SourcePin.getGeometry() 读取，不自己算；每批 20~25 个器件。
3. 不得出现器件重叠、网络标签压线或悬空未标 NC 的引脚。

【自检与交付】
1. 画完回读原生网表，与冻结的逐脚连接表逐网络核对，报告差异并修复。
2. 运行 ERC，列出并修复所有错误/警告；导出原理图截图供我目视核对。
3. 交付时报告：工程路径、网表核对结果、ERC 结果、截图路径、遗留问题。
```

**单模块增量修改提示词**

> 基于当前工程，不要重建：把【模块/网络/器件】改为【目标状态】，列出受影响引脚和网络；只改相关器件和导线；改完回读网表并跑 ERC，报告修改前后差异和截图。

**实测坑**

- DRC 0 只是检查点，不等于电路正确；网表仍须人工核对，AI 原理图可能有错误连接。
- 器件重叠、网络标签压线 ERC 不一定报（重叠标签可能把两个网络短接）；必须导出截图目视核对。
- 写后读回有异步延迟，用对应等待屏障（`waitForPersistReady` / `waitForAllDocsConsistent`），别用固定 sleep。
- 官方提示词写法：每行都是数字、料号规则或验收标准；不要写「画得好看」「帮我选合适的」。
- 提示词用短句、术语统一、按模块分组、贴近结构化表达，先粗后细迭代；纠错时说明原因。
- 把稳定规范（库优先级、命名、绘图规则、验收项）沉淀成 Skill / 规范文档复用，每轮只换电路需求。

## 上位机 UI 重构检查清单（WinForms / Qt）

- [ ] 上位机设计先出 UI 视觉原稿（HTML 源稿 + 视觉稿）确认后再写代码；先上网调研同类成熟产品创意（高科技、高级感，**去其糟粕取其精华**），结论与来源写进源稿说明区
- [ ] C# WinForms 项目 UI 与代码规范沿用 LG：`projects/lg-production-system/CODE_STYLE.md`（v2.7）+ `Docs/UI设计规范/`（令牌 / 窗口外壳 / 组件 / 信息暴露边界）
- [ ] 改完后实际编译、启动，目视核对真实界面与运行期异常
- [ ] 边框、留白、配色、图标逐一对照：高端工业仪器 / 科技感 / 科幻感
- [ ] UI 逻辑与功能代码分离，界面代码不混入业务逻辑（含历史混写部分一并迁出）
- [ ] 注释规范统一，文件编码一致
- [ ] 全局主题 / 配色改动：主窗体、全部业务子窗体、配色窗、提示窗等弹窗逐窗过一遍，所有主题热切换并切回默认主题（不能只查主窗体）
- [ ] 图标按中文标签的字面语义设计（先参考成熟图标），统一线宽与圆角；品牌标 / 导航图标预制为分色 PNG/ICO 资源直接加载，禁止运行时用 Graphics 重绘；保留文字标签
- [ ] 删除界面装饰性英文，只保留 mm、ms、COM、8N1、通道 A/B/C 等通用单位与技术参数
- [ ] 多窗体统一：页头标题同字号加粗、提示类文字同字号、页头统一品牌标；缩放布局末尾重新应用字号与图标，避免被缩放还原覆盖
- [ ] 美化不拖慢实时链路：优先调主题令牌、复用「值不变不重绘」去重；不在高频 UI 定时器里做重计算（反例：`Master_Form` 50ms 定时器里 `new DataTable().Compute()`）
- [ ] 弱化文字不能压太暗：低亮度屏幕上 `TextMuted` 曾仅约 2.8:1 难辨认、已整体提亮；保留「主文字 > 次要 > 三级 > 弱化」层级区分

## 上位机 UI 文字与排版规范（WinForms）

- 字号只走两套阶梯：文字五级（Title 18 / Heading 13 / Subheading 11 / Body 10 / Caption 9 pt）+ 数字五档（Display 34 / Hero 22 / Value 18 / Metric 14 / Input 11 pt）；同层级跨窗体必须同档，不出现 <9pt 或阶梯之外的中间字号
- 缩放「只缩不放 + 档位吸附」：`Scale ≥ 1` 字号恒为基准档，`< 1` 只按档位下移；最小窗口用 `MinimumSize` 兜底（minScale 0.85）
- 字体族：中文 / 混排一律 UI 字体（HarmonyOS Sans SC → 微软雅黑 → Microsoft YaHei）；纯数字 Bahnschrift → Segoe UI；纯 ASCII 等宽 Cascadia Mono → Consolas；禁止用等宽字体渲染中文
- 留白：单行文字盒高 ≥ 行高 + 4px 取偶（9pt→20 / 10pt→22 / 11pt→24 / 13pt→26 / 14pt→28 / 18pt→36）；标签到输入控件垂直 ≥ 6px、同行水平 ≥ 8px，控件内文字距边框水平 ≥ 10px / 垂直 ≥ 6px
- 暗光可读性（四套主题取最差 + 50% 亮度模拟）：正文 / 字段标签 ≥ 15:1（50% 亮度 ≥ 4.5:1），辅助说明 ≥ 11:1（≥ 3:1），占位符 ≥ 7:1，`TextMuted` 仅限禁用态 ≥ 8:1 且不画在 `SurfaceRaised` 上；禁止 `WithAlpha` 给文字上透明度，弱化只靠换颜色档位

## 装备交付与版本发布检查清单（2026 年度述职复盘）

- [ ] 原理图阶段先评估功耗、峰值电流、电源裕量与机构负载；舵机满载动作、长时间运行列入上电前必测项
- [ ] 上位机发布前按必测用例回归：固件升级（握手 / EOT / 波特率固定）、参数写入（写后回读）、数据入库（幂等去重）、报告 / 表格导出（空数据防护）
- [ ] 写操作带校验与容错：写后回读、超时重试、空数据防护；数据入库做幂等判断
- [ ] 串口 / 通信协议补充响应状态码与数据长度校验，必要时引入状态机
- [ ] 拟合平台交付前：激光干涉仪校准（水平调整、盲区标定、误差补偿）并留记录
- [ ] BOM、图纸、通信协议、PLC 与上位机代码及时入 Git / 统一归档，避免只留在个人电脑和聊天记录
- [ ] 多现场并行前先固化标准控制箱、线束、BOM、调试参数模板与校准规范，减少重复排查和口头交接

## 技术调试套路

- [ ] 先拿证据：串口日志 / 编译报错原文 / 复现步骤
- [ ] 一次只改一个变量，改完立即验证
- [ ] Qt / CMake / MinGW / GDB 问题先看完整报错行与工具链路径
- [ ] Git 冲突：先确认当前分支与待合并变更，再决定 rebase 或 merge
- [ ] PLC（AutoShop / 台达 Easy320）：确认通讯端口、驱动与设备型号后再下载程序
- [ ] 单轴多按键（使能 / 启动 / 限位）：先列清输入输出点表与互锁逻辑，再写梯形图

## 硬件与嵌入式排错实例（2026 实测）

- [ ] 舵机大幅转动时供电波动 → 单片机复位：先补电源裕量（舵机供电回路优化），再加采样滤波与软件状态机容错
- [ ] 换脱机下载器后测试架无法下载：核对下载器配置电压与主板是否匹配（实测主板下载电压 5 V → 3.3 V 后恢复）
- [ ] 模拟量采集抗干扰：中位值滤波 + 滑动平均；兼顾采样速率（间隔 500 μs → 10 μs）与运放通道（单路 → 两路）
- [ ] 多轴 PID / 回零整定：PID + 速度前馈 + 回零方式一起调，以运行平稳、无明显啸叫与抖动为准
- [ ] 激光对光：按光斑位置与目标位置计算调整量；不同产品（LG-012、EA、EB）单独标定对光位置参数；光斑打不满检测面时先查光路与滤波参数

## 上位机已知缺陷实例（发布回归对照）

- [ ] 固件升级：EOT 响应失败；握手零应答 → 升级波特率固定为 256000；升级前先做波特率复位
- [ ] 参数写入不回读 → 写后回读校验；CA01–CA05 等不支持序列号写入的型号跳过硬件写入、直接入库
- [ ] 波形寄存 NAK 残留缓冲、波形 CSV 导出为空、采样表换算错误
- [ ] 拟合数据入库失败；LMS 同一产品重复拟合生成多条档案 → 保存前按序列号 / 硬件 ID 查找，存在则追加
- [ ] 精度报告 PDF 拟合曲线不显示；带样式 xlsx 报表导出单独回归

## 机械结构（CAD）设计检查表

- [ ] 正投影六视图布局规范、完整
- [ ] 3D 打印可行性（壁厚、悬空、装配公差）
- [ ] PCB 固定与装配便利性
- [ ] 滑槽、窗口、开孔对称性
- [ ] 门体开合角度不干涉
- [ ] 版本管理：每轮修改可回溯，不覆盖旧版本

## 日报邮件（.eml）去重

- [ ] 不能按原始字节 MD5 判重：副本 / 重新导出会改 Received、时间戳等头字段；应解析正文（text/plain 优先，否则 HTML 去标签）并归一化（去空白、标点、称呼署名）后比对
- [ ] 真重复的强特征：文件名日期相同 + 归一化正文相同 + Message-ID 相同，常带 ` (1)` 等复制后缀；保留无副本后缀 / 修改时间更早的原件
- [ ] 跨日期、不同 Message-ID 但正文相同的短日报（如连续几天都写「安装控制箱」）是不同天的真实日报，不得删除，只列为「相似组」交用户决定
- [ ] 删除前先干跑输出「保留 / 删除」清单；删除送回收站（`FileSystem.DeleteFile(path, 'OnlyErrorDialogs', 'SendToRecycleBin')`），不永久删除

## 自定义主题的浅色分支与原生控件（WinForms / AntdUI）

- [ ] 同一派生色在深浅底上会失效：深色下用 `Mix(X, Black, .8+)` 压暗做按钮底，切到浅色会变近黑/不可读（如归零按钮、危险按钮）；派生色表应按背景亮度 `IsLight` 分支，浅色用浅底 + 深字，自绘分段轨道同样别沿用深色橙棕混合
- [ ] AntdUI 原生控件显式设了 `ColorScheme = Dark` 会压过全局浅色配置：`PageHeader`、`Switch`、`Segmented` 都要随主题切 `TAMode.Light/Dark`；`SegmentedItem.ForeColor` 常在设计器里写死白/浅灰字，还须在 Skin 里逐项重设，否则浅底上未选中项不可见
- [ ] 主题持久化用用户级配置（`%LocalAppData%\<App>\theme.ini`）并临时文件 + `File.Move` 原子替换；启动时先 `ThemeManager.Initialize()` 再按 `IsLight` 调 `Application.SetColorMode(Classic/Dark)`，切换时立即写盘，非法/已删主题回退默认
- [ ] 浅色主题必须逐窗体实机检查标题、按钮、开关、分段控件与状态小字；只跑深色主题无法暴露白字/白轨问题

## Qt QSS 主题化：热切换的刷新边界（Qt 6 / QSS 令牌）

- [ ] 控件 QSS 只是「字符串令牌」的消费者；C++ 里已构造好的 `QPen/QColor/QBrush`、内联 `setStyleSheet` 常量与 `QLabel` HTML 不会随主题切换自动刷新，`resolveTokens()` 只是解析器不是刷新机制。主题可热切换（配置变更信号 → `setTheme()`）时，必须在 `setTheme()` 末尾发轻量通知（信号 / 静态回调），由图表/HTML/内联色所在页在回调里按新主题重设颜色并按需 `applyThemeTokens()`
- [ ] `loadStyleFile(path, widget)` 若是 `QMap<QWidget*, QString>` 映射，一个控件只能登记 1 份 QSS（后登记覆盖前登记，主题刷新只重载最后一份）：全局/公共 QSS 挂到尚未登记 QSS 的祖先容器（如 centralWidget `BuiToolPage`），不要挂已登记标题栏 QSS 的主窗体；新增 QSS 记得加进 `.qrc`
- [ ] 运行期改动态属性（`setProperty("state", ...)`）后必须 `style()->unpolish(q)+polish(q)` 才重新匹配 `[prop="x"]` 选择器；只在状态变化时触发。20Hz 之类的刷新槽内禁止 `setStyleSheet` / `resolveTokens` / `unpolish+polish`，颜色在构造或主题回调时缓存为成员
- [ ] Qt 6.11.1 的 QSS 不支持 `box-shadow`（`Qt6Gui.dll` 无该属性），弹窗阴影走 `QGraphicsDropShadowEffect` / `BuiShadowEffect`；`letter-spacing`、`outline`、`font-weight` 支持

## UI 同风格复刻：以目标系统源码为唯一基准

- [ ] 用户要求「跟某上位机同一个风格」时，只搬色板不够：必须把目标的令牌集（名 + 值）、组件形态（实底横幅 / 状态块 / 按钮层级 / 卡片 / 圆角 / 字号字重 / 字体栈 / 状态色用法）逐页对照目标 QSS 复刻，验收用**同主题并排截图**，不凭自评或编译通过
- [ ] 不要拿另一套设计方法论去「改良」目标风格（反例：只取 LDS 调色板 + LG 五级字号 / 去实底横幅 / 每页唯一主按钮 / 统一 4px 圆角 → 做出「现代扁平卡片」，不像 LDS）；目标风格的标志性元素（实底大横幅、大号状态块、同色主操作）要原样保留
- [ ] 目标系统自身页间不一致（如校准页淡底描边状态块 vs 测试页实底）时逐页照对应页、不在全站强行统一；目标没有而自研必需的扩展（图表六色、浅色可读性文字色）单列「扩展令牌」，不混入基础集
- [ ] 旧方案已落地的页面逐页列「回正清单」（基准值 → 当前值 → 改法），保留基础设施（主题监听、QSS 落点、空态与布局改善），只回正视觉层，不推倒重来

## HTML 视觉源稿：跨页「统一风格」并排核对

- [ ] 同系统第二张页面的 HTML 视觉源稿沿用第一张的 `:root` 令牌、文档外壳（预览条 / 舞台缩放 / 标注层 / 改版说明）与骨架尺寸（标题栏 38、导航 96、页面 padding 16 / gap 12、顶条 44、右栏 392、底栏 60、状态栏 24）；同款组件直接复用同一份 CSS 规则（card、chart-title、sec-title、pill、chip、metric、field、btn-stop / btn-start、status-line、progress），不另写近似值（内边距 11/14/10、图例色块 16px、字段高度 29 静态 / 31 输入、分隔线 margin 8/7）
- [ ] 「统一风格」用并排渲染验收：两页同视口（1366×768）各截一张逐项对照，再切 1920×1080 看弹性拉伸；页面内容决定的必要差异（多出的读数 / 设置卡 / 表格 / 页脚）与状态扩展（pill-warn、chip 置灰、徽标 success）单列「有意差异」写明原因，且只在原组件上加修饰类，不另起一套样式
- [ ] 同一页面不同状态（待机 / 运行中 / 完成 / 超量程 / 连接异常）都要过一遍截图：空值用「—」不填假 0、单位随值显隐、正常停止不用红色，红色只留给故障 / 超量程
- [ ] 改版布局先查同类成熟工业 HMI 再画，不凭感觉摆控件：如运动控制页参考 gSender 十字点动 / X−X+ 成对 / 步进预设 / 停止居中、Duet DWC 每轴状态与控制同区、伺服调试 伺服ON→正反转点动→JOG、ISA-101 正常态安静·异常才用色（色 + 字双编码）；调研结论连同参考来源写进源稿「改版要点 / 参考设计原则」，并先盘点现状代码里的控件与联锁作为布局依据

## Qt QSS 按键按下反馈（`:pressed`）

- [ ] `:pressed` 必须当独立状态逐类定义并验收，不能假设「有 hover 就有 pressed」：照抄目标系统 QSS 时先查它的 `:pressed` 是否与常态 / hover 同色（同色等于没反馈）；按下色与 hover 拉开（反色序：accent 实底常态 `accent-pressed` → 按下 `accent`，默认态按下 `bg-active` / `selection`），只用现有令牌、不新增 pressed 专属令牌
- [ ] 三类「按下没反应」根因：① 基准自身 `:pressed` 同色；② 页面 `#id[prop=...]` 属性选择器特异性压掉通用 `QPushButton:pressed`（同前缀控件要同特异性补 `:pressed`）；③ 控件级 `setStyleSheet` 内联样式会整个屏蔽 QSS 的 `:hover/:pressed`（状态色改走动态属性 + `unpolish/polish`）
- [ ] 验收：静态门禁统计可点控件 QSS 的 `:pressed` 覆盖（0 条即缺口），运行期每页实按截图 ≥3 张（主按钮 / 次按钮 / 图标或开关）

## 自绘控件整图缓存：视图变化必须清缓存（WinForms / Qt 通用）

- [ ] 自绘波形 / 图表控件若用了整图缓存（缓存 `Bitmap` + `IsCacheValid`，`OnPaint` 有有效缓存就直接贴图），滚轮缩放 / 拖动平移 / 双击复位改完可见窗口只调 `Invalidate()` 不够：`OnPaint → EnsureChartCache` 见缓存有效仍贴旧图，画面不重画
- [ ] 实时态常「看起来正常」是因为下一帧 `SetData()` 里的 `InvalidateChart()` 顺带刷了缓存；暂停 / 冻结后没有新帧，才暴露成「运行时能缩放、暂停不能缩放」——遇到时有时无的交互失效，先查是否靠数据帧顺带重绘
- [ ] 规则：凡改变数据 / 视图 / 量程的路径一律调「清缓存 + 重绘」（`InvalidateChart()`：`IsCacheValid = false; Invalidate()`）；只有画在缓存之上的叠层（悬停游标、读数气泡）才用 `Invalidate()`
- [ ] 复验：暂停态真实滚轮后对控件区域截屏做前后哈希（先把光标移出控件，排除悬停叠层干扰）——修复前视图索引已变但画面哈希相同，修复后哈希改变

## WinForms SystemAware 自绘控件：Point 字体与几何缩放防双重放大（.NET WinForms）

- [ ] 默认 `ApplicationConfiguration.Initialize()` 是 `HighDpiMode.SystemAware`：`AutoScaleMode.Dpi` 会放大控件 `Bounds`，GDI+ 的 pt 字体（`GraphicsUnit.Point`）也会由系统按 `DeviceDpi / 96` 自动放大；自绘控件若 `UiScale = DpiScale * Scale` 又把 pt 字号乘一次 `UiScale`，150% 下文字约放大 1.5×1.5≈2.25 倍，造成压字与裁切
- [ ] 规则：自绘控件几何坐标按物理缩放 `geometryScale` 放大时，pt 字号的缩放系数取 `geometryScale / (DeviceDpi / 96)`（100% DPI 下等价原值，150% DPI 下≈保持设计 pt，交给 GDI 按 DPI 放大）；用 `TextRenderer` 或写死 96 DPI 像素框的固定 pt 布局则相反，文字盒与列宽须按同比例缩放、按 `MeasureText` 实测排布，别用写死 px 槽位
- [ ] 坑：GDI `TextFormatFlags` 没有 `NoClip`（`NoClip` 只在 `StringFormatFlags`，给 GDI+ `DrawString` 用）；自绘控件 `UiScale` 的 `Math.Clamp` 上限要留足（如 0.4–3），否则 150% 下放大窗口时几何比例被截断
- [ ] 验证：PowerShell / 控制台自身 DPI-unaware，查 `GetDpiForSystem` / `Screen.Bounds` 得到虚拟化 96 与缩小尺寸；须在 SystemAware 的 .NET 进程内实测 `GetDpiForWindow=144`。截图优先 `PrintWindow(hwnd, hdc, 2)`；用 `CopyFromScreen` 前先 `SetWindowPos(HWND_TOPMOST)` 再还原，否则会截到前台其它窗口

## VS WinForms 设计器在 150% 下文字放大重叠与 Designer 零污染（.NET 6+ 进程外设计器）

- [ ] 根因：VS 18 进程外设计器 `DesignToolsServer.exe` 默认以 `-d -2`（`DPI_AWARENESS_CONTEXT_SYSTEM_AWARE`）启动；设计器为防止序列化坐标膨胀会关掉根组件几何 AutoScale（画布 `ClientSize` 与子控件 `Bounds` 保持 96 DPI 像素值），但画布绘制 `Graphics.DpiX/Y` 仍是 144，GDI+ 的 pt 字体按 144 DPI 渲染成 1.5 倍像素 → 「96 的框 + 144 的字」，出现削顶、省略号、压字（VS 顶部会弹蓝横幅建议非 DPI 感知模式）。**不要在设计期靠乘 `DpiScale` 改 `Bounds` 或 `Font` 去救，否则设计器保存会把放大后的值写回 `.Designer.cs` 造成污染**
- [ ] 官方项目级解法（只影响设计器、不改运行时 `HighDpiMode`）：在 `.csproj` `<PropertyGroup>` 加 `<ForceDesignerDpiUnaware>true</ForceDesignerDpiUnaware>`。VS 的 `HierarchyExtensions.GetApplicationDpiContext` 读到 `true` 后返回 `DpiUnaware`（`designerForcedToBeUnaware=true`），使 `DesignToolsServer.exe` 改以 `-d -1` 启动、`WinFormsWindowPane` 的 `ViewPane` 也在 96 DPI 线程上下文创建，画布先按 96 DPI 自洽渲染再统一缩放显示；横幅文案变为「此项目设置为在非 DPI 感知模式下打开 WinForms 设计器。」
- [ ] 防污染前提：皮肤 `Apply/ApplyLayout/RefreshTheme` 与基类（挂运行时窗口按钮、非客户区消息拦截、改色）加设计期守卫。`IsDesignTime` 不能只看 `DesignMode` 或 `LicenseManager`——进程外设计器构造函数里 `Site` 尚未挂载、`UsageMode` 可能是 `Runtime`；可靠做法是静态缓存 `LicenseManager.UsageMode == Designtime || 进程名为 devenv / 含 DesignToolsServer / WinFormsDesigner`（进程名忽略大小写）
- [ ] 实测验收法（不靠猜）：C# 工具引用 VS `PublicAssemblies\Microsoft.VisualStudio.Interop.dll`（VS 18 起 `EnvDTE` 类型已转发到这里，`envdte.dll` 需 `EmbedInteropTypes=false`），用 `System.Runtime.InteropServices.ComTypes.IRunningObjectTable` 枚举 ROT 取 `VisualStudio.DTE` 的 DTE 对象 → `ItemOperations.OpenFile(xxx.cs)` + `ExecuteCommand("View.ViewDesigner")` → 查 `doc.Saved` 与 `doc.Save()` 后 `Saved` → `git status --short -- '*.Designer.cs' '*.resx'` 必须为 0 diff；截 VS 主窗口用 `SetForegroundWindow` 后 `CopyFromScreen`（不要调 `ShowWindow(SW_RESTORE)`，会把最大化窗口还原成小窗）
- [ ] 改源码后设计器未生效先查影子缓存与进程复用：设计器实际加载的 `LG_Production_System.dll` 在 `%LocalAppData%\Microsoft\VisualStudio\<ver>\WinFormsDesigner\<hash>\UserAppData\` 影子目录；关闭全部设计器文档（`Solution.Close(false)`）并结束 `DesignToolsServer.exe` 进程，下次打开设计器会自动重启并加载最新 `bin` DLL（改 `.csproj` 属性则先 `Solution.Close` 再改文件再 `Solution.Open`，避免「外部修改」弹窗且强制刷新项目属性缓存）
- [ ] 设计期预览运行期动态挂载的窗口按钮：进程外设计器对继承自定义基类（`XxxForm : BaseForm`）的窗体，反序列化根实例常是**基类实例**（`IDesignerHost.RootComponentClassName` 才是派生类名），不执行派生构造函数与派生字段初始化器；应在基类设计期分支于句柄创建/绘制后 `BeginInvoke` 挂载预览（不绑 Click/拖动、不建 ToolTip，不在 `OnLayout` 同步增删控件），按钮纯 `new` + `Controls.Add` 保持 `Site == null` 即不被序列化（`ControlDesigner` 只收集 `site != null` 的组件，`ShowXxx` 开关标 `DesignerSerializationVisibility.Hidden`）。`CodeDomComponentSerializationService`（`Serialize` 后调 `store.Close()` 再从 `_objectState` 提 `Code` 语句）可离线实证生成 C#：无 Site 按钮 0 语句，而改任何 `Site != null` 控件的 `Location` 都会写回新值污染 Designer.cs

## 上位机 UI 实机核对：桌面锁屏 / 无法真实点击时

- [ ] 桌面被锁（`LogonUI` 进程存在）时 `CopyFromScreen` 报「句柄无效」，SendInput 与 `PostMessage(WM_LBUTTONDOWN/UP)` 均到不了窗口（Qt 6 实测不响应经典鼠标消息）；仍可用 `PrintWindow(hwnd, hdc, 2)` 截指定窗口，用 UI Automation 驱动：`AutomationElement.FromHandle(mainHwnd)` → 按 `Name` 找控件 → `InvokePattern.Invoke()` 点 `QPushButton` / `QCheckBox`、`ValuePattern.SetValue()` 填 `QLineEdit`，配 PrintWindow 逐状态核对（弹窗是独立 hwnd，按进程枚举可见窗口取句柄）
- [ ] 内部放 `QLabel` 的 `QPushButton`（如 LMS 设置页分类按钮）UIA `Name` 为空，按子标签文本去 Invoke 不触发 clicked——这类控件改从配置/数据层驱动，不硬点
- [ ] 另一个任务正占用同一实例时别抢窗口：`robocopy` 把 `bin` 整目录拷到临时目录（程序按 exe 目录相对路径读 `config/`，720 MB 约 3 秒），只改副本配置（如 `config/settings/global_settings.json` 的 `general.theme=light`）并从副本目录启动隔离实例；核对完停进程、删副本，原实例与原配置零改动

## 常用技术栈速查

- 机械结构：CAD 迭代设计、3D 打印、PCB 装配
- 自动化：PLC 梯形图（台达 ASD-B3 / Easy320）、PLC + LWIP 通信、步进电机定位 / 回零
- 硬件：原理图与 PCB 打板、恒流供电板、模拟量采集（滤波）、激光干涉仪校准
- 上位机：Qt / C++（Qt 6.11.1，SQLite / MySQL，QCustomPlot、QXlsx）、C# / WinForms + AntdUI
- 工具链：VS Code、CMake、MinGW、GDB、Git、串口调试