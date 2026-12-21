# AGENTS.md · 给 AI / Agent 的档案读取约定

本仓库是 @bazinga-lil 的「个人 AI 档案」。任何 AI / Agent 在本仓库工作或为用户回答前，请遵守以下约定。

## 回答前必做（已读回执）

1. 读 [README.md](README.md) 的「30 秒速览」和「文件地图」
2. 读 [02-principles.md](02-principles.md) 和 [03-preferences.md](03-preferences.md)（必读）
3. 按任务需要再读：[01-identity.md](01-identity.md)、[04-context.md](04-context.md)、[05-knowledge.md](05-knowledge.md)、[projects/](projects/README.md)
4. **开始回答前，先复述你读到的 3 条硬性要求（作为已读回执），再进入正题**

## 阅读顺序

README.md → 02-principles.md → 03-preferences.md →（按任务）01-identity.md / 04-context.md / 05-knowledge.md / projects/*.md

## 优先级与冲突

- 以本档案为准；不要根据网上同名信息猜测或补全用户信息
- 不知道就直说，不要编造

## 回写档案（用户要求更新 / 回写档案时）

1. 提炼这次对话新增的偏好、规则或已验证经验（1–3 条）
2. 按对应文件的 frontmatter 格式写入：长期规则 → 02/03，经验 → 05，近况 → 04，项目 → projects/
3. 更新 `updated` 日期，输出修改后的完整文件（或直接 commit）