import contextlib
import io
import os
import struct
import sys
import tempfile
import unittest
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import gif_stream  # noqa: E402
import p2s_reader  # noqa: E402
import vu1_interp as vu  # noqa: E402
import vu_isa as isa  # noqa: E402

LNOP, UNOP = 0x8000033C, 0x000002FF
E = 0x40000000


def upper(op, dest=15, ft=0, fs=0, fd=0):
    return (dest << 21) | (ft << 16) | (fs << 11) | (fd << 6) | op


def sq(fs, it=0, imm=0, dest=15):
    return (1 << 25) | (dest << 21) | (it << 16) | (fs << 11) | (imm & 0x7FF)


def branch(imm):
    return (0x20 << 25) | (imm & 0x7FF)


def iaddiu(it, imm):
    return (0x08 << 25) | (it << 16) | ((imm & 0x7800) << 10) | (imm & 0x7FF)


def make_micro(pairs):
    micro = [(LNOP, UNOP)] * vu.MICRO_INSTRUCTIONS
    for i, pair in enumerate(pairs):
        micro[i] = pair
    return micro


def machine(pairs, data=b"", **kwargs):
    mem = bytes(data) + bytes(vu.DATA_QWORDS * 16 - len(data))
    return vu.VU1(make_micro(pairs), mem, **kwargs)


def f2b(x):
    return struct.unpack("<I", struct.pack("<f", x))[0]


def words(m, qw):
    return struct.unpack_from("<4I", m.mem, 16 * qw)


def build_p2s(path, entries, method=zipfile.ZIP_STORED):
    with zipfile.ZipFile(path, "w", method) as z:
        for name, data in entries.items():
            z.writestr(name, data)


def full_entries():
    vf = bytearray(32 * 16)
    struct.pack_into("<4I", vf, 0, 0, 0, 0, 0x3F800000)
    internal = bytearray(0x1000)
    tag = 0x100
    internal[tag:tag + 11] = p2s_reader.VU_REGS_TAG
    internal[tag + 0x30:tag + 0x40] = p2s_reader.VF0
    internal[tag + 0x652:tag + 0x662] = p2s_reader.VF0
    internal = bytes(internal) + bytes(0x1000)
    hw = bytearray(65536)
    struct.pack_into("<I", hw, 0x3CE0, 0x27B)  # VIF1_TOP
    struct.pack_into("<I", hw, 0x3CD0, 0x1F)   # VIF1_ITOP
    return {p2s_reader.ENTRY_VERSION: b"\x24" + bytes(35), p2s_reader.ENTRY_INTERNAL: internal,
            p2s_reader.ENTRY_EE_RAM: bytes(32 << 20), p2s_reader.ENTRY_HWREGS: bytes(hw),
            p2s_reader.ENTRY_VU1_MICRO: bytes(16384), p2s_reader.ENTRY_VU1_DATA: bytes(16384)}


class P2sReaderTests(unittest.TestCase):
    def setUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.addCleanup(self.dir.cleanup)
        self.path = Path(self.dir.name) / "a.p2s"

    def test_reads_entries_and_vif1(self):
        build_p2s(self.path, full_entries())
        state = p2s_reader.Savestate(self.path)
        self.assertIn(p2s_reader.ENTRY_VU1_MICRO, state.names())
        self.assertEqual(len(state.vu1_micro()), 16384)
        self.assertEqual(len(state.vu1_data()), 16384)
        regs = state.vif1_regs()
        self.assertEqual((regs["TOP"], regs["ITOP"]), (0x27B, 0x1F))
        self.assertEqual(state.vu1_regs()["vf"][0], (0, 0, 0, 0x3F800000))

    def test_missing_entry_has_clear_message(self):
        entries = full_entries()
        del entries[p2s_reader.ENTRY_VU1_MICRO]
        build_p2s(self.path, entries)
        with self.assertRaises(p2s_reader.P2sError) as ctx:
            p2s_reader.Savestate(self.path).vu1_micro()
        self.assertIn("falta a entrada 'vu1MicroMem.bin'", str(ctx.exception))
        self.assertIn(p2s_reader.PCSX2_VERSION, str(ctx.exception))

    def test_wrong_size_and_not_a_zip(self):
        entries = full_entries()
        entries[p2s_reader.ENTRY_VU1_DATA] = b"x" * 10
        build_p2s(self.path, entries)
        with self.assertRaises(p2s_reader.P2sError):
            p2s_reader.Savestate(self.path).vu1_data()
        self.path.write_bytes(b"not a zip")
        with self.assertRaises(p2s_reader.P2sError):
            p2s_reader.Savestate(self.path)
        with self.assertRaises(p2s_reader.P2sError):
            p2s_reader.Savestate(Path(self.dir.name) / "nope.p2s")

    def test_cli_and_refuses_local_data(self):
        build_p2s(self.path, full_entries(), zipfile.ZIP_DEFLATED)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(p2s_reader.main(["list", str(self.path)]), 0)
        self.assertIn("2.9.131.0", out.getvalue())
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            self.assertEqual(p2s_reader.main(["extract", str(self.path), str(Path(self.dir.name) / "local-data" / "x")]), 1)
        self.assertIn("local-data", err.getvalue())

    def test_missing_vu_regs_tag(self):
        entries = full_entries()
        entries[p2s_reader.ENTRY_INTERNAL] = bytes(100)
        build_p2s(self.path, entries)
        with self.assertRaises(p2s_reader.P2sError):
            p2s_reader.Savestate(self.path).vu1_regs()


