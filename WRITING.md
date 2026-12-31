---
type: writing-guide
title: AI 档案写入规范
description: 往个人 AI 档案写入或修改内容的统一规范：分类归属、写入流程、文档头模板、命名、写法、版本提交与检查清单；任何 AI / 人新增或修改内容前必读
updated: 2026-12-31
---

# AI 档案写入规范

> 适用：所有往 `personal-ai-profile` 写入 / 修改 / 移动 / 删除内容的人或 AI。
> 目标：每条内容一次归位、只写一处、能被 AI 快速找到并照着做。与 [AGENTS.md](AGENTS.md) 的关系：AGENTS.md 管「怎么读、怎么回写」，本文件管「写什么、放哪里、写成什么样」。

## 0. 三条底线

1. **单一事实源**：同一事实只写一处；其他地方只放一行摘要 + 相对链接。
2. **先查重、再归位、后写入**：动手前先全文搜关键词；已有同一事实就改源头那一处，不新建第二份。
3. **写结论 + 证据，不写空话**：写能直接照着做的内容和依据；模型默认就会做的事（「认真检查」「写干净代码」）不写——删掉它行为不变，就是废句。

## 1. 写入流程（每次 5 步）

1. **查重**：搜关键词（项目名 / 函数名 / 规则原文），已有记录改源头；确实没有才新增。
2. **判层归位**：按 §2 分类表决定唯一落点；拿不准看 §2.4 决策树。
3. **写内容**：按 §4 文档头、§5 写法、§6 命名落笔。
4. **联动更新**（同一次提交内完成）：
   - 分类索引：新增 / 移动 / 改入口时，同步 `05-knowledge/README.md`、`projects/README.md`、项目 `README.md` 或 `Docs/README.md`
   - 文件 frontmatter 的 `updated` 改为当天
   - 根 [README.md](README.md) 版本号 +1（如 v3.71 → v3.72）
   - [CHANGELOG.md](CHANGELOG.md) 表格顶部加一行：`| YYYY-MM-DD | vX.Y | 一句话说明 |`
5. **自检与提交**：按 §8 清单逐项过；`python scripts/check_links.py .`（0 断链）与 `python scripts/check_consistency.py .`（0 问题）都必须通过；逐文件 `git add -- <明确路径>`（严禁 `git add -A` / `git add .`），`git diff --cached --name-only` 核对暂存区不含并行会话未提交现场或未确认二进制后再 commit。

## 2. 分类归属表（唯一落点）

### 2.1 个人基础 / 规则 / 经验

| 内容类型 | 写到哪 | 判定问句 |
| --- | --- | --- |
| 身份、职业背景、长期方向 | [01-identity.md](01-identity.md) | 我是谁？ |
| 长期原则、验收标准、红线 | [02-principles.md](02-principles.md) | 每次都要守的底线 / 判断标准？ |
| 协作偏好、回答风格、技术口径、UI 审美、文档归档习惯 | [03-preferences.md](03-preferences.md) | 我希望 AI 怎么和我协作？ |
| 近况、当前重点、待办 | [04-context.md](04-context.md) | 最近在做什么？（只留一行摘要） |
| 跨项目通用的经验 / 规范 / 检查清单 | `05-knowledge/<分类>.md`（§2.2） | 换个项目还用得上吗？是 |
| Skill 清单、场景路由、安装 / 更新 / 淘汰规则 | [SKILLS.md](SKILLS.md) | 是 Skill 装什么、什么时候用的约定吗？ |
| 单个项目的状态 / 下一步 / 经验 / 已否决方案 / 反馈 | [projects/README.md](projects/README.md) 索引的 `projects/<项目>.md` | 只对这个项目成立吗？是 |
| 单个项目的代码规范 | `projects/<项目>/CODE_STYLE.md` | 有独立版本号与门禁的规范 |
| 单个项目的方案 / 报告 / 规范 / 验证 / 协议 / 源码 / 原理图 | `projects/<项目>/Docs/<类型>/`（§2.3） | 是一份文档或资料文件吗？是 |
| 历次变更记录 | [CHANGELOG.md](CHANGELOG.md) | 什么时候改了什么？ |

