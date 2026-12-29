"""port/audio: o misturador contra um modelo escrito à parte, pedido por pedido e amostra por amostra."""
import random
import re
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

FILTERS = ((0, 0), (60, 0), (115, -52), (98, -55), (122, -60))
MEMORY, BUFFERS = 0x10000, (0x10000, 0x14000, 0x18000)
SIZES = (0x2000, 0x3000, 0x4000)  # pequenos, para dar a volta


def clamp(value):
    return max(-0x8000, min(0x7FFF, value))


def table():
    text = (ROOT / "port" / "audio" / "mixer.cpp").read_text(encoding="utf-8")
    return [int(n) for n in re.findall(r"-?\d+", re.search(r"kGauss\[512\] = \{(.*?)\};", text, re.S)[1])]


class Decoder:
    def __init__(self):
        self.near = self.far = 0

    def block(self, data):
        shift, (a, b), out = data[0] & 15, FILTERS[min(data[0] >> 4 & 7, 4)], []
        for i in range(28):
            nibble = data[2 + i // 2] >> (4 if i & 1 else 0) & 15
            value = (nibble - 16 if nibble > 7 else nibble) * 0x1000 >> (9 if shift > 12 else shift)
            value = clamp(value + ((self.near * a + self.far * b + 32) >> 6))
            self.near, self.far = value, self.near
            out.append(value)
        return out


class Lane:
    """Uma sequência de amostras lida em outra velocidade."""

    def __init__(self, gauss):
        self.gauss, self.last, self.position = gauss, [0] * 4, 0

    def value(self):
        i, g = self.position >> 4, self.gauss
        return sum(k * s >> 15 for k, s in zip((g[255 - i], g[511 - i], g[256 + i], g[i]), self.last))


class Model:
    def __init__(self, data, gauss):
        self.data, self.gauss, self.master, self.stereo, self.clock = data, gauss, {}, 1, 0
        self.voices = {(c, v): dict(l=0, r=0, pitch=0, start=0, loop=0, level=0, state="off") for c in (0, 1) for v in range(24)}
        self.ended = [0, 0]
        self.streams, self.levels = [None] * 3, [0x100] * 3
        self.clips = [None] * 2

    def volume(self, core, voice, left, right): self.voices[core, voice].update(l=left, r=right)
    def pitch(self, core, voice, pitch): self.voices[core, voice].update(pitch=pitch)
    def start(self, core, voice, start, loop): self.voices[core, voice].update(start=start, loop=loop)

    def on(self, core, voices):
        for v in range(24):
            if voices >> v & 1:
                self.voices[core, v].update(state="on", level=0, at=self.voices[core, v]["start"], last=False, left=[], decoder=Decoder(), lane=Lane(self.gauss))
                self.ended[core] &= ~(1 << v)

    def off(self, core, voices):
        for v in range(24):
            if voices >> v & 1 and self.voices[core, v]["state"] == "on":
                self.voices[core, v]["state"] = "release"

    def set_master(self, core, left, right): self.master[core] = (left, right)

    def open(self, i, at, size):
        self.streams[i] = dict(at=at, size=size, written=0, read=0, played=0, volume=0, target=0x3FFF, scale=0x100, queue=[], now=[[], []],
                               after=[bytes(0x800)] if i == 1 else [bytes(0x400)] * 2, decoders=[Decoder(), Decoder()], lanes=[Lane(self.gauss), Lane(self.gauss)])

    def queue(self, i, size, sides, first):
        s = self.streams[i]
        s["written"] = (s["written"] + size) % s["size"]
        s["queue"].append([size, sides, first])

    def stop(self, i):
        s = self.streams[i]
        s["written"] = -(-s["written"] // 0x800) * 0x800
        s.update(read=s["written"] % s["size"], played=0, queue=[])

    def target(self, i, volume): self.streams[i]["target"] = volume
    def level(self, i, value): self.levels[i] = value  # o volume das falas, de quem joga

    def scales(self, stereo, *scales):
        self.stereo = stereo
        for s, scale in zip(self.streams, scales):
            s["scale"] = scale

    def clip(self, i, rate, volume): self.clips[i] = dict(rate=rate, volume=volume, clock=0, samples=[])
    def silence(self, i): self.clips[i] = None

    def push(self, i, at, count, channels):
        values = struct.unpack_from(f"<{count * channels}h", self.data, at)
        self.clips[i]["samples"] += [(values[k], values[k + channels - 1]) for k in range(0, len(values), channels)]

    def clip_sample(self, clip, side):
        i, part = divmod(clip["clock"] * clip["rate"], 48000)
        if i + 1 >= len(clip["samples"]):
            return 0
        a, b = clip["samples"][i][side], clip["samples"][i + 1][side]
        return int((a + (b - a) * part / 48000) * clip["volume"] / 32768)

    def refill(self, i, s):
        """O pedaço em espera começa a tocar e o seguinte sai do buffer."""
        for side, piece in enumerate(s["after"]):
            s["now"][side] = [x for p in range(0, len(piece), 16) for x in s["decoders"][side].block(piece[p:p + 16])]
        shared = i != 1 and s["queue"] and not s["queue"][0][1]
        used = 0x400 if shared else 0x800
        if not s["queue"] or (s["written"] - s["read"]) % s["size"] < used:
            s["after"] = [bytes(len(piece)) for piece in s["after"]]
            return
        piece = self.data[s["at"] + s["read"]:s["at"] + s["read"] + used]
        s["after"] = [piece] if i == 1 else [piece, piece] if shared else [piece[:0x400], piece[0x400:]]
        if s["queue"][0][2]:
            s["played"], s["queue"][0][2] = 0, 0
        s["read"], s["played"] = (s["read"] + used) % s["size"], s["played"] + used
        s["queue"][0][0] -= used
        if s["queue"][0][0] <= 0:
            s["queue"].pop(0)

    def voice_sample(self, core, number, v):
        if not v["left"]:
            if v["last"]:
                v.update(state="off", level=0)
                return 0
            block = self.data[v["at"]:v["at"] + 16]
            v["left"] = v["decoder"].block(block)
            if block[1] & 4:
                v["loop"] = v["at"]
            v["at"] += 16
            if block[1] & 1:
                v.update(at=v["loop"], last=not block[1] & 2)
                self.ended[core] |= 1 << number
        return v["left"].pop(0)

    def frame(self):
        if self.clock % 288 == 0:
            for i, s in enumerate(self.streams):
                if s and s["volume"] != s["target"]:
                    up = 0x40 if i == 0 else 0xC0
                    s["volume"] = max(s["volume"] - 0x20, s["target"]) if s["volume"] > s["target"] else min(s["volume"] + up, s["target"])
        self.clock += 1
        dry = [[0, 0], [0, 0]]
        for (core, number), v in self.voices.items():
            if v["state"] == "off":
                continue
            if v["state"] == "on":
                v["level"] = min(v["level"] + 0x3800, 0x7FFF)
            else:
                v["level"] -= 0x4000
                if v["level"] <= 0:
                    v["state"] = "off"
                    continue
            lane = v["lane"]
            value = lane.value()
            lane.position += v["pitch"]
            while lane.position >= 0x1000:
                lane.position -= 0x1000
                lane.last = lane.last[1:] + [self.voice_sample(core, number, v)]
            value = value * v["level"] >> 15
            dry[core][0] += value * v["l"] * 2 >> 15
            dry[core][1] += value * v["r"] * 2 >> 15
        for i, s in enumerate(self.streams):
            if not s:
                continue
            values = [lane.value() for lane in s["lanes"]]
            for lane in s["lanes"]:
                lane.position += 0x7FE
            if s["lanes"][0].position >= 0x1000:
                if not s["now"][0]:
                    self.refill(i, s)
                for side in range(1 if i == 1 else 2):
                    s["lanes"][side].last = s["lanes"][side].last[1:] + [s["now"][side].pop(0)]
                for lane in s["lanes"]:
                    lane.position -= 0x1000
            volume = ((s["volume"] * s["scale"] >> 8) * self.levels[i] >> 8) * 2
            left, right = (values[0] * volume >> 15, values[1] * volume >> 15)
            if i == 1:
                left = right = values[0] * volume >> 15
            elif not self.stereo:
                left = right = left + right
            dry[1][0], dry[1][1] = dry[1][0] + left, dry[1][1] + right
        out = []
        for side in (0, 1):
            first = clamp(dry[0][side]) * self.master[0][side] * 2 >> 15
            mixed = clamp(dry[1][side] + (first * 0x7FFF >> 15)) * self.master[1][side] * 2 >> 15
            out.append(clamp(mixed + sum(self.clip_sample(clip, side) for clip in self.clips if clip)))
        for clip in self.clips:
            if clip:
                clip["clock"] += 1
        return out


def sound(rng, blocks, loop=None):
    """Uma amostra de `blocks` blocos; com loop, volta para aquele bloco no fim."""
    out = bytearray()
    for i in range(blocks):
        flags = (4 if i == loop else 0) | ((3 if loop is not None else 1) if i == blocks - 1 else 0)
        out += bytes([rng.randrange(5) << 4 | rng.randrange(3, 14), flags]) + rng.randbytes(14)
    return bytes(out)


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class AudioTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.exe = build_port.build_tool("audio_tool")
        cls.gauss = table()

    def check(self, data, script, near=0):
        """Roda os mesmos pedidos nos dois; devolve o que os dois responderam."""
        model, want, answers = Model(data, self.gauss), [], []
        for what, *numbers in script:
            if what == "render":
                want += [x for _ in range(numbers[0]) for x in model.frame()]
            elif what == "ended":
                answers.append("%x %x" % tuple(model.ended))
            elif what == "clock":
                clip = model.clips[numbers[0]]
                answers.append("%d %d" % (clip["clock"], clip["clock"] * clip["rate"] // 48000 >= len(clip["samples"])))
            elif what == "status":
                answers.append("%d %d %d %d" % tuple(model.streams[numbers[0]][k] for k in ("written", "read", "volume", "played")))
            else:
                getattr(model, {"master": "set_master"}.get(what, what))(*numbers)
        with tempfile.TemporaryDirectory() as tmp:
            source, orders, target = (Path(tmp, name) for name in ("data", "script", "out"))
            source.write_bytes(data)
            orders.write_text("\n".join(" ".join(map(str, line)) for line in script), encoding="utf-8")
            done = subprocess.run([str(self.exe), str(source), str(orders), str(target)], capture_output=True, text=True, timeout=60)
            self.assertEqual(done.returncode, 0, done.stderr)
            got = list(struct.unpack(f"<{len(want)}h", target.read_bytes()))
        self.assertEqual(done.stdout.split("\n")[:-1], answers)
        self.assertEqual(next(((i // 2, a, b) for i, (a, b) in enumerate(zip(got, want)) if abs(a - b) > near), None), None)
        return want, answers

    def test_table(self):
        self.assertEqual(len(self.gauss), 512)
        for i in range(256):  # os quatro pesos somam um
            self.assertAlmostEqual(self.gauss[i] + self.gauss[255 - i] + self.gauss[256 + i] + self.gauss[511 - i], 0x8000, delta=0x100)

    def test_voices(self):
        for seed in range(4):
            rng = random.Random(seed)
            data, starts = bytearray(0x100), []
            while len(data) < 0x4000:
                blocks = rng.randrange(2, 20)
                starts.append(len(data))
                data += sound(rng, blocks, rng.choice([None, 0, blocks // 2]))
            script = [("master", 0, 0x3FFF, 0x3000), ("master", 1, 0x2FFF, 0x3FFF)]
            for _ in range(60):
                core, voice = rng.randrange(2), rng.randrange(24)
                if rng.random() < 0.3:
                    script.append(("off", core, rng.getrandbits(24)))
                else:
                    script += [("volume", core, voice, *((0x3FFF, 0x3FFF) if seed == 3 else (rng.randrange(0x800), rng.randrange(0x800)))),
                               ("pitch", core, voice, rng.choice([0x1000, 0x3FFF, rng.randrange(0x4000)])),
                               ("start", core, voice, rng.choice(starts), 0x40), ("on", core, 1 << voice)]
                script += [("render", rng.randrange(1, 120)), ("ended",)]
            want, answers = self.check(bytes(data), script)
            self.assertGreater(max(map(abs, want)), 3000)
            self.assertGreater(len(set(answers)), 10)
            if seed == 3:
                self.assertIn(0x7FFF * 0x7FFE >> 15, want)  # o som cheio bate no limite

    def test_streams(self):
        for seed in range(3):
            rng = random.Random(100 + seed)
            data = bytearray(MEMORY) + b"".join(sound(rng, 0x4000 // 16) for _ in range(3))
            script = [("master", 0, 0x3FFF, 0x3FFF), ("master", 1, 0x3FFF, 0x3FFF)]
            script += [("open", i, BUFFERS[i], SIZES[i]) for i in range(3)] + [("scales", int(seed != 1), 0x40, 0x100, 0x60)]
            room = [size - 0x800 for size in SIZES]
            for step in range(12):
                for i in range(3):
                    if room[i] >= 0x1000 and step != 6:
                        script.append(("queue", i, 0x1000, int(i == 2 or seed == 2), int(rng.random() < 0.5)))
                        room[i] -= 0x1000
                if step == 5:
                    script += [("target", 0, 0x100), ("target", 1, 0)]
                if seed and step in (3, 9):
                    script.append(("level", 1, 0x73 if step == 3 else 0))
                if step == 8:
                    script += [("queue", 2, 0x900, 1, 0), ("stop", 2)]  # para no meio de um pedaço
                    room[2] = SIZES[2] - 0x800
                script += [("render", 2600), *(("status", i) for i in range(3))]
                for i in range(3):  # no mínimo isto já foi consumido
                    room[i] = min(SIZES[i] - 0x800, room[i] + (0x400 if i == 0 and seed != 2 else 0x800))
            want, answers = self.check(bytes(data), script)
            self.assertGreater(max(map(abs, want)), 3000)
            self.assertGreater(len(set(answers)), 20)

    def test_clips(self):
        """O som dos vídeos: taxa própria, estéreo ou não, com atraso no meio e mais de um segundo (o que já tocou é esquecido)."""
        rng = random.Random(5)
        data = bytes(0x100) + struct.pack("<96000h", *(rng.randrange(-0x7000, 0x7000) for _ in range(96000)))
        script = [("master", 0, 0, 0), ("master", 1, 0x3FFF, 0x3FFF), ("clip", 0, 48000, 32768), ("clip", 1, 18000, 20000), ("push", 1, 0x100, 9000, 1), ("clock", 1)]
        for i in range(24):
            script += [("push", 0, 0x100 + 4 * 1700 * i, 1700, 2)] if i not in (4, 5) else []  # falta som: silêncio, sem atrasar o resto
            script += [("render", 1600 if i % 3 else 3300), ("clock", 0), ("clock", 1)]
        script += [("clip", 0, 48000, 16384)] + [line for i in range(40) for line in (("push", 0, 0x100 + 4 * 1600 * (i % 14), 1600, 2), ("render", 1600), ("clock", 0))]
        script += [("silence", 0), ("render", 100)]
        want, answers = self.check(data, script, near=1)
        self.assertIn(0x7FFF, want)  # as somas batem no limite
        self.assertEqual({a.split()[1] for a in answers}, {"0", "1"})
        self.assertEqual(set(want[-200:]), {0})


if __name__ == "__main__":
    unittest.main()
