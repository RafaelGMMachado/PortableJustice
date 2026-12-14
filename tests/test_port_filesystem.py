"""port/filesystem: caminhos do PS2 -> pasta extraída, leitura por arquivo e por setor, LSN (árvore sintética)."""
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

SECTOR = 2048


def fnv1a(data: bytes) -> str:
    h = 1469598103934665603
    for b in data:
        h = ((h ^ b) * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return f"{h:016x}"


def sample(size, seed):
    return bytes((i * 7 + seed) & 0xFF for i in range(size))


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class FilesystemTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build_tool("fs_tool")
        cls._tmp = tempfile.TemporaryDirectory()
        base = Path(cls._tmp.name)
        cls.disc, cls.mc, cls.host = base / "disc", base / "mc", base / "host"
        (cls.disc / "GAME" / "CUTS").mkdir(parents=True)
        (cls.disc / "GAME" / "DATA").mkdir()
        (cls.mc / "mc0" / "SAVE").mkdir(parents=True)
        cls.host.mkdir()
        cls.files = {
            "SLUS_213.04;1": sample(5000, 1),
            "SYSTEM.CNF;1": sample(100, 2),
            "GAME/CUTS/INTRO.BIK;1": sample(2 * SECTOR, 3),
            "GAME/DATA/Level01.Pak;1": sample(SECTOR + 1, 4),
            "GAME/DATA/EMPTY.BIN;1": b"",
        }
        for name, data in cls.files.items():
            (cls.disc / name).write_bytes(data)
        (cls.mc / "mc0" / "SAVE" / "slot.bin").write_bytes(sample(64, 5))
        (cls.host / "Notes.TXT").write_bytes(sample(10, 6))
        cls.env = dict(os.environ, JLH_DISC_ROOT=str(cls.disc), JLH_HOST_ROOT=str(cls.host), JLH_MC_ROOT=str(cls.mc))
        cls.env.pop("JLH_LSN_MAP", None)

    @classmethod
    def tearDownClass(cls):
        cls._tmp.cleanup()

    def tool(self, *args, env=None):
        result = subprocess.run([str(self.exe), *args], capture_output=True, text=True, encoding="utf-8",
                                env=env or self.env, timeout=120)
        return result.returncode, result.stdout.strip()

    # --- caminhos ---
    def test_path_spellings_resolve_to_the_same_file(self):
        want = "ok file GAME/CUTS/INTRO.BIK;1 size=4096"
        for path in (r"cdrom0:\GAME\CUTS\INTRO.BIK;1", "cdrom0:/game/cuts/intro.bik", "CDROM:\\Game\\Cuts\\Intro.Bik;1",
                     r"cdrom0:\\GAME\CUTS\INTRO.BIK", r"cdrom0:GAME/CUTS/./INTRO.BIK;1", r"cdrom0:\GAME\DATA\..\CUTS\intro.bik"):
            self.assertEqual(self.tool("resolve", path), (0, want), path)

    def test_version_suffix_is_optional_on_both_sides(self):
        self.assertEqual(self.tool("resolve", r"cdrom0:\SLUS_213.04;1")[1], "ok file SLUS_213.04;1 size=5000")
        self.assertEqual(self.tool("resolve", r"cdrom0:\slus_213.04")[1], "ok file SLUS_213.04;1 size=5000")
        self.assertEqual(self.tool("resolve", r"cdrom0:\GAME\DATA\LEVEL01.PAK;1")[1], "ok file GAME/DATA/Level01.Pak;1 size=2049")

    def test_directories_and_other_devices(self):
        self.assertEqual(self.tool("resolve", r"cdrom0:\GAME\CUTS")[1], "ok dir GAME/CUTS size=0")
        self.assertEqual(self.tool("resolve", "host0:notes.txt")[1], "ok file Notes.TXT size=10")
        self.assertEqual(self.tool("resolve", r"mc0:\save\SLOT.BIN")[1], "ok file SAVE/slot.bin size=64")

    def test_errors(self):
        cases = {
            r"cdrom0:\GAME\NOPE.BIK": "erro nao-encontrado",
            r"cdrom0:\..\x": "erro sai-da-raiz",
            r"cdrom0:\GAME\..\..\x": "erro sai-da-raiz",
            r"rom0:\ROMVER": "erro dispositivo-nao-tratado",
            r"pfs0:\x": "erro dispositivo-nao-tratado",
            r"semdispositivo": "erro caminho-invalido",
            r"cdrom0:\a*b": "erro caminho-invalido",
            r"mc1:\x": "erro raiz-nao-configurada",  # <mc>/mc1 não existe
        }
        for path, want in cases.items():
            self.assertEqual(self.tool("resolve", path), (1, want), path)
        env = dict(self.env)
        env.pop("JLH_MC_ROOT")
        self.assertEqual(self.tool("resolve", r"mc0:\SAVE", env=env), (1, "erro raiz-nao-configurada"))

    def test_no_absolute_path_is_ever_printed(self):
        outputs = [self.tool("resolve", r"cdrom0:\GAME")[1], self.tool("map")[1], self.tool("resolve", "cdrom0:/x")[1]]
        for text in outputs:
            self.assertNotIn(str(self.disc), text)
            self.assertNotIn(self.disc.name + os.sep, text)

    # --- leitura por arquivo e por setor ---
    def test_read_by_file(self):
        data = self.files["GAME/CUTS/INTRO.BIK;1"]
        self.assertEqual(self.tool("read", r"cdrom0:\game\cuts\intro.bik;1", "100", "300"),
                         (0, f"ok bytes=300 fnv1a={fnv1a(data[100:400])}"))
        # leitura curta no fim: devolve o que existe
        self.assertEqual(self.tool("read", r"cdrom0:\SYSTEM.CNF;1", "90", "50"), (0, f"ok bytes=10 fnv1a={fnv1a(self.files['SYSTEM.CNF;1'][90:])}"))
        self.assertEqual(self.tool("read", r"cdrom0:\SYSTEM.CNF;1", "101", "1"), (1, "erro fora-do-intervalo"))
        self.assertEqual(self.tool("read", r"cdrom0:\GAME", "0", "1"), (1, "erro e-diretorio"))

    def test_read_by_sector_pads_the_last_sector(self):
        data = self.files["GAME/DATA/Level01.Pak;1"]  # 2049 bytes = 2 setores
        self.assertEqual(self.tool("sectors", r"cdrom0:\GAME\DATA\LEVEL01.PAK", "0", "1"), (0, f"ok bytes=2048 fnv1a={fnv1a(data[:SECTOR])}"))
        last = data[SECTOR:] + bytes(SECTOR - 1)
        self.assertEqual(self.tool("sectors", r"cdrom0:\GAME\DATA\LEVEL01.PAK", "1", "1"), (0, f"ok bytes=2048 fnv1a={fnv1a(last)}"))
        self.assertEqual(self.tool("sectors", r"cdrom0:\GAME\DATA\LEVEL01.PAK", "0", "2"), (0, f"ok bytes=4096 fnv1a={fnv1a(data + bytes(SECTOR - 1))}"))
        self.assertEqual(self.tool("sectors", r"cdrom0:\GAME\DATA\LEVEL01.PAK", "2", "1"), (1, "erro fora-do-intervalo"))

    # --- LSN ---
    def test_synthetic_lsn_layout_is_sorted_contiguous_and_stable(self):
        code, out = self.tool("map")
        self.assertEqual(code, 0)
        rows = [line.split("\t") for line in out.splitlines()]
        self.assertEqual([r[2] for r in rows], sorted(r[2] for r in rows))
        self.assertEqual(rows[0][0], "256")
        expected = 256
        for lsn, size, path in rows:
            self.assertEqual(int(lsn), expected, path)
            expected += max(1, -(-int(size) // SECTOR))
        self.assertIn("game/data/level01.pak", [r[2] for r in rows])  # normalizado
        self.assertEqual(self.tool("map"), (code, out))

    def test_search_and_read_by_lsn_agree_with_the_file(self):
        code, out = self.tool("search", r"cdrom0:\GAME\DATA\Level01.Pak;1")
        self.assertEqual(code, 0)
        fields = dict(item.split("=") for item in out.split()[1:])
        self.assertEqual((fields["size"], fields["sectors"]), ("2049", "2"))
        lsn = int(fields["lsn"])
        by_lsn = self.tool("lsn", str(lsn), "2")
        by_sector = self.tool("sectors", r"cdrom0:\GAME\DATA\LEVEL01.PAK", "0", "2")
        self.assertEqual(by_lsn, by_sector)
        self.assertEqual(self.tool("lsn", str(lsn + 1), "1"), self.tool("sectors", r"cdrom0:\GAME\DATA\LEVEL01.PAK", "1", "1"))
        self.assertEqual(self.tool("search", r"cdrom0:\GAME\NOPE")[1], "erro nao-encontrado")
        self.assertEqual(self.tool("search", "host0:x")[1], "erro dispositivo-nao-tratado")

    def test_lsn_range_crossing_files_and_unmapped_lsn(self):
        rows = [line.split("\t") for line in self.tool("map")[1].splitlines()]
        first = int(rows[0][0])
        self.assertEqual(self.tool("lsn", str(first - 1), "1"), (1, "erro fora-do-intervalo"))
        total = sum(max(1, -(-int(r[1]) // SECTOR)) for r in rows)
        self.assertEqual(self.tool("lsn", str(first), str(total))[0], 0)  # atravessa todos os arquivos
        self.assertEqual(self.tool("lsn", str(first), str(total + 1)), (1, "erro fora-do-intervalo"))

    def test_lsn_map_from_tsv_overrides_the_synthetic_layout(self):
        tsv = Path(self._tmp.name) / "lsn.tsv"
        tsv.write_text("# lsn\ttamanho\tcaminho\n"
                       "24\t100\tSYSTEM.CNF;1\n"
                       "5000\t4096\tGAME\\CUTS\\INTRO.BIK;1\n", encoding="utf-8")
        env = dict(self.env, JLH_LSN_MAP=str(tsv))
        self.assertEqual(self.tool("search", r"cdrom0:\game\cuts\intro.bik", env=env), (0, "ok lsn=5000 size=4096 sectors=2"))
        intro = self.files["GAME/CUTS/INTRO.BIK;1"]
        self.assertEqual(self.tool("lsn", "5001", "1", env=env), (0, f"ok bytes=2048 fnv1a={fnv1a(intro[SECTOR:])}"))
        self.assertEqual(self.tool("lsn", "25", "1", env=env), (1, "erro fora-do-intervalo"))  # buraco entre arquivos

    def test_a_missing_disc_root_is_reported_not_created(self):
        env = dict(self.env, JLH_DISC_ROOT=str(Path(self._tmp.name) / "naoexiste"))
        self.assertEqual(self.tool("resolve", r"cdrom0:\SYSTEM.CNF;1", env=env), (1, "erro raiz-nao-configurada"))
        self.assertFalse((Path(self._tmp.name) / "naoexiste").exists())

    def test_two_runs_are_identical(self):
        for args in (("map",), ("resolve", r"cdrom0:\GAME"), ("sectors", r"cdrom0:\SLUS_213.04", "0", "3")):
            self.assertEqual(self.tool(*args), self.tool(*args), args)


def real_disc():
    for var in ("JLH_DISC_ROOT",):
        if os.environ.get(var) and (Path(os.environ[var]) / "SYSTEM.CNF;1").exists():
            return Path(os.environ[var])
    for base in (Path(os.environ.get("ORQ_MAIN_REPO", "")), ROOT):
        candidate = base / "local-data" / "extracted-run1"
        if base.parts and (candidate / "SYSTEM.CNF;1").exists():
            return candidate
    return None


@unittest.skipUnless(build_port.compiler() and real_disc(), "sem zig ou sem o disco extraído (somente leitura)")
class RealDiscTest(unittest.TestCase):
    """Só LÊ o disco extraído do usuário; não copia bytes e não escreve nada ali."""

    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build_tool("fs_tool")
        cls.disc = real_disc()
        cls.env = dict(os.environ, JLH_DISC_ROOT=str(cls.disc))
        cls.env.pop("JLH_LSN_MAP", None)

    def tool(self, *args):
        result = subprocess.run([str(self.exe), *args], capture_output=True, text=True, encoding="utf-8", env=self.env,
                                timeout=300)
        return result.returncode, result.stdout.strip()

    def test_boot_files_resolve_with_the_ps2_spellings(self):
        for path, name in ((r"cdrom0:\SLUS_213.04;1", "SLUS_213.04;1"), ("cdrom0:/system.cnf", "SYSTEM.CNF;1")):
            code, out = self.tool("resolve", path)
            self.assertEqual(code, 0, out)
            size = (self.disc / name).stat().st_size
            self.assertEqual(out, f"ok file {name} size={size}")

    def test_read_sizes_match_the_disk(self):
        size = (self.disc / "SYSTEM.CNF;1").stat().st_size
        code, out = self.tool("read", r"cdrom0:\SYSTEM.CNF;1", "0", str(size + 100))
        self.assertEqual((code, out.split()[1]), (0, f"bytes={size}"))

    def test_synthetic_lsn_map_covers_every_file_of_the_disc(self):
        code, out = self.tool("map")
        self.assertEqual(code, 0)
        mapped = {line.split("\t")[2] for line in out.splitlines()}
        on_disk = {"/".join(p.relative_to(self.disc).parts).lower().split(";")[0] if p.name.endswith(";1") else
                   "/".join(p.relative_to(self.disc).parts).lower() for p in self.disc.rglob("*") if p.is_file()}
        self.assertEqual(mapped, {x for x in on_disk})


if __name__ == "__main__":
    unittest.main()
