---
type: skills-registry
title: Skill 管理与使用约定
description: 已装 35 个 Skill 的清单、场景路由表、AI 主动使用规则、安装 / 更新 / 淘汰流程与调研来源；做任务前先查本表，命中场景必须先加载对应 Skill
updated: 2026-12-31
---

# Skill 管理与使用约定

> 全文唯一事实源：Skill 清单、安装位置、路由表、安装 / 更新 / 淘汰规则都写在这里，其他文件只放一行摘要 + 链接。
> 已装位置（2026-12-31 实测仅此一份）：`C:\Users\Administrator\Doubao\skills\<name>\SKILL.md`（用户级；workspace `.skills` 为内置 / 插件 Skill 目录，未同步本表外部 Skill）。
> Skill 是一个文件夹：`SKILL.md`（frontmatter + 步骤）+ 可选 `scripts/`、`references/`、`assets/`。

## 1. AI 主动使用规则（每条任务必走）

1. **动手前先过路由表**：接到任务，先在 §3「场景 → Skill 路由表」里找；**命中就 Read 对应 `<name>/SKILL.md` 全文再开始**，不凭记忆仿写、不跳过。
2. **命中必须用；不用要说明**：命中但决定不用（用户说不用、只改一行的琐事）→ 回复里一句话说明为什么不用，不默认跳过。
3. **档案优先**：本档案 02 / 03 与项目 `CODE_STYLE.md` 优先于任何 Skill 模板（如 UI 实机验收、文件头保持原样、LMS 注释规范）；Skill 只补方法，不改用户规矩。
4. **Skill 互引照做**：Skill 正文写 `Call the Skill tool with "X"`、`Call the Skill tool twice, for "X" and "Y"` 或 `Use ... skill` 时，本机没有 Claude 的 `Skill` 工具，等价动作就是立即 `Read C:\Users\Administrator\Doubao\skills\X\SKILL.md` 全文并按其执行（如 `grill-me` → Read `grilling`；`grill-with-docs` → 依次 Read `grilling`、`domain-modeling`）。
5. **同一任务同一 Skill 读一次就够**；不为「显得用过」硬套。
6. **收尾自检**：给最终答复前自问「这次有没有命中路由表却没加载的 Skill」→ 有就补读补做。
7. **内置能力照旧优先**：`doubao-*`、`lark-*`、`pdf` / `word` / `sheet` / `ppt`、`easyeda-cli` 等照常用；本表外部 Skill 是方法论补充。

**触发词速记（出现任一就查表）**：方案 / 需求 / 规格 / 写代码 / 改代码 / 调试 / 报错 / 测试失败 / 审查 / 重构 / 简化 / 架构 / 决策记录 / UI 视觉稿 / 设计系统 / 写文档 / 报告 / 去 AI 味 / 出图 / 流程图 / 架构图 / 交接 / 调研 / 原型 / 复盘 / 术语 / 写 Skill。

## 2. 先读后做

- 读取路径：`C:\Users\Administrator\Doubao\skills\<name>\SKILL.md`。
- Skill 里写 `references/…`、`scripts/…` 等相对路径时，相对 Skill 自己的文件夹解析。
- 脚本类（如 `ui-ux-pro-max` 的 `scripts/search.py`）用 `python` 跑（本机 Python 3.13 可用）。
- 部分 Skill 带 Claude Code 专有 frontmatter（`disable-model-invocation`、`allowed-tools` 等）：本机没有那套钩子，按 SKILL.md 正文步骤照做即可。

## 3. 场景 → Skill 路由表

