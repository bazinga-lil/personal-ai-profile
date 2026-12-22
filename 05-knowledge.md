---
type: knowledge
title: 可复用经验
description: 调试套路、验收清单、设计检查表；技术方案、排错、规范类问题时读
updated: 2026-12-22
---

# 05 · 可复用经验

> 这里放「沉淀下来的做法」。一条经验被反复验证后，可以升级成 02 里的原则。

## 上位机 UI 重构检查清单（WinForms / Qt）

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

## 文字显示改造检查清单（WinForms，LG_Production_System 2026-12-21 实机验证）

- [ ] 字号统一到单一数据源 `UiTypography`（五级文字 + 五档数字），Designer / Skin / 自绘控件三处一起改，删掉所有 <9pt 原始字号
- [ ] 缩放改「档位吸附 + 只缩不放」，最小窗口由 `SkinLayoutEngine.ApplyMinimumWindowSize()` 写入 `Host.MinimumSize` 兜底
- [ ] 文字盒高统一 `MinTextHeight(pt) = 取偶(行高px + 4)`；关键文案放不下时加宽或按语义显式拆两行，不靠自动折行硬塞
- [ ] 自绘控件 `UiScale` 不能只在 `Skin.ApplyLayout()` 设一次——窗口缩放只走 `ScaleChildren`、不回调皮肤，必须在外层 `ArrangeRootControls` 回调里按当前比例同步，否则小窗口文字被裁
- [ ] 页眉时钟 / 胶囊等右侧元素按「页眉宽 − 窗口按钮预留宽」限位，空间不足整体左移，避免被窗口按钮区截断
- [ ] 门禁：`dotnet build LG_Production_System.slnx -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true` 0 错 0 警；`pwsh Tools/ui-audit.ps1` 20 项全 PASS
- [ ] 实机验收：真实 exe 在 125% DPI 下按「每窗体原生 + 最小窗口」逐张截图目视（本轮 6 窗体 12 张）；抓图用 `PrintWindow(hWnd, hdc, 2)`，`CopyFromScreen` 会截到上层窗口

## 设计器重写与显示打磨（LG_Production_System 2026-12-21 下午）

- [ ] VS 设计器删除控件并保存会整体重写 `.Designer.cs` / `.resx`：保留删除结果，只清理 Skin 构造、窗体注册表与 `DesignerSurfaceBinder` 中的引用；重写常连带 4 类回退——颜色令牌注释丢失、控件被改名（如 `segmentedItemVolatile` → `segmentedItem1`）、字体退回微软雅黑、控件尺寸被改（`LabelResetNote` 250×20 → 136×30），保存后先跑 `ui-audit.ps1` 再逐窗截图核对
- [ ] 批量补回 Designer 注释用 .NET `ReadAllText/WriteAllText` 保持 UTF-8 BOM + CRLF；若文件已是纯 LF 先统一成 CRLF，避免整文件换行 diff 噪音与 git LF→CRLF 警告
- [ ] 自绘侧栏导航在最小窗口被省略号截断（「CMOS 波形」「波特率复位」）：降一档字号（10 → 9pt Caption）**同时**收窄胶囊左右留白（6 → 2.5 px×scale）加宽胶囊；只放大文字 rect 不够（GDI+ MeasureString 9pt 约 67.3px 仍大于 64.4px 可用宽）
- [ ] 卡片副标题不要重复卡片标题：改成「内容 · 维度」式语义副标题（如「采集参数 · 读取与同步」「阶段 · 进度 · 校验」）；页头元信息同理，不重复页面标题
- [ ] 批测关闭子窗体：子窗成为前台时 `Process.MainWindowHandle` 会指向子窗，按句柄关窗须在启动时保存主窗 hwnd，或点自绘关闭钮；重新编译前先杀 `LG_Production_System.exe`（否则 MSB3027 文件占用）

## VS WinForms 设计器回写事故（LG_Production_System 2026-12-21）

