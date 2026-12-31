#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""档案一致性检查脚本（与 check_links.py 并列的回写 / 体检强制门禁）。

用法：
    python scripts/check_consistency.py .     # 传仓库根目录（默认当前目录）

检查项：
  1. 所有 .md 无制表符/换行/回车以外的控制字符（防 \\x08 等吞字）。
  2. YAML frontmatter：updated 为合法 YYYY-MM-DD；description ≤ 80 字且不含
     clean / 未提交 / HEAD 等易漂移快照词；项目档案 status ∈ 四值英文枚举。
  3. 状态列映射一致：projects/README.md 与 04-context.md 中各项目状态列中文标签
     与该项目 frontmatter status 严格一致。
  4. CHANGELOG 表格：数据行格式合法、每行至多一个版本号标记（防两条记录粘连漏换行），
     首行版本与根 README.md 的 **版本** 一致。
  5. 项目 Docs/ 一级子目录属于 8 类固定白名单，不存在「验收截图」目录。
  6. 防漂移与已知结论门禁：当前状态小节中的工作区 clean/未提交表述必须同行带日期；
     核心非历史文件不含 Docs 7 类、PLC 未写代码/业务代码仍为、easyeda-cli 已装两份等已纠错结论。

退出码：0 全部通过；1 存在任一 FAIL。
纯 Python 标准库，无第三方依赖。
"""

from __future__ import annotations

import datetime
import re
import sys
from pathlib import Path

STATUS_MAP = {
    "active": "进行中",
    "maintaining": "维护中",
    "paused": "暂停",
    "archived": "已归档",
}

DOCS_WHITELIST = {
    "UI设计规范",
    "设计方案",
    "分析报告",
    "验证记录",
    "协议文档",
    "教学手册",
    "源码",
    "原理图",
}

VOLATILE_DESC_RE = re.compile(r"(?:工作区\s*clean|未提交|\bHEAD\b)", re.IGNORECASE)


def iter_md_files(root: Path):
    for p in sorted(root.rglob("*.md")):
        parts = p.relative_to(root).parts
        if ".git" in parts:
            continue
        yield p


def read_md(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def parse_frontmatter(text: str):
    """返回 (frontmatter dict, body text, start_offset_of_body)。无 frontmatter 返回 (None, text, 0)。"""
    m = re.match(r"\A---\r?\n(.*?)\r?\n---\r?\n", text, re.DOTALL)
    if not m:
        return None, text, 0
    fm = {}
    for line in m.group(1).splitlines():
        kv = re.match(r"^([A-Za-z_][A-Za-z0-9_-]*)\s*:\s*(.*)$", line)
        if kv:
            val = kv.group(2).strip()
            if len(val) >= 2 and val[0] == val[-1] and val[0] in ("'", '"'):
                val = val[1:-1]
            fm[kv.group(1)] = val
    return fm, text[m.end():], m.end()


def extract_section(body: str, heading: str) -> str:
    """提取从指定 '## 标题' 到下一个同级或更高级标题之间的正文。"""
    m = re.search(rf"^{re.escape(heading)}\s*$", body, re.MULTILINE)
    if not m:
        return ""
    level = len(heading) - len(heading.lstrip("#"))
    rest = body[m.end():]
    m_next = re.search(rf"^#{{1,{level}}}\s", rest, re.MULTILINE)
    return rest[: m_next.start()] if m_next else rest


def check_control_chars(root: Path, errors: list[str]) -> int:
    count = 0
    for p in iter_md_files(root):
        count += 1
        txt = read_md(p)
        for idx, ch in enumerate(txt):
            code = ord(ch)
            if (code < 32 and ch not in "\t\n\r") or code == 127:
                line_no = txt.count("\n", 0, idx) + 1
                errors.append(
                    f"[控制字符] {p.relative_to(root).as_posix()}:{line_no} "
                    f"含 0x{code:02X} 控制字符"
                )
                break
    return count


def check_frontmatter_and_status_map(root: Path, errors: list[str]) -> None:
    # 2. frontmatter 基础规则 + 收集项目 status
    proj_status: dict[str, str] = {}  # key = 项目档案文件名（如 PLC_SetParameter.md）
    for p in iter_md_files(root):
        rel = p.relative_to(root)
        txt = read_md(p)
        fm, _, _ = parse_frontmatter(txt)
        if fm is None:
            continue

        if "updated" in fm:
            u = fm["updated"]
            ok = bool(re.fullmatch(r"\d{4}-\d{2}-\d{2}", u))
            if ok:
                try:
                    datetime.date.fromisoformat(u)
                except ValueError:
                    ok = False
            if not ok:
                errors.append(f"[frontmatter] {rel.as_posix()} updated 非法：{u!r}（要求 YYYY-MM-DD）")

        if "description" in fm:
            d = fm["description"]
            if len(d) > 80:
                errors.append(f"[frontmatter] {rel.as_posix()} description 长度 {len(d)} > 80 字")
            if VOLATILE_DESC_RE.search(d):
                errors.append(
                    f"[frontmatter] {rel.as_posix()} description 含易漂移快照词（clean/未提交/HEAD）"
                )

        if rel.parent.as_posix() == "projects" and rel.name != "README.md":
            st = fm.get("status", "")
            if st not in STATUS_MAP:
                errors.append(
                    f"[status 枚举] {rel.as_posix()} status={st!r} 不在 {list(STATUS_MAP)} 中"
                )
            else:
                proj_status[rel.name] = st

    # 3. 索引表状态列与 frontmatter 映射一致（第 2 个单元格为状态列）
    for rel_str in ("projects/README.md", "04-context.md"):
        p = root / rel_str
        if not p.exists():
            errors.append(f"[缺失文件] {rel_str} 不存在")
            continue
        _, body, _ = parse_frontmatter(read_md(p))
        for lineno, line in enumerate(body.splitlines(), start=1):
            if not line.startswith("|"):
                continue
            links = re.findall(r"\]\((?:projects/)?([A-Za-z0-9_\-]+\.md)\)", line)
            proj_links = [x for x in links if x in proj_status]
            if not proj_links:
                continue
            cols = [c.strip() for c in line.strip().strip("|").split("|")]
            if len(cols) < 2:
                continue
            cell_status = cols[1]
            for name in proj_links:
                expected = STATUS_MAP[proj_status[name]]
                if cell_status != expected:
                    errors.append(
                        f"[状态映射] {rel_str}:{lineno} 项目 {name} 状态列={cell_status!r}，"
                        f"与 frontmatter {proj_status[name]}（应为 {expected!r}）不一致"
                    )


def check_changelog(root: Path, errors: list[str]) -> None:
    cl = root / "CHANGELOG.md"
    if not cl.exists():
        errors.append("[缺失文件] CHANGELOG.md 不存在")
        return
    lines = read_md(cl).splitlines()
    header_idx = None
    for i, l in enumerate(lines):
        if l.strip().startswith("|") and "日期" in l and "版本" in l and "说明" in l:
            header_idx = i
            break
    if header_idx is None:
        errors.append("[CHANGELOG] 未找到表头行（| 日期 | 版本 | 说明 |）")
        return

    row_re = re.compile(r"^\|\s*(\d{4}-\d{2}-\d{2})\s*\|\s*(v\d+\.\d+)\s*\|.*\|\s*$")
    ver_token_re = re.compile(r"\|\s*v\d+\.\d+\s*\|")
    first_ver = None
    for i in range(header_idx + 1, len(lines)):
        l = lines[i]
        s = l.strip()
        if not s:
            continue
        if not s.startswith("|"):
            errors.append(f"[CHANGELOG] 第 {i+1} 行非表格行出现在变更表内：{s[:50]}")
            continue
        if re.match(r"^\|\s*:?-{3,}", s):
            continue  # 分隔行
        m = row_re.match(s)
        vt = ver_token_re.findall(s)
        if not m or len(vt) != 1:
            errors.append(
                f"[CHANGELOG] 第 {i+1} 行格式异常或发生多条记录粘连（版本标记数={len(vt)}，应为 1）：{s[:80]}"
            )
            continue
        if first_ver is None:
            first_ver = m.group(2)

    rm = root / "README.md"
    if rm.exists():
        m_readme = re.search(r"\*\*版本\*\*：\s*(v\d+\.\d+)", read_md(rm))
        if not m_readme:
            errors.append("[版本同步] 根 README.md 未找到 **版本**：vX.Y 标记")
        elif first_ver and m_readme.group(1) != first_ver:
            errors.append(
                f"[版本同步] 根 README 版本 {m_readme.group(1)} 与 CHANGELOG 首行版本 {first_ver} 不一致"
            )
    else:
        errors.append("[缺失文件] 根 README.md 不存在")


def check_docs_dirs(root: Path, errors: list[str]) -> None:
    for docs in sorted(root.glob("projects/*/Docs")):
        if not docs.is_dir():
            continue
        for child in sorted(docs.iterdir()):
            if not child.is_dir():
                continue
            if child.name == "验收截图" or child.name not in DOCS_WHITELIST:
                errors.append(
                    f"[Docs 分类] {child.relative_to(root).as_posix()} 不在 8 类白名单内"
                    f"（截图/验收资料请归入 验证记录/ 或对应 UI设计规范/视觉稿/）"
                )


def check_stale_claims(root: Path, errors: list[str]) -> None:
    # 6a. 核心非历史文件关键词禁出现
    forbid_map = {
        "WRITING.md": ["Docs 7 类"],
        "03-preferences.md": ["Docs 7 类"],
        "projects/README.md": ["Docs 7 类", "自研中"],
        "PROMPT.md": ["Docs 7 类", "未写代码"],
        "04-context.md": ["业务代码仍为", "| 自研中 |", "| 迭代中 |", "| 开发中 |"],
        "05-knowledge/01-原理图设计.md": ["已装两份"],
    }
    for rel, needles in forbid_map.items():
        p = root / rel
        if not p.exists():
            continue
        _, body, _ = parse_frontmatter(read_md(p))
        for n in needles:
            if n in body:
                errors.append(f"[过时结论] {rel} 正文仍含已淘汰表述 {n!r}")

    # 6b. 项目档案「当前状态」小节防裸写工作区状态与已纠正口径
    for p in sorted((root / "projects").glob("*.md")):
        if p.name == "README.md":
            continue
        rel = p.relative_to(root).as_posix()
        _, body, _ = parse_frontmatter(read_md(p))
        sec = extract_section(body, "## 当前状态")
        if not sec:
            continue
        for lineno, line in enumerate(sec.splitlines(), start=1):
            if ("工作区" in line and ("clean" in line or "未提交" in line)) and "2026-" not in line and "截至" not in line:
                errors.append(
                    f"[状态时点] {rel}「当前状态」中含无日期的工作区 clean/未提交表述，"
                    f"请标注快照日期（如「截至 YYYY-MM-DD 实测」）：{line[:60]}"
                )
        if p.name == "PLC_SetParameter.md":
            for bad in ("未写代码", "业务代码仍为", "业务代码仍未"):
                if bad in sec:
                    errors.append(f"[过时结论] {rel}「当前状态」仍含 {bad!r}")
        if p.name == "lg-production-system.md":
            if "工作区未提交（2026" in sec:
                errors.append(f"[过时结论] {rel}「当前状态」仍含旧的未提交标题，请更新为当前提交状态")

    # 6c. PLC UI 规范 README 的「状态」小节不得写「业务代码仍为」
    ui_readme = root / "projects/PLC_SetParameter/Docs/UI设计规范/README.md"
    if ui_readme.exists():
        txt = read_md(ui_readme)
        sec = extract_section(txt, "## 状态")
        if "业务代码仍为" in sec:
            errors.append("[过时结论] PLC UI设计规范/README.md「状态」仍含「业务代码仍为」")


def main() -> int:
    root = Path(sys.argv[1]) if len(sys.argv) > 1 else Path.cwd()
    root = root.resolve()
    if not (root / "README.md").exists():
        print(f"ERROR: {root} 不像档案仓库根目录（无 README.md）", file=sys.stderr)
        return 2

    errors: list[str] = []
    n_md = check_control_chars(root, errors)
    check_frontmatter_and_status_map(root, errors)
    check_changelog(root, errors)
    check_docs_dirs(root, errors)
    check_stale_claims(root, errors)

    if errors:
        print(f"FAIL: 一致性检查发现 {len(errors)} 个问题：")
        for e in errors:
            print(f"  - {e}")
        return 1

    print(
        f"PASS: 一致性检查全部通过（扫描 {n_md} 个 .md 文件；控制字符 / frontmatter / "
        f"状态映射 / CHANGELOG / Docs 8 类目录 / 过时结论门禁均为 0 问题）"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
