---
type: project
title: LG 上位机（LG_Production_System）
description: SENPUM CMOS 激光测微仪产线与调试上位机的项目档案（结构、文字显示规范、门禁与当前状态）；涉及 LG_Production_System 时读
status: active
updated: 2026-12-22
---

# LG 上位机（LG_Production_System）

- 项目说明：SENPUM CMOS 系列激光测微仪的产线与调试上位机（当前 v1.3.0）：感测头 A/B 双通道串口采集、偏移值 / CMOS 波形显示、17 项参数读写、IAP 固件升级、波特率复位、四套深色主题即时切换。
- 我的角色：开发、UI 重构与功能迭代
- 技术栈：C# / .NET 10（net10.0-windows）/ WinForms + AntdUI 2.4.19；界面基于自绘控件 + Skin 皮肤层；解决方案 `LG_Production_System.slnx`
- 仓库：`D:\Mine_File\Work\WIndowsForm\LG_Production_System`（origin: gitcode.com/senpumCMOS/LG_Production_System，分支 master）
- 目录结构：`LG_Production_System/{Forms, Controls/{Common,Master,Waveform,Settings,Upgrade,Reset,Warn,Theme}, Core, UI/{Theme,Shell,Layout,Drawing,Skins}, Icon, Properties}`；`Tools/ui-audit.ps1`（UI 规范静态门禁 20 项）；`Docs/{UI设计规范,协议文档}`；`CODE_STYLE.md`（v2.7）
- 当前状态 / 下一步：2026-12-22 发布 **v1.3.0**（提交 `3e43651`，已 push master + tag `v1.3.0`；Release 单文件 `Publish\LG_Production_System.exe` 115.5 MB）：品牌徽标重绘（四主题 128 PNG + `lg.ico`，新增 `Tools/gen-brand-icons.ps1` 与四主题预览图）；0x4026 全量程改为直接返回原始值（不再 ÷100），0x4011 / 0x4012 边缘值支持 -100~-1 / 1~100 补码与范围校验；Reset 波特率复位窗体 HUD 重做；Oscilloscope 待机态收敛交互并修复遥测刷新顺序；Master 移除帧龄展示、侧栏页脚版本 1.3.0；各窗体 Designer 控件补齐、`DesignerSurfaceBinder` 同步 Up 分段项与 `LabelFooterHint`、补回 1288 处颜色令牌注释、Master 周期单位字号吸附 11F、感测头 A/B 单位标签加宽至 26px。验收：编译 0 错 0 警、`ui-audit.ps1` 20/20 PASS、96 DPI 实机六窗体 × 原生/最小窗 12 张 + Publish exe 12 张核对通过。此前 2026-12-21 完成 v1.1 文字显示美化（`219a446`、`ec9f60c`）与 v1.1.1 显示打磨（`37ef84c`）。
- 遗留 / 边界：四主题全矩阵与 150% DPI 未逐张截图；缺字体回退未在无字体机器实测；Theme / Warn 无真实入口仅走查；根目录 `shot.png`（12-19 旧临时截图）未跟踪，发布提交时排除；`Publish/` 为 gitignore 的本地发布产物目录。
- 偏好与约束：文字字号只用「五级文字档 + 五档数字档」，禁止 <9pt 与阶梯外中间字号；缩放只缩不放 + 档位吸附，minScale 0.85 用 `MinimumSize` 兜底；对比度红线（正文 ≥ 15:1、辅助 ≥ 11:1、占位 ≥ 7:1，50% 亮度下正文 ≥ 4.5:1、辅助 ≥ 3:1）；禁止 alpha 文字；含中文一律 UI 字体，禁止等宽字体渲染中文；UI 代码分层（Designer 静态外观 → Controls 自绘 → UI/Skins 运行时样式）。
- 验收命令：`dotnet build LG_Production_System.slnx -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true`（0 错 0 警）→ `pwsh Tools/ui-audit.ps1`（20 项全 PASS，退出码 0）→ 启动真实 exe 逐窗体截图目视（96 DPI / 125% DPI，原生 + 最小窗口；抓图用 `PrintWindow(hWnd, hdc, 2)`）→ `dotnet publish LG_Production_System\LG_Production_System.csproj -c Release -r win-x64 --self-contained true -p:PublishSingleFile=true -o Publish` → 启动 `Publish\LG_Production_System.exe` 复核。
- 参考资料：`Docs/UI设计规范/规范文档/项目文字显示美化方案｜LG Production System.md`（v1.1，§10 实施与验证记录；§11 v1.1.1 显示打磨记录）、`项目文字显示美化方案 可行性分析｜LG Production System.md`（§10 S1–S10 回写）、`Docs/UI设计规范/视觉稿/文字显示验收/v1.1.1_显示打磨_100DPI/`、`Docs/UI设计规范/README.md`、`Docs/README.md`、`Docs/协议文档/IAP升级协议实测结论.md`；2026 年度述职报告（第 3 条成绩）
- 优秀范例：（暂无）
- 反馈记录：2026 年度述职口径——11 月基于 AntdUI 深色主题重构主窗体、参数设置、波形显示和报警弹窗，11 月 30 日发布 v1.2.2，12 月主窗体和 CMOS 波形界面通过验收。2026-12-21 最小窗口 125% DPI 实机回归发现并修复 4 类文字瑕疵——自绘控件 `UiScale` 不随窗口缩放同步、Set 底部注释折行被裁、Up 底部注脚 / 设备卡提示折行、Master 时钟胶囊被窗口按钮区截断；下午 100% DPI 打磨修复最小窗口侧栏截断与 Reset 注脚裁切，统一五窗体语义副标题。2026-12-22 v1.3.0 发布回归：96 DPI 最小窗口（minScale 0.85）下感测头 A/B 单位标签 24px 宽把 `mm` 折成两行，加宽至 26px 修复；VS 重写 Designer 后补回 1288 处令牌注释并同步 Up 分段项绑定、Master 周期单位 12F 吸附 11F。