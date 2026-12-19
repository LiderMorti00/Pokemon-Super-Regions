"""Static contracts for the original optional first-badge field report."""
import unittest
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
SCRIPT = (ROOT / "data/scripts/regions_heart_soul.inc").read_text()


class HeartSoulReportTests(unittest.TestCase):
    def test_badge_gate_and_optional_branch(self):
        guide = SCRIPT.split("RegionsHS_VioletGymGuide::", 1)[1]
        self.assertIn("goto_if_set FLAG_JOHTO_BADGE1_GET, RegionsHS_VioletFieldReport", guide)
        self.assertIn("RegionsHS_VioletFieldReportPending:\n    msgbox", guide)
        self.assertIn("You can travel onward", guide)

    def test_reward_guard_and_bag_failure_order(self):
        report = SCRIPT.split("RegionsHS_VioletFieldReport:", 1)[1].split("RegionsHS_VioletFieldReportDone:", 1)[0]
        self.assertLess(report.index("goto_if_eq VAR_REGIONS_HS_FIELD_REPORT, 1"), report.index("giveitem"))
        self.assertLess(report.index("goto_if_lt VAR_0x8006, 3"), report.index("giveitem"))
        self.assertLess(report.index("giveitem ITEM_GREAT_BALL, 3"), report.index("goto_if_eq VAR_RESULT, FALSE"))
        self.assertLess(report.index("goto_if_eq VAR_RESULT, FALSE"), report.index("setvar VAR_REGIONS_HS_FIELD_REPORT, 1"))
        self.assertEqual(SCRIPT.count("setvar VAR_REGIONS_HS_FIELD_REPORT, 1"), 1)

    def test_dex_uses_national_count(self):
        self.assertIn("special EnableNationalPokedex", SCRIPT)
        self.assertIn("setvar VAR_0x8004, 1\n    specialvar VAR_RESULT, ScriptGetPokedexInfo", SCRIPT)
