"""Menu split (tools/gs_prims.py, tools/gs_menu.py, tools/gs_compare.py): synthetic dumps, no game data."""
import struct
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tests"))
import gs_compare  # noqa: E402
import gs_menu  # noqa: E402
import gs_prims  # noqa: E402
import gsdump  # noqa: E402
from test_gsdump import build, transfer  # noqa: E402


def quad(low, high=0):
    return struct.pack("<QQ", low, high)


def tag(nloop, flag, regs, prim=None):
    low = nloop | 1 << 15 | flag << 58 | (len(regs) & 15) << 60
    if prim is not None:
        low |= 1 << 46 | prim << 47
    return quad(low, sum(r << (4 * i) for i, r in enumerate(regs)))


def ad(*writes):
    return tag(len(writes), 0, [0xE]) + b"".join(quad(value, address) for address, value in writes)


def sprite(x0, y0, x1, y1, u0=0, v0=0, u1=1, v1=1):
    """Two PACKED vertices (UV then XYZ2) of a textured sprite; coordinates in pixels, offset 0."""
    def vertex(x, y, u, v):
        return quad(u * 16 | v * 16 << 32) + quad(int(x * 16) | int(y * 16) << 32)
    return (tag(1, 0, [3, 5, 3, 5], prim=6 | 1 << 4 | 1 << 8)
            + vertex(x0, y0, u0, v0) + vertex(x1, y1, u1, v1))


STATE = bytes(12) + b"\x01" + bytes(51)  # PRMODECONT = 1: attributes from PRIM
WIDTH_FBW = 20  # 1280 pixels
FRAME = WIDTH_FBW << 16
TEX0_A = 100 | 0 << 20  # TBP0 100, PSMCT32
TEX0_B = 200


def background(blend=False):
    """Two sprites, each 640x32 of the 1280-wide canvas, textured from CT32 blocks 100 and 200."""
    parts = []
    for texture, x0 in ((TEX0_A, 0), (TEX0_B, 640)):
        parts.append(ad((0x4C, FRAME), (0x06, texture), (0x18, 0)) + sprite(x0, 0, x0 + 640, 32))
    return b"".join(parts)