### 2.2 知识库 8 个分类（`05-knowledge/`）

| # | 文件 | 收录什么 | 典型触发词 |
| --- | --- | --- | --- |
| 01 | 01-原理图设计.md | 画 / 改原理图的必读规范、提示词模板、实测坑 | 原理图、嘉立创EDA、ERC、网表 |
| 02 | 02-上位机UI设计.md | UI 结构检查清单、文字排版规范、同风格复刻、HTML 视觉源稿核对 | UI 设计、改版、视觉稿、排版 |
| 03 | 03-上位机开发.md | WinForms / Qt 主题、QSS、自绘控件、高 DPI、VS 设计器、实机核对 | 上位机编码、主题、DPI、设计器 |
| 04 | 04-硬件与嵌入式.md | 板卡、嵌入式排错实例 | 硬件、STM32、电源、排错 |
| 05 | 05-机械结构.md | 机械 CAD 设计检查表 | 结构、外壳、工程图 |
| 06 | 06-调试与发布.md | 调试套路、发布回归、交付检查清单 | 调试、发布、回归、交付 |
| 07 | 07-工具与效率.md | 工具 / 批处理 / 日报邮件去重 | 脚本、批量、日报、邮件 |
| 08 | 08-技术栈速查.md | 技术栈速查与选型 | 选型、速查 |

- **新建分类**：新建 `05-knowledge/<两位序号>-<分类名>.md`，同步 `05-knowledge/README.md` 导航表、根 README 文件地图、`updated` 与 CHANGELOG。
- **边界**：只对单个项目成立 → 不进知识库，写 `projects/<项目>.md`「经验与踩坑」；反复验证且每次都用得上的跨项目经验 → 升级进 `02-principles.md`。

### 2.3 项目资料库 `projects/<项目>/Docs/` 分类

| 目录 | 放什么 | 典型文件 |
| --- | --- | --- |
| UI设计规范/ | HTML 视觉源稿、UI 设计规范 / 方案、UI 可行性分析、视觉稿（内分 `HTML源稿/`、`规范文档/`、`视觉稿/`） | `HTML源稿/xxx界面重设计.html`、`视觉稿/<专题>_YYYYMMDD/xxx.png` |
| 设计方案/ | 设计方案、优化方案、总体方案 | `xxx设计方案_YYYYMMDD.md` |
| 分析报告/ | 可行性分析、统计、评估报告 | `xxx可行性分析_YYYYMMDD.md` |
| 验证记录/ | 专项验证报告与配套截图 | `YYYY-MM-DD_<主题>验证.md` + 截图目录 |
| 协议文档/ | 通信协议实测记录 | `xxx协议实测.md` |
| 教学手册/ | 面向初学者的电路 / 技术逐块讲解手册 | `xxx电路教学手册_YYYYMMDD.md` |
| 源码/ | 随方案归档的示例 / 驱动源码 | `laser_drv.c`、`laser_drv.h` |
| 原理图/ | 原理图 PDF / PNG、框图、EDA 工程导出、BOM | `Sch_P1_xxx.png`、`<EDA导出目录>/` |

- **白名单边界（门禁强制）**：`projects/<项目>/Docs/` 一级子目录固定为上表 **8 类**（与 [projects/README.md](projects/README.md)「资料库分类约定」完全一致），不得另建 `验收截图/` 等第 9 类目录，也不散放在 `Docs/` 根下。验收截图 / 联调截图统一归 `验证记录/`（或随 UI 专题放 `UI设计规范/视觉稿/`）。确有全新资料类型必须新增一级目录时，须先获用户确认，并同步修改本表、`projects/README.md`、`scripts/check_consistency.py` 白名单。
- **索引**：项目 `README.md` 列出资料入口；`Docs/README.md` 维护本目录树与文档索引。

### 2.4 决策树（拿不准按这个走）

