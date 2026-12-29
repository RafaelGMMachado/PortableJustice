"""VU0 do interpretador do EE dos testes: roda o microprograma que está no ELF, com a aritmética de tools/vu1_interp.py."""
import struct
import sys

import ee_interp

sys.path.insert(0, str(ee_interp.ROOT / "tools"))
import vu1_interp  # noqa: E402
import vu_isa  # noqa: E402

PROGRAM, PROGRAM_SIZE = 0x0039FFF0, 0x320  # o que os savestates têm no começo da memória da VU0


class Vu0(vu1_interp.VU1):
    def __init__(self, ram):
        words = struct.unpack_from(f"<{PROGRAM_SIZE // 4}I", ram, PROGRAM)
        micro = list(zip(words[::2], words[1::2]))
        micro += [(0x8000033C, vu_isa.UPPER_E | 0x2FF)] * (vu1_interp.MICRO_INSTRUCTIONS - len(micro))
        super().__init__(micro, bytes(vu1_interp.DATA_QWORDS * 16))

    def start(self, address):
        """vcallms: roda até o bit E."""
        assert address < PROGRAM_SIZE, f"microprograma fora do que foi carregado: 0x{address:X}"
        result = self.run(address // 8)
        assert result.finished, result.error
        assert max(self.written, default=0) < 256 * 4, "escrita fora dos 4 KB da VU0"
