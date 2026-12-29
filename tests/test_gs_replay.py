"""port/graphics through synthetic dumps (no game data), plus checks on real dumps when present."""
import contextlib
import io
import os
import random
import struct
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402
import gs_compare  # noqa: E402
import gs_image  # noqa: E402
import gs_replay  # noqa: E402
import gs_report  # noqa: E402

VRAM = 4 << 20
CT32, CT24, CT16, T8, T4 = 0, 1, 2, 0x13, 0x14

PRIM, RGBAQ, UV, XYZ2, TEX0, XYOFFSET, SCISSOR, ALPHA, DIMX, DTHE = 0, 1, 3, 5, 6, 0x18, 0x40, 0x42, 0x44, 0x45
SCANMSK = 0x22
TEXA, COLCLAMP, TEST, FRAME, ZBUF, BITBLTBUF, TRXPOS, TRXREG, TRXDIR = 0x3B, 0x46, 0x47, 0x4C, 0x4E, 0x50, 0x51, 0x52, 0x53
SPRITE, TRIANGLE, LINE, LINE_STRIP = 6, 3, 1, 2
GOURAUD, TEXTURED, FOG, BLEND, AA1, UVMODE = 1 << 3, 1 << 4, 1 << 5, 1 << 6, 1 << 7, 1 << 8
CLAMP, CLAMPED = 0x08, 1 | 1 << 2  # CLAMP_1 and "clamp both axes"
Z_ALWAYS, Z_GEQUAL = 1 << 16 | 1 << 17, 1 << 16 | 2 << 17
WIDTH, HEIGHT = 64, 32  # the synthetic screen: frame buffer at block 0, FBW=1, CT32
TEXTURE, CLUT, ZBASE = 0x1000, 0x2000, 0x3000


# --- GIF packets -----------------------------------------------------------------------------

def quad(low, high=0):
    return struct.pack("<QQ", low, high)


def tag(nloop, flag, regs, prim=None):
    low = nloop | 1 << 15 | flag << 58 | (len(regs) & 15) << 60
    if prim is not None:
        low |= 1 << 46 | prim << 47
    return quad(low, sum(r << (4 * i) for i, r in enumerate(regs)))


def ad(*writes):
    return tag(len(writes), 0, [0xE]) + b"".join(quad(value, address) for address, value in writes)


