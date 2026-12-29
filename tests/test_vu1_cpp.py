"""Testes do interpretador C++ do VU1 (`port/graphics/vu1_interp.*`, ferramenta `vu1_tool`).

(a) sinteticos: instrucoes isoladas, desvio, XGKICK, limite de passos, instrucao nao suportada, aritmetica de float;
    mais uma comparacao diferencial C++ x Python com programas aleatorios de semente fixa;
(b) equivalencia: para cada savestate de `local-data`, as 32 entradas do bloco B dao saida identica no C++ e no Python;
(c) ponta a ponta no par 14: o pacote do C++ aparece no PATH1 do dump.

Os testes que dependem de `local-data` sao pulados com mensagem clara; os que precisam de compilador pulam sem `zig`.
Nenhum byte do jogo vai para o git (o .tsv guarda so contagens e hashes).
"""
import os
import random
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402
import vu1_cpp_check  # noqa: E402
import vu1_interp as vu  # noqa: E402
import vu1_state as vs  # noqa: E402
import vu_isa as isa  # noqa: E402

LNOP, UNOP = 0x8000033C, 0x000002FF
E = 0x40000000
TSV = ROOT / "docs" / "port" / "vu1_cpp.tsv"
DUMP_14 = "Justice League Heroes_SLUS-21304_20261209201025.gs.xz"


def upper(op, dest=15, ft=0, fs=0, fd=0):
    return (dest << 21) | (ft << 16) | (fs << 11) | (fd << 6) | op


def sq(fs, it=0, imm=0, dest=15):
    return (1 << 25) | (dest << 21) | (it << 16) | (fs << 11) | (imm & 0x7FF)


def branch(imm):
    return (0x20 << 25) | (imm & 0x7FF)


def iaddiu(it, imm):
    return (0x08 << 25) | (it << 16) | ((imm & 0x7800) << 10) | (imm & 0x7FF)


def f2b(x):
    return struct.unpack("<I", struct.pack("<f", x))[0]


def blank_micro(pairs=(), at=0):
    micro = [(LNOP, UNOP)] * vu.MICRO_INSTRUCTIONS
    for i, pair in enumerate(pairs):
        micro[at + i] = pair
    return micro


def local_data_dirs():
    found = []
    for base in (ROOT, Path(os.environ["ORQ_MAIN_REPO"]) if os.environ.get("ORQ_MAIN_REPO") else None):
        if base is not None and (base / "local-data").is_dir():
            found.append(base / "local-data")
    return found


def find_savestates():
    files = []
    for data in local_data_dirs():
        for folder in ("savestates", "savestates-novos"):
            files += sorted((data / folder).glob("*.p2s"))
    seen, unique = set(), []
    for path in files:  # o mesmo arquivo pode aparecer na copia de trabalho e no repositorio principal
        if path.name not in seen:
            seen.add(path.name)
            unique.append(path)
    return unique