class DecoderTests(unittest.TestCase):
    def test_nops_and_fields(self):
        self.assertEqual(isa.decode_upper(UNOP).name, "NOP")
        self.assertEqual(isa.decode_lower(LNOP).name, "NOP")
        move = isa.decode_lower(0x81E4133C)  # microprograma do jogo: MOVE.xyzw vf4, vf2
        self.assertEqual((move.name, move.dest, move.ft, move.fs), ("MOVE", 15, 4, 2))
        turn = isa.decode_lower(0x803EEB3D)  # microprograma do jogo: MR32.w vf30, vf29
        self.assertEqual((turn.name, turn.dest, turn.ft, turn.fs), ("MR32", 1, 30, 29))
        self.assertEqual(isa.decode_lower(0x80DD733E).name, "?")
        u = isa.decode_upper(upper(0x28, 8, 3, 2, 1))
        self.assertEqual((u.name, u.dest, u.ft, u.fs, u.fd), ("ADD", 8, 3, 2, 1))
        self.assertEqual(isa.decode_upper(upper(0x02)).name, "ADDz")
        self.assertEqual(isa.decode_lower(0x800006FC).name, "XGKICK")
        self.assertEqual(isa.decode_lower(branch(-1)).imm, -1)
        self.assertEqual(isa.decode_lower(iaddiu(1, 1024)).imm, 1024)


class FloatTests(unittest.TestCase):
    def test_truncation_and_clamp(self):
        one = f2b(1.0)
        self.assertEqual(vu.f_add(one, f2b(2.0))[0], f2b(3.0))
        self.assertEqual(vu.f_add(one, 0x33800000)[0], one)  # 1 + 2^-24 trunca para 1
        self.assertEqual(vu.f_add(0x7FFFFFFF, 0x7FFFFFFF), (0x7FFFFFFF, True, False))
        self.assertEqual(vu.f_mul(f2b(1e-30), f2b(1e-30))[2], True)  # underflow
        self.assertEqual(vu.f_mul(f2b(3.0), f2b(-2.0))[0], f2b(-6.0))

    def test_div_conversions(self):
        self.assertEqual(vu.f_div(f2b(1.0), f2b(4.0))[0], f2b(0.25))
        self.assertEqual(vu.f_div(f2b(1.0), 0), (vu.MAX_FLOAT_DIV, vu.STATUS_D))
        self.assertEqual(vu.f_div(0, 0)[1], vu.STATUS_I)
        self.assertEqual(vu.f_sqrt(f2b(16.0))[0], f2b(4.0))
        self.assertEqual(vu.f_rsqrt(f2b(1.0), f2b(4.0))[0], f2b(0.5))
        self.assertEqual(vu.f_ftoi(f2b(-2.5), 0), (-2) & 0xFFFFFFFF)
        self.assertEqual(vu.f_ftoi(f2b(1.5), 4), 24)
        self.assertEqual(vu.f_itof(24, 4), f2b(1.5))