def image(data):
    data += bytes(-len(data) % 16)
    return tag(len(data) // 16, 2, [0]) + data


def upload(bp, bw, psm, width, height, data):
    return ad((BITBLTBUF, bp << 32 | bw << 48 | psm << 56), (TRXPOS, 0), (TRXREG, width | height << 32),
              (TRXDIR, 0)) + image(data)


def xyz(x, y, z=0):
    return int(x * 16) | int(y * 16) << 16 | z << 32


def rgba(r, g, b, a=0x80):
    return r | g << 8 | b << 16 | a << 24 | 0x3F800000 << 32  # Q = 1.0


def uv(u, v):
    return int(u * 16) | int(v * 16) << 16


def setup(frame=0 | 1 << 16, test=Z_ALWAYS, zbuf=1 << 32):
    return ad((FRAME, frame), (SCISSOR, (WIDTH - 1) << 16 | (HEIGHT - 1) << 48), (XYOFFSET, 0),
              (TEST, test), (ZBUF, zbuf), (COLCLAMP, 1))


def sprite(x0, y0, x1, y1, color, z=0, flags=0):
    return ad((PRIM, SPRITE | flags), (RGBAQ, color), (XYZ2, xyz(x0, y0, z)), (XYZ2, xyz(x1, y1, z)))


def textured_sprite(x, y, width, height, flags=0):
    return ad((PRIM, SPRITE | TEXTURED | UVMODE | flags), (RGBAQ, rgba(128, 128, 128)), (UV, uv(0, 0)),
              (XYZ2, xyz(x, y)), (UV, uv(width, height)), (XYZ2, xyz(x + width, y + height)))


def line(points, color, flags=0, kind=LINE):
    """`points` are (x, y) or (x, y, z); `color` one color or one per point."""
    colors = color if isinstance(color, list) else [color] * len(points)
    writes = [(PRIM, kind | flags)]
    for point, value in zip(points, colors):
        writes += [(RGBAQ, value), (XYZ2, xyz(*point))]
    return ad(*writes)


def local_copy(source, destination, size, psm=CT32, dpsm=None, direction=0):
    """`source` and `destination` are (bp, x, y) in 64-pixel wide buffers."""
    (sbp, sx, sy), (dbp, dx, dy) = source, destination
    return ad((BITBLTBUF, sbp | 1 << 16 | psm << 24 | dbp << 32 | 1 << 48 | (psm if dpsm is None else dpsm) << 56),
              (TRXPOS, sx | sy << 16 | dx << 32 | dy << 48 | direction << 59),
              (TRXREG, size[0] | size[1] << 32), (TRXDIR, 2))


def tex0(bp, bw, psm, log_w, log_h, tfx=1, cbp=0, cpsm=0, tcc=1):
    cld = 1 if psm in (T8, T4) else 0
    return (bp | bw << 14 | psm << 20 | log_w << 26 | log_h << 30 | tcc << 34 | tfx << 35 | cbp << 37
            | cpsm << 51 | cld << 61)


# --- dump ------------------------------------------------------------------------------------

class VSync(int):
    """A VSync packet of this interlace field (None in `dump` is a VSync of field 0)."""


def dump(*transfers, smode2=0, display_height=HEIGHT, version=9, path=3, field=0):
    state = bytearray(425 + VRAM + 84)
    struct.pack_into("<I", state, 0, version)
    for offset, value in ((12, 1), (68, 1), (92, 3)):  # PRMODECONT, COLCLAMP, TRXDIR
        struct.pack_into("<Q", state, offset, value)
    privileged = bytearray(8192)
    struct.pack_into("<Q", privileged, 0, 2)  # PMODE: circuit 2
    struct.pack_into("<Q", privileged, 0x20, smode2)
    struct.pack_into("<Q", privileged, 0x90, 1 << 9)  # DISPFB2: base 0, FBW 1, CT32
    struct.pack_into("<Q", privileged, 0xA0, (WIDTH - 1) << 32 | (display_height - 1) << 44)
    screenshot = bytes(WIDTH * HEIGHT * 4)
    header = struct.pack("<9I", version, len(state), 36, 0, 0, WIDTH, HEIGHT, 36, len(screenshot))
    packets = b"".join(struct.pack("<BB", 1, 0 if t is None else int(t)) if t is None or isinstance(t, VSync)
                       else struct.pack("<BBI", 0, path, len(t)) + t for t in transfers)
    return (struct.pack("<II", 0xFFFFFFFF, len(header) + len(screenshot)) + header + screenshot
            + state + privileged + packets + struct.pack("<BB", 1, field))


# --- published layout of a PSMCT32 page, to read the VRAM the tool writes ------------------

BLOCKS32 = ((0, 1, 4, 5, 16, 17, 20, 21), (2, 3, 6, 7, 18, 19, 22, 23),
            (8, 9, 12, 13, 24, 25, 28, 29), (10, 11, 14, 15, 26, 27, 30, 31))
COLUMNS32 = ((0, 1, 4, 5, 8, 9, 12, 13), (2, 3, 6, 7, 10, 11, 14, 15))


def lit(pixels, color=None):
    """Positions that are not black (or that hold `color`)."""
    return {p for p, value in pixels.items() if (value == color if color else value != (0, 0, 0))}


def word32(x, y, bp=0, bw=1):
    page = (y // 32) * bw + x // 64
    block = BLOCKS32[(y % 32) // 8][(x % 64) // 8]
    return (bp + page * 32 + block) * 64 + (y % 8) // 2 * 16 + COLUMNS32[y % 2][x % 8]


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class ReplayTest(unittest.TestCase):
    scale = ()

    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build()

    def run_dump(self, data, *extra):
        """(report, {(x, y): (r, g, b)}, vram)"""
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / "t.gs").write_bytes(data)
            report = gs_replay.replay(self.exe, tmp / "t.gs", tmp / "out.ppm", ["--vram", tmp / "vram", *self.scale, *extra])
            width, height, rgb = gs_image.read_ppm(tmp / "out.ppm")
            pixels = {(x, y): tuple(rgb[(y * width + x) * 3:(y * width + x) * 3 + 3])
                      for y in range(height) for x in range(width)}
            return report, pixels, (tmp / "vram").read_bytes()

    def assertClean(self, report):
        self.assertEqual((report["primitivas_descartadas"], report["nao_suportado"]), ({}, {}))

    # -- addressing and upload --

    def test_addressing_of_each_format(self):
        # format: (bits, page size, bw, {(x, y): position in units of the format})
        cases = {
            CT32: (32, (64, 32), 1, {(1, 0): 1, (2, 0): 4, (0, 1): 2, (0, 2): 16, (8, 0): 64, (0, 8): 128,
                                     (63, 31): 2047}),
            CT16: (16, (64, 64), 1, {(1, 0): 2, (8, 0): 1, (0, 1): 4, (0, 2): 32, (16, 0): 256, (0, 8): 128,
                                     (63, 63): 4095}),
            T8: (8, (128, 64), 2, {(1, 0): 4, (8, 0): 2, (0, 1): 8, (0, 2): 33, (0, 4): 96, (0, 6): 65,
                                   (16, 0): 256, (0, 16): 512, (127, 63): 8191}),
            T4: (4, (128, 128), 2, {(1, 0): 8, (8, 0): 2, (0, 1): 16, (0, 2): 65, (0, 4): 192, (32, 0): 1024,
                                    (0, 16): 512, (127, 127): 16383}),
        }
        for psm, (size, (page_w, page_h), bw, positions) in cases.items():
            for (x, y), expected in positions.items():
                with self.subTest(psm=psm, x=x, y=y):
                    # Upload one pixel of ones at (x, y) and find it in memory.
                    mask = (1 << size) - 1
                    data = mask.to_bytes(max(1, size // 8), "little")
                    packet = ad((BITBLTBUF, TEXTURE << 32 | bw << 48 | psm << 56), (TRXPOS, x << 32 | y << 48),
                                (TRXREG, 1 | 1 << 32), (TRXDIR, 0)) + image(data)
                    vram = self.run_dump(dump(packet))[2]
                    changed = int.from_bytes(vram, "little")
                    low = (changed & -changed).bit_length() - 1
                    self.assertEqual(changed, mask << low)
                    self.assertEqual(low // size - TEXTURE * 256 * 8 // size, expected)

    def test_upload_fills_exactly_one_page(self):
        for psm, width, height, bw in ((CT32, 64, 32, 1), (CT16, 64, 64, 1), (T8, 128, 64, 2), (T4, 128, 128, 2),
                                       (0x0A, 64, 64, 1)):
            with self.subTest(psm=psm):
                vram = self.run_dump(dump(upload(TEXTURE, bw, psm, width, height, b"\xff" * 8192)))[2]
                start = TEXTURE * 256
                self.assertEqual(vram[start:start + 8192], b"\xff" * 8192)
                self.assertEqual(vram.count(0), VRAM - 8192)

    def test_upload_24_bits_split_between_transfers(self):
        before = upload(0, 1, CT32, 8, 8, struct.pack("<I", 0xAA000000) * 64)
        packet = upload(0, 1, CT24, 8, 8, b"".join(bytes((i, 2 * i, 3 * i)) for i in range(64)))
        cut = 16 * 7 + 5  # inside a quadword, and inside a pixel
        report, pixels, vram = self.run_dump(dump(before, packet[:cut], packet[cut:]))
        self.assertEqual(report["uploads"], 2)
        for x, y in ((0, 0), (5, 3), (7, 7)):
            i = y * 8 + x
            self.assertEqual(pixels[x, y], (i, 2 * i, 3 * i))
            self.assertEqual(vram[word32(x, y) * 4 + 3], 0xAA)  # upper byte kept

    # -- textures and CLUT --

    def test_clut_psmt8_csm1(self):
        palette = bytearray(16 * 16 * 4)
        for i in range(256):  # CSM1: entries 0-7 and 8-15 are two rows of the left half, 16-31 of the right
            x, y = (i & 7) + 8 * (i >> 4 & 1), (i >> 3 & 1) + 2 * (i >> 5)
            struct.pack_into("<4B", palette, (y * 16 + x) * 4, i, 255 - i, i ^ 0x55, 0x80)
        indices = bytes((y * 16 + x) for y in range(16) for x in range(16))
        report, pixels, _ = self.run_dump(dump(
            upload(CLUT, 1, CT32, 16, 16, bytes(palette)), upload(TEXTURE, 2, T8, 16, 16, indices),
            setup() + ad((TEX0, tex0(TEXTURE, 2, T8, 4, 4, cbp=CLUT))) + textured_sprite(0, 0, 16, 16)))
        self.assertClean(report)
        for i in range(256):
            self.assertEqual(pixels[i % 16, i // 16], (i, 255 - i, i ^ 0x55), i)

    def test_clut_psmt4_16_bit_and_texa(self):
        # 16 colors in 8x2: red = index; entry 15 has the alpha bit.
        palette = struct.pack("<16H", *[i | (0x8000 if i == 15 else 0) for i in range(16)])
        palette = palette[:16] + bytes(112) + palette[16:] + bytes(112)  # two rows of a 64-wide transfer
        indices = bytes((2 * i) | (2 * i + 1) << 4 for i in range(8))
        blend = ad((TEXA, 0x80 | 0x40 << 32), (ALPHA, 0 | 2 << 2 | 0 << 4 | 2 << 6))  # Cs * As >> 7
        report, pixels, _ = self.run_dump(dump(
            upload(CLUT, 1, CT16, 64, 2, palette), upload(TEXTURE, 2, T4, 16, 1, indices),
            setup() + blend + ad((TEX0, tex0(TEXTURE, 2, T4, 4, 0, cbp=CLUT, cpsm=CT16)))
            + textured_sprite(0, 0, 16, 1, flags=BLEND)))
        self.assertClean(report)
        self.assertEqual(pixels[1, 0], (8, 0, 0))  # TA0 = 0x80 keeps the color
        self.assertEqual(pixels[14, 0], (14 * 8, 0, 0))
        self.assertEqual(pixels[15, 0], (15 * 8 * 0x40 >> 7, 0, 0))  # TA1 = 0x40 halves it

    # -- GIF --

    def test_giftag_packed_reglist_adc_and_split(self):
        # PACKED with PRE/PRIM: a sprite through RGBAQ + XYZ2, another one with ADC (not drawn).
        def packed_color(r, g, b):
            return quad(r | g << 32, b | 0x80 << 32)

        def packed_xyz(x, y, adc=0):
            return quad(x * 16 | (y * 16) << 32, adc << 47)

        packed = tag(2, 0, [RGBAQ, XYZ2, XYZ2], prim=SPRITE) + (
            packed_color(10, 20, 30) + packed_xyz(0, 0) + packed_xyz(8, 8)
            + packed_color(99, 99, 99) + packed_xyz(16, 0) + packed_xyz(24, 8, adc=1))
        # REGLIST with an odd register count: the last half of the second quadword is padding.
        reglist = tag(1, 1, [RGBAQ, XYZ2, XYZ2]) + quad(rgba(40, 50, 60), xyz(32, 0)) + quad(xyz(40, 8), 0xDEAD)
        data = setup() + packed + ad((PRIM, SPRITE)) + reglist
        report, pixels, _ = self.run_dump(dump(data[:50], data[50:151], data[151:]))
        self.assertClean(report)
        self.assertEqual(report["primitivas_desenhadas"], {"sprite": 2})
        self.assertEqual((pixels[4, 4], pixels[20, 4], pixels[36, 4]), ((10, 20, 30), (0, 0, 0), (40, 50, 60)))

    # -- drawing --

    def test_sprite_coverage_scissor_and_gouraud_triangle(self):
        triangle = ad((PRIM, TRIANGLE | GOURAUD), (RGBAQ, rgba(200, 0, 0)), (XYZ2, xyz(16, 8)),
                      (RGBAQ, rgba(0, 200, 0)), (XYZ2, xyz(48, 8)), (RGBAQ, rgba(0, 0, 200)), (XYZ2, xyz(16, 24)))
        report, pixels, _ = self.run_dump(dump(setup() + sprite(2, 3, 10, 7, rgba(1, 2, 3))
                                               + sprite(60, 28, 80, 40, rgba(7, 7, 7)) + triangle))
        self.assertClean(report)
        # Left/top edges are drawn, right/bottom are not.
        self.assertEqual([pixels[p] for p in ((2, 3), (9, 6), (10, 3), (2, 7), (1, 3), (2, 2))],
                         [(1, 2, 3), (1, 2, 3), (0, 0, 0), (0, 0, 0), (0, 0, 0), (0, 0, 0)])
        self.assertEqual(pixels[63, 31], (7, 7, 7))
        self.assertEqual(pixels[16, 8], (200, 0, 0))
        self.assertEqual(pixels[32, 8], (100, 100, 0))
        self.assertEqual(pixels[16, 16], (100, 0, 100))

    def test_blend_alpha_test_and_depth(self):
        # (Cs - Cd) * As + Cd with As = 0x40.
        blended = ad((ALPHA, 0 | 1 << 2 | 0 << 4 | 1 << 6)) + sprite(0, 0, 8, 8, rgba(200, 10, 100)) \
            + sprite(0, 0, 8, 8, rgba(100, 210, 100, 0x40), flags=BLEND)
        # Alpha GREATER 0x80, fail = KEEP: the second sprite fails.
        alpha_test = ad((TEST, 1 | 6 << 1 | 0x80 << 4 | Z_ALWAYS)) + sprite(8, 0, 16, 8, rgba(5, 5, 5, 0x81)) \
            + sprite(8, 0, 16, 8, rgba(9, 9, 9, 0x80))
        # Z GEQUAL with writes: the farther (smaller Z) sprite drawn later loses.
        depth = ad((TEST, Z_GEQUAL), (ZBUF, ZBASE // 32 | 2 << 24)) + sprite(16, 0, 24, 8, rgba(11, 0, 0), z=1000) \
            + sprite(16, 0, 24, 8, rgba(22, 0, 0), z=999) + sprite(20, 0, 24, 8, rgba(33, 0, 0), z=1000)
        report, pixels, _ = self.run_dump(dump(setup() + blended + alpha_test + depth))
        self.assertClean(report)
        self.assertEqual(pixels[4, 4], (150, 110, 100))
        self.assertEqual(pixels[12, 4], (5, 5, 5))
        self.assertEqual((pixels[17, 4], pixels[22, 4]), ((11, 0, 0), (33, 0, 0)))

    def test_16_bit_target_dither_and_frame_as_texture(self):
        # Draw into a CT16 buffer with dithering, then sample it into the screen.
        offscreen = TEXTURE // 32 | 1 << 16 | CT16 << 24
        dimx = sum((value & 7) << (4 * i) for i, value in enumerate([-4, 3] * 8))
        draw = setup(frame=offscreen) + ad((DTHE, 1), (DIMX, dimx)) + sprite(0, 0, 8, 8, rgba(100, 100, 100)) \
            + ad((DTHE, 0), (FRAME, 1 << 16), (TEX0, tex0(TEXTURE, 1, CT16, 3, 3, tcc=0))) \
            + textured_sprite(0, 0, 8, 8)
        report, pixels, _ = self.run_dump(dump(draw))
        self.assertClean(report)
        self.assertEqual(pixels[0, 0], (96, 96, 96))  # (100 - 4) truncated to 5 bits
        self.assertEqual(pixels[1, 0], (96, 96, 96))  # (100 + 3) truncated
        self.assertEqual(pixels[7, 7], (96, 96, 96))

    def test_interlaced_frame_mode_halves_the_buffer_height(self):
        draw = setup() + sprite(0, 0, WIDTH, HEIGHT // 2, rgba(50, 60, 70))
        pixels = self.run_dump(dump(draw, smode2=3, display_height=HEIGHT))[1]
        self.assertEqual((pixels[0, 0], pixels[63, 31]), ((50, 60, 70), (50, 60, 70)))

    def gradient_dump(self, field, first=None):
        """Buffer line y holds red = 8 * y (32 lines); the last VSync is of `field`."""
        draw = setup() + b"".join(sprite(0, y, WIDTH, y + 1, rgba(8 * y, 0, 0)) for y in range(HEIGHT))
        return dump(draw, *([] if first is None else [VSync(first)]), smode2=3, display_height=2 * HEIGHT, field=field)

    def test_output_stretch_puts_first_and_last_lines_on_the_edges_and_offsets_by_field(self):
        rows = 65  # 32 buffer lines -> 65 output lines: step 31 / 64 buffer lines
        for field, offset in ((0, -0.05), (1, -0.4)):
            pixels = self.run_dump(self.gradient_dump(field), "--size", f"{WIDTH}x{rows}")[1]
            for row in (0, 1, 32, 63, 64):
                expected = min(max(row * 31 / 64 + offset, 0), 31) * 8
                self.assertAlmostEqual(pixels[5, row][0], expected, delta=1.01, msg=f"campo {field}, linha {row}")
            self.assertEqual(pixels[5, 0][0], 0)  # the first line is not blended with anything above it

    def two_field_buffers(self, field):
        """Buffer at page 0 (shown at the last VSync, of `field`) all red 100; the other, at page 1 (shown before),
        all red 200. Interlaced frame mode, 32 lines per buffer."""
        def snapshot(page):
            privileged = bytearray(8192)
            struct.pack_into("<Q", privileged, 0, 2)
            struct.pack_into("<Q", privileged, 0x20, 3)
            struct.pack_into("<Q", privileged, 0x90, page | 1 << 9)
            struct.pack_into("<Q", privileged, 0xA0, (WIDTH - 1) << 32 | (2 * HEIGHT - 1) << 44)
            return bytes(privileged)
        draw = (setup(frame=0 | 1 << 16) + sprite(0, 0, WIDTH, HEIGHT, rgba(100, 0, 0))
                + setup(frame=1 | 1 << 16) + sprite(0, 0, WIDTH, HEIGHT, rgba(200, 0, 0)))
        base = dump(draw, smode2=3, display_height=2 * HEIGHT, field=0)[:-2]  # without the closing VSync
        privileged = lambda page: struct.pack("<B", 3) + snapshot(page)  # noqa: E731
        return (base + privileged(1) + struct.pack("<BB", 1, 1 - field) + privileged(0) + struct.pack("<BB", 1, field))

    def test_weave_puts_each_field_buffer_on_the_lines_of_its_parity(self):
        rows = 127  # 64 woven lines -> 127 output lines: step 0.5, so row 2k+1 is woven line k - 0.5 + 0.5 = k exactly
        for field, shown in ((0, (100, 200)), (1, (200, 100))):
            pixels = self.run_dump(self.two_field_buffers(field), "--size", f"{WIDTH}x{rows}", "--weave")[1]
            for k in range(1, 6):
                self.assertEqual(pixels[5, 2 * k + 1][0], shown[k % 2], msg=f"campo {field}, linha tecida {k}")
        # without --weave (the default) only the displayed buffer is used, whatever the field
        pixels = self.run_dump(self.two_field_buffers(0), "--size", f"{WIDTH}x{rows}")[1]
        self.assertEqual({pixels[5, row][0] for row in range(rows)}, {100})

    def test_weave_is_not_used_at_the_buffers_own_size_nor_with_one_buffer(self):
        pixels = self.run_dump(self.two_field_buffers(0), "--size", f"{WIDTH}x{HEIGHT}", "--weave")[1]
        self.assertEqual({pixels[5, row][0] for row in range(HEIGHT)}, {100})  # copied as it is
        draw = setup() + sprite(0, 0, WIDTH, HEIGHT, rgba(100, 0, 0))
        pixels = self.run_dump(dump(draw, smode2=3, display_height=2 * HEIGHT), "--size", f"{WIDTH}x127", "--weave")[1]
        self.assertEqual({pixels[5, row][0] for row in range(127)}, {100})  # no second buffer in the dump

    def test_horizontal_stretch_keeps_the_first_and_last_columns(self):
        draw = setup() + sprite(0, 0, 1, HEIGHT, rgba(200, 0, 0)) + sprite(WIDTH - 1, 0, WIDTH, HEIGHT, rgba(0, 200, 0))
        pixels = self.run_dump(dump(draw, smode2=3, display_height=2 * HEIGHT), "--size", "127x32")[1]
        self.assertEqual((pixels[0, 3][0], pixels[126, 3][1]), (200, 200))
        self.assertEqual((pixels[1, 3][0] < 200, pixels[125, 3][1] < 200), (True, True))

    def test_report_gives_the_field_of_every_frame_and_of_the_start(self):
        draw = setup() + sprite(0, 0, 8, 8, rgba(1, 2, 3))
        report = self.run_dump(dump(draw, VSync(1), None, smode2=3, display_height=2 * HEIGHT, field=1))[0]
        # The screenshot is of the field before the first VSync's.
        self.assertEqual(report["quadro_inicial"]["campo"], 0)
        self.assertEqual([frame["campo"] for frame in report["quadros_detalhe"]], [1, 0, 1])

    # -- lines --

    def test_line_covers_the_first_point_and_not_the_last(self):
        white = rgba(255, 255, 255)
        cases = {
            "horizontal": (((2, 3), (10, 3)), {(x, 3) for x in range(2, 10)}),
            "para a esquerda": (((10, 3), (2, 3)), {(x, 3) for x in range(3, 11)}),
            "vertical": (((5, 2), (5, 9)), {(5, y) for y in range(2, 9)}),
            "para cima": (((5, 9), (5, 2)), {(5, y) for y in range(3, 10)}),
            "diagonal": (((0, 0), (8, 8)), {(i, i) for i in range(8)}),
            "diagonal ao contrário": (((8, 8), (0, 0)), {(i, i) for i in range(1, 9)}),
        }
        for name, (points, expected) in cases.items():
            with self.subTest(name):
                report, pixels, _ = self.run_dump(dump(setup() + line(points, white)))
                self.assertClean(report)
                self.assertEqual(report["primitivas_desenhadas"], {"linha": 1})
                self.assertEqual(lit(pixels), expected)

    def test_line_slope_has_one_pixel_per_step(self):
        for end in ((20, 7), (7, 20), (20, -9), (-13, 5)):
            with self.subTest(end=end):
                points = ((30, 12), (30 + end[0], 12 + end[1]))
                pixels = self.run_dump(dump(setup() + line(points, rgba(9, 9, 9))))[1]
                major = 0 if abs(end[0]) >= abs(end[1]) else 1
                found = sorted(p[major] for p in lit(pixels))
                self.assertEqual(len(found), len(set(found)))
                self.assertEqual(len(found), abs(end[major]))

    def test_line_strip_gouraud_and_flat_color(self):
        red, green = rgba(0, 0, 0), rgba(160, 80, 0)
        strip = line([(0, 4), (16, 4), (16, 12)], [red, green, red], flags=GOURAUD, kind=LINE_STRIP)
        flat = line([(0, 20), (8, 20)], [rgba(1, 2, 3), rgba(4, 5, 6)])
        report, pixels, _ = self.run_dump(dump(setup() + strip + flat))
        self.assertClean(report)
        self.assertEqual(report["primitivas_desenhadas"], {"line_strip": 2, "linha": 1})
        self.assertEqual([pixels[x, 4] for x in (4, 8, 12)], [(40, 20, 0), (80, 40, 0), (120, 60, 0)])
        self.assertEqual([pixels[16, y] for y in (4, 8, 11)], [(160, 80, 0), (80, 40, 0), (20, 10, 0)])
        self.assertEqual(lit(pixels, (4, 5, 6)), {(x, 20) for x in range(8)})  # flat: the last vertex

    def test_line_scissor_blend_alpha_test_and_depth(self):
        background = sprite(0, 0, 16, 8, rgba(200, 10, 100))
        blended = ad((ALPHA, 0 | 1 << 2 | 0 << 4 | 1 << 6)) + line([(0, 1), (8, 1)], rgba(100, 210, 100, 0x40), BLEND)
        alpha_test = ad((TEST, 1 | 6 << 1 | 0x80 << 4 | Z_ALWAYS)) + line([(0, 2), (8, 2)], rgba(9, 9, 9, 0x80))
        scissor = ad((TEST, Z_ALWAYS), (SCISSOR, 4 | 6 << 16 | 31 << 48)) + line([(0, 3), (16, 3)], rgba(1, 1, 1))
        depth = ad((SCISSOR, 63 << 16 | 31 << 48), (TEST, Z_GEQUAL), (ZBUF, ZBASE // 32 | 2 << 24)) \
            + sprite(8, 16, 24, 17, rgba(11, 0, 0), z=1000) + line([(0, 16, 500), (32, 16, 500)], rgba(22, 0, 0))
        report, pixels, _ = self.run_dump(dump(setup() + background + blended + alpha_test + scissor + depth))
        self.assertClean(report)
        self.assertEqual(pixels[4, 1], (150, 110, 100))
        self.assertEqual(pixels[4, 2], (200, 10, 100))
        self.assertEqual(lit(pixels, (1, 1, 1)), {(4, 3), (5, 3), (6, 3)})
        self.assertEqual((pixels[4, 16], pixels[12, 16], pixels[28, 16]), ((22, 0, 0), (11, 0, 0), (22, 0, 0)))

    def test_textured_line(self):
        texels = b"".join(struct.pack("<4B", i * 10, i, 0, 0x80) for i in range(8))
        draw = setup() + ad((TEX0, tex0(TEXTURE, 1, CT32, 3, 0)),
                            (PRIM, LINE | TEXTURED | UVMODE), (RGBAQ, rgba(128, 128, 128)),
                            (UV, uv(0, 0)), (XYZ2, xyz(4, 5)), (UV, uv(8, 0)), (XYZ2, xyz(12, 5)))
        report, pixels, _ = self.run_dump(dump(upload(TEXTURE, 1, CT32, 8, 1, texels), draw))
        self.assertClean(report)
        self.assertEqual([pixels[4 + i, 5] for i in range(8)], [(i * 10, i, 0) for i in range(8)])

    # -- local -> local --

    def test_local_copy_of_what_was_just_drawn(self):
        # The source is still only in the renderer's copy of the target, and so is the destination.
        draw = setup() + sprite(0, 0, 8, 8, rgba(10, 20, 30)) + local_copy((0, 0, 0), (0, 16, 4), (8, 8)) \
            + sprite(0, 0, 8, 8, rgba(40, 50, 60))
        report, pixels, _ = self.run_dump(dump(draw))
        self.assertClean(report)
        self.assertEqual(report["copias_locais"], 1)
        self.assertEqual(lit(pixels, (10, 20, 30)), {(x, y) for x in range(16, 24) for y in range(4, 12)})
        self.assertEqual(pixels[4, 4], (40, 50, 60))

    def test_local_copy_16_bits_and_overlap_direction(self):
        data = struct.pack("<8H", *range(1, 9))
        row = upload(TEXTURE, 1, CT16, 8, 1, data)
        # One pixel to the right, over itself: right to left keeps the values, left to right smears.
        for direction, expected in ((2, [1, 1, 2, 3, 4, 5, 6, 7, 8]), (0, [1] * 9)):
            with self.subTest(direction=direction):
                report, _, vram = self.run_dump(dump(row, local_copy((TEXTURE, 0, 0), (TEXTURE, 1, 0), (8, 1),
                                                                     CT16, direction=direction),
                                                     local_copy((TEXTURE, 0, 0), (CLUT, 0, 0), (9, 1), CT16)))
                self.assertClean(report)
                # The copy at CLUT is of the 9 pixels, in the same order; PSMCT16 columns of row 0:
                halves = struct.unpack_from("<128H", vram, CLUT * 256)
                columns = (0, 2, 8, 10, 16, 18, 24, 26, 1)
                self.assertEqual([halves[c] for c in columns], expected)

    def test_local_copy_between_different_sizes_is_reported(self):
        report = self.run_dump(dump(local_copy((0, 0, 0), (TEXTURE, 0, 0), (8, 8), CT32, dpsm=CT16)))[0]
        self.assertEqual(report["nao_suportado"], {"cópia local -> local em formato não suportado: 0 -> 2": 1})
        self.assertEqual(report["copias_locais"], 0)

    # -- sampling what is being drawn --

    def copy_sprite(self, u, x):
        return ad((PRIM, SPRITE | TEXTURED | UVMODE), (RGBAQ, rgba(128, 128, 128)), (UV, uv(u, 0)),
                  (XYZ2, xyz(x, 0)), (UV, uv(u + 8, 8)), (XYZ2, xyz(x + 8, 8)))

    def test_a_primitive_sees_what_the_same_batch_drew_before_it(self):
        draw = setup() + sprite(0, 0, 8, 8, rgba(10, 20, 30)) \
            + ad((TEX0, tex0(0, 1, CT32, 6, 5)), (CLAMP, CLAMPED)) + self.copy_sprite(0, 16) + self.copy_sprite(16, 32)
        report, pixels, _ = self.run_dump(dump(draw))
        self.assertClean(report)
        self.assertEqual(report["lotes_divididos_por_leitura"], 1)
        self.assertEqual((pixels[20, 4], pixels[36, 4]), ((10, 20, 30), (10, 20, 30)))

    def test_same_page_without_a_shared_block_is_not_a_read_of_itself(self):
        draw = setup() + sprite(0, 0, 8, 8, rgba(10, 20, 30)) \
            + ad((TEX0, tex0(0, 1, CT32, 6, 5)), (CLAMP, CLAMPED)) + self.copy_sprite(0, 24) + self.copy_sprite(0, 40)
        report, pixels, _ = self.run_dump(dump(draw))
        self.assertClean(report)
        self.assertEqual(report["lotes_divididos_por_leitura"], 0)
        self.assertEqual((pixels[28, 4], pixels[44, 4]), ((10, 20, 30), (10, 20, 30)))

    def test_a_primitive_over_its_own_texture_sees_the_image_before_it(self):
        stripes = b"".join(sprite(x, 0, x + 1, 8, rgba(x + 1, 0, 0)) for x in range(16))
        draw = setup() + stripes + ad((TEX0, tex0(0, 1, CT32, 6, 5)), (CLAMP, CLAMPED)) + self.copy_sprite(0, 4)
        report, pixels, _ = self.run_dump(dump(draw))
        self.assertEqual(report["nao_suportado"], {
            "primitiva que lê como textura o que ela mesma desenha (vê a imagem anterior a ela)": 1})
        self.assertEqual([pixels[x, 4][0] for x in range(4, 12)], list(range(1, 9)))

    def strips(self, seed, regs, prepare, whole=True, flat=False, inside=False):
        """A dump of random triangle strips as the VU1 programs send them, or the same registers one at a time."""
        rng = random.Random(seed)
        draw = b""
        for _ in range(12):
            vertices = []
            for i in range(rng.choice((2, 3, 5, 24))):
                x, y = (rng.randrange(32 * 16, 60 * 16), rng.randrange(28 * 16)) if inside else (rng.randrange(-300, 1400), rng.randrange(-300, 900))
                z = 0x123456 if flat else rng.choice((0, 5, 0xFFFFFF, rng.randrange(1 << 24)))
                vertices.append(((rng.randrange(1 << 9), rng.randrange(1 << 9)), [rng.randrange(256) for _ in range(4)], x + 1024, y + 1024, z, rng.random() < .25))
            draw += ad((PRIM, 4 | GOURAUD | TEXTURED | UVMODE))
            if whole:
                draw += tag(len(vertices), 0, regs)
            for (u, v), color, x, y, z, adc in vertices:
                if whole:
                    # The bits that the GS does not look at are not zero.
                    quads = {UV: quad(u | 0xABCDC000 | v << 32), RGBAQ: quad(color[0] | 0x5500 | color[1] << 32, color[2] | color[3] << 32),
                             4: quad(x | 0x70000 | y << 32, z << 4 | 7 | adc << 47), 15: quad(1, 2)}
                    draw += b"".join(quads[r] for r in regs)
                else:
                    r, g, b, a = color
                    draw += ad((UV, u | v << 16), (RGBAQ, rgba(r, g, b, a)), (0xC if adc else 4, x | y << 16 | z << 32))
            # What comes after goes on from the last two vertices.
            draw += ad((UV, uv(3, 5)), (RGBAQ, rgba(9, 200, 30)), (4, (40 * 16 + 1024) | (20 * 16 + 1024) << 16 | 77 << 32))
        texels = upload(TEXTURE, 1, CT32, 64, 32, rng.randbytes(64 * 32 * 4))
        return self.run_dump(dump(texels, prepare + ad((XYOFFSET, 1024 | 1024 << 32)) + draw))

    def test_a_whole_strip_is_the_same_as_its_vertices_one_by_one(self):
        depth = ZBASE // 32 | 1 << 24
        texture = ad((TEX0, tex0(TEXTURE, 1, CT32, 6, 5, tfx=0)), (CLAMP, CLAMPED))
        inner = ad((SCISSOR, 5 | 50 << 16 | 3 << 32 | 27 << 48))
        itself = ad((TEX0, tex0(0, 1, CT32, 6, 5, tfx=0)), (CLAMP, CLAMPED))
        first = sprite(0, 0, 32, 32, rgba(90, 140, 200))
        cases = [([UV, RGBAQ, 4], setup(test=Z_GEQUAL, zbuf=depth) + texture, {}), ([UV, RGBAQ, 15, 4], setup(test=Z_GEQUAL, zbuf=depth) + inner + texture, {}),
                 ([15, UV, RGBAQ, 4], setup(test=Z_GEQUAL, zbuf=depth) + inner + texture, {"flat": True}),
                 ([UV, 15, RGBAQ, 4], setup(test=Z_GEQUAL, zbuf=depth) + first + itself, {"inside": True}),
                 ([UV, RGBAQ, 4], setup(test=Z_GEQUAL, zbuf=depth) + first + itself, {})]  # reads what it draws: goes vertex by vertex
        for seed, (regs, prepare, how) in enumerate(cases):
            with self.subTest(regs=regs, **how):
                report, got, vram = self.strips(seed, regs, prepare, **how)
                other, want, memory = self.strips(seed, regs, prepare, whole=False, **how)
                whole = report.pop("faixas_em_bloco")
                self.assertTrue(0 < whole < 6 if seed == 4 else whole > 6, whole)
                self.assertEqual(other.pop("faixas_em_bloco"), 0)
                self.assertGreater(len(set(want.values())), 100)
                self.assertEqual({k: (report[k], other[k]) for k in report if report[k] != other[k] and k != "bytes"}, {})
                self.assertTrue(got == want, [(p, got[p], want[p]) for p in want if got[p] != want[p]][:5])
                self.assertTrue(vram == memory)

    def test_a_texture_in_another_format_of_what_was_drawn(self):
        """The texels of a target in another format come straight from it: same picture as when they are in local memory."""
        rng = random.Random(4)
        colors = [rgba(rng.randrange(256), rng.randrange(256), rng.randrange(256), rng.randrange(256)) for _ in range(128)]
        palette = rng.randbytes(1024)
        for frame, psm, late, mended in ((CT32, T8, 0, 1), (CT32, T4, 0, 1), (CT32, CT16, 0, 1), (CT32, CT24, 1, 1), (CT32, T8, 1, 1), (CT16, T8, 0, 1), (CT16, T4, 1, 1),
                                         (CT16, CT32, 0, 0)):
            with self.subTest(frame=frame, texture=psm, late=late):
                pages = frame << 24 | 1 << 16
                noise = b"".join(sprite(i % 16, i // 16, i % 16 + 1, i // 16 + 1, color) for i, color in enumerate(colors))
                over = upload(0, 1, frame, 8, 8, rng.randbytes(256 if frame == CT32 else 128)) if late else b""
                clut = upload(CLUT, 1, CT32, 16, 16, palette)
                use = setup(TEXTURE // 32 | 1 << 16) + ad((TEXA, 0x30 | 1 << 15 | 0x70 << 32), (TEX0, tex0(0, 1, psm, 6, 5, cbp=CLUT)), (CLAMP, CLAMPED)) \
                    + textured_sprite(0, 0, 32, 16)
                show = setup() + ad((TEX0, tex0(TEXTURE, 1, CT32, 6, 5))) + textured_sprite(0, 0, WIDTH, HEIGHT)
                draw = setup(frame=pages) + noise + over
                straight, got, vram = self.run_dump(dump(clut, draw, use, show))
                # The VSync brings the drawn page back to local memory first.
                settled, want, other = self.run_dump(dump(clut, draw, None, use, show))
                self.assertEqual(straight["texturas_emendadas"], mended)
                self.assertEqual(settled["texturas_emendadas"], 0)
                self.assertGreater(len(set(want.values())), 12)
                self.assertEqual(got, want)
                self.assertEqual(vram, other)

    def test_surfaces_start_from_memory_and_take_what_is_uploaded_later(self):
        color = lambda x, y, k: (x * 3 + k, y * 7, 50 + k)
        texels = lambda width, height, k: b"".join(struct.pack("<4B", *color(x, y, k), 0x80) for y in range(height) for x in range(width))
        draw = setup() + sprite(20, 10, 24, 12, rgba(1, 2, 3)) + sprite(0, 0, 1, 1, rgba(1, 2, 3))
        want = {(x, y): color(x, y, 0) for x in range(WIDTH) for y in range(HEIGHT)}
        want |= {(x, y): (1, 2, 3) for x in range(20, 24) for y in range(10, 12)} | {(0, 0): (1, 2, 3)}
        report, pixels, _ = self.run_dump(dump(upload(0, 1, CT32, WIDTH, HEIGHT, texels(WIDTH, HEIGHT, 0)), draw))
        self.assertClean(report)
        self.assertEqual(pixels, want)
        report, pixels, _ = self.run_dump(dump(upload(0, 1, CT32, WIDTH, HEIGHT, texels(WIDTH, HEIGHT, 0)), draw, upload(0, 1, CT32, 16, 8, texels(16, 8, 9)),
                                               sprite(40, 8, 44, 10, rgba(4, 5, 6))))
        self.assertClean(report)
        want |= {(x, y): color(x, y, 9) for x in range(16) for y in range(8)} | {(x, y): (4, 5, 6) for x in range(40, 44) for y in range(8, 10)}
        self.assertEqual(pixels, want)

    def test_a_draw_that_ends_where_the_depth_begins(self):
        """The last line of a sprite is the one before its bottom edge: a fade of the whole picture leaves the depth, next in memory, where it is."""
        scissor = ad((SCISSOR, (WIDTH - 1) << 16 | 99 << 48))
        near = setup(test=Z_GEQUAL, zbuf=2) + scissor + b"".join(sprite(8 * i, 0, 8 * i + 8, 64, rgba(9 * i, 7, 5), z=i + 1) for i in range(8))
        fade = ad((ALPHA, 0 | 1 << 2 | 0 << 4 | 1 << 6), (TEST, Z_ALWAYS), (ZBUF, 2 | 1 << 32))
        for bottom, reads in ((64, 2), (64 + 1 / 16, 3)):  # the color and the depth, at the end; one more line drives the picture out before
            with self.subTest(bottom=bottom):
                draw = near + fade + sprite(0, 0, 64, bottom, rgba(0, 0, 0, 0x40), flags=BLEND)
                straight, got, vram = self.run_dump(dump(draw))
                _, want, memory = self.run_dump(dump(near, None, setup() + scissor + fade + sprite(0, 0, 64, bottom, rgba(0, 0, 0, 0x40), flags=BLEND)))
                self.assertEqual(straight["copias_para_a_memoria"], reads)
                self.assertEqual(len(set(want.values())), 8)
                self.assertEqual(got, want)
                self.assertTrue(vram == memory)

    def cleared(self, page, psm, color, lines, how=""):
        """A target that starts with two sprites, side by side, over all that it has."""
        blend = BLEND if how == "blend" else 0
        return ad((FRAME, page | 1 << 16 | psm << 24 | (0xFF << 32 if how == "mask" else 0)), (SCISSOR, (62 if how == "scissor" else 63) << 16 | (lines - 1) << 48), (XYOFFSET, 0),
                  (ZBUF, 1 << 32), (COLCLAMP, 1), (ALPHA, 0 | 1 << 2 | 0 << 4 | 1 << 6), (TEST, Z_ALWAYS | (1 | (3 if how == "color" else 1) << 12 if how in ("never", "color") else 0))) \
            + sprite(0, 1 if how == "top" else 0, 32, lines, color, flags=blend) + sprite(33 if how == "gap" else 32, 0, 64, lines, color, flags=blend)

    def test_targets_that_take_the_place_of_each_other(self):
        """One that is cleared as a whole does not bring back what was there, and what is left of the other one is not lost."""
        target = lambda page, k: self.cleared(page, CT32, rgba(k, 2 * k, 3, k), 64, "never") + sprite(k, 5, k + 9, 60, rgba(200, k, 9))
        report, _, vram = self.run_dump(dump(b"".join(target(8 + k % 2, k + 1) for k in range(12))))
        _, _, memory = self.run_dump(dump(*(x for k in range(12) for x in (target(8 + k % 2, k + 1), None))))
        self.assertEqual(report["copias_para_a_memoria"], 2)  # at the end
        self.assertTrue(vram == memory)

        # Only the upper half of a tall one is drawn again, with another one over the lower half.
        steps = [self.cleared(8, CT32, rgba(1, 2, 3), 128), self.cleared(10, CT32, rgba(40, 50, 60), 64),
                 ad((FRAME, 8 | 1 << 16), (SCISSOR, 63 << 16 | 63 << 48)) + sprite(3, 3, 9, 9, rgba(7, 8, 9)), ad((FRAME, 10 | 1 << 16)) + sprite(5, 5, 9, 9, rgba(70, 80, 90))]
        _, _, vram = self.run_dump(dump(*steps))
        _, _, memory = self.run_dump(dump(*(x for step in steps for x in (step, None))))
        self.assertTrue(vram == memory)

        rng = random.Random(8)
        color = lambda: rgba(*(rng.randrange(256) for _ in range(4)))
        saved = 0
        for case in range(16):
            steps = [upload(8 * 32, 1, CT32, 64, 192, rng.randbytes(64 * 192 * 4))]
            for _ in range(24):
                page, psm, lines, kind = 8 + rng.randrange(4), rng.choice((CT32, CT32, CT16)), rng.choice((32, 64, 128)), rng.randrange(10)
                if kind < 5:
                    step = self.cleared(page, psm, color(), lines, rng.choice(("", "", "never", "never", "color", "blend", "mask", "scissor", "gap", "top")))
                elif kind < 7:
                    step = ad((FRAME, page | 1 << 16 | psm << 24), (SCISSOR, 63 << 16 | (lines - 1) << 48), (XYOFFSET, 0), (TEST, Z_ALWAYS), (ZBUF, 1 << 32), (COLCLAMP, 1))
                elif kind < 9:
                    width, height = rng.choice(((8, 8), (64, 32), (24, 40)))
                    step = upload(page * 32 + rng.choice((0, 0, 8)), 1, psm, width, height, rng.randbytes(width * height * (4 if psm == CT32 else 2)))
                else:
                    step = setup(TEXTURE // 32 | 1 << 16) + ad((TEX0, tex0(page * 32, 1, psm, 6, 5)), (CLAMP, CLAMPED)) + textured_sprite(0, 0, 32, 16)
                if kind < 7:
                    for _ in range(rng.randrange(3)):
                        x, y = rng.randrange(56), rng.randrange(lines - 8)
                        step += sprite(x, y, x + rng.randrange(1, 9), y + rng.randrange(1, 9), color())
                steps.append(step)
            with self.subTest(case=case):
                straight, _, vram = self.run_dump(dump(*steps))
                settled, _, memory = self.run_dump(dump(*(x for step in steps for x in (step, None))))
                saved += settled["copias_para_a_memoria"] - straight["copias_para_a_memoria"]
                wrong = [i for i in range(0, VRAM, 256) if vram[i:i + 256] != memory[i:i + 256]]
                self.assertEqual([f"{i // 256:X}" for i in wrong[:8]], [])
        self.assertGreater(saved, 40)

    def test_copy_to_another_surface_and_texture_from_its_second_page(self):
        stripes = b"".join(sprite(x, 0, x + 1, 8, rgba(x + 1, 0, 0)) for x in range(16))
        copy = ad((BITBLTBUF, 0 | 1 << 16 | CT32 << 24 | TEXTURE << 32 | 2 << 48 | CT32 << 56), (TRXPOS, 4 | 72 << 32 | 3 << 48), (TRXREG, 8 | 8 << 32), (TRXDIR, 2))
        # The copy is at 72, 3 of a surface two pages wide: 8, 3 of its second page.
        use = ad((TEX0, tex0(TEXTURE + 32, 2, CT32, 6, 5)), (CLAMP, CLAMPED), (PRIM, SPRITE | TEXTURED | UVMODE), (RGBAQ, rgba(128, 128, 128)),
                 (UV, uv(8, 3)), (XYZ2, xyz(30, 20)), (UV, uv(16, 7)), (XYZ2, xyz(38, 24)))
        report, pixels, _ = self.run_dump(dump(setup() + stripes + copy + use))
        self.assertClean(report)
        self.assertEqual((report["copias_locais"], report["texturas_de_alvo"]), (1, 1))
        self.assertEqual({p: v for p, v in pixels.items() if p[1] >= 8 and v != (0, 0, 0)}, {(30 + x, 20 + y): (5 + x, 0, 0) for x in range(8) for y in range(4)})

    def test_antialiased_line_spreads_over_the_two_nearest_pixels(self):
        add = (ALPHA, 0 | 2 << 2 | 0 << 4 | 1 << 6)  # source * alpha + destination
        cases = {"no meio": ([(4, 5), (12, 5)], {(x, 5): 128 for x in range(4, 12)}),
                 "um quarto abaixo": ([(4, 5.25), (12, 5.25)], {(x, y): 96 if y == 5 else 32 for x in range(4, 12) for y in (5, 6)}),
                 "vertical": ([(7.5, 3), (7.5, 9)], {(x, y): 64 for x in (7, 8) for y in range(3, 9)}),
                 "inclinada": ([(0, 2), (8, 6)], {(x, 2 + x // 2 + k): 64 if x % 2 else 128 for x in range(8) for k in range(1 + x % 2)})}
        for name, (points, want) in cases.items():
            with self.subTest(name):
                report, pixels, _ = self.run_dump(dump(setup() + ad(add) + line(points, rgba(200, 100, 40), AA1 | BLEND)))
                self.assertClean(report)
                self.assertEqual({p: v for p, v in pixels.items() if v != (0, 0, 0)}, {p: tuple(c * a >> 7 for c in (200, 100, 40)) for p, a in want.items()})
        # Another alpha is kept, and the depth of the line is not written.
        near = setup(test=Z_GEQUAL, zbuf=ZBASE // 32 | 2 << 24) + ad(add) + line([(4, 5.5, 9), (12, 5.5, 9)], rgba(200, 100, 40, 0x20), AA1 | BLEND) + sprite(4, 5, 12, 6, rgba(1, 2, 3), z=1)
        report, pixels, _ = self.run_dump(dump(near))
        self.assertClean(report)
        self.assertEqual((pixels[6, 5], pixels[6, 6]), ((1, 2, 3), (50, 25, 10)))

    def test_scanmsk_skips_the_even_or_the_odd_lines(self):
        for mask, lines in ((0, {0, 1}), (2, {1}), (3, {0})):
            with self.subTest(mask=mask):
                report, pixels, _ = self.run_dump(dump(setup() + ad((SCANMSK, mask)) + sprite(4, 3, 12, 9, rgba(9, 8, 7)) + ad((SCANMSK, 0)) + sprite(20, 3, 24, 9, rgba(9, 8, 7))))
                self.assertClean(report)
                self.assertEqual(lit(pixels), {(x, y) for y in range(3, 9) for x in range(4, 24) if x >= 20 or (x < 12 and y % 2 in lines)})

    # -- which frame is compared --

    def two_buffers(self):
        """VSync 0 shows what was in memory before the dump; VSync 1 what the replay drew."""
        full = sprite(0, 0, WIDTH, HEIGHT, rgba(0, 0, 0))
        return dump(setup(frame=TEXTURE // 32 | 1 << 16) + full, None, setup() + full)

    def test_frames_and_their_dependence_on_what_was_there_before(self):
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / "t.gs").write_bytes(self.two_buffers())
            report = gs_replay.replay_and_compare(self.exe, tmp / "t.gs", tmp / "out.ppm", tmp / "v")
            evaluation = report["comparacao"]
            self.assertEqual([f["herdado"] for f in evaluation["quadros"]], [100.0, 0.0])
            # Both are black like the screenshot: the choice is the independent one, not the first best.
            self.assertEqual([f["porcentagem"] for f in evaluation["quadros"]], [100.0, 100.0])
            self.assertEqual((evaluation["usado"], evaluation["porcentagem"]), (1, 100.0))
            self.assertEqual(evaluation["inicial"]["porcentagem"], 100.0)
            self.assertIn("<- usado", gs_compare.describe(evaluation))
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                code = gs_compare.main([str(tmp / "t.gs"), "--exe", str(self.exe), "--min", "95"])
            self.assertEqual(code, 0)
            for text in ("VSync 0", "VSync 1", "herdado 100.000%", "usado: VSync 1"):
                self.assertIn(text, out.getvalue())

    def test_html_report_of_a_folder_is_reproducible(self):
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / "dumps" / "sub").mkdir(parents=True)
            (tmp / "dumps" / "a.gs").write_bytes(self.two_buffers())
            (tmp / "dumps" / "sub" / "b.gs").write_bytes(dump(setup() + line([(0, 0), (0, 0)], rgba(1, 1, 1)), None))
            (tmp / "dumps" / "ruim.gs").write_bytes(b"nada")
            pages = []
            for run in ("um", "dois"):
                out = io.StringIO()
                with contextlib.redirect_stdout(out):
                    code = gs_report.main([str(tmp / "dumps"), "-o", str(tmp / run), "--exe", str(self.exe)])
                self.assertEqual(code, 1)  # one dump cannot be read
                pages.append({p.relative_to(tmp / run).as_posix(): p.read_bytes()
                              for p in sorted((tmp / run).rglob("*")) if p.is_file()})
            self.assertEqual(pages[0], pages[1])
            self.assertIn("a/port.png", pages[0])
            self.assertIn("b/pcsx2.png", pages[0])
            page = pages[0]["index.html"].decode("utf-8")
            for text in ("a/diferenca.png", "100.000%", "linha de comprimento zero", "falhou"):
                self.assertIn(text, page)

    def test_nothing_is_dropped_silently(self):
        draw = setup() + line([(3, 3), (3, 3)], rgba(1, 1, 1)) + line([(0, 9), (5, 9)], rgba(1, 1, 1), AA1) \
            + sprite(100, 100, 110, 110, rgba(1, 1, 1)) + sprite(0, 0, 4, 4, rgba(1, 1, 1), flags=FOG) \
            + ad((0x7F, 0))
        report = self.run_dump(dump(draw))[0]
        self.assertEqual(report["primitivas_recebidas"], 4)
        self.assertEqual(report["primitivas_desenhadas"], {"sprite": 1, "linha": 1})
        self.assertEqual(report["primitivas_descartadas"], {"linha de comprimento zero": 1, "fora do scissor": 1})
        self.assertEqual(report["nao_suportado"], {"antialias (AA1) ignorado": 1, "névoa (fog) ignorada": 1,
                                                   "registrador desconhecido 0x7F": 1})

    def test_two_runs_are_identical(self):
        data = dump(setup() + sprite(0, 0, 33, 17, rgba(9, 8, 7)))
        first, second = self.run_dump(data), self.run_dump(data)
        self.assertEqual(first, second)

    def test_unknown_state_version_is_refused(self):
        with self.assertRaisesRegex(gs_replay.ReplayError, "versão 8"):
            self.run_dump(dump(setup(), version=8))


class LargeReplayTest(ReplayTest):
    """With more pixels than the console: the first of each cell is the pixel of the console, so memory ends up the same."""
    scale = ("--scale", "4")

    def large(self, data):
        """All the pixels of the picture: {(x, y): (r, g, b)}, 4 for one of the console in each direction."""
        with tempfile.TemporaryDirectory() as tmp:
            self.run_dump(data, "--large", Path(tmp) / "large", f"0,1,{WIDTH},{HEIGHT}")
            raw = (Path(tmp) / "large").read_bytes()
        self.assertEqual(len(raw), WIDTH * HEIGHT * 64)
        return {(i % (4 * WIDTH), i // (4 * WIDTH)): tuple(raw[4 * i:4 * i + 3]) for i in range(len(raw) // 4)}

    def test_edges_are_finer_than_a_pixel_of_the_console(self):
        pixels = self.large(dump(setup() + sprite(4.25, 3.5, 6.5, 5, rgba(9, 9, 9))))
        self.assertEqual(lit(pixels), {(x, y) for x in range(17, 26) for y in range(14, 20)})

    def test_dither_is_as_fine_as_the_pixels(self):
        matrix = sum((1 if (x + y) % 2 else 0) << (4 * (4 * y + x)) for y in range(4) for x in range(4))  # 7 + 1 reaches the next 5-bit step
        draw = setup(frame=TEXTURE // 32 | 1 << 16 | CT16 << 24) + ad((DIMX, matrix), (DTHE, 1)) + sprite(0, 0, 8, 8, rgba(7, 7, 7)) \
            + ad((DTHE, 0), (FRAME, 1 << 16), (TEX0, tex0(TEXTURE, 1, CT16, 3, 3, tcc=0))) + textured_sprite(0, 0, 8, 8)
        self.assertEqual(lit(self.large(dump(draw))), {(x, y) for x in range(32) for y in range(32) if (x // 4 + x % 4 + y // 4 + y % 4) % 2})

    def test_a_surface_as_texture_keeps_its_pixels_and_its_border(self):
        # A step a quarter of a pixel from the edge, copied from the top left to the right; past the clamp there is only the last column.
        draw = setup() + sprite(0, 0, 8, 8, rgba(10, 0, 0)) + sprite(7.75, 0, 8, 8, rgba(200, 0, 0)) + ad((TEX0, tex0(0, 1, CT32, 6, 5)), (CLAMP, 2 | 2 << 2 | 7 << 14 | 7 << 34)) \
            + textured_sprite(16, 0, 12, 8)
        pixels = self.large(dump(draw))
        self.assertEqual([pixels[x, 9][0] for x in range(64, 112)], [10] * 31 + [200] * 17)


class CardTest(ReplayTest):
    """The same on the video card, where the driver does not wait between draws (Overlap, in d3d11_backend.cpp)."""
    scale = ("--scale", "4", "--hardware")

    @classmethod
    def setUpClass(cls):
        super().setUpClass()
        with tempfile.TemporaryDirectory() as tmp:
            (Path(tmp) / "t.gs").write_bytes(dump(setup()))
            try:
                gs_replay.replay(cls.exe, Path(tmp) / "t.gs", Path(tmp) / "out.ppm", list(cls.scale))
            except Exception as error:
                raise unittest.SkipTest(f"sem placa de vídeo que sirva: {error}")


class WindowTest(unittest.TestCase):
    """What a window shows: the picture resized to 4:3 and sharpened."""
    scale = ()
    run_dump = ReplayTest.run_dump

    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build()

    def window(self, data, width, height, sharpness=0, scale=1, hud=1, page=0):
        with tempfile.TemporaryDirectory() as tmp:
            self.run_dump(data, "--scale", str(scale), "--large", Path(tmp) / "w", f"{32 * page},1,{WIDTH},{HEIGHT}", "--window", f"{width}x{height},{sharpness}", "--hud", str(hud))
            raw = (Path(tmp) / "w").read_bytes()
        self.assertEqual(len(raw), width * height * 4)
        return [[tuple(raw[4 * (y * width + x):][:3]) for x in range(width)] for y in range(height)]

    def test_narrow_hud(self):
        # In a picture wider than 4:3 the HUD is narrower, around the center: what comes flat by path 2 at its depths, except the whole width.
        back, color = (0, 0, 0), (200, 100, 50)
        strip = ad((PRIM, 4), (RGBAQ, rgba(*color)), *((XYZ2, xyz(x, y, 10)) for x in (8, 24) for y in (0, HEIGHT)))
        page = setup(frame=1 | 1 << 16) + sprite(0, 0, WIDTH, HEIGHT, rgba(*back)) + sprite(8, 0, 24, HEIGHT, rgba(*color), 10)
        for name, draw, path, expected in (("z 10", sprite(8, 0, 24, HEIGHT, rgba(*color), 10), 2, (14, 26)), ("z 0", sprite(8, 0, 24, HEIGHT, rgba(*color), 0), 2, (14, 26)),
                                           ("last z", sprite(40, 0, 56, HEIGHT, rgba(*color), 0xFFFFFFFF), 2, (38, 50)), ("strip", strip, 2, (14, 26)),
                                           ("menu shape", sprite(8, 0, 24, HEIGHT, rgba(*color), 400), 2, (14, 26)),
                                           ("world", sprite(8, 0, 24, HEIGHT, rgba(*color), 11), 2, (8, 24)), ("path 3", sprite(8, 0, 24, HEIGHT, rgba(*color), 10), 3, (8, 24)),
                                           ("whole width", sprite(0, 0, WIDTH, HEIGHT, rgba(*color), 10), 2, (0, WIDTH)), ("other page", page, 2, (8, 24))):
            with self.subTest(name):
                row = self.window(dump(setup() + sprite(0, 0, WIDTH, HEIGHT, rgba(*back)) + draw, path=path), WIDTH, 48, hud=0.75, page=name == "other page")[24]
                self.assertEqual(row, [color if expected[0] <= x < expected[1] else back for x in range(WIDTH)])

    def test_flat_color_and_bars(self):
        full = dump(setup() + sprite(0, 0, WIDTH, HEIGHT, rgba(90, 160, 30)))
        for width, height, left, top in ((128, 96, 0, 0), (160, 96, 16, 0), (128, 120, 0, 12), (40, 30, 0, 0)):
            for sharpness in (0, 1):
                with self.subTest(size=(width, height), sharpness=sharpness):
                    rows = self.window(full, width, height, sharpness, 4 if width == 40 else 1)
                    wrong = [(x, y, rows[y][x]) for y in range(height) for x in range(width)
                             if rows[y][x] != ((90, 160, 30) if left <= x < width - left and top <= y < height - top else (0, 0, 0))]
                    self.assertEqual(wrong[:4], [])

    def test_same_width_keeps_the_columns(self):
        stripes = setup() + b"".join(sprite(x, 0, x + 1, HEIGHT, rgba(x * 4, 255 - x * 3, x * 37 % 256)) for x in range(WIDTH))
        for row in self.window(dump(stripes), WIDTH, 48):
            self.assertEqual(row, [(x * 4, 255 - x * 3, x * 37 % 256) for x in range(WIDTH)])

    def test_smaller_window_counts_every_pixel(self):
        # Columns one pixel wide in an enlarged picture: skipping pixels would leave black or white ones.
        lines = setup() + sprite(0, 0, WIDTH, HEIGHT, rgba(0, 0, 0)) + b"".join(sprite(x + 0.25 * k, 0, x + 0.25 * k + 0.25, HEIGHT, rgba(200, 200, 200)) for x in range(WIDTH) for k in (0, 2))
        rows = self.window(dump(lines), 80, 60, scale=4)
        for row in rows:
            for value in row[4:-4]:
                self.assertTrue(all(85 <= v <= 115 for v in value), value)

    def test_sharpening_stays_between_the_neighbors(self):
        steps = dump(setup() + b"".join(sprite(x, 0, x + 1, HEIGHT, rgba(*[60 if x < 30 else 100 if x == 30 else 180] * 3)) for x in range(WIDTH)))
        soft, half, sharp = (self.window(steps, WIDTH, 48, s)[20] for s in (0, 0.5, 1))
        self.assertEqual([soft[x][0] for x in (28, 29, 30, 31, 32)], [60, 60, 100, 180, 180])
        self.assertLess(sharp[29][0], 60)
        self.assertLess(sharp[30][0], 100)
        self.assertGreater(sharp[31][0], 180)
        self.assertEqual((sharp[10], sharp[50]), (soft[10], soft[50]))
        for x, order in ((29, -1), (30, -1), (31, 1)):
            self.assertLess(order * soft[x][0], order * half[x][0])
            self.assertLess(order * half[x][0], order * sharp[x][0])


class CompareTest(unittest.TestCase):
    def test_frame_choice_ignores_percentages(self):
        frames = [{"herdado": 100.0}, {"herdado": 0.0}, {"herdado": 0.0}]
        self.assertEqual(gs_compare.select_frame(frames)[0], 1)
        index, reason = gs_compare.select_frame([{"herdado": 40.0}, {"herdado": 2.5}, {"herdado": 2.5}])
        self.assertEqual(index, 1)
        self.assertIn("2.500%", reason)
        with self.assertRaises(ValueError):
            gs_compare.select_frame([])

    def test_percentage_and_difference(self):
        expected = bytes([100] * 12)
        picture = bytes([108, 92, 100, 109, 100, 100, 100, 100, 100, 0, 0, 0])
        percentage, largest, difference = gs_compare.compare(picture, expected)
        self.assertEqual((percentage, largest), (50.0, 100))
        self.assertEqual(difference[:3], bytes([25] * 3))
        self.assertEqual(difference[3:6], bytes([114, 0, 0]))
        with self.assertRaises(ValueError):
            gs_compare.compare(picture, expected[:3])

    def test_regions_split_the_picture_by_the_reference(self):
        # 8 x 4: left half 0, right half 200 (an edge at column 3); one texture pixel of step 20 at column 6.
        expected = bytearray()
        for _ in range(4):
            expected += bytes([0] * 12 + [200] * 9 + [220] * 3)
        picture = bytearray(expected)
        picture[9:12] = bytes([90] * 3)  # row 0, column 3: the edge pixel is wrong
        result = gs_compare.regions(bytes(picture), bytes(expected), 8)
        self.assertEqual(result["borda"], {"parcela": 12.5, "porcentagem": 75.0})
        self.assertEqual(result["liso"]["porcentagem"], 100.0)
        self.assertEqual(result["textura"], {"parcela": 12.5, "porcentagem": 100.0})
        self.assertEqual(sum(result[name]["parcela"] for name in gs_compare.REGION_NAMES), 100.0)

    def test_regions_texture_class(self):
        expected = bytes([100, 100, 100, 120, 120, 120] * 2)  # 2 x 2: a step of 20 to the right in the first column
        wrong = bytes([100, 100, 100, 150, 120, 120] * 2)  # the second column is off, and it is smooth
        result = gs_compare.regions(wrong, expected, 2)
        self.assertEqual(result["textura"], {"parcela": 50.0, "porcentagem": 100.0})
        self.assertEqual(result["liso"], {"parcela": 50.0, "porcentagem": 0.0})
        self.assertEqual(result["borda"], {"parcela": 0.0, "porcentagem": None})

    def test_best_shift_finds_a_displaced_reference_and_prefers_none(self):
        width = height = 16
        picture = bytes((x * 37 + y * 91 + c * 53) % 256 for y in range(height) for x in range(width) for c in range(3))
        expected = bytearray(len(picture))
        for y in range(height - 1):
            for x in range(width - 1):
                at, src = (y * width + x) * 3, ((y + 1) * width + x + 1) * 3
                expected[at:at + 3] = picture[src:src + 3]
        found = gs_compare.best_shift(picture, bytes(expected), width, radius=2, row_step=1)
        self.assertEqual((found["dx"], found["dy"], found["porcentagem"]), (1, 1, 100.0))
        same = gs_compare.best_shift(picture, picture, width, radius=2, row_step=1)
        self.assertEqual((same["dx"], same["dy"], same["porcentagem"]), (0, 0, 100.0))

    def test_command_line_against_embedded_screenshot(self):
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            (tmp / "t.gs").write_bytes(dump())  # black screenshot
            half = bytes(WIDTH * HEIGHT // 2 * 3) + bytes([255]) * (WIDTH * HEIGHT // 2 * 3)
            gs_image.write(tmp / "a.ppm", WIDTH, HEIGHT, half)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                code = gs_compare.main([str(tmp / "a.ppm"), str(tmp / "t.gs"), "--min", "95",
                                        "--diff", str(tmp / "d.png")])
            self.assertEqual(code, 1)
            self.assertIn("50.000%", out.getvalue())
            self.assertTrue((tmp / "d.png").read_bytes().startswith(b"\x89PNG"))


def local_dumps():
    candidates = [os.environ.get("JLH_GS_DUMPS"), ROOT / "local-data/gs-dumps"]
    if os.environ.get("ORQ_MAIN_REPO"):
        candidates.append(Path(os.environ["ORQ_MAIN_REPO"]) / "local-data/gs-dumps")
    for directory in filter(None, candidates):
        found = sorted(Path(directory).glob("*.gs.xz")) + sorted(Path(directory).glob("*.gs"))
        if found:
            return found
    return []


@unittest.skipUnless(local_dumps() and build_port.compiler(), "sem dumps reais ou sem compilador")
class RealDumpTest(unittest.TestCase):
    def test_every_primitive_is_accounted_for_and_runs_repeat(self):
        exe = build_port.build()
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            for index, path in enumerate(local_dumps()):
                with self.subTest(path.name):
                    report = gs_replay.replay(exe, path, tmp / "a.ppm")
                    self.assertEqual(report["primitivas_recebidas"],
                                     sum(report["primitivas_desenhadas"].values())
                                     + sum(report["primitivas_descartadas"].values()))
                    if index < 2:  # the picture must come from the replay and be reproducible
                        gs_replay.replay(exe, path, tmp / "b.ppm", ["--clear-display"])
                        self.assertEqual((tmp / "a.ppm").read_bytes(), (tmp / "b.ppm").read_bytes())


if __name__ == "__main__":
    unittest.main()
