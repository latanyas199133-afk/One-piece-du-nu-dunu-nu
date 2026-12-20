#!/usr/bin/env python3
"""Defense-in-depth guard against adding persistence or external I/O to the prototype.

This is a source-pattern check, not a proof of runtime safety. Any legitimate future
storage feature must first update the documented safety design and undergo review.
"""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
RUNTIME_DIRS = [ROOT / "src"]
FORBIDDEN = [
    re.compile(r"\b(?:fopen|freopen|fclose|open|close|read|write|unlink|rmdir)\s*\("),
    re.compile(r"\b(?:remove|rename)\s*\("),
    re.compile(r"\b(?:ifstream|ofstream|fstream)\b"),
    re.compile(r"\bfilesystem\s*::"),
    re.compile(r"\b(?:CCUserDefault|CCFileUtils)\b"),
    re.compile(r"\b(?:getSaveDir|getConfigDir|createDirectory|removeFile|deleteFile)\s*\("),
    re.compile(r"\b(?:getModsSaveDir|getModPersistentDir|getSaveContainer|getSavedValue|setSavedValue)\s*\("),
    re.compile(r"\btrySaveGame\s*\("),
    re.compile(r"\butils\s*::\s*game\s*::\s*(?:exit|restart)\s*\("),
    re.compile(r"\b(?:saveGame|loadGame|saveData|loadData)\s*\("),
    re.compile(r"\b(?:system|popen|execv|execl|fork)\s*\("),
    re.compile(r"\b(?:curl_easy_init|socket|connect)\s*\("),
    re.compile(r"\bhttps?://", re.IGNORECASE),
]

violations = []
for root in RUNTIME_DIRS:
    for path in sorted(root.rglob("*")):
        if not path.is_file() or path.suffix not in {".cpp", ".hpp", ".h", ".cc", ".c"}:
            continue
        for line_number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
            for pattern in FORBIDDEN:
                if pattern.search(line):
                    violations.append(f"{path.relative_to(ROOT)}:{line_number}: {line.strip()}")
                    break

if violations:
    print("Player-data safety source guard: FAIL")
    print("Review these runtime-source matches before proceeding:")
    print("\n".join(violations))
    sys.exit(1)

print("Player-data safety source guard: PASS (no prohibited I/O/persistence/network/process patterns found)")
print("Note: this pattern scan is not a complete security audit or proof of zero risk.")
