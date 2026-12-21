---
type: knowledge
title: 可复用经验
description: 调试套路、验收清单、设计检查表；技术方案、排错、规范类问题时读
updated: 2026-12-21
---

# 05 · 可复用经验

> 这里放「沉淀下来的做法」。一条经验被反复验证后，可以升级成 02 里的原则。

## 上位机 UI 重构检查清单（WinForms / Qt）

- [ ] 改完后实际编译、启动，目视核对真实界面与运行期异常
- [ ] 边框、留白、配色、图标逐一对照：高端工业仪器 / 科技感 / 科幻感
- [ ] UI 逻辑与功能代码分离，界面代码不混入业务逻辑
- [ ] 注释规范统一，文件编码一致
- [ ] 主题切换（深 / 浅色）每个窗体、子窗体、弹窗都过一遍

## 文字显示改造检查清单（WinForms，LG_Production_System 2026-12-21 实机验证）

- [ ] 字号统一到单一数据源 `UiTypography`（五级文字 + 五档数字），Designer / Skin / 自绘控件三处一起改，删掉所有 <9pt 原始字号
- [ ] 缩放改「档位吸附 + 只缩不放」，最小窗口由 `SkinLayoutEngine.ApplyMinimumWindowSize()` 写入 `Host.MinimumSize` 兜底
- [ ] 文字盒高统一 `MinTextHeight(pt) = 取偶(行高px + 4)`；关键文案放不下时加宽或按语义显式拆两行，不靠自动折行硬塞
- [ ] 自绘控件 `UiScale` 不能只在 `Skin.ApplyLayout()` 设一次——窗口缩放只走 `ScaleChildren`、不回调皮肤，必须在外层 `ArrangeRootControls` 回调里按当前比例同步，否则小窗口文字被裁
- [ ] 页眉时钟 / 胶囊等右侧元素按「页眉宽 − 窗口按钮预留宽」限位，空间不足整体左移，避免被窗口按钮区截断
- [ ] 门禁：`dotnet build LG_Production_System.slnx -p:GenerateDocumentationFile=true -p:TreatWarningsAsErrors=true` 0 错 0 警；`pwsh Tools/ui-audit.ps1` 20 项全 PASS
- [ ] 实机验收：真实 exe 在 125% DPI 下按「每窗体原生 + 最小窗口」逐张截图目视（本轮 6 窗体 12 张）；抓图用 `PrintWindow(hWnd, hdc, 2)`，`CopyFromScreen` 会截到上层窗口

## 项目目录重组（分类）注意

- [ ] 只改物理位置，不改命名空间（类型仍为 `LG_Production_System`），避免全项目改引用
- [ ] 窗体 `.resx` 的 `LogicalName` 在 csproj 里显式保留，否则 Designer 资源失效
- [ ] 同步更新静态门禁 / 脚本里的路径查找（改为递归查找或目录映射），以及 README、CODE_STYLE 的目录结构
- [ ] 重组后照样跑编译 + ui-audit 门禁 + 启动实机截图核对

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

## 常用技术栈速查

- 机械结构：CAD 迭代设计、3D 打印、PCB 装配
- 自动化：PLC 梯形图（台达 ASD-B3 / Easy320）
- 上位机：Qt / C++、C# / WinForms
- 工具链：VS Code、CMake、MinGW、GDB、Git、串口调试