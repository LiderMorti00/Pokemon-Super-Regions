#!/usr/bin/env python3
"""Detect numeric IDs shared by campaign-specific and existing save constants.

Checks direct integer literals in the primary flag and variable headers.
Aliases and calculated constants are intentionally not resolved here, since
they can depend on preprocessor configuration. The existing project checker
also scans the other flag headers.
"""
import re
from collections import defaultdict
from pathlib import Path

DIRECT = re.compile(
    r"^\s*#\s*define\s+((?:FLAG|VAR)_\w+)\s+"
    r"(0[xX][0-9a-fA-F]+|[0-9]+)\s*(?://.*|/\*.*\*/\s*)?$",
    re.MULTILINE,
)
PREFIXES = ("FLAG_REGIONS_", "FLAG_SE_", "FLAG_SFR_", "VAR_REGIONS_", "VAR_SE_", "VAR_SFR_", "VAR_BUG_CONTEST_")
BOUNDARIES = ("_START", "_END", "_FIRST", "_LAST", "_COUNT", "_BASE")


def collisions(text):
    """Return (numeric ID, sorted names), excluding explicit boundary aliases."""
    by_id = defaultdict(set)
    # MULTILINE whitespace should not consume newlines after a number. Match
    # individual lines, keeping comments and preprocessor directives local.
    for line in text.splitlines():
        match = DIRECT.fullmatch(line)
        if not match:
            continue
        name, raw = match.groups()
        if name.endswith(BOUNDARIES):
            continue
        by_id[int(raw, 16 if raw.lower().startswith("0x") else 10)].add(name)
    return [
        (value, sorted(names))
        for value, names in sorted(by_id.items())
        if len(names) > 1 and any(name.startswith(PREFIXES) for name in names)
    ]


def main(root=Path(".")):
    problems = []
    for path in ("include/constants/flags.h", "include/constants/vars.h"):
        for value, names in collisions((root / path).read_text(encoding="utf-8")):
            problems.append(f"{path}: {' / '.join(names)} share 0x{value:04X}")
    return problems


if __name__ == "__main__":
    problems = main()
    for problem in problems:
        print(problem)
    print(f"{len(problems)} campaign ID collisions")
    raise SystemExit(bool(problems))
