# PLC_SetParameter · UI 设计规范

本目录存放「汇川 Easy521 轴参数设置上位机」的 UI 视觉源稿、视觉稿截图与设计规范。所有界面沿用 `LG_Production_System` 的 `StudioTheme` 令牌与组件语言。

## 当前版本（v2.0 重设计，2026-12-29）

| 类型 | 文件 | 说明 |
|---|---|---|
| HTML 源稿 | [轴参数设置界面_视觉稿.html](HTML源稿/轴参数设置界面_视觉稿.html) | 单文件自包含，1514×860；`?state=` 或键盘 ← / → 切换 **31 态**；内置溢出 / 裁切 / 字号 / 弹窗越界自检 |
| 设计规范 | [轴参数设置窗体 UI 设计规范｜PLC_SetParameter.md](规范文档/轴参数设置窗体%20UI%20设计规范｜PLC_SetParameter.md) | v2.0：设计判断、二轮调研取舍、令牌、重设计坐标、31 态状态表、WinForms 落地映射 |
| 视觉稿目录 | `视觉稿/轴参数设置_重设计_20261229/` | 31 张 2× 截图（3028×1720），由 Edge 无头模式渲染 |
| 历史首版 | `视觉稿/轴参数设置_20261229/` | v1.4 / v1.5 首版 10 张，仅作对照，不再更新 |

### 视觉稿索引（31 张，与 `?state=` 一一对应）

| `?state=` | 截图文件 | 说明 |
|---|---|---|
| `ready` | [轴参数设置_已连接.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_已连接.png) | 默认态：链路条 本机 → PLC、10 项已读取、无改动 |
| `notready` | [轴参数设置_已连接未就绪.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_已连接未就绪.png) | 已连接但使能未就绪：该状态块单独转灰，底栏琥珀 |
| `dirty` | [轴参数设置_已修改待保存.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_已修改待保存.png) | 加速度 500.000 → 800.000，行级琥珀 +「待写入」 |
| `confirm` | [轴参数设置_确认写入.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_确认写入.png) | 620×392 居中模态：参数 / 当前值 / 写入值 |
| `success` | [轴参数设置_写入成功.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_写入成功.png) | 回读一致：当前值刷新、行级绿色「已生效」 |
| `unsynced` | [轴参数设置_已写入显示未同步.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_已写入显示未同步.png) | 保存值已写、显示未刷新：琥珀「待重启生效」 |
| `failed` | [轴参数设置_写入失败.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_写入失败.png) | 回读不一致：行级红色边条 + 原因，保留新值可重试 |
| `running` | [轴参数设置_运行中拒绝写入.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_运行中拒绝写入.png) | 520×286「暂时不能写入」模态，背景保持 dirty |
| `offline` | [轴参数设置_无法连接.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_无法连接.png) | 无法连接 192.168.10.10:502；参数全部「未读取」 |
| `ipmismatch` | [轴参数设置_本机IP不在网段.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_本机IP不在网段.png) | 底栏「本机 IP 不在 PLC 网段」+ [设置本机 IP] |
| `apipa` | [轴参数设置_未获取到有效IP.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_未获取到有效IP.png) | 169.254.x.x / 无有效 IPv4 的网段提示变体 |
| `nonic` | [轴参数设置_未检测到有线网卡.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_未检测到有线网卡.png) | N01：未检测到有线网卡 + [重新检测] |
| `unplugged` | [轴参数设置_网线未插好或未上电.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_网线未插好或未上电.png) | N02：网线未插好或 PLC 未上电 + [重新检测] |
| `nic-disabled` | [轴参数设置_有线网卡已禁用.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_有线网卡已禁用.png) | N03：有线网卡已禁用 + [打开网络连接] |
| `conflict` | [轴参数设置_本机地址冲突.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_本机地址冲突.png) | N17：本机地址与网络内设备冲突 + [设置本机 IP] |
| `readfail` | [轴参数设置_读取失败.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_读取失败.png) | 读取重试仍失败：底栏红字「读取失败：加速度」 |
| `resumed` | [轴参数设置_恢复原网络入口.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_恢复原网络入口.png) | N53：上次改过本机 IP，底栏追加 [恢复原网络设置] |
| `restore` | [轴参数设置_恢复原网络确认.png](视觉稿/轴参数设置_重设计_20261229/轴参数设置_恢复原网络确认.png) | 560×416「恢复原网络设置？」确认模态 |
| `net-setup` | [本机网络设置_默认.png](视觉稿/轴参数设置_重设计_20261229/本机网络设置_默认.png) | 780×600「设置本机 IP 地址」模态默认态 |
| `net-multi` | [本机网络设置_多网卡.png](视觉稿/轴参数设置_重设计_20261229/本机网络设置_多网卡.png) | 有线网卡下拉展开：无网关推荐 / 有默认网关提示 |
| `net-error` | [本机网络设置_地址校验.png](视觉稿/轴参数设置_重设计_20261229/本机网络设置_地址校验.png) | 最后一段与 PLC 相同：红框 + 红字拦住 |
| `net-warning` | [本机网络设置_同网段其他网卡.png](视觉稿/轴参数设置_重设计_20261229/本机网络设置_同网段其他网卡.png) | 另一张网卡也在 192.168.10.x 的琥珀告警条 |
| `net-nonadmin` | [本机网络设置_需要管理员权限.png](视觉稿/轴参数设置_重设计_20261229/本机网络设置_需要管理员权限.png) | 表单淡化 + [以管理员身份重启] |
| `net-applying` | [本机网络设置_应用中.png](视觉稿/轴参数设置_重设计_20261229/本机网络设置_应用中.png) | 表单锁定、关闭隐藏、转圈「正在应用…」 |
| `net-success` | [本机网络设置_已连接.png](视觉稿/轴参数设置_重设计_20261229/本机网络设置_已连接.png) | 本机 192.168.10.100 + 绿标「已与 PLC 同网段」+ [完成] |
| `net-failed` | [本机网络设置_设置失败.png](视觉稿/轴参数设置_重设计_20261229/本机网络设置_设置失败.png) | 失败原因 + 下一步；[关闭] [重试] |
| `net-unreachable` | [本机网络设置_本机已设PLC不可达.png](视觉稿/轴参数设置_重设计_20261229/本机网络设置_本机已设PLC不可达.png) | N39：本机已设 192.168.10.100，但 TCP 502 不通；[重试] + 恢复入口 |
| `net-conflict` | [本机网络设置_地址冲突回退.png](视觉稿/轴参数设置_重设计_20261229/本机网络设置_地址冲突回退.png) | N17：冲突后回退原配置，输入自动换 .101 |
| `conn` | [连接设置_默认.png](视觉稿/轴参数设置_重设计_20261229/连接设置_默认.png) | 880×520 工程师连接设置：PLC 连接 + 本机网络摘要 |
| `conn-error` | [连接设置_地址校验.png](视觉稿/轴参数设置_重设计_20261229/连接设置_地址校验.png) | 主机 IP 非法（192.168.10.15a）就地红字拦住 |
| `conn-diag` | [连接设置_诊断展开.png](视觉稿/轴参数设置_重设计_20261229/连接设置_诊断展开.png) | 880×760：地址对照双表 + 最近通讯记录 |

