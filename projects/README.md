---
type: projects-index
title: 我的项目
description: 项目索引与项目模板；涉及具体项目时按需读
updated: 2026-12-29
---

# 我的项目

## 项目索引

| 项目 | 状态 | 项目档案 | 资料库（`CODE_STYLE.md` / `Docs/`） |
| --- | --- | --- | --- |
| 激光测距拟合平台 | 进行中 | [laser-ranging-platform.md](laser-ranging-platform.md) | — |
| 激光纠偏拟合平台 | 进行中 | [laser-deviation-fitting-platform.md](laser-deviation-fitting-platform.md) | — |
| LMS 纠偏上位机 | 维护中 | [lms-host-app.md](lms-host-app.md) | [lms-host-app/](lms-host-app/README.md)：代码规范 v1.1、设计方案、分析报告、UI 设计规范 |
| 激光器供电板 | 自研中 | [laser-power-board.md](laser-power-board.md) | [laser-power-board/](laser-power-board/README.md)：设计方案、源码、原理图（7 页 A3 + 嘉立创EDA 导出）、教学手册 |
| LG 上位机（LG_Production_System） | 迭代中 | [lg-production-system.md](lg-production-system.md) | [lg-production-system/](lg-production-system/README.md)：代码规范 v2.7、UI 设计规范、协议文档、验证记录 |
| 汇川 PLC 轴参数设置上位机（PLC_SetParameter） | 方案设计 | [PLC_SetParameter.md](PLC_SetParameter.md) | [PLC_SetParameter/](PLC_SetParameter/README.md)：设计方案、UI 设计规范 |

## 资料库分类约定

- 每个项目的资料放在同名文件夹 `projects/<项目>/`：`README.md`（资料索引）+ `CODE_STYLE.md`（如有）+ `Docs/`
- `Docs/` 按资料类型分目录：
  - `UI设计规范/`：`HTML源稿/`、`规范文档/`、`视觉稿/`
  - `设计方案/`：设计方案、优化方案、总体方案
  - `分析报告/`：可行性分析、统计、评估报告
  - `验证记录/`：专项验证报告与截图
  - `协议文档/`：通信协议实测记录
  - `教学手册/`：面向初学者的电路 / 技术逐块讲解手册
  - 硬件项目：`源码/`、`原理图/`
- 新资料先归入对应分类目录，再更新该项目的 `README.md` / `Docs/README.md` 与本索引
- 分类判定、文档头、命名与检查清单的完整规则见 [WRITING.md](../WRITING.md)「AI 档案写入规范」

## 写法约定

- **项目档案**（`projects/<项目>.md`）只写「当前状态 / 下一步 / 偏好与约束 / 经验与踩坑 / 已否决方案 / 参考资料 / 反馈记录」
- **当前状态** 只写「现在做到哪」；历史里程碑一行带过，不写流水账
- 只对单个项目成立的经验写「经验与踩坑」；跨项目通用的经验放 [05-knowledge/README.md](../05-knowledge/README.md) 对应分类
- 「已否决方案」记下试过但否决的做法和原因，避免 AI 下次重提
- 改完更新 frontmatter 的 `updated` 日期

## 项目模板（新项目复制这段）

````markdown
---
type: project
title: 项目名称
description: 一句话说明这个项目 + 什么时候该读它
status: active | maintaining | paused | archived
updated: YYYY-MM-DD
---

# 项目名称

## 概览

- **项目说明**：
- **我的角色**：
- **技术栈**：
- **仓库 / 目录**：

## 当前状态

- 

## 下一步

- 

## 偏好与约束

- 

## 经验与踩坑

- 

## 已否决方案（不要再提）

- （试过但否决的做法 + 原因；没有就写「暂无」）

## 参考资料

- 

## 反馈记录

- 
````