- [ ] 现象：在 Visual Studio 里逐个打开 / 保存 `Forms/*.Designer.cs` 后，设计器按旧代码模型重写 `InitializeComponent`——丢掉 `LabelHeaderKicker` / `LabelFooterBrand` / `LabelResetProtocol` 等控件，主题色 / 字号 / 坐标整体回退（如字体回退为 微软雅黑 12F），编译报 `CS0103 当前上下文中不存在名称…`；`.resx` 同时被重写（丢 BOM、混入 Icon 资源）
- [ ] 定位：`git diff` 按属性语义对比（去注释、忽略顺序）确认是整体回退而非有意修改，不要逐行手工补回
- [ ] 修复：先 `git diff > 备份.patch` → `git checkout -- LG_Production_System/Forms` → 重新编译（0 错 0 警）→ `pwsh Tools/ui-audit.ps1`（20/20 PASS）→ 启动 exe 逐个点左侧导航截 6 窗体（Master / Oscilloscope / DataWave / Set / Up / Reset）核对 + 查 Application 日志 `.NET Runtime` 事件
- [ ] 预防：自绘 + 皮肤层的窗体不要在 VS 设计器里保存；VS 还开着设计器页时先关掉再恢复，避免 Ctrl+S 再次覆盖

## AntdUI ThemedWindow 的 FormBorderStyle：保持 Sizable，不要选 None（LG_Production_System 2026-12-22）

- [ ] 本项目窗体都继承 `ThemedWindow : AntdUI.Window : AntdUI.BaseForm`；`AntdUI.BaseForm` 用 `new` 遮蔽 `FormBorderStyle`（字段默认 Sizable），`AntdUI.Window.WndProc` 拦截 `WM_NCCALCSIZE`（非最大化 `m.Result=1` 直接返回）把非客户区裁掉 → **Sizable 时系统标题栏被折叠、视觉无边框**；DWM 1px 边框/圆角、最大化修正、边缘缩放也走这条路
- [ ] 选 `None` 会把 `WS_CAPTION/WS_THICKFRAME/WS_SYSMENU` 全删（实测 GWL_STYLE=0x16010000），绕过 AntdUI 折叠路径，DWM 边框/圆角/最大化修正失效；运行期实测 None 与 Sizable 都无系统标题栏（点页头/客户区/失焦/激活都不变）→ "None 点别处冒标题栏"只可能发生在 VS 设计器画布
- [ ] 结论：AntdUI 窗体在 Designer 里保持 `FormBorderStyle = Sizable`（或删掉该行让 ThemedWindow 构造设 None），别按普通 Form 经验选 None；VS 设计器保存自绘 Designer.cs 会丢控件（如 `LabelSensorAAge/B/C`）并剥掉令牌注释 → 再次验证「自绘+皮肤层窗体别在设计器里保存」

## VS 设计器空白：InitializeComponent 只调 helper 方法（LG Set_SlaveForm 2026-12-21）

- [ ] 现象：VS 打开 `Set_SlaveForm.cs [设计]` 只有窗体底色 `#090E14` 和右上角关闭按钮，看不到任何子控件；运行 exe 的界面正常
- [ ] 根因：`InitializeComponent()` 只调 6 个私有 `BuildXxx()` 方法，控件在方法体里用 `CreateLabel(...)`、对象初始化器、`for` 循环和参数表创建；VS 设计器只回放可序列化语句（字段 + `new 控件()` + 逐条属性赋值 + `Controls.Add`），不执行 helper 方法体，所以控件树为空
- [ ] 修复：把 helper 全量展开为标准 Designer 代码（如用脚本从旧结构生成）：每个局部控件改为私有字段（唯一命名），`Controls.Add` 顺序直接表达 z-order（末尾 = 最底层 / index 0 = 最前，可去掉运行时 `SendToBack` / `BringToFront`）；控件 `Name` 保持皮肤 `FindRequired` / `Controls.Find` 的契约不变
- [ ] 回写坑 1：属性标 `[DesignerSerializationVisibility(Hidden)]`，设计器保存会丢掉该赋值（如 `ParamRowsMeasure.RowCount = 9`）→ 改用 `[DefaultValue(8)]` 让非默认值照常序列化
- [ ] 回写坑 2：VS 设计器保存会删掉所有 `// = StudioTheme.X` 令牌注释，`ui-audit.ps1` 第 2 项直接 FAIL → 从 git HEAD 提取「控件.属性|RGB → 令牌」映射批量补回注释（保留用户在设计器里做的位置 / 尺寸改动，不还原）
- [ ] 空白设计器页里不要拖控件或 Ctrl+S，否则会用残缺内容覆盖 `Designer.cs`；写回后提示用户在 VS 重新加载文件并关掉旧设计器页签重开
- [ ] 批量核查其他窗体能否在 VS 设计器里显示：用 COM 启动 VS（`New-Object -ComObject VisualStudio.DTE.18.0`）→ `Solution.Open` → `ItemOperations.OpenFile("xxx.cs", "{7651A704-06E5-11D1-8DBA-00C04FB6E849}")`（设计视图 GUID）逐个打开 → 用 `PrintWindow` 抓 VS 主窗截图目视；`ActiveWindow.Caption` 在 `SuppressUI` 下可能为空，以截图为准；`Solution.Close($false)` + `Quit()` 避免保存回写
- [ ] 标准 Designer.cs 的窗体也可能"部分不可见"：自绘控件 `OnPaint` 在色板 / 数据为空时直接 `return`，而皮肤只在运行时注入（构造 / Load 不跑）→ 设计器里空白（如 `Theme_SlaveForm` 的四张 `ThemePreviewCard`）。修法：给控件加可序列化的 `ThemeKey`（Designer.cs 里逐卡设 `"default"/"midnight"/"amber"/"graphite"`），`OnPaint` 缺色板时按 `ThemeKey` 从 `ThemeCatalog` 回退、再兜底默认主题；`IsCurrent` 去掉 `DesignerSerializationVisibility.Hidden` 改 `[DefaultValue(false)]` 才能在 Designer.cs 里设 `true`

