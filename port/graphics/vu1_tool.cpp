// vu1_tool: executa o VU1 (vu1_interp) sobre um arquivo de estado e imprime os pacotes XGKICK em hexadecimal.
//
// Uso:
//   vu1_tool ESTADO.bin [--entries auto|N,N,...] [--max-steps N] [--dump-state] [--repeat N]
//                       [--round-nearest] [--fused-madd] [--no-interlock]
//   vu1_tool --floats ENTRADA.bin     (pares de palavras de 32 bits; imprime a aritmetica de float do VU)
//
// Formato do estado (little-endian; gerado por tools/vu1_state.py):
//   0   "VU1S" (0x53315556)      4  versao (1)         8  pc de entrada      12  TOP      16  ITOP     20  reservado
//   24  micromemoria: 2048 x (lower u32, upper u32)    = 16384 bytes
//   +   memoria de dados: 16384 bytes
//   +   VF[32] (4 x u32)  = 512 bytes
//   +   VI[32] (u32)      = 128 bytes (16 status, 17 MAC, 18 clip, 20 R, 21 I, 22 Q, como no savestate)
//   +   ACC (4 x u32)     = 16 bytes
// A saida (stdout) e deterministica; tempos (--repeat) vao para stderr.
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "vu1_interp.hpp"

namespace {

constexpr uint32_t kMagic = 0x53315556u;  // "VU1S"
constexpr size_t kHeader = 24;
constexpr size_t kStateSize = kHeader + vu1::kMicroInstructions * 8 + vu1::kDataBytes + 32 * 16 + 32 * 4 + 16;

uint32_t le32(const uint8_t* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | (static_cast<uint32_t>(p[3]) << 24); }

bool readFile(const char* path, std::vector<uint8_t>& out) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    out.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    return true;
}

std::string hex(const uint8_t* data, size_t size) {
    static const char digits[] = "0123456789abcdef";
    std::string s;
    s.reserve(size * 2);
    for (size_t i = 0; i < size; ++i) {
        s += digits[data[i] >> 4];
        s += digits[data[i] & 15];
    }
    return s;
}

struct State {
    std::vector<vu1::MicroPair> micro;
    std::vector<uint8_t> data;
    vu1::Registers regs;
    int entry = 0;
};

bool parseState(const std::vector<uint8_t>& blob, State& state, std::string& error) {
    if (blob.size() != kStateSize) {
        error = "arquivo de estado com " + std::to_string(blob.size()) + " bytes, esperado " + std::to_string(kStateSize);
        return false;
    }
    if (le32(&blob[0]) != kMagic || le32(&blob[4]) != 1) {
        error = "arquivo de estado com marca ou versao invalida";
        return false;
    }
    state.entry = static_cast<int>(le32(&blob[8]));
    state.regs.top = le32(&blob[12]);
    state.regs.itop = le32(&blob[16]);
    const uint8_t* p = &blob[kHeader];
    state.micro.resize(vu1::kMicroInstructions);
    for (int i = 0; i < vu1::kMicroInstructions; ++i, p += 8) state.micro[i] = {le32(p), le32(p + 4)};
    state.data.assign(p, p + vu1::kDataBytes);
    p += vu1::kDataBytes;
    for (int r = 0; r < 32; ++r)
        for (int c = 0; c < 4; ++c, p += 4) state.regs.vf[r][c] = le32(p);
    for (int r = 0; r < 32; ++r, p += 4) state.regs.vi[r] = le32(p);
    for (int c = 0; c < 4; ++c, p += 4) state.regs.acc[c] = le32(p);
    return true;
}

void printResult(int entry, const vu1::RunResult& r) {
    std::printf("entry %d finished=%d cycles=%lld steps=%lld xgkicks=%zu error=%s\n", entry, r.finished ? 1 : 0,
                static_cast<long long>(r.cycles), static_cast<long long>(r.steps), r.xgkicks.size(), r.error.c_str());
    std::printf("hazards stall=%lld vf=%lld flag=%lld q=%lld vi_branch=%lld\n", static_cast<long long>(r.hazards.stallCycles),
                static_cast<long long>(r.hazards.pendingVfReads), static_cast<long long>(r.hazards.pendingFlagReads),
                static_cast<long long>(r.hazards.pendingQReads),
                static_cast<long long>(r.hazards.viWrittenByPreviousReadByBranch));
    for (const vu1::Xgkick& k : r.xgkicks) {
        std::printf("xgkick pc=%d cycle=%lld address=%d closed=%d qwords=%zu\n", k.pc, static_cast<long long>(k.cycle),
                    k.address, k.closed ? 1 : 0, k.data.size() / 16);
        std::printf("data %s\n", hex(k.data.data(), k.data.size()).c_str());
        std::string written;
        for (uint8_t w : k.written) written += w ? '1' : '0';
        std::printf("written %s\n", written.c_str());
    }
}

void printState(const vu1::Machine& m, const vu1::RunResult& r) {
    std::printf("pcs");
    for (uint16_t pc : r.pcs) std::printf(" %u", pc);
    std::printf("\n");
    for (int i = 0; i < 32; ++i)
        std::printf("vf%d %08x %08x %08x %08x\n", i, m.vf()[i][0], m.vf()[i][1], m.vf()[i][2], m.vf()[i][3]);
    std::printf("vi");
    for (int i = 0; i < 16; ++i) std::printf(" %04x", m.vi()[i]);
    std::printf("\nacc %08x %08x %08x %08x\n", m.acc()[0], m.acc()[1], m.acc()[2], m.acc()[3]);
    std::printf("regs mac=%04x status=%03x clip=%06x q=%08x i=%08x r=%08x\n", m.mac(), m.status(), m.clip(), m.q(), m.i(),
                m.r());
    std::printf("mem %s\n", hex(m.memory(), vu1::kDataBytes).c_str());
}

