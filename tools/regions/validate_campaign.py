#!/usr/bin/env python3
"""Validate a monotonic, original campaign design before game implementation.

The logical state identifiers are abstract. This tool deliberately does not
allocate ROM save flags or implement event scripts. Runtime behaviour must
be tested separately because this graph cannot model loss/reset or inventory.
"""
import argparse
import json
import re
from collections import Counter
from pathlib import Path


IDENTIFIER = re.compile(r"[a-z][a-z0-9_]*\Z")


def validate(data):
    errors = []
    if not isinstance(data, dict) or data.get("schema_version") != 1:
        return ["unsupported manifest schema"], []
    events = data.get("events")
    initial_values = data.get("initial")
    if not isinstance(events, list) or not events or not isinstance(initial_values, list):
        return ["events and initial must be lists, with at least one event"], []
    if not all(isinstance(s, str) and IDENTIFIER.fullmatch(s) for s in initial_values):
        return ["invalid initial state identifier"], []
    once = Counter(initial_values)
    if any(n > 1 for n in once.values()):
        errors.append("duplicate initial state")
    initial = set(initial_values)
    by_id, producer = {}, {}
    for entry in events:
        if not isinstance(entry, dict):
            errors.append("event must be an object")
            continue
        key = entry.get("id")
        req, grants = entry.get("requires"), entry.get("grants")
        if not isinstance(key, str) or not IDENTIFIER.fullmatch(key):
            errors.append("invalid event identifier")
            continue
        if key in by_id:
            errors.append(f"duplicate event: {key}")
            continue
        if not isinstance(entry.get("optional"), bool):
            errors.append(f"{key}: optional must be boolean")
            continue
        if not isinstance(req, list) or not isinstance(grants, list) or not grants:
            errors.append(f"{key}: invalid requires/grants")
            continue
        if not all(isinstance(s, str) and IDENTIFIER.fullmatch(s) for s in req + grants):
            errors.append(f"{key}: invalid state identifier")
            continue
        by_id[key] = entry
        for state in grants:
            if state in initial or state in producer:
                errors.append(f"state has multiple writers: {state}")
            else:
                producer[state] = key
    if errors:
        return errors, []
    final = data.get("completion_event")
    if not isinstance(final, str) or final not in by_id:
        return ["completion event missing"], []
    if by_id[final]["optional"]:
        errors.append("completion event cannot be optional")
    for key, entry in by_id.items():
        for state in entry["requires"]:
            if state not in initial and state not in producer:
                errors.append(f"{key}: missing requirement {state}")
    if errors:
        return errors, []
    available, remaining, order = set(initial), set(by_id), []
    while remaining:
        ready = sorted(key for key in remaining if set(by_id[key]["requires"]) <= available)
        if not ready:
            break
        for key in ready:
            available.update(by_id[key]["grants"])
        remaining.difference_update(ready)
        order.extend(ready)
    for key in sorted(remaining):
        errors.append(f"unreachable or cyclic event: {key}")
    # Every required challenge must feed the completion state; optional
    # activities must not become an accidental prerequisite of the main path.
    ancestors, todo = set(), [final]
    while todo:
        key = todo.pop()
        if key in ancestors:
            continue
        ancestors.add(key)
        todo.extend(producer[s] for s in by_id[key]["requires"] if s in producer)
    for key, entry in by_id.items():
        if not entry["optional"] and key not in ancestors:
            errors.append(f"required event not enforced before completion: {key}")
        if entry["optional"] and key in ancestors:
            errors.append(f"optional event blocks completion: {key}")
    return errors, order


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("manifest", type=Path)
    args = parser.parse_args()
    errors, order = validate(json.loads(args.manifest.read_text(encoding="utf-8")))
    for error in errors:
        print(error)
    print(f"{len(order)} reachable events; {len(errors)} design errors")
    if not errors:
        print("One valid progression:", " -> ".join(order))
    return bool(errors)


if __name__ == "__main__":
    raise SystemExit(main())