def upload(dbp, pixels):
    data = b"".join(bytes(p) for p in pixels)
    data += bytes(-len(data) % 16)
    return (ad((0x50, dbp << 32 | 1 << 48), (0x51, 0), (0x52, len(pixels) | 1 << 32), (0x53, 0))
            + tag(len(data) // 16, 2, [0]) + data)


class PrimTest(unittest.TestCase):
    def test_sprite_geometry_texture_and_frame(self):
        dump = gsdump.parse(build(transfer(3, background()), state=STATE))
        prims = gs_prims.primitives(dump)
        self.assertEqual(len(prims), 2)
        first = prims[0]
        self.assertEqual((first["tipo"], first["x0"], first["y0"], first["x1"], first["y1"]), ("sprite", 0, 0, 640, 32))
        self.assertEqual(first["quadro"]["largura"], 1280)
        self.assertEqual((first["textura"]["base"], first["textura"]["psm"]), (100, "PSMCT32"))
        self.assertEqual(prims[1]["x0"], 640)

    def test_upload_runs_are_located(self):
        pixels = [(10, 20, 30, 40)] * 8
        dump = gsdump.parse(build(transfer(3, upload(100, pixels)), state=STATE))
        runs = gs_prims.analyze(dump).runs
        self.assertEqual(len(runs), 1)
        self.assertEqual((runs[0]["tamanho"], runs[0]["destino"]["dbp"], runs[0]["destino"]["psm"]),
                         (32, 100, "PSMCT32"))


class VideoTest(unittest.TestCase):
    def test_find_video_and_ignore_blended_or_partial(self):
        found = gs_menu.find_video(gs_prims.analyze(gsdump.parse(build(transfer(3, background()), state=STATE))))
        self.assertEqual(found["texturas"], [100, 200])
        self.assertEqual(found["cobertura"], 1.0)
        # only the left half: it does not span the canvas width
        half = ad((0x4C, FRAME), (0x06, TEX0_A), (0x18, 0)) + sprite(0, 0, 640, 32)
        self.assertIsNone(gs_menu.find_video(gs_prims.analyze(gsdump.parse(build(transfer(3, half), state=STATE)))))

    def test_neutralize_changes_only_rgb_of_the_video_uploads(self):
        video = [(1, 2, 3, 77), (4, 5, 6, 88), (7, 8, 9, 99), (10, 11, 12, 66)]
        other = [(9, 9, 9, 9)] * 4
        raw = build(transfer(3, background() + upload(100, video) + upload(555, other)), state=STATE)
        dump = gsdump.parse(raw)
        analysis = gs_prims.analyze(dump)
        patched, changed = gs_menu.neutralize(raw, dump, analysis, [100, 200], 255)
        self.assertEqual(changed, 4)
        self.assertEqual(len(patched), len(raw))
        after = gsdump.parse(patched)
        self.assertEqual(gs_prims.analyze(after).prims, analysis.prims)  # nothing else moved
        data = b"".join(p.data for p in after.packets)
        self.assertIn(bytes((255, 255, 255, 77, 255, 255, 255, 88)), data)  # alpha kept
        self.assertIn(bytes((9, 9, 9, 9) * 4), data)  # another destination untouched
        self.assertEqual(sum(a != b for a, b in zip(raw, patched)), 12)

    def test_payload_offsets_match_packets(self):
        raw = build(transfer(3, background()) + struct.pack("<BB", 1, 0), state=STATE)
        dump = gsdump.parse(raw)
        offsets = gs_menu.payload_offsets(raw, dump)
        self.assertEqual(len(offsets), 2)
        self.assertEqual(raw[offsets[0]:offsets[0] + len(dump.packets[0].data)], dump.packets[0].data)


class ClassesTest(unittest.TestCase):
    def test_classes_and_agreement(self):
        black = bytes((0, 0, 0, 10, 10, 10, 0, 0, 0))
        white = bytes((255, 255, 255, 110, 110, 110, 5, 5, 5))
        classes = gs_compare.video_classes(black, white)
        self.assertEqual(classes, bytes((2, 1, 0)))
        image = bytes((0, 0, 0, 50, 50, 50, 9, 9, 9))
        expected = bytes((8, 8, 8, 50, 50, 50, 0, 0, 0))
        result = gs_compare.split_agreement(image, expected, classes)
        self.assertEqual(result["video"], {"parcela": 33.333, "porcentagem": 100.0})
        self.assertEqual(result["misto"]["porcentagem"], 100.0)
        self.assertEqual(result["jogo"]["porcentagem"], 0.0)  # 9 away from 0: outside ±8
        self.assertEqual(result["fora_do_video"]["porcentagem"], 50.0)
        self.assertEqual(result["total"]["porcentagem"], 66.667)
        self.assertEqual(gs_compare.agreement(image, expected, classes, [2], tolerance=0)["porcentagem"], 0.0)

    def test_empty_class_has_no_percentage(self):
        self.assertIsNone(gs_compare.agreement(bytes(3), bytes(3), bytes(1), [2])["porcentagem"])

    def test_instants_use_only_pixels_where_both_show_the_same_layer(self):
        classes = bytes((0, 0, 2, 2))
        a = {"image": bytes(12), "expected": bytes([0] * 6 + [100] * 6), "classes": classes}
        b = {"image": bytes([0] * 6 + [50] * 6), "expected": bytes([0] * 6 + [10] * 6), "classes": classes}
        result = gs_menu.instants(a, b)
        self.assertEqual(result["jogo"]["captura"], 100.0)
        self.assertEqual(result["video"]["captura"], 0.0)
        self.assertEqual(result["video"]["parcela"], 50.0)

    def test_menu_labels(self):
        self.assertEqual(gs_menu.menu_label("Justice_League_Heroes_SLUS-21304_20261209193639")[0], "menu principal")
        self.assertEqual(gs_menu.menu_label("Justice League Heroes_SLUS-21304_20261209193717.gs.xz")[0],
                         "poderes do Superman")
        self.assertIsNone(gs_menu.menu_label("Justice_League_Heroes_SLUS-21304_20261208230006"))

    def test_criterion_a_uses_only_the_region_outside_the_video_and_the_dump_own_limit(self):
        # pixel 0 game, 1 translucent, 2 video; the video pixel is wrong in the port and must not matter
        classes = bytes((0, 1, 2))
        expected = bytes((10, 10, 10, 50, 50, 50, 200, 200, 200))
        port = bytes((10, 10, 10, 50, 50, 50, 0, 0, 0))
        memory = bytes((10, 10, 10, 90, 90, 90, 200, 200, 200))  # PCSX2 memory composed: 1 of 2 outside right
        split = gs_menu.measure([port], expected, [classes], [{"campo": 0, "herdado": 0}], 0, memory)
        verdict = split["criterio_a"]
        self.assertEqual(verdict, {"port": 100.0, "limite": 50.0, "margem": 2.0, "passa": True,
                                   "so_jogo": {"port": 100.0, "limite": 100.0, "passa": True}})
        # the same port below the limit by more than the margin does not pass; exactly at limit - 2 passes
        self.assertTrue(gs_menu.criterion_a({"oficial": {"fora_do_video": {"porcentagem": 78.0}},
                                             "limite_memoria": {"fora_do_video": {"porcentagem": 80.0}}})["passa"])
        self.assertFalse(gs_menu.criterion_a({"oficial": {"fora_do_video": {"porcentagem": 77.9}},
                                              "limite_memoria": {"fora_do_video": {"porcentagem": 80.0}}})["passa"])
        # a dump with only video has nothing to judge
        none = gs_menu.measure([port], expected, [bytes((2, 2, 2))], [{"campo": 0, "herdado": 0}], 0, memory)
        self.assertIsNone(none["criterio_a"])

    def test_report_marks_criterion_a(self):
        import gs_report
        yes = {"criterio_a": {"port": 80.0, "limite": 80.0, "margem": 2.0, "passa": True}}
        no = {"criterio_a": {"port": 70.0, "limite": 80.0, "margem": 2.0, "passa": False}}
        self.assertEqual(gs_report.criterion_text(yes), "passa (80.0 ≥ 80.0 − 2)")
        self.assertEqual(gs_report.criterion_text(no), "não passa (70.0 < 80.0 − 2)")
        both = {"criterio_a": {**yes["criterio_a"], "so_jogo": {"port": 60.0, "limite": 80.0, "passa": False}}}
        self.assertEqual(gs_report.criterion_text(both),
                         "passa (80.0 ≥ 80.0 − 2); só jogo: não passa (60.0 < 80.0 − 2)")
        self.assertEqual(gs_report.criterion_text({"criterio_a": None}), "-")

    def test_no_video_means_everything_is_game(self):
        self.assertEqual(gs_menu.no_video_classes(bytes(12)), bytes(4))


if __name__ == "__main__":
    unittest.main()