## VS 设计器"部分不可见"：皮肤在运行时 new 控件（LG Reset_SlaveForm 2026-12-21）

- [ ] 现象：`Reset_SlaveForm` 的 Designer.cs 是标准格式、VS 设计器能打开，但只显示 26 个基础控件——缺页头协议标注与"待复位"胶囊、卡片编号 01/02、卡片副标题、顶边冷光线/高光、复位靶环（3× 应答 待机）、3 段步骤轨、页脚条框与 HUD 背景
- [ ] 根因：皮肤 `ResetSlaveFormSkin.Apply()` 运行时 `new` 了 14 个控件并 `Controls.Add` / `BringToFront` + `ApplyDesignBounds` 调位置——设计器不执行皮肤代码，这些运行期创建的元素天然不可见（与 Theme 的 OnPaint 提前 return 是另一类）
- [ ] 排查：逐个 Skin 搜 `new AntdUI.` / `new XxxView` / `Controls.Add(` / `BringToFront`；只有 Reset 皮肤 new 内容控件，其他皮肤仅挂背景层；再对照运行时基线截图逐项找缺失，别只凭设计器截图"看着差不多"
- [ ] 修法：把这 14 个控件（含自绘 `ResetSequenceView` / `ResetStepRail` / `HudBackdropView`、被移入页脚条的 `LabelFooterHint`）全部搬进 Designer.cs 成私有字段并写死属性；`Controls.Add` 顺序 = 最终 z-order（先加的最前，背景层最后）；皮肤改为 `Layout.FindRequired<T>("控件名")` 取引用，删掉 `Apply()` 里的创建 / `AttachBackdrop` 代码；`Layout.SetBackdrop(backdrop)` 提前到皮肤构造函数
- [ ] 配套：Designer 新增 `Color.FromArgb` 行要补 `// = StudioTheme.*` / `// = ThemeDerived.*` 注释（门禁 2），并在 `DesignerSurfaceBinder` 表补对应 `(控件, 属性)→令牌` 条目（门禁 12，否则 FAIL）；主题刷新由 binder 统一重绑，`SetState` 仍负责状态色
- [ ] 门禁 18/19：皮肤原先按运行期算出的盒子不满足设计器最小盒高（13pt 编号盒 18 < 26、9pt 副标题盒 14 < 20）→ Designer 里把盒高提到下限、Y 相应上移保持文字中心不变；`LabelFooterHint` 从 (20,468,256,27) 改为页脚条内 (16,6,606,20)
- [ ] 复验：证明运行期没变，用同一 harness 同一环境分别跑「改前代码」与「改后代码」`PrintWindow` 截图做像素 diff；本窗体差异仅 5605 px 且集中在靶环/编号/副标题/步骤轨（原皮肤用 Panel.ClientSize 算比例导致 1–2px 偏差，新版按设计坐标缩放反而更准）；`ui-audit.ps1` 20/20、真实 VS 设计器截图完整、四主题与失败状态实机截图正常
- [ ] 注意：`Reset_SlaveForm` 运行期客户区是 930×530，不是 Designer 的 946×569（`SkinLayoutEngine` 按 0.9315 缩放 + x 居中偏移 24），核对控件坐标要乘缩放系数

## 波形交互闪烁：待采样态缺数据门禁（LG_Production_System 2026-12-22）