class InterpreterTests(unittest.TestCase):
    def test_immediate_add_store_and_interlock(self):
        pairs = [
            (f2b(1.5), UNOP | 0x80000000),                       # I = 1.5
            (f2b(7.0), upper(0x22, 15, 0, 0, 1) | 0x80000000),  # ADDi vf1 = vf0 + I: ainda 1.5
            (sq(1), UNOP),                                         # SQ logo apos: o interlock espera o FMAC
            (LNOP, UNOP | E),
            (LNOP, UNOP),
        ]
        m = machine(pairs)
        result = m.run(0)
        self.assertTrue(result.finished, result.error)
        self.assertEqual(words(m, 0), (f2b(1.5),) * 3 + (f2b(2.5),))  # vf0.w = 1.0
        self.assertGreater(result.hazards["stall_ciclos"], 0)

    def test_branch_delay_slot_executes(self):
        pairs = [
            (branch(2), UNOP),            # alvo = pc 3
            (iaddiu(1, 7), UNOP),         # slot de atraso executa
            (iaddiu(1, 99), UNOP),        # pulado
            (sq(0, 1, 0), UNOP),          # nao usado
            (LNOP, UNOP | E),
            (LNOP, UNOP),
        ]
        m = machine(pairs)
        result = m.run(0)
        self.assertTrue(result.finished, result.error)
        self.assertEqual(result.pcs, [0, 1, 3, 4, 5])
        self.assertEqual(m.vi[1], 7)

    def test_xgkick_reads_packet_until_eop(self):
        tag = struct.pack("<QQ", 1 | (1 << 15) | (2 << 58), 0)
        data = tag + bytes(range(16)) + b"\xAA" * 16
        pairs = [(0x800006FC, UNOP), (LNOP, UNOP | E), (LNOP, UNOP)]
        m = machine(pairs, data)
        result = m.run(0)
        self.assertEqual(len(result.xgkicks), 1)
        kick = result.xgkicks[0]
        self.assertTrue(kick.closed)
        self.assertEqual(kick.data, tag + bytes(range(16)))

    def test_unsupported_instruction_is_reported(self):
        pairs = [(0x80000000 | (0x1C << 6) | 0x3C, UNOP)]  # ESADD (E-unit)
        result = machine(pairs).run(0)
        self.assertFalse(result.finished)
        self.assertIn("Unsupported", result.error)

    def test_step_limit(self):
        pairs = [(branch(-1), UNOP), (LNOP, UNOP)]
        result = machine(pairs).run(0, max_steps=50)
        self.assertIn("StepLimit", result.error)

    def test_deterministic(self):
        pairs = [(f2b(2.0), upper(0x22, 15, 0, 0, 1) | 0x80000000), (sq(1), UNOP), (LNOP, UNOP | E), (LNOP, UNOP)]
        a, b = machine(pairs), machine(pairs)
        ra, rb = a.run(0), b.run(0)
        self.assertEqual((ra.cycles, bytes(a.mem)), (rb.cycles, bytes(b.mem)))


class GifTests(unittest.TestCase):
    def test_split_packed_and_image(self):
        tag1 = struct.pack("<QQ", 2 | (1 << 60), 0x1)        # PACKED, NREG=1, NLOOP=2, sem EOP
        tag2 = struct.pack("<QQ", 1 | (1 << 15) | (2 << 58), 0)  # IMAGE, 1 qw, EOP
        data = tag1 + bytes(32) + tag2 + bytes(16)
        packets, rest = gif_stream.split_packets(data)
        self.assertEqual((len(packets), rest), (1, 0))
        self.assertEqual(len(packets[0]), len(data))

    def test_truncated_packet_reports_rest(self):
        tag = struct.pack("<QQ", 5 | (1 << 15) | (2 << 58), 0)
        packets, rest = gif_stream.split_packets(tag + bytes(32))
        self.assertEqual((packets, rest), ([], 3))


@unittest.skipUnless(os.environ.get("ORQ_MAIN_REPO"), "ELF de referencia so existe no repositorio principal")
class BlockBTests(unittest.TestCase):
    def test_block_b_shape(self):
        import vu1_blockb
        elf = Path(os.environ["ORQ_MAIN_REPO"]) / "local-data" / "target" / "SLUS_213.04"
        if not elf.exists():
            self.skipTest("ELF ausente")
        uploads = vu1_blockb.load_block_b(elf)
        self.assertEqual(sum(len(c) for _, c in uploads), 1868)
        micro = vu1_blockb.flatten(uploads)
        branches = [k for k in range(40) if isa.decode_lower(micro[2 * k][0]).name == "B"]
        self.assertEqual(len(branches), 32)


if __name__ == "__main__":
    unittest.main()
