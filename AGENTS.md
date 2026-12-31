# AGENTS.md · 给 AI / Agent 的档案读取与回写约定

本仓库是 @bazinga-lil 的「个人 AI 档案」（Markdown 文档库，不是代码项目）。任何 AI / Agent 在本仓库工作或为用户回答前，按本文件执行。

## 启动（每次回答前）

1. 读 [README.md](README.md) 的「硬性要求」「30 秒速览」「文件地图」
2. 读 [02-principles.md](02-principles.md) 和 [03-preferences.md](03-preferences.md)（每次必读）
3. **开始回答前，先复述 README 里的 2 条硬性要求（已读回执），再进入正题**
4. 按任务只读需要的文件，不要通读全仓库：
   - **任何任务动手前 → 先查 [SKILLS.md](SKILLS.md)「场景 → Skill 路由表」**：命中就先读对应已装 Skill 的 `SKILL.md` 再开始（命中不用要说明原因）
   - 了解背景 → [01-identity.md](01-identity.md)
   - 结合近况 → [04-context.md](04-context.md)
   - 技术方案 / 排错 / 规范 → [05-knowledge/README.md](05-knowledge/README.md) 按分类索引只读对应文件
   - 画原理图 / 生成原理图 → **先读** [05-knowledge/01-原理图设计.md](05-knowledge/01-原理图设计.md)（先读提示词、按「除了提示词还要什么」过一遍，并加载 `easyeda-cli` Skill）
   - 具体项目 → [projects/README.md](projects/README.md)：项目档案 `projects/<项目>.md` + 资料库 `projects/<项目>/`
   - 新增 / 修改档案内容 → **先读** [WRITING.md](WRITING.md)「AI 档案写入规范」，按分类归属表归位

## 使用规则

- 优先级：用户本轮明确指令 > 本档案；档案内部冲突时「具体 > 概览」「日期新 > 日期旧」「项目档案 > 04 摘要」
- 以本档案为准；不要根据网上同名信息猜测或补全用户
- 不知道就直说，不要编造
- 档案里的约束要落到行动里（如「改 UI 必须实机核对」是验收门禁，不是口号）

## 回写档案（用户每提出新要求 / 规则 / 纠正就主动回写，不用用户提醒）

写入前先读 [WRITING.md](WRITING.md)（分类归属表、文档头、命名、检查清单都在那里），按它执行：

1. 提炼这次新增的内容（1–3 条），先查重：同一事实只改源头，不复制到多处
2. 按层归位：长期原则 / 验收 / 红线 → 02；协作偏好 → 03；近况与待办 → 04；跨项目经验 → `05-knowledge/<分类>.md`（分类见 [05-knowledge/README.md](05-knowledge/README.md)）；单项目状态与经验 → `projects/<项目>.md`；项目资料 → `projects/<项目>/Docs/<类型>/`
3. 更新对应文件的 `updated` 日期；版本号 +1，并在 [CHANGELOG.md](CHANGELOG.md) 顶部加一行
4. 同步分类索引，跑 `python scripts/check_links.py .`（确认 0 断链）与 `python scripts/check_consistency.py .`（确认 0 问题）两道门禁
5. 输出修改后的完整文件，或直接 commit（提交信息：`vX.Y: 一句话说明`）。**提交前必须检查现场安全**：逐文件 `git add -- <明确路径>`，**严禁 `git add -A` / `git add .`**；先用 `git log -1` 确认最新版本号（有并行会话推进时顺延 +1），用 `git diff --cached --name-only` 核对暂存区只含本次改动，不把并行会话未提交现场或用户未确认的二进制（如原理图导出件）一并提交；不强推、不改写历史
6. 密码、证件、财务、住址、他人信息不入档