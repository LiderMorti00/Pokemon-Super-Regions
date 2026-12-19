import copy
import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from validate_campaign import validate


class ManifestTests(unittest.TestCase):
    def setUp(self):
        self.data = json.loads((ROOT / "design/heart_soul.json").read_text())

    def test_complete_reachable_design(self):
        errors, order = validate(self.data)
        self.assertEqual(errors, [])
        self.assertEqual(len(order), 10)

    def test_missing_dependency(self):
        self.data["events"][0]["requires"].append("unknown_state")
        self.assertTrue(any("missing requirement" in e for e in validate(self.data)[0]))

    def test_cycle(self):
        self.data["events"][0]["requires"].append("johto_progressed")
        self.assertTrue(any("cyclic" in e for e in validate(self.data)[0]))

    def test_duplicate_writer(self):
        self.data["events"][1]["grants"].append("journey_started")
        self.assertTrue(any("multiple writers" in e for e in validate(self.data)[0]))

    def test_required_challenge_cannot_be_bypassed(self):
        self.data["events"][6]["requires"].remove("kanto_complete")
        self.assertTrue(any("not enforced" in e for e in validate(self.data)[0]))

    def test_optional_cannot_block_main_path(self):
        self.data["events"][3]["optional"] = True
        self.assertTrue(any("optional event blocks" in e for e in validate(self.data)[0]))

    def test_postgame_destinations_independent(self):
        options = [e for e in self.data["events"] if e["optional"]]
        self.assertEqual({e["id"] for e in options}, {"sevii_access", "hoenn_access", "sinnoh_access"})
        self.assertTrue(all(e["requires"] == ["campaign_clear"] for e in options))

    def test_bad_event_structure(self):
        self.data["events"][0]["requires"] = None
        self.assertTrue(validate(self.data)[0])

    def test_bad_completion(self):
        self.data["completion_event"] = "missing"
        self.assertTrue(validate(self.data)[0])


if __name__ == "__main__":
    unittest.main()