视觉稿由 Edge 无头 + CDP 渲染，`deviceScaleFactor = 2`，输出 3028×1720；每态渲染前先过页内自检（无溢出 / 无裁切 / 字号 ≥ 12px / 模态内元素不越界 / 页脚不遮挡）。

## 设计边界

- 只覆盖方案 v1.6 确认的 **10 项参数**：连接状态 / 使能准备好 / 原点初始化状态（只看轴 1）、设备名称 / 版本号当前显示、零点位置偏移 / 设备名称 / 版本号 / 加速度 / 减速度 5 个可写项。
- 只服务于「连得上」的**本机网络设置**（`ipmismatch / apipa / nonic / unplugged / nic-disabled / conflict` + `net-*` 10 态 + `restore`）：只改本机物理有线网卡的 IPv4（默认 192.168.10.100 / 24），不改 PLC 的 IP，不改 Wi-Fi / 虚拟网卡 / DNS / 防火墙；不改参数范围（方案 §3.8）。
- 主界面不显示寄存器地址、位号、数据类型、字节序、原始报文；**不提供密码入口或密码写入**；寄存器对照与字符串字节序只在工程师用的「连接设置」诊断区出现。
- 不出现轴 1–5 切换控件。
- 全界面信息文字 ≥ 12px，不放装饰性英文（仅保留 `mm`、`IP`、`PLC`、`DHCP`、`Gbps`、版本号等有效内容）。

## 调研结论摘要

重设计前做了二轮调研（高性能 HMI 配色、精密仪器控制台、工程化 UI 令牌），完整来源与取舍见设计规范「网上调研与取舍」、HTML 源稿头部注释：

- **取**：石墨低饱和底 + 单一冷青强调；坏数据绝不冒充实时值（灰化 + 文字）；操作指令有回执（应用中 / 成功 / 失败分态）；读数等宽右对齐成列、凹槽显示、4px 网格；链路条 / 刻度环 / 1px 角括号做克制的仪器感；状态胶囊带图标 + 中文双重编码。
- **舍**：玻璃拟态、霓虹渐变、3D 数字孪生、粒子背景、装饰性英文小字、6–8px 微缩标签、全屏 HUD 框线、概念站式大标题。