```text
这条内容是什么？
├─ 密码 / 证件 / 财务 / 住址 / 他人信息 ──────────────→ 不写（红线）
├─ 一次性任务指令 / 临时上下文（今天用哪个文件、帮我写封邮件）→ 不写
├─ 什么时候改了什么 ───────────────────────────────→ CHANGELOG.md 顶部一行
├─ 长期原则 / 验收 / 红线 ─────────────────────────→ 02-principles.md
├─ 协作偏好 / 回答风格 / UI 审美 / 归档习惯 ────────→ 03-preferences.md
├─ 最近在做什么 / 待办 ───────────────────────────→ 04-context.md（一行）
├─ 只对单个项目成立的状态 / 经验 / 反馈 ────────────→ projects/<项目>.md
│   ├─ 代码规范 ────────────────────────────────→ projects/<项目>/CODE_STYLE.md
│   └─ 一份文档 / 资料文件 ─────────────────────→ projects/<项目>/Docs/<类型>/
└─ 换个项目还用得上的经验 / 规范 ──────────────────→ 05-knowledge/<分类>.md
```

## 3. 什么值得写、什么不写

**写入触发（出现任一即写）**

- 用户提出新要求、规则、纠正、反馈，或说「记住」
- 同一个坑 / 同一条纠正出现第二次
- 每次都要重新交代的背景或约束
- 项目状态、方案、验证结论发生实质变化

**不写**

- 模型默认就会做的事（「写干净的代码」「认真检查」）
- 一次性指令、临时上下文、未确认的猜测
- 能从代码 / 文件 / Git 历史直接查到的事实（给路径或链接即可）
- 过期计划、已失效路径（按 §7 清理）

**升级 / 降级**：项目档案经验 → 反复验证且跨项目 → `05-knowledge/<分类>.md` → 每次必守 → `02-principles.md`；过期内容删除或压成一行历史。

## 4. 文档头与模板

所有 `.md` 新建文件顶部写 YAML frontmatter，修改旧文件只更新 `updated`：

```yaml
---
type: project                 # 文档类型：identity / principles / preferences / context / knowledge / knowledge-index / project / projects-index / design / report / writing-guide ...
title: 一句话标题
description: 一句话说明「这是什么 + 什么时候该读它」（含触发词）
status: active                # 仅项目档案：active / maintaining / paused / archived
updated: YYYY-MM-DD
---
```

- `description` 是 AI 判断「要不要打开这个文件」的依据：具体、含场景触发词，**≤ 80 字且写稳定事实**（门禁检查；不写 `工作区 clean` / `未提交` / `HEAD` 等易漂移快照词，也不写「未写代码」这类随进度失效的状态）。
- 日期一律 ISO 8601 `YYYY-MM-DD`（门禁校验合法日期），不写 `12/29/26`。
- **`status` 与索引中文状态映射**（门禁强制一致）：frontmatter `status` 只用四值：`active`（进行中）/ `maintaining`（维护中）/ `paused`（暂停）/ `archived`（已归档）；`projects/README.md` 与 `04-context.md` 项目表「状态」列只写对应中文值（`active`→进行中、`maintaining`→维护中、`paused`→暂停、`archived`→已归档），项目具体阶段写进说明列。
- 项目档案模板见 [projects/README.md](projects/README.md)「项目模板」。
- 知识库分类文件：`type: knowledge`，正文按 `##` 一节一条经验，节标题即检索关键词。
- `Docs/` 下没有 frontmatter 的方案 / 报告：标题下补元信息表（文档性质 / 编制日期 / 对象仓库 / 代码基线），格式参照现有方案文档。

## 5. 写法规范

- **一条一事**：一条经验 ≤ 2 行；先给结论（怎么做 / 不要怎么做），再给证据（文件:行号、命令输出、实测数据、日期）。
- **可验证**：写成具体动作和数值（「字号最小 12px」而不是「字号合适」）。
- **当前状态不写流水账、不带无日期漂移状态**：只写「现在做到哪」；历史里程碑一行带过，变更记 CHANGELOG，逐版改稿过程移文末附录或「反馈记录」并标注时点。若写 `工作区 clean / 未提交`，同行必须带「截至 YYYY-MM-DD」快照日期（门禁检查）。已被后续版本推翻的旧约束必须明确标「已废止」，不与当前有效约束并列。
- **已否决方案**：写「做法 + 否决原因」，避免 AI 下次再提。
- **用词统一**：项目名、产品名按用户口径（如「激光测距拟合平台」「激光纠偏拟合平台」不合并）；正文中文，技术术语保留英文。
- **链接**：一律仓库内相对路径；链接文字写描述性标题（如 `[AI 画原理图规范](05-knowledge/01-原理图设计.md)`），不写「点击这里」；外链给完整 URL。
- **图片**：必须写 alt 文本；截图 / 原理图不得含密码、序列号等敏感信息。
- **未证实不写死**：推测标「待核实」并写清验证方法；不编造数据、行号或来源。