- [ ] 现象：偏移值波形窗体在无连接「待采样」时，点击 / 拖拽 / 双击空波形区界面闪一下（灰 → 琥珀 FREE / 绿 LIVE → 灰），状态条还可能残留「视图锁定 / 历史浏览」
- [ ] 根因：`Oscilloscope` 鼠标事件只判「左键落在绘图区」，没有数据量 / 状态门禁 → `OnMouseDown` 关掉自动跟随并抛 `AutoScrollChanged` → 窗体 `SetState(Free)`；≤50 ms 后 `UiRefreshTimer` 发现串口未开，又 `ClearAllData() + SetState(Idle)` 打回，形成一帧闪烁
- [ ] 修复：自绘波形控件 `OnMouseDown` / `OnMouseWheel` / `OnMouseDoubleClick` 开头加 `if (TotalSampleCount <= 0) return;`；窗体 `HandleWaveformAutoScrollChanged` / `HandleWaveformLiveViewRequested` 兜底 `if (Skin.State == OscilloscopeUiState.Idle) return;`
- [ ] 附带缺陷：`ClearAllData()` 里 `UpdateTelemetry()` 在 `SetState` 之前调用，按旧状态把「视图锁定 / 历史浏览」写进 `HeaderMeta` / `StatusLeft` / `ChartFooterRight`，而 `SetState(Idle)` 不重写这三处 → 把 `UpdateTelemetry()` 移到调用方 `SetState` 之后
- [ ] 复验套路：开发态 exe 未注册 App（`gcu` 看不到窗口）时，用 PowerShell 真实鼠标 `SetCursorPos + mouse_event` 点左侧导航（`SideNav` 自绘项无子窗口文本，按源码命中矩形：首项 `x 6–86, y 96–156`）；空闲态点击 / 双击 / 拖拽前后用 `PrintWindow(hWnd, hdc, 2)` 截图比对 SHA256，完全一致即无闪烁，并确认 stdout 无「串口已关闭，回到待采样」日志

## 项目目录重组（分类）注意

- [ ] 只改物理位置，不改命名空间（类型仍为 `LG_Production_System`），避免全项目改引用
- [ ] 窗体 `.resx` 的 `LogicalName` 在 csproj 里显式保留，否则 Designer 资源失效
- [ ] 同步更新静态门禁 / 脚本里的路径查找（改为递归查找或目录映射），以及 README、CODE_STYLE 的目录结构
- [ ] 重组后照样跑编译 + ui-audit 门禁 + 启动实机截图核对

## 装备交付与版本发布检查清单（2026 年度述职复盘）

- [ ] 原理图阶段先评估功耗、峰值电流、电源裕量与机构负载；舵机满载动作、长时间运行列入上电前必测项
- [ ] 上位机发布前按必测用例回归：固件升级（握手 / EOT / 波特率固定）、参数写入（写后回读）、数据入库（幂等去重）、报告 / 表格导出（空数据防护）
- [ ] 写操作带校验与容错：写后回读、超时重试、空数据防护；数据入库做幂等判断
- [ ] 串口 / 通信协议补充响应状态码与数据长度校验，必要时引入状态机
- [ ] 拟合平台交付前：激光干涉仪校准（水平调整、盲区标定、误差补偿）并留记录
- [ ] BOM、图纸、通信协议、PLC 与上位机代码及时入 Git / 统一归档，避免只留在个人电脑和聊天记录
- [ ] 多现场并行前先固化标准控制箱、线束、BOM、调试参数模板与校准规范，减少重复排查和口头交接

## 硬件与嵌入式排错实例（2026 实测）

- [ ] 舵机大幅转动时供电波动 → 单片机复位：先补电源裕量（舵机供电回路优化），再加采样滤波与软件状态机容错；原理图阶段就要评估峰值电流与机构负载，把舵机满载动作、长时间运行列入上电前必测
- [ ] 换脱机下载器后测试架无法下载：核对下载器配置电压与主板是否匹配（实测主板下载电压 5 V → 3.3 V 后恢复）
- [ ] 模拟量采集抗干扰：中位值滤波 + 滑动平均；兼顾采样速率（间隔 500 μs → 10 μs）与运放通道（单路 → 两路）
- [ ] 多轴 PID / 回零整定：PID + 速度前馈 + 回零方式一起调，以运行平稳、无明显啸叫与抖动为准
- [ ] 激光对光：按光斑位置与目标位置计算调整量；不同产品（LG-012、EA、EB）单独标定对光位置参数；光斑打不满检测面时先查光路与滤波参数

