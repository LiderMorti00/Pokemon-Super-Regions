import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from memory_budget import parse_usage

TABLE = """Memory region         Used Size  Region Size  %age Used
           EWRAM:      200000 B       256 KB     76.29%
           IWRAM:       32000 B        32 KB     97.66%
             ROM:      31.5 MB        32 MB     98.44%
"""

class MemoryBudgetTests(unittest.TestCase):
    def test_exact_capacity(self):
        regions = parse_usage(TABLE)
        self.assertEqual(regions["ROM"]["free_bytes"], 512 * 1024)
        self.assertEqual(regions["IWRAM"]["free_bytes"], 768)

    def test_last_table(self):
        regions = parse_usage(TABLE + TABLE.replace("31.5 MB", "30 MB"))
        self.assertEqual(regions["ROM"]["free_bytes"], 2 * 1024 * 1024)

    def test_partial_table_is_not_a_pass(self):
        with self.assertRaises(ValueError):
            parse_usage(TABLE + "Memory region Used Size Region Size %age Used\n")

    def test_absence_is_not_a_pass(self):
        with self.assertRaises(ValueError):
            parse_usage("Build failed")


if __name__ == "__main__":
    unittest.main()
