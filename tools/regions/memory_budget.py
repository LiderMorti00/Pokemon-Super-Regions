#!/usr/bin/env python3
"""Read the last GNU linker memory-usage table from a complete build log."""
import argparse
import json
import re
from decimal import Decimal
from pathlib import Path

ROW = re.compile(
    r"^\s*(ROM|EWRAM|IWRAM):\s+(\d+(?:\.\d+)?)\s*(B|KB|MB)\s+"
    r"(\d+(?:\.\d+)?)\s*(B|KB|MB)\s+[\d.]+%\s*$"
)
UNIT = {"B": 1, "KB": 1024, "MB": 1024 * 1024}


def parse_usage(text):
    regions = {}
    for line in text.splitlines():
        # A partial later build must not inherit regions from an earlier one.
        if "Memory region" in line and "Used Size" in line:
            regions = {}
        m = ROW.match(line)
        if m:
            name, used, uunit, size, sunit = m.groups()
            used = int(Decimal(used) * UNIT[uunit])
            capacity = int(Decimal(size) * UNIT[sunit])
            regions[name] = {
                "used_bytes": used,
                "capacity_bytes": capacity,
                "free_bytes": capacity - used,
            }
    if set(regions) != {"ROM", "EWRAM", "IWRAM"}:
        raise ValueError("complete ROM/EWRAM/IWRAM linker usage table not found")
    return regions


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--min-rom-free", type=int, default=256 * 1024)
    parser.add_argument("--strict", action="store_true", help="fail if ROM headroom is below threshold")
    args = parser.parse_args()
    if args.min_rom_free < 0:
        parser.error("--min-rom-free must be nonnegative")
    try:
        usage = parse_usage(args.log.read_text(encoding="utf-8", errors="replace"))
    except ValueError as exc:
        parser.error(str(exc))
    low = usage["ROM"]["free_bytes"] < args.min_rom_free
    overflow = any(region["free_bytes"] < 0 for region in usage.values())
    print(json.dumps({"regions": usage, "rom_headroom_warning": low,
                      "minimum_rom_free_bytes": args.min_rom_free}, indent=2))
    return bool(overflow or (low and args.strict))


if __name__ == "__main__":
    raise SystemExit(main())
