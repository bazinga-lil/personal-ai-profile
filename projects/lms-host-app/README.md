# LMS 上位机 · 项目资料库

> 项目状态、经验与反馈见 [../lms-host-app.md](../lms-host-app.md)。本资料库仅归档在个人 AI 档案：`CODE_STYLE.md` 为 LMS 代码规范 v1.1（2026-12-26，不入项目仓库）；UI 设计规范归档于 `Docs/UI设计规范/`。

## 目录

| 资料 | 入口 | 说明 |
| --- | --- | --- |
| 代码规范 | [CODE_STYLE.md](CODE_STYLE.md) | C++ / Qt 代码规范 v1.1（2026-12-26）：文件头（保持原样，不改 `@version`、不新建 `@par 功能说明 / @par 日志` 区块）、命名、注释（`.h` 函数声明只写一句话用途注释、不写完整 Doxygen 块；`.cpp` 文件级 `static` 辅助函数归 `/* 本地函数 --- */` 区段）、语句块、方法、类型、数值、日志（`DrvLogQ` → glog）、界面与交互（43 令牌、`:pressed` P1–P6、G1–G10 门禁、信息暴露边界）、自动校验；参照 LG 规范 v2.7 改写，含与 LG 差异对照（附录 C）与存量基线（附录 B） |
| UI 设计规范 | [Docs/UI设计规范/README.md](Docs/UI设计规范/README.md) | UI 美化设计方案 v2.1（对齐 LDS「工业风 · 令牌化」+ 按键按下反馈）+ 可行性分析 v2.0 + 现状基线截图（2026-12-24） |

## 路径约定

- `CODE_STYLE.md` 只存个人 AI 档案、不入项目仓库；规范文档内以 `Docs/...` 开头的路径，均以本目录（`projects/lms-host-app/`）为根解析。
- 资料修改后同步更新对应 `README.md` 与本索引；项目代码的状态、踩坑写回 [../lms-host-app.md](../lms-host-app.md)。