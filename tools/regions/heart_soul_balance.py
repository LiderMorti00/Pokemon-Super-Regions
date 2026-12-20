"""Edition-specific balance overlay for the first three Johto chapters.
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
    "MAP_DARK_CAVE_SOUTH_SIDE_HNS": (6, 9),
    "MAP_RUINS_OF_ALPH_OUTSIDE_HNS": (8, 10),
    "MAP_RUINS_OF_ALPH_B1F_HNS": (8, 10),
    "MAP_ROUTE32_HNS": (9, 13),
    "MAP_UNION_CAVE_1F_HNS": (11, 14),
    "MAP_UNION_CAVE_B1F_HNS": (12, 16),
    "MAP_ROUTE33_HNS": (12, 15),
    "MAP_SLOWPOKE_WELL_B1F_HNS": (13, 16),
    "MAP_ILEX_FOREST_HNS": (15, 19),
    "MAP_ROUTE34_HNS": (16, 20),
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
    "TRAINER_ALBERT_HNS": [("RATTATA", 10), ("ZUBAT", 11)],
    "TRAINER_LIZ_HNS": [("WOOPER", 12)],
    "TRAINER_ROLAND_HNS": [("NIDORAN_M", 12)],
    "TRAINER_RALPH_HNS": [("GOLDEEN", 13)],
    "TRAINER_HENRY_HNS": [("POLIWAG", 11), ("GOLDEEN", 12)],
    "TRAINER_JUSTIN_HNS": [("MAGIKARP", 10), ("WOOPER", 12)],
    "TRAINER_GORDON_HNS": [("MAREEP", 13)],
    "TRAINER_PETER_HNS": [("PIDGEY", 12), ("SPEAROW", 13)],
    "TRAINER_DANIEL_HNS": [("ONIX", 13)],
    "TRAINER_RUSSELL_HNS": [("GEODUDE", 12), ("DUNSPARCE", 14)],
    "TRAINER_BILL_HNS": [("SLUGMA", 14)],
    "TRAINER_LARRY_HNS": [("SLOWPOKE", 14)],
    "TRAINER_RAY_HNS": [("VULPIX", 14)],
    "TRAINER_PHILLIP_HNS": [("GEODUDE", 13), ("MACHOP", 14)],
    "TRAINER_LEONARD_HNS": [("ONIX", 14), ("SANDSHREW", 14)],
    "TRAINER_CALVIN_HNS": [("SLOWPOKE", 15)],
    "TRAINER_ANDREW_HNS": [("MARILL", 15)],
    "TRAINER_ANTHONY_HNS": [("MACHOP", 14), ("GEODUDE", 14)],
    "TRAINER_AMY_AND_MAY_HNS": [("LEDYBA", 15), ("SPINARAK", 15)],
    "TRAINER_BENNY_HNS": [("METAPOD", 14), ("BEEDRILL", 16)],
    "TRAINER_JOSH_HNS": [("KAKUNA", 14), ("BUTTERFREE", 16)],
    "TRAINER_AL_HNS": [("PARAS", 16)],
    "TRAINER_SE_LEADER_BUGSY": [("ARIADOS", 16), ("YANMA", 17), ("SCYTHER", 19)],
    "TRAINER_WAYNE_HNS": [("HOOTHOOT", 17), ("SPINARAK", 16)],
    "TRAINER_SAMUEL_HNS": [("SANDSHREW", 17), ("RATTATA", 17)],
    "TRAINER_BRANDON_HNS": [("SNUBBULL", 18)],
    "TRAINER_TODD_HNS": [("PSYDUCK", 18)],
    "TRAINER_IAN_HNS": [("MANKEY", 17), ("DIGLETT", 18)],
    "TRAINER_JENN_HNS": [("ODDISH", 17), ("HOPPIP", 18)],
    "TRAINER_IRENE_HNS": [("GOLDEEN", 18), ("MARILL", 18)],
    "TRAINER_KATE_HNS": [("POLIWAG", 18), ("WOOPER", 18)],
    "TRAINER_KEITH_HNS": [("GROWLITHE", 19)],
    "TRAINER_GINA_HNS": [("HOPPIP", 17), ("BULBASAUR", 18)],
    "TRAINER_CARRIE_HNS": [("SNUBBULL", 19)],
    "TRAINER_VICTORIA_HNS": [("JIGGLYPUFF", 18), ("CLEFFA", 19)],
    "TRAINER_SAMANTHA_HNS": [("FLOETTE", 20)],
    "TRAINER_BRIDGET_HNS": [("MARILL", 19), ("TOGETIC", 20)],
    "TRAINER_SE_LEADER_WHITNEY": [("JIGGLYPUFF", 19), ("SNUBBULL", 20), ("FLOETTE", 21), ("CLEFABLE", 22)],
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
