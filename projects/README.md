---
type: projects-index
title: 我的项目
description: 项目索引与项目模板；涉及具体项目时按需读
updated: 2026-12-31
---

# 我的项目

## 项目索引

| 项目 | 状态 | 项目档案 | 资料库（`CODE_STYLE.md` / `Docs/`） |
| --- | --- | --- | --- |
| 激光测距拟合平台 | 进行中 | [laser-ranging-platform.md](laser-ranging-platform.md) | — |
| 激光纠偏拟合平台 | 进行中 | [laser-deviation-fitting-platform.md](laser-deviation-fitting-platform.md) | — |
| LMS 纠偏上位机 | 维护中 | [lms-host-app.md](lms-host-app.md) | [lms-host-app/](lms-host-app/README.md)：代码规范 v1.1、设计方案、分析报告、UI 设计规范 |
| 激光器供电板 | 进行中 | [laser-power-board.md](laser-power-board.md) | [laser-power-board/](laser-power-board/README.md)：设计方案与可行性分析、源码、原理图（7 页 A3 + 嘉立创EDA 导出）、教学手册 |
| LG 上位机（LG_Production_System） | 进行中 | [lg-production-system.md](lg-production-system.md) | [lg-production-system/](lg-production-system/README.md)：代码规范 v2.7、UI 设计规范、协议文档、验证记录 |
| 汇川 PLC 轴参数设置上位机（PLC_SetParameter） | 进行中 | [PLC_SetParameter.md](PLC_SetParameter.md) | [PLC_SetParameter/](PLC_SetParameter/README.md)：设计方案、UI 设计规范、验证记录 |
| 深圳电动自行车购置（个人事项） | 进行中 | [ebike-purchase-shenzhen.md](ebike-purchase-shenzhen.md) | [ebike-purchase-shenzhen/](ebike-purchase-shenzhen/README.md)：选购方案与门店尽调分析报告、到店购车沟通手册（Markdown + 4 页 A4 PDF） |

## 资料库分类约定

- 每个项目的资料放在同名文件夹 `projects/<项目>/`：`README.md`（资料索引）+ `CODE_STYLE.md`（如有）+ `Docs/`
- `Docs/` 一级子目录固定 **8 类白名单**（所有项目统一口径，不再新增未登记顶层目录）：
  - `UI设计规范/`：`HTML源稿/`、`规范文档/`、`视觉稿/`（含 UI 可行性分析）
  - `设计方案/`：设计方案、优化方案、总体方案
  - `分析报告/`：电路 / 代码 / 方案可行性分析、统计、评估报告
  - `验证记录/`：专项验证报告与验收截图（验收截图统一放这里，或随 UI 专题放 `UI设计规范/视觉稿/`，**不单建 `验收截图/` 目录**）
  - `协议文档/`：通信协议实测记录
  - `教学手册/`：面向初学者的电路 / 技术逐块讲解手册
  - `源码/`：随方案归档的示例 / 驱动源码（硬件项目常用）
  - `原理图/`：原理图 PDF / PNG / SVG、框图、EDA 工程导出、BOM（硬件项目常用）
- 新资料先归入对应分类目录，再更新该项目的 `README.md` / `Docs/README.md` 与本索引
- 分类判定、文档头、命名与检查清单的完整规则见 [WRITING.md](../WRITING.md)「AI 档案写入规范」

## 写法约定

- **项目档案**（`projects/<项目>.md`）只写「当前状态 / 下一步 / 偏好与约束 / 经验与踩坑 / 已否决方案 / 参考资料 / 反馈记录」（逐版视觉稿等大量历史过程放文末「附录」并标注时点，不与当前约束混写）
- **当前状态** 只写「现在做到哪」；历史里程碑一行带过，不写流水账；若引用工作区 clean / 未提交等 Git 状态，**同行必须写明快照日期**（如「截至 2026-12-31 实测」）
- **状态列统一映射**（门禁强制一致）：frontmatter `status` 只用 `active`（进行中）/ `maintaining`（维护中）/ `paused`（暂停）/ `archived`（已归档）四值；本页索引与 `04-context.md` 表格的「状态」列只写对应中文值（`active`→进行中、`maintaining`→维护中、`paused`→暂停、`archived`→已归档）。项目阶段（如「视觉稿待确认」「联调中」）写进说明列，不占用状态列
- **`description` 写稳定定位**：≤ 80 字，写清「这是什么项目 + 什么时候读」；**禁止写** `工作区 clean`、`未提交`、`HEAD` 等 Git 快照或「未写代码」等快速过期的进度状态
- 只对单个项目成立的经验写「经验与踩坑」；跨项目通用的经验放 [05-knowledge/README.md](../05-knowledge/README.md) 对应分类
- 「已否决方案」记下试过但否决的做法和原因，避免 AI 下次重提
- 改完更新 frontmatter 的 `updated` 日期

## 项目模板（新项目复制这段）

````markdown
---
type: project
title: 项目名称
description: 一句话说明项目定位 + 什么时候该读（≤80 字，不写 clean/未提交/HEAD）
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
