import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from audit_map_dependencies import build_graph, reachable, weak_components


class MapGraphTests(unittest.TestCase):
    def setUp(self):
        self.maps = [
            {"id":"A","warp_events":[{"dest_map":"B"}]},
            {"id":"B","connections":[{"map":"C"}],"warp_events":[{"dest_map":"DYNAMIC"}]},
            {"id":"C","warp_events":[]},
            {"id":"D","connections":[]},
        ]

    def test_graph(self):
        graph, unresolved = build_graph(self.maps)
        self.assertEqual(graph["A"], {"B"})
        self.assertEqual(unresolved["DYNAMIC"], 1)

    def test_directed_reachability(self):
        graph, _ = build_graph(self.maps)
        self.assertEqual(reachable(graph,["A"]), {"A","B","C"})
        self.assertEqual(reachable(graph,["C"]), {"C"})

    def test_components(self):
        self.assertEqual(weak_components(build_graph(self.maps)[0]), [3,1])

    def test_bad_root(self):
        with self.assertRaises(ValueError):
            reachable(build_graph(self.maps)[0], ["missing"])

    def test_duplicate_map(self):
        with self.assertRaises(ValueError):
            build_graph(self.maps + [{"id":"A"}])


if __name__ == "__main__":
    unittest.main()