主要来源：
- https://plcprogramming.io/blog/hmi-design-best-practices-complete-guide
- https://www.currycontrols.com/controls/scada-hmi/hmi-design/high-performance-hmi/
- https://hmilibrary.com/learn/hmi-color-palette
- https://documents.opto22.com/2061_High_Performance_HMI_white_paper.pdf
- https://sleek.design/pt/templates/calculator-app
- http://raw.githubusercontent.com/Camilo959/nexora-ui/HEAD/DESIGN.md
- https://chrislemke.github.io/website_designs/designs/Sci_Fi_Interface.html
- https://www.nuget.org/packages/IndustrialControls.Avalonia/1.2.0
- https://thelondondesignawards.com/winner-info.php?id=6528
- https://habr.com/en/companies/psm_unlim/articles/1112190/
- https://www.tdl-ia.com/insights/isa-101-hmi-design-philosophy-style-guide-display-hierarchy.html
- https://blog.isa.org/the-high-performance-hmi?hs_amp=true
- https://hmi-project.com/media/pages/projects/sig-cruiser-neo/b4453f94d7-1795162481/hmiproject-sigcruiser-presentation-en.pdf
- https://www.uxmatters.com/mt/archives/2019/05/lessons-on-visualization-from-the-industrial-environment.php
- https://elements.envato.com/learn/ux-ui-design-trends
- https://fuselabcreative.com/ui-ux-design-trends-2026-modern-ui-trends-ux-trends-guide/

## 应用图标（2026-12-29，v1.0 已确认并接入工程）

| 类型 | 文件 | 说明 |
|---|---|---|
| HTML 源稿 | [应用图标_视觉源稿.html](HTML源稿/应用图标_视觉源稿.html) | 单文件自包含（内联 3 档 SVG）；主图 + 全尺寸对照 + 场景模拟 + 规格与导出 + 调研与取舍 |
| 预览板 | [应用图标_预览板.png](视觉稿/应用图标_20261229/应用图标_预览板.png) | 1600×2484 整板截图（Edge 无头 1×，透明底裁切） |
| 图标资源 | `视觉稿/应用图标_20261229/` | `PLC_SetParameter.ico`（10 帧：16 / 20 / 24 / 32 / 40 / 48 / 64 / 96 / 128 / 256；≤64 为 32 位 BMP DIB、≥96 为 PNG）+ 10 张单尺寸 PNG + `SVG源稿/` 完整版 / 中尺寸版 / 小尺寸版 |

- **设计**：页头 36px 品牌标（同心圆 + 四向准星刻度 + 斜向指针 + 中心点）放大重构为 256×256 主图——深色圆角底板 240×240 r55（#152B3D → #0B1722 → #060C12）+ 冷青刻度环 r56×12（#B8FFF8 → #3AE0CF → #169D94）+ 四向准星刻度 + 8 个 30° 副刻度 + 内环 + 45° 指针 + 中心点；三档绘制（≥48 完整版 / 24–40 中尺寸版 / 16–20 小尺寸版），不做整图缩放。
- **调研来源**：Microsoft Learn《Design guidelines for Windows app icons》《Construct your Windows App's Icon》、Win32 UX Guide《Icons (Design basics)》、仪表 / 精测类 App 图标案例（详见源稿说明区与「调研与取舍」节）。
- **状态**：已确认并接入工程（项目提交 `bc8395d`）：`PLC_SetParameter.ico` 已入工程根目录并设 `<ApplicationIcon>`，同一 ICO 以 `EmbeddedResource`（`PLC_SetParameter.AppIcon.ico`）嵌入，`AppIcon` 按 `DeviceDpi` 选帧经 `WM_SETICON` 设 `ThemedWindow` 与 `ModalViewBase` 的大/小图标（不在 OnPaint 重绘）；构建 0 警 0 错、SelfTest 82 项通过，150% DPI 实机核对 `WM_GETICON`（24×24 / 48×48）与任务栏图标（截图归档 `Docs/验收截图/应用图标接入_20261229/`）。

## 状态

- 视觉原稿：v2.0 重设计已完成（2026-12-29，31 态 + 规范 + 31 张 2× 视觉稿）；应用图标 v1.0 已确认并接入工程（2026-12-29，提交 `bc8395d`）。
- 业务代码已落地于工程仓库 `PLC_SetParameter/`（多窗体 + 自绘控件 + Tools）；本目录存放设计规范、视觉源稿与验收资料。