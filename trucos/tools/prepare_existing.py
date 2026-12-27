#!/usr/bin/env python3
"""Rebuild against the checked-in fingerprint table, without distributing ACC.exe."""
from pathlib import Path
import re
import sys

src, out = map(Path, sys.argv[1:3])
out.mkdir(parents=True, exist_ok=True)
table = (src / "huellas.h").read_text(encoding="utf-8")
addresses = re.findall(r"^\{(0x14[0-9a-f]{7})ull,", table, re.MULTILINE)
count = int(re.search(r"#define NCOSA (\d+)", table).group(1))
assert len(addresses) == count and len(set(addresses)) == count
index = {int(a, 16): n for n, a in enumerate(addresses)}
pattern = re.compile(r"0x14[0-9a-f]{7}(?:ull)?\b")

def replace(match):
    a = int(match[0].rstrip("ul"), 16)
    if a == 0x140000000:
        return "BASE"
    return f"D({index[a]})" if a in index else match[0]

for path in [*src.glob("*.h"), src / "trucos.c"]:
    text = path.read_text(encoding="utf-8")
    if path.name not in {"busca.h", "huellas.h"}:
        text = pattern.sub(replace, text)
    (out / path.name).write_text(text, encoding="utf-8")
print(f"Prepared {count} checked-in signatures")