| 触发场景（命中就加载） | Skill | 一句话 |
| --- | --- | --- |
| 新功能 / 改需求前，先把方案问清问穿 | `grill-me` | 逐分支拷问计划或设计（正文调 `grilling`，先 Read 它） |
| 拷问方案，同时统一术语口径并沉淀 GLOSSARY / ADR | `grill-with-docs` | 正文是调 `grilling` + `domain-modeling`，两个都 Read 后执行；产出按 03 归档到档案项目目录，不在仓库根新建 |
| 单独要求多轮追问、压力测试一个想法 / 决策 | `grilling` | 按设计树分轮问当前可决策项、每问附推荐答案（`grill-me` / `grill-with-docs` 内部引擎） |
| 把当前对话落成规格 | `to-spec` | 对话整理成 spec |
| 从零做新东西 / 大改前 | `brainstorming` | 先头脑风暴定方案再动手 |
| 写规格（PRD / 验收标准 / 范围） | `spec-driven-development` | 目标、结构、代码风格、测试写清楚 |
| 多步任务开工前做计划 | `writing-plans` | spec 拆成可验证的小步计划 |
| 一次只推一小步、每步可验证 | `incremental-implementation` | 薄切片：实现 → 验证 → 提交 |
| 写 / 改代码、修 bug 要测试先行 | `test-driven-development` | 红-绿-重构 |
| 遇 bug、测试失败、行为异常 | `systematic-debugging` | 先诊断根因再提修复（四阶段） |
| 难 bug / 性能回归，反复修不好 | `diagnosing-bugs` | 先建可复现的反馈环，再二分定位 |
| 说「改完 / 修好 / 通过」之前 | `verification-before-completion` | 必须真的跑过验证才能说完成 |
| 非平凡决策想被挑战一遍 | `doubt-driven-development` | 新上下文对抗式复审 |
| 依赖官方文档 / 版本行为下结论 | `source-driven-development` | 以一手来源为准并引用 |
| 代码审查 / 提 PR 前 | `code-review` | 标准 + 规格两轴审 diff |
| 请人（子 agent）审自己的改动 | `requesting-code-review` | 按清单发起审查 |
| 重构、去重、可读性优化 | `code-simplification` | 不改行为地简化 |
| 想删代码 / 防过度设计 | `ponytail` | 最懒资深开发：最小改动 |
| 模块划分 / 接口设计 | `codebase-design` | 深模块词汇表与设计法 |
| 架构决策 / 写 ADR | `documentation-and-adrs` | 决策记录 + 文档防漂移 |
| 讨论 / 统一项目术语与概念边界，写或改 GLOSSARY / ADR | `domain-modeling` | 挑冲突与模糊词、对照代码验证；GLOSSARY/ADR 放档案对应项目目录（或用户指定处），不进仓库根 |
| 写技术方案前查一手资料 | `research` | 高可信来源调研并落 Markdown |
| 验证一个设计行不行 | `prototype` | 一次性原型回答一个问题 |
| 跨会话 / 上下文快满，交接 | `handoff` | 压缩成交接文档 |
| 长任务，中断或 /clear 后要续 | `planning-with-files` | task_plan.md / findings.md 落盘 |
| 写 AGENTS.md 等给 AI 看的文档 | `writing-for-agents` | 给 agent 的文档怎么写 |
| 一段编码 / 改稿会话结束，复盘 AI 环境与规则、去空话 | `retro` | 按严重度只给改进建议不擅改；规则归口到现有 03 / AGENTS / CODE_STYLE，不新建 CODING_STANDARDS.md |
| 新建 / 改 Skill | `writing-skills`、`skill-creator` | 流程派 / 官方脚手架 + 评测 |
| 写代码、审代码的行为准则 | `karpathy-guidelines` | 少假设、少膨胀、少顺手改 |
| 破坏性命令（删除 / 覆盖 / 批量改） | `careful` | 先拦危险命令 |
| 上位机 UI 视觉稿、设计系统、配色排版 | `ui-ux-pro-max` | 设计规则库、样式库、设计系统生成 |
| UI critique / audit / polish | `impeccable` | 设计词汇：打磨、批评、审计、防 AI 味 |
| 述职 / 总结 / 对外文字去 AI 味 | `humanizer` | 改文风不改事实 |
| 方案 / 流程 / 架构出图 | `archify` | 想法 / 方案 / 代码 → 交互图或一页答案 |

## 4. 已安装清单（35 个）

