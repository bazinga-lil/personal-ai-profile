# 个人 AI 档案 · Personal AI Profile

> 一份写给任何 AI 模型看的「个人说明书」。开新对话时把这份档案交给 AI，让它在了解我、而不是靠猜的前提下工作。

**版本**：v3.2 · 最后更新：2026-12-22

## 使用方法

新对话开头，粘贴本文件或相关文件，并附上这句指令：

> 以下是我的真实信息，请以此为准。不要根据网络上的同名信息猜测或补全我；信息冲突时，以这份档案优先。

**开始回答前，先复述你读到的 3 条硬性要求（已读回执），再进入正题。**

支持读文件的 AI 可直接读取本仓库，按下方「文件地图」按需加载。

## 30 秒速览

- **方向**：机械结构设计 / 嵌入式开发 / 自动化控制 / 上位机软件（Qt·C++、C#·WinForms）
- **在做的项目**：激光测距拟合平台（配套 LDS 上位机）、激光纠偏拟合平台、LMS 纠偏上位机、LG 上位机（LG_Production_System）、激光器供电板
- **沟通偏好**：先给结论，简洁不啰嗦；技术问题要定位到证据，给可直接操作的指令或代码
- **硬性要求**：改 WinForms 上位机 UI 后，必须实际编译、启动、亲眼核对真实界面与运行期异常
- **底线**：不编造未验证的信息；总结类材料不拔高成果归属

## 文件地图

| 文件 | 回答的问题 | 什么时候读 |
| --- | --- | --- |
| [01-identity.md](01-identity.md) | 我是谁 | 第一次对话 / 需要了解背景时 |
| [02-principles.md](02-principles.md) | 我的原则与红线 | 每次对话（必读） |
| [03-preferences.md](03-preferences.md) | 我希望 AI 怎么和我协作 | 每次对话（必读） |
| [04-context.md](04-context.md) | 我现在在做什么 | 需要结合近况给建议时 |
| [05-knowledge.md](05-knowledge.md) | 我沉淀了哪些可复用经验 | 技术方案 / 排错 / 规范类问题 |
| [projects/](projects/README.md) | 我的项目档案 | 涉及具体项目时按需读 |
| [AGENTS.md](AGENTS.md) | 给 AI / Agent 的读取约定 | Agent 进入仓库时自动加载 |

## 更新记录

