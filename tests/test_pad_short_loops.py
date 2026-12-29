"""Laços curtos com rótulo de entrada no meio (probe_compile.pad_short_loops)."""
from __future__ import annotations

import unittest

from decomp.tools import probe_compile as probe

ENTRY = "\tb\t$L18\n"


class EntryLabelTests(unittest.TestCase):
    def test_entry_label_in_the_middle_does_not_end_the_loop(self):
        head = ENTRY + "$L19:\n\tlb\t$3,0($4)\n$L18:\n\tbeq\t$3,$0,$L12\n\tli\t$2,10\n"
        tail = "\tbeql\t$3,$2,$L19\n"
        self.assertEqual(probe.pad_short_loops(head + tail), head + "\tnop\n" + tail)

    def assertUnchanged(self, text):
        self.assertEqual(probe.pad_short_loops(text), text)

    def test_label_that_is_not_the_entry_ends_the_loop(self):
        self.assertUnchanged("$L14:\n\tj\t$31\n$L8:\n\tli\t$2,3\n\tbne\t$3,$2,$L14\n")

    def test_adjacent_labels_end_the_loop(self):
        self.assertUnchanged(ENTRY + "$L7:\n$L18:\n\tlw\t$3,72($4)\n\tbeq\t$3,$0,$L6\n\tbne\t$2,$16,$L7\n")

    def test_loop_with_call_is_left_alone(self):
        self.assertUnchanged(ENTRY + "$L20:\n\tjal\tFUN_00119418\n$L18:\n\tjal\tFUN_00119690\n\tbne\t$2,$0,$L20\n")


if __name__ == "__main__":
    unittest.main()
