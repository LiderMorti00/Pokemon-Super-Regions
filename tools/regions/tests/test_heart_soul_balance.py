"""Verify the edition overlay changes only explicitly listed trainer/encounter data."""
import copy
import importlib.util
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
spec = importlib.util.spec_from_file_location("hs_balance", ROOT / "tools/regions/heart_soul_balance.py")
balance = importlib.util.module_from_spec(spec)
spec.loader.exec_module(balance)


class HeartSoulBalanceTests(unittest.TestCase):
    def test_wild_preserves_other_maps_and_encounter_types(self):
        original = json.loads((ROOT / "src/data/wild_encounters.json").read_text())
        output = balance.apply_wild(copy.deepcopy(original))
        for old_group, new_group in zip(original["wild_encounter_groups"], output["wild_encounter_groups"]):
            for old, new in zip(old_group["encounters"], new_group["encounters"]):
                if old.get("map") not in balance.LAND_LEVELS or "land_mons" not in old:
                    self.assertEqual(old, new)
                    continue
                self.assertEqual({k:v for k,v in old.items() if k != "land_mons"},
                                 {k:v for k,v in new.items() if k != "land_mons"})
                self.assertEqual(old["land_mons"]["encounter_rate"], new["land_mons"]["encounter_rate"])
                self.assertEqual([m["species"] for m in old["land_mons"]["mons"]],
                                 [m["species"] for m in new["land_mons"]["mons"]])
                low, high = balance.LAND_LEVELS[old["map"]]
                self.assertTrue(all(low <= m["min_level"] <= m["max_level"] <= high
                                    for m in new["land_mons"]["mons"]))

    def test_trainers_preserve_ids_and_non_overridden_blocks(self):
        def blocks(text):
            chunks = re.split(r"(?m)^=== (TRAINER_\w+) ===\n", text)
            return dict(zip(chunks[1::2], chunks[2::2]))
        for filename in ("trainers_johto.party", "trainers_se_johto.party"):
            source = (ROOT / "src/data" / filename).read_text()
            expected = {name for name in balance.TEAMS if name.startswith("TRAINER_SE_") == ("_se_" in filename)}
            output = balance.apply_trainers(source, expected)
            old, new = blocks(source), blocks(output)
            self.assertEqual(list(old), list(new))
            for name in old:
                if name not in expected:
                    self.assertEqual(old[name], new[name])
                else:
                    self.assertEqual(re.findall(r"^Level: (\d+)$", new[name], re.M),
                                     [str(level) for _, level in balance.TEAMS[name]])

    def test_missing_trainer_is_error(self):
        with self.assertRaises(ValueError):
            balance.apply_trainers("", {"TRAINER_JOEY_HNS"})


if __name__ == "__main__":
    unittest.main()
