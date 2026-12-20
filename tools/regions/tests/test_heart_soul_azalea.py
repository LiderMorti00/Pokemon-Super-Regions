"""Static contracts for the original Azalea survey and shared Cut gift."""
import unittest
from pathlib import Path

SCRIPT = (Path(__file__).resolve().parents[3] / "data/scripts/regions_heart_soul.inc").read_text()


class HeartSoulAzaleaTests(unittest.TestCase):
    def test_survey_requires_visit(self):
        start = SCRIPT.split("RegionsHS_AzaleaSurvey::", 1)[1].split("RegionsHS_WellTransition::", 1)[0]
        self.assertIn("goto_if_eq VAR_REGIONS_HS_AZALEA_SURVEY, 2, RegionsHS_AzaleaSurveyReward", start)
        self.assertIn("setvar VAR_REGIONS_HS_AZALEA_SURVEY, 1", start)
        self.assertNotIn("giveitem", start)
        visit = SCRIPT.split("RegionsHS_WellTransition::", 1)[1].split("RegionsHS_AzaleaSurveyReward:", 1)[0]
        self.assertIn("goto_if_ne VAR_REGIONS_HS_AZALEA_SURVEY, 1, RegionsHS_WellTransitionEnd", visit)
        self.assertIn("setvar VAR_REGIONS_HS_AZALEA_SURVEY, 2", visit)

    def test_reward_cannot_repeat_or_be_lost_with_full_bag(self):
        self.assertIn("goto_if_eq VAR_REGIONS_HS_AZALEA_SURVEY, 3, RegionsHS_AzaleaSurveyDone", SCRIPT)
        reward = SCRIPT.split("RegionsHS_AzaleaSurveyReward:", 1)[1].split("RegionsHS_AzaleaSurveyDone:", 1)[0]
        self.assertLess(reward.index("giveitem ITEM_SUPER_POTION, 2"), reward.index("goto_if_eq VAR_RESULT, FALSE"))
        self.assertLess(reward.index("goto_if_eq VAR_RESULT, FALSE"), reward.index("setvar VAR_REGIONS_HS_AZALEA_SURVEY, 3"))
        self.assertEqual(SCRIPT.count("setvar VAR_REGIONS_HS_AZALEA_SURVEY, 3"), 1)

    def test_both_cut_givers_require_second_badge(self):
        for label in ("RegionsHS_AzaleaGymGuide::", "RegionsHS_ForestOfficer::"):
            branch = SCRIPT.split(label, 1)[1]
            self.assertTrue(branch.lstrip().startswith("goto_if_set FLAG_JOHTO_BADGE2_GET, RegionsHS_CutGift"))
        gift = SCRIPT.split("RegionsHS_CutGift:", 1)[1].split("RegionsHS_CutGiftDone:", 1)[0]
        self.assertLess(gift.index("checkitem ITEM_HM_CUT, 1"), gift.index("goto_if_eq VAR_RESULT, TRUE"))
        self.assertLess(gift.index("goto_if_eq VAR_RESULT, TRUE"), gift.index("giveitem ITEM_HM_CUT, 1"))
        self.assertIn("goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull", gift)
