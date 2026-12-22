---
type: project
title: LG 上位机（LG_Production_System）
description: SENPUM CMOS 激光测微仪产线与调试上位机的项目档案（结构、规范、门禁、状态与踩坑）；涉及 LG_Production_System 时读
status: active
updated: 2026-12-22
---

# LG 上位机（LG_Production_System）

## 概览

- **项目说明**：SENPUM CMOS 系列激光测微仪的产线与调试上位机（当前 v1.3.0）：感测头 A/B 双通道串口采集、偏移值 / CMOS 波形显示、17 项参数读写、IAP 固件升级、波特率复位、四套深色主题即时切换。
- **我的角色**：开发、UI 重构与功能迭代
- **技术栈**：C# / .NET 10（net10.0-windows）/ WinForms + AntdUI 2.4.19；界面基于自绘控件 + Skin 皮肤层；解决方案 `LG_Production_System.slnx`
- **仓库**：`D:\Mine_File\Work\WIndowsForm\LG_Production_System`（origin: gitcode.com/senpumCMOS/LG_Production_System，分支 master）
- **目录结构**：`LG_Production_System/{Forms, Controls/{Common,Master,Waveform,Settings,Upgrade,Reset,Warn,Theme}, Core, UI/{Theme,Shell,Layout,Drawing,Skins}, Icon, Properties}`；`Tools/ui-audit.ps1`（UI 规范静态门禁 20 项）；`Docs/{UI设计规范,协议文档}`；`CODE_STYLE.md`（v2.7）

## 当前状态

- **v1.3.0（2026-12-22 发布）**：提交 `3e43651`，已 push master + tag `v1.3.0`；Release 单文件 `Publish\LG_Production_System.exe`（115.5 MB）
  - 品牌徽标重绘：四主题 128 PNG + `lg.ico`，新增 `Tools/gen-brand-icons.ps1` 与四主题预览图
  - 协议：0x4026 全量程改为直接返回原始值（不再 ÷100）；0x4011 / 0x4012 边缘值支持 -100~-1 / 1~100 补码与范围校验
  - Reset 波特率复位窗体 HUD 重做；Oscilloscope 待机态收敛交互并修复遥测刷新顺序；Master 移除帧龄展示、侧栏页脚版本 1.3.0
  - Designer 控件补齐、`DesignerSurfaceBinder` 同步 Up 分段项与 `LabelFooterHint`、补回 1288 处颜色令牌注释、Master 周期单位字号吸附 11F、感测头 A/B 单位标签加宽至 26px
  - 验收：编译 0 错 0 警、`ui-audit.ps1` 20/20 PASS、96 DPI 实机六窗体 × 原生/最小窗 12 张 + Publish exe 12 张核对通过
- 此前：2026-12-21 完成 v1.1 文字显示美化（`219a446`、`ec9f60c`）与 v1.1.1 显示打磨（`37ef84c`）

## 下一步 / 遗留

- 四主题全矩阵与 150% DPI 未逐张截图；缺字体回退未在无字体机器实测；Theme / Warn 无真实入口仅走查
- 根目录 `shot.png`（12-19 旧临时截图）未跟踪，发布提交时排除；`Publish/` 为 gitignore 的本地发布产物目录

## 偏好与约束

- 文字排版遵循 [05-knowledge.md](../05-knowledge.md)「上位机 UI 文字与排版规范」：字号只走五级文字档 + 五档数字档（禁止 <9pt 与阶梯外中间字号）；缩放只缩不放 + 档位吸附（minScale 0.85，`MinimumSize` 兜底）；含中文一律 UI 字体
- 对比度红线：正文 ≥ 15:1、辅助 ≥ 11:1、占位 ≥ 7:1；50% 亮度下正文 ≥ 4.5:1、辅助 ≥ 3:1；禁止 alpha 文字
- UI 代码分层：Designer 静态外观 → Controls 自绘 → UI/Skins 运行时样式

## 验收命令

1. `dotnet build LG_Production_System.slnx -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true`（0 错 0 警）
2. `pwsh Tools/ui-audit.ps1`（20 项全 PASS，退出码 0）
3. 启动真实 exe 逐窗体截图目视（96 DPI / 125% DPI，原生 + 最小窗口；抓图用 `PrintWindow(hWnd, hdc, 2)`，`CopyFromScreen` 会截到上层窗口）
4. `dotnet publish LG_Production_System\LG_Production_System.csproj -c Release -r win-x64 --self-contained true -p:PublishSingleFile=true -o Publish`
5. 启动 `Publish\LG_Production_System.exe` 复核

## 经验与踩坑

### 文字显示改造（2026-12-21 实机验证）

- [ ] 字号统一到单一数据源 `UiTypography`（五级文字 + 五档数字），Designer / Skin / 自绘控件三处一起改，删掉所有 <9pt 原始字号
- [ ] 缩放改「档位吸附 + 只缩不放」，最小窗口由 `SkinLayoutEngine.ApplyMinimumWindowSize()` 写入 `Host.MinimumSize` 兜底
- [ ] 文字盒高统一 `MinTextHeight(pt) = 取偶(行高px + 4)`；关键文案放不下时加宽或按语义显式拆两行，不靠自动折行硬塞
- [ ] 自绘控件 `UiScale` 不能只在 `Skin.ApplyLayout()` 设一次——窗口缩放只走 `ScaleChildren`、不回调皮肤，必须在外层 `ArrangeRootControls` 回调里按当前比例同步，否则小窗口文字被裁
- [ ] 页眉时钟 / 胶囊等右侧元素按「页眉宽 − 窗口按钮预留宽」限位，空间不足整体左移，避免被窗口按钮区截断