## 上位机已知缺陷实例（2026 LG / LMS 修复，发布回归对照）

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

## 技术调试套路

- [ ] 先拿证据：串口日志 / 编译报错原文 / 复现步骤
- [ ] 一次只改一个变量，改完立即验证
- [ ] Qt / CMake / MinGW / GDB 问题先看完整报错行与工具链路径
- [ ] Git 冲突：先确认当前分支与待合并变更，再决定 rebase 或 merge
- [ ] PLC（AutoShop / 台达 Easy320）：确认通讯端口、驱动与设备型号后再下载程序
- [ ] 单轴多按键（使能 / 启动 / 限位）：先列清输入输出点表与互锁逻辑，再写梯形图

## 日报邮件（.eml）去重

- [ ] 不能按原始字节 MD5 判重：副本 / 重新导出会改 Received、时间戳等头字段；应解析正文（text/plain 优先，否则 HTML 去标签）并归一化（去空白、标点、称呼署名）后比对
- [ ] 真重复的强特征：文件名日期相同 + 归一化正文相同 + Message-ID 相同，常带 ` (1)` 等复制后缀；保留无副本后缀 / 修改时间更早的原件
- [ ] 跨日期、不同 Message-ID 但正文相同的短日报（如连续几天都写「安装控制箱」）是不同天的真实日报，不得删除，只列为「相似组」交用户决定
- [ ] 删除前先干跑输出「保留 / 删除」清单；删除送回收站（`FileSystem.DeleteFile(path, 'OnlyErrorDialogs', 'SendToRecycleBin')`），不永久删除

## Qt / MinGW 上位机（LMS）改完怎么验（2026-12-22）

- [ ] 纯函数独立验证（不起主程序）：从 `build-qt/compile_commands.json` 取被测 cpp 的 `-I/-D/-isystem` 参数，用 `D:\Qt\Tools\mingw1310_64\bin\g++.exe` 把测试 cpp + 被测 cpp 编成控制台 exe；被测文件引用到的 `DrvSql` 符号在测试 cpp 写空桩（`QPointer<DrvSql> DrvSql::database(...)`、`saveData`、`updateData`、`readOneRow`），链接 `-lQt6Sql -lQt6Core -lQt6Concurrent`；运行前 PATH 前加 `D:\Qt\6.11.1\mingw_64\bin;D:\Qt\Tools\mingw1310_64\bin`；qInfo/qDebug 走 stderr（管道下易丢），测试结果用 printf(utf8) + fflush
- [ ] 命令行直接启 `bin\LMS_Production_System.exe` 秒退且退出码 `-1073741515`（0xC0000135）= 缺 DLL：bin 里没有 Qt / MinGW 运行库，把上面两个 bin 加进 PATH 后 `Start-Process -WorkingDirectory bin`，截屏核对主窗体（无硬件时状态栏：设备连接失败/型号库连接失败属正常）
- [ ] Qt 6 的 `QSqlRecord` 没有 `addField`：测试里造一条记录用 `record.append(QSqlField("列名")); record.setValue("列名", 值);`
- [ ] LMS `calibration` 表存储格式：`sampling_data` 6 组 `[像素0,距离0,像素1,距离1,像素2,距离2]`，`test_data` 3 组 `[拟合0,拟合1,拟合2]`，`fitting_result` 文本按 `曲线:N  a0: ...` 行；单曲线由 `FittingRunParams.isAllandAlone == false` + `CurrentFittingCurveNumber`（0/1/2）判定；`DrvSql::saveData` 插入时自动补 `ID`（`DrvSyncId::next()`），`readOneRow(table,col,value)` 异步返回整行（含 ID），`updateData(map,"ID",id)` 生成 `update ... set ... where ID = :whereValue`

## 常用技术栈速查

- 机械结构：CAD 迭代设计、3D 打印、PCB 装配
- 自动化：PLC 梯形图（台达 ASD-B3 / Easy320）、PLC + LWIP 通信、步进电机定位 / 回零
- 硬件：原理图与 PCB 打板、恒流供电板、模拟量采集（滤波）、激光干涉仪校准
- 上位机：Qt / C++（Qt 6.11.1，SQLite / MySQL，QCustomPlot、QXlsx）、C# / WinForms + AntdUI
- 工具链：VS Code、CMake、MinGW、GDB、Git、串口调试