| 分组 | Skill（目录名 = frontmatter name） | 来源仓库（短 commit）· 星 |
| --- | --- | --- |
| 工程方法论 · Superpowers | `brainstorming` `writing-plans` `systematic-debugging` `verification-before-completion` `requesting-code-review` `test-driven-development` `writing-skills` | obra/superpowers（522986d）· 34.6 万 |
| 工程方法论 · Matt Pocock（13 个） | `grill-me` `grill-with-docs` `grilling` `domain-modeling` `retro` `to-spec` `diagnosing-bugs` `code-review` `research` `prototype` `handoff` `codebase-design` `writing-for-agents` | mattpocock/skills（558baad）· 36.3 万 |
| 工程方法论 · Addy Osmani | `spec-driven-development` `doubt-driven-development` `source-driven-development` `code-simplification` `documentation-and-adrs` `incremental-implementation` | addyosmani/agent-skills（abeb209）· 12.8 万 |
| 行为准则 | `karpathy-guidelines` | multica-ai/andrej-karpathy-skills（2c60614）· 24.4 万 |
| 反过度设计 | `ponytail` | DietrichGebert/ponytail（c018488）· 22.3 万 |
| 危险命令护栏 | `careful` | garrytan/gstack（1a7fd64）· 14.7 万 |
| UI 设计 | `ui-ux-pro-max` | nextlevelbuilder/ui-ux-pro-max-skill（c5bf3c9）· 17.7 万 |
| UI 设计 | `impeccable` | pbakaus/impeccable（98b3a9d）· 13.4 万 |
| 写作 | `humanizer` | blader/humanizer（4440bf2）· 8.6 万 |
| 图表 | `archify` | tt-a1i/archify（4e9bcf3）· 11.6 万 |
| 自建 Skill | `skill-creator` | anthropics/skills（719bc4d）· 21.4 万 |
| 长任务计划 | `planning-with-files` | OthmanAdi/planning-with-files（04f1cc3）· 2.9 万 |

**看过未装 / 已淘汰（用户需要时才按 §6 装，不主动推荐安装）**：Nutlope/hallmark、Leonxlnx/taste-skill（114 MB 太重）、Graphify-Labs/graphify、anthropics/skills 的 docx / pdf / pptx / xlsx（与内置 `pdf` / `word` / `sheet` / `ppt` 重复）、superpowers 其余（dispatching-parallel-agents 等）、gstack 其余（review / ship / freeze 等）、ponytail 其余子技能、archify-pr、planning-with-files 多语言版；zhinkgit/embeddedskills 嵌入式工具链 11 个（`keil` `gcc` `eide` `jlink` `openocd` `probe-rs` `serial` `can` `net` `terminal` `workflow`，commit `1f3566d`，2026-12-31 用户反馈目前用不到已移回收站淘汰）；社区热榜核查后明确不推荐（2026-12-31，不主动推荐）：`caveman`（JetBrains 实测仅省 8.5% token、电报腔伤可读性、完整 CLI 带代理遥测）、`frontend-design` / `taste-skill` / `hallmark`（偏 Web 网页审美，与已装 `ui-ux-pro-max`+`impeccable` 及 WinForms LG 规范重复）、`webapp-testing`（内置 `playwright-browser-automation` 已覆盖）、`last30days` 原版（需 API key / X 或浏览器 cookie）、`to-tickets` / `triage` / `wayfinder`（绑 GitHub Issues 工单流）、Superpowers `executing-plans` / `subagent-driven-development`（绑 git worktree + bash 脚本，Windows 豆包水土不服，执行计划用 `incremental-implementation` 接棒），以及来路不明的 `security-audit`（skills.sh 投毒重灾区，JFrog 2026-12-21 披露）。

## 5. 更新与淘汰

- **更新**：按 §4 的短 commit 回原仓库拉新版 → 覆盖已装目录 → 改 §4 的 commit 与日期 → CHANGELOG 记一行。
- **淘汰**：连续两个项目没用到 / 被更好的取代 / 上游停更 / 用户反馈当前用不到 → 删已装目录（走回收站，不永久删除）+ 删 §3 / §4 对应行（来源记入「看过未装 / 已淘汰」备查）→ CHANGELOG 记一行。
- 任何增删改后：改本文件 `updated`，CHANGELOG 加一行，根 README 版本 +1。