| 日期 | 版本 | 说明 |
| --- | --- | --- |
| 2026-12-22 | v3.2 | 回写 LG_Production_System：参数设置窗体全量程按设备原始值显示（不 ÷1000；`SetSlaveFormSkin.SetFullRange` / `UpdateMetaLabels` 同步，UI 设计规范同步；无实机时用反射 harness 调 `Skin.SetConnected` 截图验证） |
| 2026-12-22 | v3.1 | 回写「波形交互闪烁：待采样态缺数据门禁」（偏移值波形无连接时点击/拖拽/双击空波形区：`Oscilloscope` 鼠标事件缺数据门禁 → 短暂 FREE/LIVE 再被 50 ms 刷新打回；`ClearAllData` 的 `UpdateTelemetry` 早于 `SetState` 残留「视图锁定」文案；附 PowerShell 真实鼠标点击 + PrintWindow 哈希复验法）；同步项目档案与 04 |
| 2026-12-21 | v3.0 | 新增「VS 设计器部分不可见：皮肤运行时 new 控件」经验（`Reset_SlaveForm` 14 个动态控件搬入 Designer.cs；皮肤改 `Layout.FindRequired<T>`；补齐 DesignerSurfaceBinder 表与令牌注释；门禁 18 盒高与同环境 PrintWindow 像素 diff 复验法） |
| 2026-12-21 | v2.9 | 补「用 VS DTE 批量截图核查 8 个窗体设计器」的做法与结果（7 个标准 Designer 窗体可见、Set 重写后可见）；新增"标准 Designer 也可能部分不可见"：自绘控件 OnPaint 缺色板提前 return（Theme 预览卡）→ `ThemeKey` 设计期回退色板 + `IsCurrent` 改 `[DefaultValue(false)]` |
| 2026-12-21 | v2.8 | 回写「VS 设计器空白」经验：`InitializeComponent` 只调 helper 方法时设计器不执行方法体 → 控件树为空；修复为展开成标准 Designer 代码（169 控件、`Controls.Add` 定 z-order、控件名保皮肤契约）；记两个回写坑（`DesignerSerializationVisibility.Hidden` 丢值改 `DefaultValue`；设计器保存删令牌注释按 HEAD 映射补回）；同步 LG 项目档案与 04 |
| 2026-12-21 | v2.7 | 回写 LG_Production_System 显示打磨 v1.1.1（`37ef84c` 已 push）：项目档案更新状态 / 遗留 / 验收命令 / 反馈记录；04 同步近况与待办；05 新增「设计器重写与显示打磨」经验（保留设计器删除、BOM+CRLF、侧栏降档加宽胶囊、语义副标题、子窗批测） |
| 2026-12-21 | v2.7 | 回写 LG_Production_System 事故经验：VS 设计器保存回写 `Designer.cs`（丢控件 / 主题回退 / `CS0103`）的定位、`git checkout -- Forms` 恢复与实机复验，以及「自绘 + 皮肤层窗体勿在 VS 设计器里保存」预防项（05、项目档案、04） |
| 2026-12-21 | v2.6 | 补齐测距平台配套的 LDS 上位机（LDS_Production_System：Qt 6 / C++17 / CMake，v1.3.0，仓库 / 分支 / 提交）到测距平台档案与 04；补对光模块结构件目录、LMS `待修改.md` 同口径待办与反馈记录（并修正 LMS 文档目录为 `doc/`、源码目录补 `dbg`）、供电盒打印参数；05 增「硬件与嵌入式排错实例」「上位机已知缺陷实例」 |
| 2026-12-21 | v2.5 | 用本地工程 / 仓库核实并补强项目档案：激光测距拟合平台（雷赛 60CME30X + CL57C、4000 mm 滑台、高创 CDHD2、台达 Easy320、CA06 治具终稿、资料目录）、LMS 上位机（仓库 / 分支 / 提交 `e9ea24c`、Qt 6.11.1·C++17·CMake·SQLite/MySQL·QCustomPlot·QXlsx）、激光器供电板（供电盒 V14→V15 改模：刻字 0.8、出线孔 (2.65,18)、窗区壁厚 3.0→2.0）；01 增协作对象，02 增「删除走回收站」红线 |
| 2026-12-21 | v2.4 | 按 2026 年度述职报告（成稿 v2）完善档案：01 补齐职位 / 能力 / 短板；02 增硬件、发布、交付、归档验收标准；03 增写操作校验与述职口径用词；04 补 2027 计划与长期目标；05 增装备交付与发布检查清单；补齐各项目档案并新增「激光纠偏拟合平台」，修正 LMS 技术栈为 Qt / C++ |
| 2026-12-21 | v2.3 | 回写通用经验：05 增「日报邮件（.eml）去重」，补齐图标 / 文案 / 美化性能 / 全窗体主题验收要点；03 / 02 同步补充；01 增「文字材料与资料整理」 |
| 2026-12-21 | v2.2 | 回写 LG_Production_System：新增 projects/lg-production-system.md；03 增「文字与排版」规范；05 增「文字显示改造」「目录重组」检查清单；04 / 01 同步项目与近况 |
| 2026-12-21 | v2.1 | 新增 AGENTS.md 读取约定（阅读顺序 + 已读回执）；使用方法补充回执要求 |
| 2026-12-21 | v2.0 | 拆分为五层文件 + projects/ 目录；新增 frontmatter、文件地图、05-knowledge |
| 2026-12-21 | v1.0 | 首次创建 |