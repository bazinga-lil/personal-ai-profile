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

## 版本发布收口与最小窗口单位标签（LG_Production_System 2026-12-22）

- [ ] 发布顺序：`dotnet build LG_Production_System.slnx -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true`（0 错 0 警）→ `pwsh Tools/ui-audit.ps1`（20/20 PASS）→ 真实 exe 实机截图（每窗体原生 + 最小窗口）→ `git add`（排除临时 `shot.png`）→ commit → `git tag vX.Y.Z` → `git push origin master` + `git push origin vX.Y.Z` → `dotnet publish LG_Production_System\LG_Production_System.csproj -c Release -r win-x64 --self-contained true -p:PublishSingleFile=true -o Publish` → 启动 `Publish\LG_Production_System.exe` 复跑截图核对
- [ ] VS 再次重写 Designer 后会整批丢失颜色令牌注释（v1.3.0 为 1288 处）：按「同文件 HEAD 旧注释（控件.属性）+ 默认色板 RGB→令牌映射」批量补回；`DesignerSurfaceBinder` 同步改名后的控件（Up `segmentedItem3/4` → `segmentedItem1/2`），阶梯外字号吸附回合法档（Master 周期单位 `12F` → `11F`），再跑 `ui-audit.ps1` 确认 20/20
- [ ] 96 DPI 最小窗口（minScale 0.85）下 24px 宽的 `mm` 单位标签（9pt，`LabelSensorAUnit` / `LabelSensorBUnit`）会把 `m m` 折成两行；加宽到 26px（与 `LabelSensorCUnit` 一致）修复，最小窗口回归要同时覆盖 96 DPI 与 125% DPI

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

## 常用技术栈速查

- 机械结构：CAD 迭代设计、3D 打印、PCB 装配
- 自动化：PLC 梯形图（台达 ASD-B3 / Easy320）、PLC + LWIP 通信、步进电机定位 / 回零
- 硬件：原理图与 PCB 打板、恒流供电板、模拟量采集（滤波）、激光干涉仪校准
- 上位机：Qt / C++（Qt 6.11.1，SQLite / MySQL，QCustomPlot、QXlsx）、C# / WinForms + AntdUI
- 工具链：VS Code、CMake、MinGW、GDB、Git、串口调试