int runFloats(const char* path, bool nearest) {
    std::vector<uint8_t> blob;
    if (!readFile(path, blob) || blob.size() % 8) {
        std::fprintf(stderr, "erro: nao consegui ler pares de palavras de %s\n", path);
        return 2;
    }
    const vu1::Fpu fpu(nearest);
    static const int shifts[] = {0, 4, 12, 15};
    for (size_t off = 0; off < blob.size(); off += 8) {
        const uint32_t a = le32(&blob[off]), b = le32(&blob[off + 4]);
        const vu1::FloatResult add = fpu.add(a, b), sub = fpu.sub(a, b), mul = fpu.mul(a, b);
        const vu1::DivResult div = fpu.div(a, b), sq = fpu.sqrt(b), rs = fpu.rsqrt(a, b);
        std::printf("%08x %08x add=%08x,%d,%d sub=%08x,%d,%d mul=%08x,%d,%d div=%08x,%x sqrt=%08x,%x rsqrt=%08x,%x", a, b,
                    add.bits, add.over, add.under, sub.bits, sub.over, sub.under, mul.bits, mul.over, mul.under, div.bits,
                    div.status, sq.bits, sq.status, rs.bits, rs.status);
        for (int s : shifts) std::printf(" itof%d=%08x", s, fpu.itof(a, s));
        for (int s : shifts) std::printf(" ftoi%d=%08x", s, vu1::Fpu::ftoi(a, s));
        std::printf("\n");
    }
    return 0;
}

}  // namespace

int main(int argc, char** argv) {
    const char* statePath = nullptr;
    std::string entriesArg;
    long long maxSteps = 30000;
    long repeat = 0;
    bool dumpState = false, floats = false;
    vu1::Options options;
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        if (a == "--entries" && i + 1 < argc) entriesArg = argv[++i];
        else if (a == "--max-steps" && i + 1 < argc) maxSteps = std::atoll(argv[++i]);
        else if (a == "--repeat" && i + 1 < argc) repeat = std::atol(argv[++i]);
        else if (a == "--dump-state") dumpState = true;
        else if (a == "--round-nearest") options.roundNearest = true;
        else if (a == "--fused-madd") options.fusedMadd = true;
        else if (a == "--no-interlock") options.interlock = false;
        else if (a == "--floats") floats = true;
        else if (!a.empty() && a[0] != '-' && !statePath) statePath = argv[i];
        else {
            std::fprintf(stderr, "erro: argumento desconhecido: %s\n", a.c_str());
            return 2;
        }
    }
    if (!statePath) {
        std::fprintf(stderr, "uso: vu1_tool ESTADO.bin [--entries auto|N,N,...] [--max-steps N] [--dump-state] [--repeat N]\n"
                             "     vu1_tool --floats ENTRADA.bin\n");
        return 2;
    }
    if (floats) return runFloats(statePath, options.roundNearest);
    std::vector<uint8_t> blob;
    State state;
    std::string error;
    if (!readFile(statePath, blob)) {
        std::fprintf(stderr, "erro: nao consegui ler %s\n", statePath);
        return 2;
    }
    if (!parseState(blob, state, error)) {
        std::fprintf(stderr, "erro: %s\n", error.c_str());
        return 2;
    }
    const auto decodeStart = std::chrono::steady_clock::now();
    const vu1::Program program(state.micro.data());
    const auto decodeEnd = std::chrono::steady_clock::now();

    std::vector<int> entries;
    if (entriesArg.empty()) {
        entries.push_back(state.entry);
    } else if (entriesArg == "auto") {  // tabela de despacho do bloco B: 40 posicoes de 2 instrucoes cujo inferior e B
        for (int k = 0; k < 40; ++k)
            if (program.lower(2 * k).kind == vu1::LKind::B) entries.push_back(2 * k);
    } else {
        size_t pos = 0;
        while (pos <= entriesArg.size()) {
            const size_t comma = entriesArg.find(',', pos);
            entries.push_back(std::atoi(entriesArg.substr(pos, comma == std::string::npos ? std::string::npos : comma - pos).c_str()));
            if (comma == std::string::npos) break;
            pos = comma + 1;
        }
    }

    for (int entry : entries) {
        vu1::Machine machine(program, state.data.data(), &state.regs, options);
        const vu1::RunResult result = machine.run(entry, maxSteps);
        printResult(entry, result);
        if (dumpState) printState(machine, result);
        if (repeat > 0) {
            const auto start = std::chrono::steady_clock::now();
            size_t sink = 0;
            for (long k = 0; k < repeat; ++k) {
                vu1::Machine again(program, state.data.data(), &state.regs, options);
                sink += again.run(entry, maxSteps).xgkicks.size();
            }
            const double micros =
                std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count() / repeat;
            std::fprintf(stderr, "tempo entrada=%d pares=%lld repeticoes=%ld us_por_execucao=%.2f (%zu)\n", entry,
                         static_cast<long long>(result.steps), repeat, micros, sink);
        }
    }
    if (repeat > 0)
        std::fprintf(stderr, "tempo decodificacao_us=%.2f\n",
                     std::chrono::duration<double, std::micro>(decodeEnd - decodeStart).count());
    return 0;
}
