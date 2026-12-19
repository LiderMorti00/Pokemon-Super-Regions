#!/usr/bin/env python3
"""Read-only inventory of static map dependencies to plan per-edition builds.

This is NOT a safe asset-pruner. Scripts, C functions, dynamically configured
warps and global tables may introduce more edges than map JSON describes.
"""
import argparse
import json
from collections import Counter, defaultdict, deque
from pathlib import Path


def build_graph(maps):
    graph = {m["id"]: set() for m in maps}
    unresolved = Counter()
    seen = set()
    for m in maps:
        source = m["id"]
        if source in seen:
            raise ValueError(f"duplicate map id: {source}")
        seen.add(source)
        for key, field in (("warp_events", "dest_map"), ("connections", "map")):
            for edge in m.get(key) or []:
                destination = edge.get(field)
                if isinstance(destination, str) and destination in graph:
                    graph[source].add(destination)
                else:
                    unresolved[str(destination)] += 1
    return graph, unresolved


def reachable(graph, roots):
    visited, queue = set(), deque(roots)
    while queue:
        node = queue.popleft()
        if node not in graph:
            raise ValueError(f"unknown root: {node}")
        if node in visited:
            continue
        visited.add(node)
        queue.extend(graph[node] - visited)
    return visited


def weak_components(graph):
    reverse = defaultdict(set)
    for source, destinations in graph.items():
        for dest in destinations:
            reverse[dest].add(source)
    sizes, seen = [], set()
    for source in sorted(graph):
        if source in seen:
            continue
        queue = deque([source])
        size = 0
        while queue:
            node = queue.popleft()
            if node in seen:
                continue
            seen.add(node)
            size += 1
            queue.extend((graph[node] | reverse[node]) - seen)
        sizes.append(size)
    return sorted(sizes, reverse=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path("."))
    parser.add_argument("--start", action="append", default=[], help="optional map identifier, repeatable")
    args = parser.parse_args()
    maps = [json.loads(p.read_text(encoding="utf-8")) for p in sorted((args.root / "data/maps").glob("*/map.json"))]
    if not maps:
        parser.error("no map JSON found")
    graph, unresolved = build_graph(maps)
    components = weak_components(graph)
    result = {
        "maps_scanned": len(graph),
        "static_directed_edges": sum(map(len, graph.values())),
        "unresolved_link_count": sum(unresolved.values()),
        "weak_components": len(components),
        "largest_component": components[0],
        "scope": "JSON links only; not a safe exclusion list",
    }
    if args.start:
        result["static_reachable_from_roots"] = len(reachable(graph, args.start))
    print(json.dumps(result, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
