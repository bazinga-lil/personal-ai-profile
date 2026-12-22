# UI 设计规范资料库

> 本目录集中存放 LG_Production_System 的 UI 设计规范、视觉稿与 HTML/CSS 源稿。
> 代码风格与通用工程规则见资料库根目录 `CODE_STYLE.md`（与 Docs 同属 AI 档案 `projects/lg-production-system/`）。

## 目录结构

```text
Docs/UI设计规范/
├─ README.md                 本索引
├─ 规范文档/                 七份窗体规范、优化方案与可行性分析
│  ├─ 主窗体 UI 设计规范｜LG Production System.md
│  ├─ 参数设置窗体 UI 设计规范｜LG Production System.md
│  ├─ 固件升级窗体 UI 设计规范｜LG Production System.md
│  ├─ CMOS波形窗体 UI 设计规范｜LG Production System.md
│  ├─ 偏移值波形窗体 UI 设计规范｜LG Production System.md
│  ├─ 提示窗 UI 设计规范｜LG Production System.md
│  ├─ 主题配色窗体 UI 设计规范｜LG Production System.md
│  ├─ 主题与窗口外壳统一优化方案｜LG Production System.md
│  ├─ 项目UI代码优化方案｜LG Production System.md
│  ├─ 项目UI代码优化方案 可行性分析｜LG Production System.md
│  ├─ 项目文字显示美化方案｜LG Production System.md
│  └─ 项目文字显示美化方案 可行性分析｜LG Production System.md
├─ 视觉稿/
│  ├─ 主窗体/                运行态、待机态、布局标注
│  ├─ 参数设置/              已连接态、未连接态
│  ├─ 固件升级/              就绪、传输、完成、布局标注
│  ├─ CMOS波形/              原视觉稿 + 当前实现截图
│  ├─ 偏移值波形/            采集态、浏览态、待采样态、布局标注
│  ├─ 提示窗/                警告态、错误态、成功态、通知态、布局标注
│  ├─ 主题配色/              四套主题视觉稿、布局标注
│  └─ 文字显示验收/          实机截图：旧 4 张对照图（含 HEAD 基线）+ v1.1_实机回归_125DPI/ 12 张（6 窗体 × 原生 / 最小窗口）+ v1.1.1_显示打磨_100DPI/ 21 张（6 窗体 × 默认 / 最小窗口、Theme / Warn、侧栏局部、放大窗口/ 6 张）+ v1.1.2_界面打磨_100DPI/ 37 张（默认 / 最小窗口、趋势探针、四主题矩阵 20 张）
└─ HTML源稿/                 可复现的 HTML/CSS 源文件
```

## 规范索引

| 窗体 | 规范文档 | 视觉稿 | HTML 源稿 |
| --- | --- | --- | --- |
| 主窗体 `Master_Form` | `规范文档/主窗体 UI 设计规范｜LG Production System.md` | `视觉稿/主窗体/主界面_运行态.png`、`主界面_待机态.png`、`主界面_布局标注.png` | `HTML源稿/master.html`、`master-redline.html`、`master.css` |
| 参数设置 `Set_SlaveForm` | `规范文档/参数设置窗体 UI 设计规范｜LG Production System.md` | `视觉稿/参数设置/参数设置_已连接态.png`、`参数设置_未连接态.png` | `HTML源稿/set.html`、`set.css`；依赖同目录 `cmos.css` |
| 固件升级 `Up_SlaveForm` | `规范文档/固件升级窗体 UI 设计规范｜LG Production System.md` | `视觉稿/固件升级/` 四张 | `HTML源稿/ready.html`、`transfer.html`、`success.html`、`redline.html`、`style.css` |
| CMOS 波形 `DataWave_SlaveForm` | `规范文档/CMOS波形窗体 UI 设计规范｜LG Production System.md` | `视觉稿/CMOS波形/` 原视觉稿与 `_重构_` 实现截图 | `HTML源稿/cmos.html`、`cmos-redline.html`、`cmos.css` |
| 偏移值波形 `Oscilloscope_SlaveForm` | `规范文档/偏移值波形窗体 UI 设计规范｜LG Production System.md` | `视觉稿/偏移值波形/偏移值波形_采集态.png`、`偏移值波形_浏览态.png`、`偏移值波形_待采样态.png`、`偏移值波形_布局标注.png` | `HTML源稿/scope.html`、`scope.css`、`scope-redline.html` |
| 提示窗 `Warn_SlaveForm` | `规范文档/提示窗 UI 设计规范｜LG Production System.md` | `视觉稿/提示窗/提示窗_警告态.png`、`提示窗_错误态.png`、`提示窗_成功态.png`、`提示窗_通知态.png`、`提示窗_布局标注.png` | `HTML源稿/warn.html`、`warn.css`、`warn-redline.html` |
| 主题配色 `Theme_SlaveForm` | `规范文档/主题配色窗体 UI 设计规范｜LG Production System.md` | `视觉稿/主题配色/主题配色_深空青.png`、`主题配色_午夜蓝.png`、`主题配色_琥珀暖光.png`、`主题配色_石墨高对比.png`、`主题配色_布局标注.png` | `HTML源稿/theme.html`、`theme.css`、`theme-redline.html` |

