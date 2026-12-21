---
type: project
title: LG 上位机（LG_Production_System）
description: SENPUM CMOS 激光测微仪产线与调试上位机的项目档案（结构、文字显示规范、门禁与当前状态）；涉及 LG_Production_System 时读
status: active
updated: 2026-12-21
---

# LG 上位机（LG_Production_System）

- 项目说明：SENPUM CMOS 系列激光测微仪的产线与调试上位机（当前 v1.2.3）：感测头 A/B 双通道串口采集、偏移值 / CMOS 波形显示、17 项参数读写、IAP 固件升级、波特率复位、四套深色主题即时切换。
- 我的角色：开发、UI 重构与功能迭代
- 技术栈：C# / .NET 10（net10.0-windows）/ WinForms + AntdUI 2.4.19；界面基于自绘控件 + Skin 皮肤层；解决方案 `LG_Production_System.slnx`
- 仓库：`D:\Mine_File\Work\WIndowsForm\LG_Production_System`（origin: gitcode.com/senpumCMOS/LG_Production_System，分支 master）
- 目录结构：`LG_Production_System/{Forms, Controls/{Common,Master,Waveform,Settings,Upgrade,Reset,Warn,Theme}, Core, UI/{Theme,Shell,Layout,Drawing,Skins}, Icon, Properties}`；`Tools/ui-audit.ps1`（UI 规范静态门禁 20 项）；`Docs/{UI设计规范,协议文档}`；`CODE_STYLE.md`（v2.7）
- 当前状态 / 下一步：2026-12-21 完成「项目文字显示美化」v1.1 并提交（`219a446` T1–T5 落地、`ec9f60c` S1–S10 修订）；同批完成目录重组（Forms / Controls 按窗体归类 / UI 分层，命名空间不变，`.resx` 的 `LogicalName` 显式保留）。当天下午继续显示打磨 v1.1.1（提交 `37ef84c`，已 push 到 origin）：保留设计器删除并修复 3 项门禁回退（799 处颜色令牌注释、`DesignerSurfaceBinder` 分段项改名与 `BrandHeaderMark.BackColor`、Master 周期 −/+ 字体恢复 Bahnschrift 并统一 44×40 对称）、侧栏导航最小窗 7 项不截断、Reset 注脚盒 250×20、五窗体卡片改语义副标题、Reset 页头元信息改为「1250000 8N1 · 固定复位速率」。验收：编译 0 错 0 警、`ui-audit.ps1` 20/20 PASS；v1.1 125% DPI 实机回归 12 张；v1.1.1 100% DPI 实机截图 21 张（归档 `Docs/UI设计规范/视觉稿/文字显示验收/v1.1.1_显示打磨_100DPI/`：6 窗体 × 默认/最小窗口 12 张、Theme / Warn 各 1 张、侧栏局部 1 张、放大窗口 6 张）。2026-12-21 定位 `Set_SlaveForm` VS 设计器空白根因（`InitializeComponent` 只调 6 个 `BuildXxx` helper 方法）并重写 `Set_SlaveForm.Designer.cs` 为标准设计器格式（169 控件字段 + 逐条属性 + `Controls.Add`，控件名保持皮肤契约不变）；`ParamRowViews.RowCount` 由 `Hidden` 改 `[DefaultValue(8)]`；编译 0 错 0 警、`ui-audit.ps1` 20/20 PASS，实机 `Set_SlaveForm` 1514×860 截图与 v1.1.2 基线一致。同日用 VS DTE 逐窗体截图核查其余 7 个窗体设计器：Master / Oscilloscope / DataWave / Up / Reset / Warn 均完整可见；`Theme_SlaveForm` 四张主题预览卡因 `ThemePreviewCard.OnPaint` 在色板未注入时提前 return 而不可见，已加可序列化的 `ThemeKey`（`default`/`midnight`/`amber`/`graphite`）做设计期色板回退、`IsCurrent` 改 `[DefaultValue(false)]` 并在 Designer.cs 设默认卡 `IsCurrent=true`，VS 设计器与运行时复验正常。用户随后指出 `Reset_SlaveForm` 设计器不完整：根因是 `ResetSlaveFormSkin.Apply()` 运行时 new 了 14 个内容控件（页头协议标注/状态胶囊、卡片编号/副标题/顶边线、复位靶环 `ResetSequenceView`、步骤轨 `ResetStepRail`、页脚条 `PanelFooterBar`、HUD 背景）并动态挂载；已全部搬入 `Reset_SlaveForm.Designer.cs`（45 控件），皮肤改用 `Layout.FindRequired<T>` 取引用并删掉创建代码，补 `DesignerSurfaceBinder` 的 Reset 表条目与令牌注释；build 0/0、ui-audit 20/20、真实 VS 设计器完整显示、默认/午夜蓝/琥珀暖光主题及失败状态运行时截图正常、与改前 PrintWindow 像素 diff 仅 5605 px（靶环/编号/副标题/步骤轨 1–2px 取整差）。
- 遗留 / 边界：S10 拆分提交与 `v1.1-text` 标签未做；Theme / Warn 无真实入口仅走查；100% / 150% DPI 与四主题全矩阵未逐张截图；缺字体回退未在无字体机器实测。
- 遗留 / 边界：S10 拆分提交与 `v1.1-text` 标签未做；Theme / Warn 无真实入口仅走查（v1.1.1 用辅助宿主承载截图走查通过）；四主题全矩阵与 150% DPI 未逐张截图；缺字体回退未在无字体机器实测；根目录 `shot.png`（12-19 旧临时截图）仍未跟踪。
- 偏好与约束：文字字号只用「五级文字档 + 五档数字档」，禁止 <9pt 与阶梯外中间字号；缩放只缩不放 + 档位吸附，minScale 0.85 用 `MinimumSize` 兜底；对比度红线（正文 ≥ 15:1、辅助 ≥ 11:1、占位 ≥ 7:1，50% 亮度下正文 ≥ 4.5:1、辅助 ≥ 3:1）；禁止 alpha 文字；含中文一律 UI 字体，禁止等宽字体渲染中文；UI 代码分层（Designer 静态外观 → Controls 自绘 → UI/Skins 运行时样式）。
- 验收命令：`dotnet build LG_Production_System.slnx -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true`（0 错 0 警）→ `pwsh Tools/ui-audit.ps1`（20 项全 PASS，退出码 0）→ 启动真实 exe 逐窗体截图目视（v1.1 为 125% DPI 原生 + 最小窗口；v1.1.1 为 100% DPI 默认 + 最小 + 放大窗口；抓图用 `PrintWindow(hWnd, hdc, 2)`）。
- 参考资料：`Docs/UI设计规范/规范文档/项目文字显示美化方案｜LG Production System.md`（v1.1，§10 实施与验证记录；§11 v1.1.1 显示打磨记录）、`项目文字显示美化方案 可行性分析｜LG Production System.md`（§10 S1–S10 回写）、`Docs/UI设计规范/视觉稿/文字显示验收/v1.1.1_显示打磨_100DPI/`、`Docs/UI设计规范/README.md`、`Docs/README.md`、`Docs/协议文档/IAP升级协议实测结论.md`；2026 年度述职报告（第 3 条成绩）
- 优秀范例：（暂无）
- 反馈记录：2026 年度述职口径——11 月基于 AntdUI 深色主题重构主窗体、参数设置、波形显示和报警弹窗，11 月 30 日发布 v1.2.2，12 月主窗体和 CMOS 波形界面通过验收。2026-12-21 最小窗口 125% DPI 实机回归发现并修复 4 类文字瑕疵——自绘控件 `UiScale` 不随窗口缩放同步、Set 底部注释折行被裁、Up 底部注脚 / 设备卡提示折行、Master 时钟胶囊被窗口按钮区截断。2026-12-21 下午显示打磨（100% DPI 实测）：修复最小窗口侧栏「CMOS 波形」「波特率复位」省略号截断（降 Caption 档 + 加宽胶囊）、Reset 注脚折行裁切，统一五窗体语义副标题并修正 Reset 页头元信息重复。2026-12-21 VS 设计器逐窗体保存回写 `Forms/*.Designer.cs`（旧布局、丢 `LabelHeaderKicker` 等 3 个控件、`.resx` 被重写）导致 `CS0103` 编译失败——已 `git checkout -- LG_Production_System/Forms` 恢复到 `ec9f60c` 并复验（编译 0 错 0 警、`ui-audit.ps1` 20/20、实机 6 窗体截图正常）；自绘 + 皮肤层窗体勿在 VS 设计器里保存。同日再查 `Set_SlaveForm` 设计器空白：根因是 `InitializeComponent` 只调 helper 方法，设计器只回放可序列化语句、不执行方法体；已把 `Set_SlaveForm.Designer.cs` 重写为标准设计器代码并复验（编译 0 错 0 警、`ui-audit.ps1` 20/20、实机截图与基线一致）；`Oscilloscope_SlaveForm.Designer.cs` 设计器回写删掉的令牌注释已从 HEAD 映射补回（只保留其 `LabelHeaderMeta` 位置 / 尺寸改动）。