## 6. 命名规范

| 对象 | 规则 | 示例 |
| --- | --- | --- |
| 根文件 | 个人基础带序号前缀；约定 / 索引类用大写英文名 | `01-identity.md`、`AGENTS.md`、`README.md`、`WRITING.md`、`CHANGELOG.md` |
| 知识库分类 | 两位序号 + 中文分类名 | `05-knowledge/03-上位机开发.md` |
| 项目档案 | `projects/<项目>.md`（与项目仓库名或既有约定一致） | `projects/lms-host-app.md`、`projects/PLC_SetParameter.md` |
| 项目资料库 | `projects/<项目>/README.md`、`CODE_STYLE.md`、`Docs/` | `projects/PLC_SetParameter/Docs/README.md` |
| 方案 / 报告 | `<主题>_<YYYYMMDD>.md` | `代码检查修复与维护总体方案_20261226.md` |
| 验证记录 | `YYYY-MM-DD_<主题>.md` + 截图目录 | `2026-12-28_150DPI设计器与运行期适配验证.md` |
| UI 视觉稿 | `视觉稿/<专题>_<YYYYMMDD>/<画面名>.png` | `轴参数设置_重设计_20261229/...` |
| HTML 源稿 | `<页面>界面重设计.html` | `设备信息界面重设计.html` |
| 目录 / 文件 | 不用空格；中文或英文与所在目录既有风格一致；改名必须同步全仓引用 | — |

## 7. 维护与清理

- 每次写入先做「删掉它，AI 的行为会不同吗？」自测：不会 → 不写或删掉。
- 过期的状态、路径、已结束的待办：删；有历史价值的压成项目档案「历史」一行或记入 CHANGELOG。
- 同一事实散落两处：保留源头较新的一处，另一处改成一行摘要 + 链接。
- 移动 / 重命名文件：同一次提交里改完全部相对链接，并跑链接检查。

## 8. 写入检查清单（提交前逐项过）

- [ ] 已全文查重，没有第二份重复事实
- [ ] 按 §2 归位到唯一分类（知识库 8 类 / 项目 Docs 固定 8 类白名单，截图归 `验证记录/`）
- [ ] frontmatter 完整，`updated` 为当天
- [ ] 分类索引已同步（新增 / 移动 / 改入口时）
- [ ] 根 README 版本号 +1，CHANGELOG 顶部加一行
- [ ] 链接检查 0 断链：`python scripts/check_links.py .`
- [ ] 一致性门禁 0 问题：`python scripts/check_consistency.py .`（控制字符 / frontmatter / status 映射 / CHANGELOG / Docs 白名单 / 过时结论）
- [ ] 无敏感信息、无 no-op 空话、无未证实结论
- [ ] 提交信息 `vX.Y: 一句话说明`（版本号提交前先 `git log -1` 核对未被并行会话占用）；逐文件 `git add -- <明确路径>`（**严禁 `git add -A` / `git add .`**），提交前 `git diff --cached --name-only` 核对只含本次改动（不把并行会话未提交现场、用户未确认的原理图二进制或 `Publish/` 大产物提交进去）

## 9. 调研结论与来源（2026-12-29）

