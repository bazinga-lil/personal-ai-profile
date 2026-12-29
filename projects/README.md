---
type: projects-index
title: 我的项目
description: 项目索引与项目模板；涉及具体项目时按需读
updated: 2026-12-29
---

# 我的项目

| 项目 | 状态 | 文件 |
| --- | --- | --- |
| 激光测距拟合平台 | 进行中 | [laser-ranging-platform.md](laser-ranging-platform.md) |
| 激光纠偏拟合平台 | 进行中 | [laser-deviation-fitting-platform.md](laser-deviation-fitting-platform.md) |
| LMS 纠偏上位机 | 维护中 | [lms-host-app.md](lms-host-app.md) |
| 激光器供电板 | 自研中 | [laser-power-board.md](laser-power-board.md) |
| LG 上位机（LG_Production_System） | 迭代中 | [lg-production-system.md](lg-production-system.md) |
| 汇川 PLC 轴参数设置上位机（PlcAxisParamTool） | 方案设计 | [plc-axis-param-tool.md](plc-axis-param-tool.md) |

## 项目资料库

- [LG 上位机（LG_Production_System）资料库](lg-production-system/README.md)：代码规范 `CODE_STYLE.md`、UI 设计规范（规范文档 + 视觉稿 + HTML 源稿）、IAP 协议实测结论（2026-12-22 从项目仓库迁入）
- [LMS 上位机（LMS_Production_System）资料库](lms-host-app/README.md)：代码规范 `CODE_STYLE.md`（v1.1）、UI 设计规范（方案 v2.2 + 可行性分析 v2.0 + 现状基线截图 + 全页重设计视觉源稿）

## 写法约定

- **当前状态** 只写「现在做到哪」；历史里程碑一行带过，不写流水账
- 只对单个项目成立的经验写「经验与踩坑」；跨项目通用的经验放 [05-knowledge.md](../05-knowledge.md)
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