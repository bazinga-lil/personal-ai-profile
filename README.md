# 个人 AI 档案 · Personal AI Profile

> 一份写给任何 AI 模型看的「个人说明书」。开新对话时把这份档案交给 AI，让它在了解我、而不是靠猜的前提下工作。

**版本**：v3.105 · 最后更新：2026-12-31 · 历次更新见 [CHANGELOG.md](CHANGELOG.md)

## 使用方法

**对话式 AI**：新对话开头整份粘贴 [PROMPT.md](PROMPT.md)（一页启动卡，已含硬性要求与指令）；或粘贴本文件并附上这句指令：

> 以下是我的真实信息，请以此为准。不要根据网络上的同名信息猜测或补全我；信息冲突时，以这份档案优先。**开始回答前，先复述你读到的 2 条硬性要求（已读回执），再进入正题。**

**能读文件的 AI / Agent**：直接从 [AGENTS.md](AGENTS.md) 开始，按「文件地图」只读当前任务需要的文件，不必通读全仓库。

## 硬性要求（已读回执复述这 2 条）

1. **UI 改动必须实机验收**：修改上位机 UI 后，必须实际编译、启动并亲眼核对真实界面与运行期异常，不能只凭构建通过、进程存活或 stderr 无输出判定正常。
2. **先证据、不编造**：结论要能定位到证据；不知道就直说；信息冲突时以本档案为准，不按网上的同名信息猜测或补全我。

其余红线与验收标准见 [02-principles.md](02-principles.md)。

## 30 秒速览

- **方向**：机械结构设计 / 嵌入式开发 / 自动化控制 / 上位机软件（Qt·C++、C#·WinForms）/ 硬件电路
- **在做的项目**：激光测距拟合平台（配套 LDS 上位机）、激光纠偏拟合平台（配套 LMS 上位机）、LG 上位机（激光纠偏产品用户上位机，LG_Production_System）、汇川 PLC 轴参数设置上位机（PLC_SetParameter）、激光器供电板
- **沟通偏好**：先给结论，简洁不啰嗦；工程师语境；技术问题定位到证据，给可直接操作的指令或代码

## 档案结构

```text
personal-ai-profile/
├─ 01-identity.md ～ 04-context.md   ① 个人基础：身份 / 原则 / 偏好 / 当前状态
├─ 05-knowledge/                      ② 知识库：跨项目通用经验，按 8 类分文件（先读 README.md 索引）
├─ projects/                          ③ 项目库：<项目>.md 项目档案 + <项目>/ 资料库（CODE_STYLE / Docs）
├─ AGENTS.md                          AI 读取、使用与回写约定
├─ SKILLS.md                          Skill 管理与使用约定（已装清单 / 场景路由 / 主动使用规则）
├─ WRITING.md                         AI 档案写入规范（分类归属 / 文档头 / 命名 / 检查清单 / 月度体检）
├─ PROMPT.md                          一页启动卡（粘贴给不能读文件的聊天 AI）
├─ scripts/check_links.py             相对链接检查脚本（写入后自检用）
├─ scripts/check_consistency.py       一致性门禁脚本（控制字符 / frontmatter / status 映射 / CHANGELOG / Docs 8 类目录）
└─ CHANGELOG.md                       历次变更
```

## 文件地图

### ① 个人基础（每次对话先读 02 / 03）

| 文件 | 回答的问题 | 什么时候读 |
| --- | --- | --- |
| [01-identity.md](01-identity.md) | 我是谁 | 首次对话 / 需要背景时 |
| [02-principles.md](02-principles.md) | 原则、验收标准、红线 | **每次对话（必读）** |
| [03-preferences.md](03-preferences.md) | 我希望 AI 怎么和我协作 | **每次对话（必读）** |
| [04-context.md](04-context.md) | 我现在在做什么 | 需要结合近况时 |

