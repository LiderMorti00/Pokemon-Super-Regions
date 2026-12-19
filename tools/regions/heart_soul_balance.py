"""Edition-specific balance overlay for the first Johto chapter.
Keep shared trainer IDs, metadata, encounter slots, species and rates intact
unless an explicit early-campaign override is declared here.
"""
import json
import re
import sys
from pathlib import Path

LAND_LEVELS = {
    "MAP_ROUTE29_HNS": (3, 5),
    "MAP_ROUTE30_HNS": (4, 6),
    "MAP_ROUTE31_HNS": (5, 7),
    "MAP_CHERRYGROVE_CITY_HNS": (4, 5),
    "MAP_VIOLET_CITY_HNS": (6, 8),
    "MAP_SPROUT_TOWER_2F_HNS": (6, 8),
    "MAP_SPROUT_TOWER_3F_HNS": (7, 9),
}
# Original balancing choices, not a reconstruction of another game's teams.
TEAMS = {
    "TRAINER_JOEY_HNS": [("RATTATA", 6)],
    "TRAINER_DON_HNS": [("LEDYBA", 5), ("SPINARAK", 6)],
    "TRAINER_MIKEY_HNS": [("SENTRET", 5), ("PIDGEY", 7)],
    "TRAINER_WADE_HNS": [("CATERPIE", 6), ("WEEDLE", 7)],
    "TRAINER_CHOW_HNS": [("BELLSPROUT", 7), ("HOPPIP", 6)],
    "TRAINER_EDMOND_HNS": [("BELLSPROUT", 8), ("SEEDOT", 7)],
    "TRAINER_NICO_HNS": [("BELLSPROUT", 8), ("ODDISH", 7)],
    "TRAINER_NEAL_HNS": [("BELLSPROUT", 9)],
    "TRAINER_JIN_HNS": [("HOOTHOOT", 9)],
    "TRAINER_TROY_HNS": [("BELLSPROUT", 9), ("HOOTHOOT", 8)],
    "TRAINER_ABE_HNS": [("SPEAROW", 10)],
    "TRAINER_ROD_HNS": [("PIDGEY", 9), ("HOOTHOOT", 11)],
    "TRAINER_SE_LEADER_FALKNER": [("HOOTHOOT", 12), ("SPEAROW", 12), ("PIDGEOTTO", 14)],
}


def apply_wild(data):
    found = set()
    for group in data["wild_encounter_groups"]:
        if not group.get("for_maps"):
            continue
        for encounter in group["encounters"]:
            map_id = encounter.get("map")
            if map_id not in LAND_LEVELS or "land_mons" not in encounter:
                continue
            found.add(map_id)
            low, high = LAND_LEVELS[map_id]
            for i, mon in enumerate(encounter["land_mons"]["mons"]):
                # Common slots start lower; rare slots can reach the regional ceiling.
                mon["min_level"] = min(high, low + i // 6)
                mon["max_level"] = min(high, mon["min_level"] + 1)
    if found != set(LAND_LEVELS):
        raise ValueError(f"Missing encounter maps: {set(LAND_LEVELS) - found}")
    return data


def apply_trainers(source, expected):
    chunks = re.split(r"(?m)^(=== (TRAINER_\w+) ===\n)", source)
    found = set()
    for i in range(1, len(chunks), 3):
        name = chunks[i + 1]
        if name not in expected:
            continue
        found.add(name)
        metadata, separator, _ = chunks[i + 2].partition("\n\n")
        if not separator:
            raise ValueError(f"No party separator for {name}")
        # Keep IDs, names, classes, pictures and AI. No full restores for first badge.
        metadata = "\n".join(line for line in metadata.splitlines() if not line.startswith("Items:"))
        mons = "\n\n".join(f"SPECIES_{species}\nLevel: {level}" for species, level in TEAMS[name])
        chunks[i + 2] = metadata + "\n\n" + mons + "\n\n"
    if found != expected:
        raise ValueError(f"Missing trainer IDs: {expected - found}")
    return chunks[0] + "".join(chunks[i] + chunks[i + 2] for i in range(1, len(chunks), 3))


if __name__ == "__main__":
    path = Path(sys.argv[2])
    if sys.argv[1] == "wild":
        json.dump(apply_wild(json.loads(path.read_text())), sys.stdout)
    elif sys.argv[1] == "trainers":
        expected = {name for name in TEAMS if name.startswith("TRAINER_SE_") == ("_se_" in path.name)}
        sys.stdout.write(apply_trainers(path.read_text(), expected))
    else:
        raise SystemExit("Expected wild or trainers")