## 优化方案索引

| 方案 | 可行性分析 | 说明 |
| --- | --- | --- |
| `规范文档/主题与窗口外壳统一优化方案｜LG Production System.md` | — | 标题栏、页头、拖拽区与窗口外壳统一 |
| `规范文档/项目UI代码优化方案｜LG Production System.md` | `规范文档/项目UI代码优化方案 可行性分析｜LG Production System.md` | O1–O7 UI 代码优化项、验收指标与落地顺序 |
| `规范文档/项目文字显示美化方案｜LG Production System.md` | `规范文档/项目文字显示美化方案 可行性分析｜LG Production System.md` | T1–T5：五级字号阶梯、只缩不放 + 最小窗口、盒高/宽度规则、暗光对比度红线与静态门禁；方案 v1.1（2026-12-21）§10 记录实施与 12 张实机回归截图，可行性分析 §10 回写 S1–S10 状态；§11 记录 v1.1.1 显示打磨（设计器重写后的门禁回退修复、4 项实机显示瑕疵与 21 张 100% DPI 回归截图）；§12 记录 v1.1.2 界面打磨（侧栏选中态、趋势卡状态位、概览条中文化、语义副标题、信息暴露边界清理、缩进修复与 37 张 100% DPI 验收截图） |

## 关键规则

- **UI 信息暴露边界**：生产界面不显示命令字、寄存器地址、`ACK` / `NAK`、状态码、帧头帧尾和原始报文；原始值只进源码常量、注释与日志。详见：
  - `规范文档/CMOS波形窗体 UI 设计规范｜LG Production System.md` 的“信息暴露边界（指令 / 寄存器）”
  - 资料库根目录 `CODE_STYLE.md` 的 9.8“信息暴露边界（生产界面）”
- **规范与实现区分**：文件名不带 `_重构_` 的通常是 2× 视觉稿；带 `_重构_` 的是当前 WinForms 实现截图，用于验收，不替代视觉稿。
- **HTML 源稿路径**：全部 HTML/CSS 平铺在 `HTML源稿/`，保持原有相对依赖关系；直接打开 `cmos.html`、`master.html`、`set.html`、`ready.html`、`scope.html?state=live`、`warn.html`、`theme.html?theme=default` 即可预览。

## 归档完整性

七个窗体的规范、视觉稿和 HTML/CSS 源稿均已归入本资料库；本地图片链接已从旧的 `Docs/UI` 路径改为资料库内的相对路径，主窗体的三张视觉稿也已直接归档，不再使用外部链接或失效路径。主题配色窗的页头品牌标记与四套主题视觉稿已同步使用新的 LG 镜环测头徽标（圆角方形玻璃徽章）。

## 维护约定

- 新增或修改规范放入 `规范文档/`，文件名保持“窗体名 UI 设计规范｜LG Production System.md”。
- 视觉稿按窗体放入 `视觉稿/<窗体>/`；实现截图统一加 `_重构_` 前缀，和设计稿区分。
- HTML/CSS 继续平铺在 `HTML源稿/`，以保持现有相对引用；新增源稿时同步更新本索引。
- 移动或改名后，同步检查规范内的图片相对路径、本索引和项目仓库 `README.md` 的文档索引。