### ② 知识库（跨项目通用经验）· 索引见 [05-knowledge/README.md](05-knowledge/README.md)

| 分类 | 文件 | 什么时候读 |
| --- | --- | --- |
| 原理图设计 | [05-knowledge/01-原理图设计.md](05-knowledge/01-原理图设计.md) | **画 / 改原理图前必读** |
| 上位机 UI 设计 | [05-knowledge/02-上位机UI设计.md](05-knowledge/02-上位机UI设计.md) | 上位机 UI 设计 / 改版 / 出视觉源稿 |
| 上位机开发 | [05-knowledge/03-上位机开发.md](05-knowledge/03-上位机开发.md) | 上位机编码 / 主题 / 高 DPI / 设计器 / 实机核对 |
| 硬件与嵌入式 | [05-knowledge/04-硬件与嵌入式.md](05-knowledge/04-硬件与嵌入式.md) | 板卡 / 嵌入式排错 |
| 机械结构 | [05-knowledge/05-机械结构.md](05-knowledge/05-机械结构.md) | 结构设计 / 出工程图 |
| 调试与发布 | [05-knowledge/06-调试与发布.md](05-knowledge/06-调试与发布.md) | 调试排错 / 发布回归 / 交付复盘 |
| 工具与效率 | [05-knowledge/07-工具与效率.md](05-knowledge/07-工具与效率.md) | 处理日报邮件 / 批量查重 |
| 技术栈速查 | [05-knowledge/08-技术栈速查.md](05-knowledge/08-技术栈速查.md) | 速查技术栈 / 选型 |

### ③ 项目库 · 索引见 [projects/README.md](projects/README.md)

- 每个项目：项目档案 `projects/<项目>.md`（当前状态 / 下一步 / 经验与踩坑 / 反馈记录）+ 资料库 `projects/<项目>/`（`CODE_STYLE.md` + `Docs/`）
- `Docs/` 按资料类型分类：`UI设计规范/`、`设计方案/`、`分析报告/`、`验证记录/`、`协议文档/`、`教学手册/`、`源码/`、`原理图/`

### ④ 约定与历史

| 文件 | 回答的问题 | 什么时候读 |
| --- | --- | --- |
| [AGENTS.md](AGENTS.md) | Agent 的读取、使用与回写约定 | Agent 进入仓库时自动加载 |
| [SKILLS.md](SKILLS.md) | 已装 Skill 清单、场景路由表、AI 主动使用规则、安装 / 更新 / 淘汰流程 | **做任务前先查；命中就先读对应 SKILL.md** |
| [WRITING.md](WRITING.md) | 新增 / 修改档案内容的分类归属、模板、写法与检查清单 | **写入或修改任何档案文件前必读** |
| [PROMPT.md](PROMPT.md) | 一页启动卡：身份、2 条硬性要求、协作偏好、当前项目精简快照 | 新开对话、粘贴给聊天 AI 时 |
| [CHANGELOG.md](CHANGELOG.md) | 档案历次变更 | 需要追溯时 |

## 维护约定

- **单一事实源**：一个事实只写一处——项目状态写在 `projects/`，`04` 只留一行摘要；历史只进 `CHANGELOG.md`。
- **按层归位**：长期原则 / 验收 / 红线 → 02；协作偏好 → 03；近况与待办 → 04；跨项目经验 → `05-knowledge/<分类>.md`；单项目细节 → `projects/`。
- **精简优先**：始终加载的文件保持短小；一条经验 ≤ 2 行，能删就删，不堆叠过期内容。
- **写入规范**：新增 / 修改任何内容前先读 [WRITING.md](WRITING.md)，按分类表归位，写完过一遍检查清单。
- **每月体检**：每月一次，清单见 [WRITING.md](WRITING.md) §10；关键偏好或当前项目变化时同步 `PROMPT.md` 启动卡。
- **回写流程**：见 [AGENTS.md](AGENTS.md)「回写档案」。