## 6. 再装一个新的（步骤）

1. **搜**：GitHub 搜 repo 或 `npx skills find <关键词>` → 看星数、最近 push、SKILL.md 质量；**只从官方 / 知名作者原仓库装**，警惕同名仿冒（不装 `surge.sh` 或陌生 `*-kit` 仓库的同名热门包，JFrog 2026-12-21 披露此类包含 Windows 偷密码木马；装前核查无可疑 `.exe` 或混淆载荷脚本）。
2. **取**：`git clone --depth 1 <repo>` 到临时目录（若 `github.com` 直连超时，改用 `api.github.com/repos/<owner>/<repo>/contents/<path>?ref=<sha>` 带 `Accept: application/vnd.github.raw` 逐文件拉取）→ 找含 `SKILL.md` 的技能文件夹（目录名 = frontmatter `name`，只含小写字母 / 数字 / 连字符，附属格式模板 / references 一起拷全）。
3. **装**：整目录复制到 `C:\Users\Administrator\Doubao\skills\<name>\`（不含 `.git`），临时目录用完清理（走回收站）。
4. **登记**：§3 路由表加一行（写清内部互引 Skill 与档案优先落盘约束）+ §4 清单加一行（来源 repo、短 commit、日期）+ 必要时补 §1 触发词速记，确保 AI 需要时能按场景查到并调用。
5. **自检**：`SKILL.md` 直接在目录下、frontmatter `name` 与目录名一致且有 `description`、内部相对链接文件齐全；跑 `python scripts/check_links.py .` 0 断链。

## 7. 调研：别人怎么管 Skill（2026-12-31）

| 来源 | 核心做法 | 本档案采纳 |
| --- | --- | --- |
| Anthropic《Lessons from building Claude Code: How we use skills》(2026-06) <https://claude.com/blog/lessons-from-building-claude-code-how-we-use-skills> | skills 分 9 类、最好干净落一类；别写模型默认就会的；gotchas 是最高信号；用文件夹做渐进披露（SKILL.md 当 hub 指子文件）；description 写给模型看、写触发词；每个 checked-in skill 都占一点上下文，规模大用插件市场按需装；靠钩子统计发现 under-triggering | §1 主动使用规则、§3 路由表、§4 只装用得上的、§5 淘汰 |
| Anthropic《Skill authoring best practices》 <https://docs.anthropic.com/en/docs/agents-and-tools/agent-skills/best-practices> | name ≤ 64 字符小写连字符；description ≤ 1024 字符、第三人称写清「做什么 + 什么时候用」；SKILL.md 正文 < 500 行，细节放 references 一层深、>100 行加目录；确定性操作给脚本 | §6 安装自检；自建 Skill 按它写 |
| Claude Code Skills 文档 <https://code.claude.com/docs/en/skills> | 个人级 `~/.claude/skills/<name>/SKILL.md`、项目级 `.claude/skills/`、插件；同名优先级 enterprise > personal > project；`/skills` 看清单、`skillOverrides`（on / name-only / user-invocable-only / off）、`disable-model-invocation: true` 只许手动调；改文件即生效；删除 = 删目录 | 个人级两份安装；「装多占上下文、要能关能删」→ §4 精简、§5 淘汰；§1 规则 2 |
| vercel-labs/skills CLI <https://github.com/vercel-labs/skills> | `npx skills add / find / list / check / update / remove / init`；`skills-lock.json` 记 commit + 内容 hash，`skills install` 可复现安装 | §5 用短 commit 记版本；§6 用 find 搜 |
| Agent Skills 开放标准 <https://agentskills.io/>（Claude Code 文档引用） | `SKILL.md` + 可选 scripts / references / assets 的文件夹结构，跨工具通用 | 本表安装形态 `skills/<name>/SKILL.md` |