### 设计器重写与显示打磨（2026-12-21 下午）

- [ ] VS 设计器删除控件并保存会整体重写 `.Designer.cs` / `.resx`：保留删除结果，只清理 Skin 构造、窗体注册表与 `DesignerSurfaceBinder` 中的引用；重写常连带 4 类回退——颜色令牌注释丢失、控件被改名（如 `segmentedItemVolatile` → `segmentedItem1`）、字体退回微软雅黑、控件尺寸被改（`LabelResetNote` 250×20 → 136×30），保存后先跑 `ui-audit.ps1` 再逐窗截图核对
- [ ] 批量补回 Designer 注释用 .NET `ReadAllText/WriteAllText` 保持 UTF-8 BOM + CRLF；若文件已是纯 LF 先统一成 CRLF，避免整文件换行 diff 噪音与 git LF→CRLF 警告
- [ ] 自绘侧栏导航在最小窗口被省略号截断（「CMOS 波形」「波特率复位」）：降一档字号（10 → 9pt Caption）**同时**收窄胶囊左右留白（6 → 2.5 px×scale）加宽胶囊；只放大文字 rect 不够（GDI+ MeasureString 9pt 约 67.3px 仍大于 64.4px 可用宽）
- [ ] 卡片副标题不要重复卡片标题：改成「内容 · 维度」式语义副标题（如「采集参数 · 读取与同步」「阶段 · 进度 · 校验」）；页头元信息同理，不重复页面标题
- [ ] 批测关闭子窗体：子窗成为前台时 `Process.MainWindowHandle` 会指向子窗，按句柄关窗须在启动时保存主窗 hwnd，或点自绘关闭钮；重新编译前先杀 `LG_Production_System.exe`（否则 MSB3027 文件占用）

### 版本发布收口（2026-12-22）

- [ ] 发布顺序：编译（0 错 0 警）→ `ui-audit.ps1`（20/20 PASS）→ 真实 exe 实机截图（每窗体原生 + 最小窗口）→ `git add`（排除临时 `shot.png`）→ commit → `git tag vX.Y.Z` → `git push origin master` + `git push origin vX.Y.Z` → `dotnet publish ... -o Publish` → 启动 `Publish\LG_Production_System.exe` 复跑截图核对
- [ ] VS 再次重写 Designer 后会整批丢失颜色令牌注释（v1.3.0 为 1288 处）：按「同文件 HEAD 旧注释（控件.属性）+ 默认色板 RGB→令牌映射」批量补回；`DesignerSurfaceBinder` 同步改名后的控件（Up `segmentedItem3/4` → `segmentedItem1/2`），阶梯外字号吸附回合法档（Master 周期单位 `12F` → `11F`），再跑 `ui-audit.ps1` 确认 20/20
- [ ] 96 DPI 最小窗口（minScale 0.85）下 24px 宽的 `mm` 单位标签（9pt，`LabelSensorAUnit` / `LabelSensorBUnit`）会把 `m m` 折成两行；加宽到 26px（与 `LabelSensorCUnit` 一致）修复；最小窗口回归要同时覆盖 96 DPI 与 125% DPI

### 项目目录重组（分类）

- [ ] 只改物理位置，不改命名空间（类型仍为 `LG_Production_System`），避免全项目改引用
- [ ] 窗体 `.resx` 的 `LogicalName` 在 csproj 里显式保留，否则 Designer 资源失效
- [ ] 同步更新静态门禁 / 脚本里的路径查找（改为递归查找或目录映射），以及 README、CODE_STYLE 的目录结构
- [ ] 重组后照样跑编译 + ui-audit 门禁 + 启动实机截图核对

## 已否决方案（不要再提）

（暂无）

## 参考资料

- `Docs/UI设计规范/规范文档/项目文字显示美化方案｜LG Production System.md`（v1.1，§10 实施与验证记录；§11 v1.1.1 显示打磨记录）
- `项目文字显示美化方案 可行性分析｜LG Production System.md`（§10 S1–S10 回写）
- `Docs/UI设计规范/视觉稿/文字显示验收/v1.1.1_显示打磨_100DPI/`
- `Docs/UI设计规范/README.md`、`Docs/README.md`、`Docs/协议文档/IAP升级协议实测结论.md`
- 2026 年度述职报告（第 3 条成绩）

## 反馈记录

- 2026 年度述职口径：11 月基于 AntdUI 深色主题重构主窗体、参数设置、波形显示和报警弹窗，11 月 30 日发布 v1.2.2，12 月主窗体和 CMOS 波形界面通过验收
- 2026-12-21 最小窗口 125% DPI 实机回归发现并修复 4 类文字瑕疵——自绘控件 `UiScale` 不随窗口缩放同步、Set 底部注释折行被裁、Up 底部注脚 / 设备卡提示折行、Master 时钟胶囊被窗口按钮区截断；下午 100% DPI 打磨修复最小窗口侧栏截断与 Reset 注脚裁切，统一五窗体语义副标题
- 2026-12-22 v1.3.0 发布回归：96 DPI 最小窗口（minScale 0.85）下感测头 A/B 单位标签 24px 宽把 `mm` 折成两行，加宽至 26px 修复；VS 重写 Designer 后补回 1288 处令牌注释并同步 Up 分段项绑定、Master 周期单位 12F 吸附 11F