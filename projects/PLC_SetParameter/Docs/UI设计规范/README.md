# PLC_SetParameter · UI 设计规范

本目录存放「汇川 Easy521 轴参数设置上位机」的 UI 视觉源稿、视觉稿截图与设计规范。所有界面沿用 `LG_Production_System` 的 `StudioTheme` 令牌与组件语言。

## 文件索引

| 类型 | 文件 | 说明 |
|---|---|---|
| HTML 源稿 | [轴参数设置界面_视觉稿.html](HTML源稿/轴参数设置界面_视觉稿.html) | 单文件自包含，1514×860；支持 `?state=ready\|dirty\|confirm\|success\|offline` 五种状态 |
| 设计规范 | [轴参数设置窗体 UI 设计规范｜PLC_SetParameter.md](规范文档/轴参数设置窗体%20UI%20设计规范｜PLC_SetParameter.md) | 设计判断、调研取舍、令牌、布局坐标、交互状态、WinForms 落地映射 |
| 视觉稿 · 已连接 | [轴参数设置_已连接.png](视觉稿/轴参数设置_20261229/轴参数设置_已连接.png) | 默认态：10 项已读取，无改动 |
| 视觉稿 · 已修改 | [轴参数设置_已修改待保存.png](视觉稿/轴参数设置_20261229/轴参数设置_已修改待保存.png) | 加速度 500.000 → 800.000，行级琥珀提示 |
| 视觉稿 · 确认写入 | [轴参数设置_确认写入.png](视觉稿/轴参数设置_20261229/轴参数设置_确认写入.png) | 居中模态：参数 / 当前值 / 写入值 |
| 视觉稿 · 写入成功 | [轴参数设置_写入成功.png](视觉稿/轴参数设置_20261229/轴参数设置_写入成功.png) | 回读一致，当前值刷新，行级绿色「已生效」 |
| 视觉稿 · 未连接 | [轴参数设置_未连接.png](视觉稿/轴参数设置_20261229/轴参数设置_未连接.png) | 全部「未读取」，底部提供「重新连接」 |

视觉稿由 Edge 无头模式渲染，`--force-device-scale-factor=2`，2× 输出 3028×1720。

## 设计边界

- 只覆盖方案 v1.3 确认的 **10 项**：连接状态 / 使能准备好 / 原点初始化状态（只看轴 1）、设备名称 / 版本号当前显示、零点位置偏移 / 设备名称 / 版本号 / 加速度 / 减速度 5 个可写项。
- 不显示寄存器地址、位号、数据类型、字节序、原始报文；**不提供密码入口或密码写入**。
- 不出现轴 1–5 切换控件。
- 全界面信息文字 ≥ 12px，不放装饰性英文（仅保留 `mm`、IP、版本号等有效内容）。

## 调研结论摘要

出稿前检索了工业 HMI、SCADA、ISA-101 与 2026 UI 趋势，结论与完整来源见设计规范「网上调研与取舍」一节、HTML 源稿头部注释：

- **取**：深色/石墨低饱和底 + 单一冷青强调；颜色与文字/形状双重编码；统一线性图标；异常时给下一步；克制圆角与微光。
- **舍**：玻璃拟态（数据层对比度不稳）、霓虹渐变、3D 数字孪生、粒子背景、装饰性英文小字、6–8px 微缩标签、概念站式大标题。

主要来源：
- https://thelondondesignawards.com/winner-info.php?id=6528
- https://habr.com/en/companies/psm_unlim/articles/1112190/
- https://www.tdl-ia.com/insights/isa-101-hmi-design-philosophy-style-guide-display-hierarchy.html
- https://blog.isa.org/the-high-performance-hmi?hs_amp=true
- https://hmi-project.com/media/pages/projects/sig-cruiser-neo/b4453f94d7-1795162481/hmiproject-sigcruiser-presentation-en.pdf
- https://elements.envato.com/learn/ux-ui-design-trends
- https://fuselabcreative.com/ui-ux-design-trends-2026-modern-ui-trends-ux-trends-guide/
- https://www.uxmatters.com/mt/archives/2019/05/lessons-on-visualization-from-the-industrial-environment.php

## 状态

- 视觉原稿：已完成（2026-12-29），待用户确认后再进入 WinForms 界面与业务代码阶段。
- 当前仅设计稿，不包含业务代码。