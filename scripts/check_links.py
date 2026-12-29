#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Check relative Markdown links in the personal AI profile repository.

Usage:
    python scripts/check_links.py [root]

Skips fenced code blocks, inline code spans, external URLs and in-page anchors.
Exits with code 1 when any relative link target does not exist.
"""
import os
import re
import sys
import urllib.parse

root = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else ".")
link_re = re.compile(r"!?\[[^\]]*\]\(([^)\s]+)\)")
fence_re = re.compile(r"^\s*(`{3,}|~{3,})")
inline_code_re = re.compile(r"(`+)(.*?)\1")

broken = []
total = 0

for dirpath, dirnames, filenames in os.walk(root):
    dirnames[:] = [d for d in dirnames if d != ".git"]
    for name in filenames:
        if not name.lower().endswith(".md"):
            continue
        path = os.path.join(dirpath, name)
        in_fence = None
        with open(path, encoding="utf-8", errors="ignore") as fh:
            for lineno, line in enumerate(fh, 1):
                m = fence_re.match(line)
                if m:
                    marker = m.group(1)[0]
                    if in_fence is None:
                        in_fence = marker
                        continue
                    if marker == in_fence:
                        in_fence = None
                        continue
                if in_fence:
                    continue
                text = inline_code_re.sub("", line)
                for lm in link_re.finditer(text):
                    target = lm.group(1).strip()
                    if not target or target.startswith(("http://", "https://", "mailto:", "#")):
                        continue
                    target = urllib.parse.unquote(target.split("#")[0])
                    if not target:
                        continue
                    total += 1
                    full = target if os.path.isabs(target) else os.path.normpath(os.path.join(dirpath, target))
                    if not os.path.exists(full):
                        broken.append((os.path.relpath(path, root), lineno, target))

print(f"links checked: {total} broken: {len(broken)}")
for rel, lineno, target in broken:
    print(f"BROKEN {rel}:{lineno} -> {target}")
sys.exit(1 if broken else 0)