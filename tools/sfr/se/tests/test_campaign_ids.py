"""Regression tests for the shared save-ID auditor; synthetic input only."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from audit_campaign_ids import collisions


class CampaignIdTests(unittest.TestCase):
    def test_campaign_vs_existing_flag(self):
        self.assertEqual(collisions("#define FLAG_REGIONS_A 0x49\n#define FLAG_OTHER 0x49"), [(0x49, ["FLAG_OTHER", "FLAG_REGIONS_A"])])

    def test_cross_campaign_variable(self):
        self.assertEqual(collisions("#define VAR_REGIONS_A 0x5037 // active\n#define VAR_BUG_CONTEST_B 20535"), [(0x5037, ["VAR_BUG_CONTEST_B", "VAR_REGIONS_A"])])

    def test_repeated_same_symbol_is_not_collision(self):
        self.assertEqual(collisions("#define FLAG_SE_A 0x9\n#define FLAG_SE_A 0x9"), [])

    def test_alias_and_boundaries(self):
        self.assertEqual(collisions("#define FLAG_SE_START 0x9\n#define FLAG_SE_A 0x9\n#define FLAG_SE_ALIAS FLAG_SE_A"), [])

    def test_unrelated_legacy_alias_not_reported(self):
        self.assertEqual(collisions("#define FLAG_LEGACY_A 0x9\n#define FLAG_LEGACY_B 0x9"), [])

    def test_unused_reservation_must_be_removed(self):
        self.assertEqual(collisions("#define FLAG_UNUSED_0x49 0x49\n#define FLAG_REGIONS_A 0x49"), [(0x49, ["FLAG_REGIONS_A", "FLAG_UNUSED_0x49"])])


if __name__ == "__main__":
    unittest.main()