def find_dump(name):
    for data in local_data_dirs():
        candidate = data / "gs-dumps" / name
        if candidate.exists():
            return candidate
    return None


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class ToolCase(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = vs.find_tool()
        cls.tmp = tempfile.TemporaryDirectory(prefix="vu1cpp_")
        cls.addClassCleanup(cls.tmp.cleanup)

    def state_file(self, name, micro, data=b"", **kwargs):
        data = bytes(data) + bytes(vu.DATA_QWORDS * 16 - len(data))
        path = Path(self.tmp.name) / name
        path.write_bytes(vs.pack_state(micro, data, **kwargs))
        return path

    def both(self, name, micro, entries, data=b"", max_steps=1000, **kwargs):
        """Roda C++ e Python no mesmo estado; exige saida completa identica; devolve os resultados do C++."""
        path = self.state_file(name, micro, data, **kwargs)
        cpp, _ = vs.run_tool(self.exe, path, entries, dump_state=True, max_steps=max_steps)
        py = vs.python_run(path.read_bytes(), entries, max_steps=max_steps, dump_state=True)
        self.assertEqual(len(cpp), len(py))
        for c, p in zip(cpp, py):
            self.assertEqual(vs.diff_results(c, p), [], f"entrada {c['entry']}")
        return cpp


def special(index, column, dest=0, ft=0, fs=0):
    return 0x80000000 | (dest << 21) | (ft << 16) | (fs << 11) | (index << 6) | 0x3C | column


class SyntheticTests(ToolCase):
    ROWS = [(0.0, 0.0, 0.0, 1.0), (1.0, 2.0, 3.0, 4.0), (5.0, 6.0, 7.0, 8.0)] + [(9.0, 9.0, 9.0, 9.0)] * 29

    def run_pairs(self, name, pairs, stored):
        """Roda os pares e devolve os registradores `stored`, em float (a partir de vf1, vf2 e do resto em 9)."""
        tail = [(sq(reg, 0, i), UNOP) for i, reg in enumerate(stored)] + [(LNOP, UNOP | E), (LNOP, UNOP)]
        vf = [tuple(f2b(x) for x in row) for row in self.ROWS]
        res = self.both(name, blank_micro(list(pairs) + tail), [0], vf=vf)[0]
        self.assertEqual((res["finished"], res["error"]), (1, ""))
        return [struct.unpack_from("<4f", res["mem"], 16 * i) for i in range(len(stored))]

    def test_move_and_mr32(self):
        pairs = [(special(0x0C, 0, 15, 3, 1), UNOP), (special(0x0C, 0, 4, 4, 1), UNOP),   # MOVE.xyzw, MOVE.y
                 (special(0x0C, 1, 15, 5, 1), UNOP), (special(0x0C, 1, 3, 6, 1), UNOP),   # MR32.xyzw, MR32.zw
                 (special(0x0C, 1, 15, 1, 1), UNOP)]                                      # MR32 sobre si mesmo
        self.assertEqual(self.run_pairs("move", pairs, [3, 4, 5, 6, 1]), [
            (1, 2, 3, 4), (9, 2, 9, 9), (2, 3, 4, 1), (9, 9, 4, 1), (2, 3, 4, 1)])

    def test_lower_reads_what_was_there_before_its_pair(self):
        add = upper(0x28, 15, 2, 1, 1)  # ADD.xyzw vf1, vf1, vf2
        new, old = (6, 8, 10, 12), (1, 2, 3, 4)
        self.assertEqual(self.run_pairs("pair_sq", [(sq(1, 0, 8), add), ((0 << 25) | (15 << 21) | (3 << 16) | 8, UNOP)],
                                        [1, 3]), [new, old])
        self.assertEqual(self.run_pairs("pair_move", [(special(0x0C, 0, 15, 3, 1), add)], [1, 3]), [new, old])
        self.assertEqual(self.run_pairs("pair_mr32", [(special(0x0C, 1, 15, 3, 1), add)], [1, 3]), [new, (2, 3, 4, 1)])
        # DIV Q = vf1.y / vf1.x com a soma no mesmo par: usa 2/1, nao 8/6
        div = special(0x0E, 0, (0 << 2) | 1, 1, 1)
        self.assertEqual(self.run_pairs("pair_div", [(div, add), (special(0x0E, 3), UNOP), (LNOP, upper(0x20, 15, 0, 0, 3))],
                                        [1, 3]), [new, (2, 2, 2, 3)])
        # o par inteiro espera uma soma ainda pendente e le o resultado dela
        self.assertEqual(self.run_pairs("pair_wait", [(LNOP, add), (special(0x0C, 0, 15, 3, 1), add)], [1, 3]),
                         [(11, 14, 17, 20), new])

    def test_upper_waits_for_q_with_its_pair(self):
        by_q = upper(0x1C, 15, 0, 1, 3)  # MULq.xyzw vf3, vf1, Q
        first = special(0x0E, 0, (0 << 2) | 1, 1, 1)   # Q = vf1.y / vf1.x = 2
        second = special(0x0E, 0, (0 << 2) | 3, 1, 1)  # Q = vf1.w / vf1.x = 4
        for name, lower in (("q_waitq", special(0x0E, 3)), ("q_div", second)):
            self.assertEqual(self.run_pairs(name, [(first, UNOP), (lower, by_q)], [3]), [(2, 4, 6, 8)], name)
        self.assertEqual(self.run_pairs("q_second", [(first, UNOP), (second, by_q), (special(0x0E, 3), upper(0x1C, 15, 0, 1, 4))],
                                        [3, 4]), [(2, 4, 6, 8), (4, 8, 12, 16)])

    def test_flags_are_read_on_an_exact_cycle(self):
        """O jogo lê o sinal de "soma igual a 255" cinco pares depois, com MULA e MADD no meio: nada ali pode esperar."""
        sub, mula, madd = upper(0x2C, 15, 1, 1, 0), upper(0x3E, 15, 2, 1, 10), upper(0x29, 15, 1, 2, 5)
        fsand = (0x16 << 25) | (3 << 16) | 1
        pairs = [(LNOP, sub), (LNOP, UNOP), (LNOP, mula), (LNOP, madd), (LNOP, UNOP), (fsand, UNOP), (LNOP, UNOP | E), (LNOP, UNOP)]
        vf = [tuple(f2b(x) for x in row) for row in self.ROWS]
        res = self.both("flags", blank_micro(pairs), [0], vf=vf)[0]
        self.assertEqual((res["finished"], res["hazards"]["stall"], res["vi"][3]), (1, 0, 1))

    def test_only_the_pending_fields_wait(self):
        add = upper(0x28, 8, 2, 1, 1)  # ADD.x vf1, vf1, vf2
        for field, stall in ((0, 3), (3, 0)):
            pairs = [(LNOP, add), (special(0x0F, 0, field, 4, 1), UNOP), (LNOP, UNOP | E), (LNOP, UNOP)]  # MTIR
            res = self.both(f"field{field}", blank_micro(pairs), [0], vf=[tuple(f2b(x) for x in row) for row in self.ROWS])[0]
            self.assertEqual(res["hazards"]["stall"], stall, field)

    def test_upper_wins_when_both_write_the_same_register(self):
        add = upper(0x28, 15, 2, 1, 3)
        self.assertEqual(self.run_pairs("both_write", [(special(0x0C, 0, 15, 3, 1), add)], [3]), [(6, 8, 10, 12)])

    def test_unknown_lower_is_refused(self):
        for column in (2, 3):
            res = self.both(f"unknown_lower{column}", blank_micro([(special(0x0C, column, 15, 3, 1), UNOP)]), [0])[0]
            self.assertIn("inferior desconhecido", res["error"])

    def test_immediate_add_store_and_interlock(self):
        pairs = [(f2b(1.5), UNOP | 0x80000000),                       # I = 1.5
                 (f2b(7.0), upper(0x22, 15, 0, 0, 1) | 0x80000000),  # ADDi vf1 = vf0 + I: ainda 1.5, o 7 vale no par seguinte
                 (sq(1), UNOP),                                         # SQ logo depois: o interlock espera o FMAC
                 (LNOP, UNOP | E), (LNOP, UNOP)]
        res = self.both("addi", blank_micro(pairs), [0])[0]
        self.assertEqual(res["finished"], 1)
        self.assertGreater(res["hazards"]["stall"], 0)
        self.assertEqual(struct.unpack_from("<4I", res["mem"], 0), (f2b(1.5),) * 3 + (f2b(2.5),))

    def test_branch_delay_slot_executes(self):
        pairs = [(branch(2), UNOP), (iaddiu(1, 7), UNOP), (iaddiu(1, 99), UNOP), (sq(0, 1, 0), UNOP),
                 (LNOP, UNOP | E), (LNOP, UNOP)]
        res = self.both("branch", blank_micro(pairs), [0])[0]
        self.assertEqual(res["pcs"], [0, 1, 3, 4, 5])
        self.assertEqual(res["vi"][1], 7)

    def test_conditional_branches_and_loop(self):
        # vi1 = 3; loop: vi1 -= 1 (ISUBIU); IBNE vi1, vi0 volta; conta os passos
        isubiu1 = (0x09 << 25) | (1 << 16) | (1 << 11) | 1
        ibne = (0x29 << 25) | (0 << 16) | (1 << 11) | ((-2) & 0x7FF)
        pairs = [(iaddiu(1, 3), UNOP), (isubiu1, UNOP), (ibne, UNOP), (LNOP, UNOP), (LNOP, UNOP | E), (LNOP, UNOP)]
        res = self.both("loop", blank_micro(pairs), [0])[0]
        self.assertEqual(res["vi"][1], 0)
        self.assertEqual(res["finished"], 1)
        self.assertEqual(res["pcs"].count(1), 3)

    def test_xgkick_reads_packet_until_eop(self):
        tag = struct.pack("<QQ", 1 | (1 << 15) | (2 << 58), 0)
        data = tag + bytes(range(16)) + b"\xAA" * 16
        pairs = [(0x800006FC, UNOP), (LNOP, UNOP | E), (LNOP, UNOP)]
        res = self.both("xgkick", blank_micro(pairs), [0], data)[0]
        self.assertEqual(len(res["xgkicks"]), 1)
        kick = res["xgkicks"][0]
        self.assertEqual((kick["closed"], kick["address"]), (1, 0))
        self.assertEqual(kick["data"], tag + bytes(range(16)))
        self.assertEqual(kick["written"], bytes(8))  # nada escrito pelo microcodigo

    def test_xgkick_written_words_and_open_packet(self):
        # SQ de vf0 (0,0,0,1.0) no quadword 0 e depois XGKICK de um pacote sem EOP: nao fecha
        tag = struct.pack("<QQ", 1 | (2 << 58), 0)  # IMAGE, sem EOP, 1 qword de dados
        pairs = [(sq(0), UNOP), (0x800006FC, UNOP), (LNOP, UNOP | E), (LNOP, UNOP)]
        res = self.both("open", blank_micro(pairs), [0], (tag + bytes(16)) * 512)[0]
        self.assertEqual(res["xgkicks"][0]["closed"], 0)
        self.assertEqual(res["xgkicks"][0]["data"], b"")

    def test_step_limit(self):
        res = self.both("limit", blank_micro([(branch(-1), UNOP), (LNOP, UNOP)]), [0], max_steps=50)[0]
        self.assertEqual(res["finished"], 0)
        self.assertEqual(res["error"], "StepLimit: limite de 50 pares sem E")
        self.assertEqual(res["steps"], 50)

    def test_unsupported_instruction_is_reported(self):
        esadd = 0x80000000 | (0x1C << 6) | 0x3C
        res = self.both("esadd", blank_micro([(esadd, UNOP)]), [0])[0]
        self.assertEqual(res["finished"], 0)
        self.assertEqual(res["error"], "Unsupported: inferior nao implementado: ESADD (pc 0)")
        res = self.both("unknown_upper", blank_micro([(LNOP, 0x30)]), [0])[0]  # op6 0x30 nao existe
        self.assertEqual(res["error"], "Unsupported: superior desconhecido no pc 0")
        res = self.both("branch_in_slot", blank_micro([(branch(4), UNOP), (branch(2), UNOP)]), [0])[0]
        self.assertTrue(res["error"].startswith("Unsupported: desvio ou bit E dentro de slot de atraso"))

    def test_fmac_flags_and_q_pipeline(self):
        # DIV Q = vf1.x / vf2.x ; MULq vf3 = vf1 * Q (le Q antes de pronto: hazard) ; WAITQ ; MULq de novo
        div = (0x40 << 25) | (0 << 23) | (0 << 21) | (2 << 16) | (1 << 11) | (0x0E << 6) | 0x3C
        waitq = (0x40 << 25) | (0x0E << 6) | 0x3F
        vf = [(0, 0, 0, 0x3F800000)] + [(f2b(8.0), f2b(2.0), f2b(-3.0), f2b(0.5))] * 31
        vf[2] = (f2b(4.0), 0, 0, 0)
        pairs = [(div, UNOP), (LNOP, upper(0x1C, 15, 0, 1, 3)), (waitq, UNOP),
                 (LNOP, upper(0x1C, 15, 0, 1, 4)), (LNOP, UNOP | E), (LNOP, UNOP)]
        res = self.both("qpipe", blank_micro(pairs), [0], vf=vf)[0]
        self.assertEqual(res["hazards"]["q"], 1)
        self.assertEqual(res["vf"][4][0], f2b(16.0))  # 8 * (8/4)
        self.assertEqual(res["vf"][3][0], 0)            # Q ainda zero: leitura antiga

    def test_every_upper_opcode_matches_python(self):
        """Todos os 64 op6 (e as 16 linhas especiais) com dados interessantes, um por entrada."""
        rnd = random.Random(1)
        pool = [0, 0x80000000, f2b(1.0), f2b(-1.0), f2b(0.5), f2b(3.5), 1, 0x7F7FFFFF, 0x00800000, 0x7FFFFFFF,
                f2b(1e-30), f2b(16.0)]
        vf = [(0, 0, 0, 0x3F800000)] + [tuple(rnd.choice(pool) for _ in range(4)) for _ in range(31)]
        tests = []
        for op6 in range(0x30):
            tests.append(upper(op6, 15, 2, 3, 4))
        for row in range(16):
            for col in range(4):
                tests.append(upper(0x3C + col, 15, 2, 3, row))
        micro = [(LNOP, UNOP)] * vu.MICRO_INSTRUCTIONS
        entries = []
        for t, word in enumerate(tests):
            pc = 4 * t
            micro[pc] = (LNOP, word)
            micro[pc + 1] = (LNOP, UNOP | E)
            entries.append(pc)
        res = self.both("upper", micro, entries, vf=vf, acc=(f2b(1.0), f2b(2.0), 0, f2b(-4.0)),
                        vi=[0] * 21 + [f2b(0.25), f2b(2.0)])
        self.assertEqual(len(res), len(tests))
        self.assertGreater(sum(r["finished"] for r in res), 90)

    def test_float_arithmetic_matches_python(self):
        for nearest in (False, True):
            with self.subTest(round_nearest=nearest):
                self.check_floats(nearest)

    def check_floats(self, nearest):
        rnd = random.Random(7)
        special = [0, 0x80000000, 1, 0x007FFFFF, 0x00800000, 0x3F800000, 0xBF800000, 0x3F800001, 0x33800000, 0x4B000000,
                   0x7F7FFFFF, 0x7F800000, 0x7FFFFFFF, 0xFFFFFFFF, 0xC0000000, 0x40490FDB, 0x3F7FFFFF, 0x2F800000]
        pairs = [(a, b) for a in special for b in special]

        def rand_float(exp=None):
            e = rnd.randrange(0, 256) if exp is None else exp
            return (rnd.getrandbits(1) << 31) | (e << 23) | rnd.getrandbits(23)

        for _ in range(1500):
            pairs.append((rand_float(), rand_float()))
        for _ in range(1500):  # expoentes proximos (cancelamento) e distantes
            e = rnd.randrange(30, 220)
            pairs.append((rand_float(e), rand_float(e + rnd.randrange(-3, 4))))
        for _ in range(500):
            pairs.append((rand_float(), rnd.getrandbits(32)))
        blob = b"".join(struct.pack("<II", a, b) for a, b in pairs)
        path = Path(self.tmp.name) / ("floats_n.bin" if nearest else "floats.bin")
        path.write_bytes(blob)
        command = [str(self.exe), "--floats", str(path)] + (["--round-nearest"] if nearest else [])
        out = subprocess.run(command, capture_output=True, text=True, check=True).stdout.splitlines()
        self.assertEqual(len(out), len(pairs))
        saved = vu.Options.round_nearest
        vu.Options.round_nearest = nearest
        try:
            for (a, b), line in zip(pairs, out):
                fa, fs_, fm = vu.f_add(a, b), vu.f_sub(a, b), vu.f_mul(a, b)
                fd, fq, fr = vu.f_div(a, b), vu.f_sqrt(b), vu.f_rsqrt(a, b)
                expected = (f"{a:08x} {b:08x} add={fa[0]:08x},{int(fa[1])},{int(fa[2])} "
                            f"sub={fs_[0]:08x},{int(fs_[1])},{int(fs_[2])} mul={fm[0]:08x},{int(fm[1])},{int(fm[2])} "
                            f"div={fd[0]:08x},{fd[1]:x} sqrt={fq[0]:08x},{fq[1]:x} rsqrt={fr[0]:08x},{fr[1]:x}")
                expected += "".join(f" itof{s}={vu.f_itof(a, s):08x}" for s in (0, 4, 12, 15))
                expected += "".join(f" ftoi{s}={vu.f_ftoi(a, s):08x}" for s in (0, 4, 12, 15))
                self.assertEqual(line, expected, f"a={a:08x} b={b:08x}")
        finally:
            vu.Options.round_nearest = saved


# --------------------------------------------------------------------------------------------
# Programas aleatorios (semente fixa): a mesma entrada nos dois interpretadores.
# --------------------------------------------------------------------------------------------
VI_FT = {"B", "ILW", "ISW", "IADDIU", "ISUBIU", "IADDI", "IADD", "ISUB", "IAND", "IOR", "IBEQ", "IBNE", "IBLTZ", "IBGTZ",
         "IBLEZ", "IBGEZ", "JR", "JALR", "BAL", "ILWR", "ISWR", "MTIR", "SQ", "SQI", "SQD", "XTOP", "XITOP", "FCGET",
         "FSEQ", "FSSET", "FSAND", "FSOR", "FMEQ", "FMAND", "FMOR"}
VI_FS = {"B", "BAL", "LQ", "LQI", "LQD", "ILW", "ISW", "ILWR", "ISWR", "IADD", "ISUB", "IAND", "IOR", "IADDIU", "ISUBIU", "IADDI",
         "IBEQ", "IBNE", "IBLTZ", "IBGTZ", "IBLEZ", "IBGEZ", "JR", "JALR", "MFIR", "XGKICK", "FMEQ", "FMAND", "FMOR"}
VI_FD = {"IADD", "ISUB", "IAND", "IOR"}
LOWER_OPS = [0x00, 0x01, 0x04, 0x05, 0x08, 0x09, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x1A, 0x1B, 0x1C,
             0x20, 0x21, 0x24, 0x25, 0x28, 0x29, 0x2C, 0x2D, 0x2E, 0x2F]
SPECIAL_INDEXES = [0x07, 0x0D, 0x0E, 0x0F, 0x10, 0x0C, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F]
INTERESTING = [0, 0x80000000, 0x3F800000, 0xBF800000, 0x40000000, 0x00000001, 0x007FFFFF, 0x7F7FFFFF, 0x7FFFFFFF,
               0xFFFFFFFF, 0x33800000, 0x49008000, 0x3F000000, 0x42C80000]


def random_lower(rnd):
    r = rnd.random()
    if r < 0.45:
        word = (rnd.choice(LOWER_OPS) << 25) | rnd.getrandbits(25)
    elif r < 0.55:
        word = (0x40 << 25) | (rnd.getrandbits(19) << 6) | rnd.choice([0x30, 0x31, 0x32, 0x34, 0x35])
    elif r < 0.95:
        word = (0x40 << 25) | (rnd.getrandbits(8) << 17) | (rnd.getrandbits(4) << 21) | (rnd.getrandbits(5) << 11) \
               | (rnd.choice(SPECIAL_INDEXES) << 6) | (0x3C + rnd.randrange(4))
    else:
        word = rnd.getrandbits(32)
    name = isa.decode_lower(word).name
    if name in VI_FT:
        word &= ~(1 << 20)
    if name in VI_FS:
        word &= ~(1 << 15)
    if name in VI_FD:
        word &= ~(1 << 10)
    return word


def random_upper(rnd):
    word = rnd.getrandbits(32) & ~(0x38000000)  # sem M, D, T
    word &= 0x3FFFFFFF if rnd.random() < 0.9 else 0xFFFFFFFF  # I so as vezes (e E nunca no sorteio de 10%)
    if rnd.random() < 0.06:
        word |= E
    if rnd.random() < 0.1:
        word |= isa.UPPER_I
    if rnd.random() < 0.7:  # operacoes validas com mais frequencia
        op6 = rnd.choice(list(range(0x2F)) + [0x3C, 0x3D, 0x3E, 0x3F] * 6)
        word = (word & ~0x3F) | op6
        if op6 >= 0x3C:
            word = (word & ~(31 << 6)) | (rnd.randrange(12) << 6)
    return word


def random_program_state(seed, tests=480):
    rnd = random.Random(seed)
    micro = [(LNOP, UNOP)] * vu.MICRO_INSTRUCTIONS
    entries = []
    for t in range(tests):
        pc = 4 * t
        micro[pc] = (random_lower(rnd), random_upper(rnd))
        micro[pc + 1] = (random_lower(rnd), random_upper(rnd) & ~E if rnd.random() < 0.8 else UNOP)
        micro[pc + 2] = (LNOP, UNOP | E)
        micro[pc + 3] = (LNOP, UNOP)
        entries.append(pc)

    def word():
        return rnd.choice(INTERESTING) if rnd.random() < 0.5 else rnd.getrandbits(32)

    data = bytearray()
    for _ in range(vu.DATA_QWORDS * 4):
        data += struct.pack("<I", word())
    for q in range(0, vu.DATA_QWORDS, 16):  # tags GIF validas e curtas (algumas fecham, outras nao)
        nloop = rnd.randrange(0, 4)
        tag = nloop | (rnd.getrandbits(1) << 15) | (rnd.randrange(3) << 58) | ((rnd.randrange(1, 5) & 15) << 60)
        struct.pack_into("<QQ", data, 16 * q, tag, rnd.getrandbits(64))
    vf = [(0, 0, 0, 0x3F800000)] + [tuple(word() for _ in range(4)) for _ in range(31)]
    vi = [rnd.choice([0, 1, 16, 32, rnd.getrandbits(16), rnd.randrange(64)]) for _ in range(16)] + \
         [rnd.getrandbits(12), rnd.getrandbits(16), rnd.getrandbits(24), 0, word(), word(), word(), 0] + [0] * 8
    acc = tuple(word() for _ in range(4))
    return micro, entries, bytes(data), vf, vi, acc


class RandomProgramTests(ToolCase):
    def test_random_programs_match_python(self):
        total = 0
        for seed in (11, 12, 13):
            micro, entries, data, vf, vi, acc = random_program_state(seed)
            path = self.state_file(f"fuzz{seed}", micro, data, vf=vf, vi=vi, acc=acc, top=0x123, itop=0x45)
            blob = path.read_bytes()
            variants = [("padrao", (), {}), ("round_nearest", ("--round-nearest",), {"round_nearest": True}),
                        ("fused_madd", ("--fused-madd",), {"fused_madd": True}),
                        ("sem_interlock", ("--no-interlock",), {"interlock": False})]
            for label, flags, options in variants:
                if seed != 11 and label != "padrao":
                    continue
                cpp, _ = vs.run_tool(self.exe, path, entries, dump_state=True, max_steps=200, options=flags)
                py = vs.python_run(blob, entries, max_steps=200, dump_state=True, **options)
                self.assertEqual(len(cpp), len(py))
                for c, p in zip(cpp, py):
                    self.assertEqual(vs.diff_results(c, p), [], f"semente {seed} {label} entrada {c['entry']}")
                total += len(cpp)
                if seed == 11 and label == "padrao":
                    self.assertGreater(sum(r["finished"] for r in cpp), 100)  # o sorteio exercita de fato
                    self.assertGreater(sum(len(r["xgkicks"]) for r in cpp), 5)
        self.assertGreater(total, 2000)


class ToolInterfaceTests(ToolCase):
    def test_two_runs_have_identical_output(self):
        micro, entries, data, vf, vi, acc = random_program_state(5, tests=100)
        path = self.state_file("det", micro, data, vf=vf, vi=vi, acc=acc)
        command = [str(self.exe), str(path), "--entries", ",".join(map(str, entries)), "--dump-state"]
        first = subprocess.run(command, capture_output=True).stdout
        second = subprocess.run(command, capture_output=True).stdout
        self.assertTrue(first)
        self.assertEqual(first, second)

    def test_entry_in_file_and_entries_list(self):
        pairs = [(iaddiu(1, 5), UNOP | E), (LNOP, UNOP)]
        path = self.state_file("entry", blank_micro(pairs), entry=0)
        results, _ = vs.run_tool(self.exe, path, "0,0")
        self.assertEqual([r["entry"] for r in results], [0, 0])
        command = [str(self.exe), str(path)]
        out = subprocess.run(command, capture_output=True, text=True).stdout
        self.assertTrue(out.startswith("entry 0 finished=1"))

    def test_bad_input_is_refused_with_clear_message(self):
        bad = Path(self.tmp.name) / "bad.bin"
        bad.write_bytes(b"x" * 100)
        done = subprocess.run([str(self.exe), str(bad)], capture_output=True, text=True)
        self.assertEqual(done.returncode, 2)
        self.assertIn("esperado", done.stderr)
        done = subprocess.run([str(self.exe), str(Path(self.tmp.name) / "nao_existe.bin")], capture_output=True, text=True)
        self.assertEqual(done.returncode, 2)
        done = subprocess.run([str(self.exe)], capture_output=True, text=True)
        self.assertEqual(done.returncode, 2)
        self.assertIn("uso:", done.stderr)

    def test_extract_refuses_local_data_and_state_roundtrip(self):
        with self.assertRaises(vs.StateError):
            vs.extract("qualquer.p2s", Path(self.tmp.name) / "local-data" / "x")
        micro, _entries, data, vf, vi, acc = random_program_state(3, tests=4)
        blob = vs.pack_state(micro, data, vf, vi, acc, top=9, itop=7, entry=12)
        self.assertEqual(len(blob), vs.STATE_SIZE)
        m, d, vf2, vi2, acc2, top, itop, entry = vs.machine_from_bytes(blob)
        self.assertEqual((m, d, vf2, acc2, top, itop, entry), (micro, data, vf, acc, 9, 7, 12))
        self.assertEqual(vi2[:len(vi)], list(vi))

    def test_graphics_sources_are_split_between_tools(self):
        # gs_replay nao leva vu1_*.cpp (cada um tem o seu main) e o vu1_tool leva so os seus dois arquivos
        names = {p.name for p in (build_port.GRAPHICS).glob("*.cpp")}
        for tool, files in build_port.OWN_SOURCES.items():
            folder = build_port.PORT / build_port.TOOLS[tool][0]
            self.assertTrue(all((folder / f).is_file() for f in files), tool)
        self.assertLessEqual(set(build_port.OWN_SOURCES["vu1_tool"]), names)
        self.assertEqual(build_port.OWN_SOURCES["vu1_tool"], ("vu1_interp.cpp", "vu1_tool.cpp"))
        self.assertIn("gs_replay", build_port.TOOLS)


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class SavestateEquivalenceTests(unittest.TestCase):
    """(b) Para cada savestate de local-data: as 32 entradas do bloco B, C++ == Python em tudo."""

    @classmethod
    def setUpClass(cls):
        cls.files = find_savestates()
        if not cls.files:
            raise unittest.SkipTest("sem savestates em local-data (so existem no repositorio principal; "
                                    "defina ORQ_MAIN_REPO)")
        cls.exe = vs.find_tool()
        cls.cache = {}

    def compare(self, path):
        if path not in self.cache:
            self.cache[path] = vu1_cpp_check.compare_savestate(self.exe, path)
        return self.cache[path]

    def test_cpp_equals_python_on_every_savestate(self):
        rows = []
        for path in self.files:
            with self.subTest(savestate=path.name):
                row, cpp, py, _ = self.compare(path)
                rows.append(row)
                self.assertEqual(len(cpp), 32, "o bloco B tem 32 entradas")
                self.assertEqual(row[2], 32, f"entradas identicas em {path.name}")
                for c, p in zip(cpp, py):
                    self.assertEqual(vs.diff_results(c, p), [], f"{path.name} entrada {c['entry']}")
                self.assertEqual(row[5], row[6])  # palavras escritas iguais: todas
        self.assertTrue(rows)

    def test_cpp_reproduces_the_saved_vu1_memory(self):
        """FATO (docs/port/GRAPHICS_RESEARCH.md 6.2 e 6.3): entrada pc=66 reproduz as palavras escritas salvas pelo PCSX2."""
        import vu1_check
        expected = {"02": 404, "12": 364, "13": 212, "14": 92}
        seen = 0
        for path in self.files:
            number = path.name.split(".")[-2]
            if number not in expected:
                continue
            _row, cpp, _py, _t = self.compare(path)
            result = next(r for r in cpp if r["entry"] == 66)
            written, equal = vu1_cpp_check.saved_memory_match(result, vu1_check.load_state(path)["data"])
            self.assertEqual((written, equal), (expected[number], expected[number]), path.name)
            seen += 1
        if not seen:
            self.skipTest("savestates 02, 12, 13 e 14 ausentes")

    def test_counts_and_hash_match_the_committed_table(self):
        if not TSV.exists():
            self.skipTest("docs/port/vu1_cpp.tsv ainda nao existe")
        expected = {line.split("\t")[0]: line.split("\t") for line in TSV.read_text(encoding="utf-8").splitlines()[1:]}
        checked = 0
        for path in self.files:
            if path.name not in expected:
                continue
            row, _c, _p, _t = self.compare(path)
            self.assertEqual([str(x) for x in row], expected[path.name], path.name)
            checked += 1
        self.assertGreater(checked, 0)

    def test_pair_14_packet_appears_in_the_dump(self):
        """(c) O pacote de 45 qwords do C++ (savestate 14) e identico a um pacote PATH1 do dump do par 14."""
        dump = find_dump(DUMP_14)
        save = [p for p in self.files if p.name.endswith(".14.p2s")]
        if dump is None or not save:
            self.skipTest("par 14 (savestate + dump .gs) ausente em local-data")
        _row, cpp, _py, _t = self.compare(save[0])
        checked, exact, best = vu1_cpp_check.dump_match(cpp, dump)
        self.assertGreaterEqual(exact, 1)
        self.assertEqual(best, 45)
        self.assertLessEqual(exact, checked)


if __name__ == "__main__":
    unittest.main()