| 来源 | 核心做法 | 本档案怎么用 |
| --- | --- | --- |
| Diátaxis 文档框架 <https://diataxis.fr/> | 按读者需求把文档分为 tutorial / how-to / reference / explanation，一页只服务一类 | `Docs/` 按资料类型分目录；知识库按「规范 / 检查清单 / 速查」分文件，不混写 |
| AGENTS.md 开放约定 <https://agents.md/> | 仓库根部的 agent 入口文件，写操作约定、边界与验证步骤 | 根 `AGENTS.md` 管读取与回写入口，本文件由它引用 |
| Claude Code 记忆文档 <https://code.claude.com/docs/en/memory> | 常驻文件保持短小（目标 < 200 行），过长降低遵守度；指令具体可验证；细节放主题文件按需读；定期清理冲突指令 | 根文件短小；知识库拆 8 类按索引读；一条经验 ≤ 2 行；§3 取舍、§7 清理 |
| Claude Code 最佳实践 <https://docs.anthropic.com/en/docs/claude-code/best-practices> | 每行问「删掉它 Claude 会犯错吗」；只留命令 / 偏好 / 坑这类无法从代码推断的信息 | §3 的 no-op 自测；不抄代码里能查到的事实 |
| llms.txt <https://llmstxt.org/> | 用小的 Markdown 索引（H1 + 一句话摘要 + H2 链接清单）指向详细内容 | README 与各级 README 即索引入口；以后需要时可在根目录按此格式补 `llms.txt` |
| MADR / ADR <https://adr.github.io/madr/> | 决策记录写清背景、被否决选项、决定与后果；已接受记录不改写，用新记录替代 | 项目档案「已否决方案」记做法与原因；方案文档保留取舍与基线 |
| Keep a Changelog <https://keepachangelog.com/> | 最新在前、ISO 日期、一行一条写给人看的变更说明 | `CHANGELOG.md` 表格式版本行、日期 `YYYY-MM-DD` |
| PARA / Johnny.Decimal <https://fortelabs.com/blog/para/> | 按行动 / 资料 / 归档分层；数字编号稳定定位 | 四块结构（个人基础 / 知识库 01–08 / 项目库 / 约定与历史） |
| 文档 metadata 实践（Microsoft Learn）<https://learn.microsoft.com/en-us/contribute/content/metadata> | `title` + `description`（决定检索与是否被打开）+ 日期字段 | frontmatter 的 `description` 写「是什么 + 什么时候读」 |
| Google 开发者文档风格指南 <https://developers.google.com/style/highlights> | 主动语态、编号步骤、描述性链接文字、明确日期格式、图片 alt | §5 写法、§6 命名、图片 alt |
| docs-as-code（Write the Docs）<https://www.writethedocs.org/> | 文档与代码同仓同评审；用链接检查 / linter 守门 | 同仓库提交；`scripts/check_links.py` 断链门禁 + `scripts/check_consistency.py` 一致性门禁 |

**裁剪掉的部分**（个人档案不适用）：完整 ADR 长模板（用一行「已否决方案」代替）、SemVer 的 MAJOR/MINOR/PATCH 规则（个人档案用 `vX.Y` 递增）、Vale / markdownlint 重工具链（规模小，先用链接检查 + 清单）。

## 10. 月度体检清单（每月 1 次，约 10 分钟）

由每月的「AI 档案体检」提醒触发，逐项做：

1. 跑 `python scripts/check_links.py .` 和 `python scripts/check_consistency.py .`，确认 0 断链、0 一致性问题
2. 版本一致：根 README 顶部版本号 = CHANGELOG 最顶行版本；本轮改过的文件都已更新 `updated`
3. 清理过期：删掉 04 里已完成的待办 / 过时状态；项目档案「当前状态 / 下一步」与最新代码、提交对一遍；失效的「已否决方案」标掉
4. 查重与精简：02 / 03 / 05-knowledge 里同一事实只留一处；每条问「删掉它行为会不同吗」，不会就删
5. 同步启动卡：02 / 03 / 04 有关键变化时，更新 [PROMPT.md](PROMPT.md)「一页启动卡」
6. 抽检回归：换新对话 / 新模型问 5–10 个固定问题（2 条硬性要求、UI 验收、代码规范、各项目当前状态），答偏就改档案措辞
7. 产出 3 类结论：通过项 / 已当场修改项（按 §1 流程升版本提交）/ 需要用户确认的取舍