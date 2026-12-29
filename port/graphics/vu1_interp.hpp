// Interpretador do VU1 (Emotion Engine) para as instrucoes do bloco B. Porta de tools/vu1_interp.py:
// o comportamento tem que ser o mesmo (tests/test_vu1_cpp.py compara os dois).
//
// Regras: documentacao publica do VU (VU User's Manual, ps2tek) e o que o Python documenta; nenhum
// codigo de outros projetos. Resumo (HIPOTESES marcadas no Python):
//  * par superior/inferior por ciclo; FMAC escreve VF/ACC 4 ciclos depois, o inferior 1 ciclo depois;
//    ler VF/ACC com escrita pendente trava (interlock); flags MAC/status/clip em 4 ciclos sem travar;
//    DIV/SQRT em 7 ciclos e RSQRT em 13 (WAITQ trava);
//  * ponto flutuante do VU: sem Inf/NaN, denormal = 0, trunca para zero, estouro = +-0x7FFFFFFF;
//  * XGKICK le o pacote da memoria do VU1 no instante da emissao e o segue ate o EOP;
//  * desvio: alvo = pc + 1 + imm, o slot de atraso executa; desvio ou bit E dentro de slot = erro.
// Instrucao nao suportada (E-unit, R...) vira `error` = "Unsupported: ..." em RunResult.
// Sem dependencias do replay do GS.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace vu1 {

constexpr int kMicroInstructions = 2048;
constexpr int kDataQwords = 1024;
constexpr int kDataBytes = kDataQwords * 16;
constexpr int kFmacLatency = 4;
constexpr int kLoadLatency = 4;  // VF escrito pelo inferior
constexpr int kAccLatency = 1;
constexpr int kLowerLatency = 1;
constexpr uint32_t kMaxFloatFmac = 0x7FFFFFFFu;
constexpr uint32_t kMaxFloatDiv = 0x7F7FFFFFu;
constexpr uint32_t kVfOne = 0x3F800000u;

constexpr uint32_t kUpperI = 0x80000000u;
constexpr uint32_t kUpperE = 0x40000000u;

enum : uint32_t { kStatusZ = 1, kStatusS = 2, kStatusU = 4, kStatusO = 8, kStatusI = 0x10, kStatusD = 0x20 };

// Variantes de arredondamento/interlock medidas contra o PCSX2 (o padrao e o adotado).
struct Options {
    bool roundNearest = false;  // false: trunca para zero (modo "chop")
    bool fusedMadd = false;     // true: MADD/MSUB somam o produto exato e arredondam uma vez
    bool interlock = true;      // false: ler VF/ACC com escrita pendente ve o valor antigo
};

// --- aritmetica de float do VU (bits de entrada e saida) ------------------------------------
struct FloatResult {
    uint32_t bits;
    bool over;
    bool under;
};
struct DivResult {
    uint32_t bits;
    uint32_t status;
};

class Fpu {
public:
    explicit Fpu(bool roundNearest = false) : nearest_(roundNearest) {}
    FloatResult add(uint32_t a, uint32_t b) const;
    FloatResult sub(uint32_t a, uint32_t b) const { return add(a, b ^ 0x80000000u); }
    FloatResult mul(uint32_t a, uint32_t b) const;
    FloatResult fma(uint32_t acc, uint32_t a, uint32_t b, bool subtract) const;
    DivResult div(uint32_t a, uint32_t b) const;
    DivResult sqrt(uint32_t b) const;
    DivResult rsqrt(uint32_t a, uint32_t b) const;
    uint32_t itof(uint32_t value, int shift) const;
    static uint32_t ftoi(uint32_t bits, int shift);
    static int64_t key(uint32_t bits);
    static uint32_t flush(uint32_t bits) { return (bits >> 23) & 255 ? bits : bits & 0x80000000u; }

private:
    bool nearest_;
};

// --- instrucoes decodificadas (espelha tools/vu_isa.py) -------------------------------------------
struct MicroPair {
    uint32_t lower;
    uint32_t upper;
};

enum class UKind : uint8_t { Nop, Unknown, Clip, Abs, Itof, Ftoi, OpMula, OpMsub, Fmac };
enum class Family : uint8_t { Add, Sub, Madd, Msub, Max, Mini, Mul };
enum class Suffix : uint8_t { None, X, Y, Z, W, I, Q };

struct Upper {
    UKind kind = UKind::Nop;
    Family family = Family::Add;
    Suffix suffix = Suffix::None;
    bool toAcc = false;
    uint8_t shift = 0;  // ITOF/FTOI: 0, 4, 12 ou 15
    uint8_t dest = 0;   // bit 3 = x ... bit 0 = w
    uint8_t ft = 0, fs = 0, fd = 0;
};

enum class LKind : uint8_t {
    Nop, Unknown, Other,  // Other: mnemonico valido ainda nao implementado (E-unit, R, MFP...)
    Lq, Sq, Lqi, Lqd, Sqi, Sqd, Ilw, Ilwr, Isw, Iswr, Iaddiu, Isubiu, Iaddi, Iadd, Isub, Iand, Ior,
    Move, Mr32, Mtir, Mfir, Div, Sqrt, Rsqrt, Waitq, Xtop, Xitop, Xgkick,
    Fceq, Fcset, Fcand, Fcor, Fcget, Fseq, Fsset, Fsand, Fsor, Fmeq, Fmand, Fmor,
    B, Bal, Jr, Jalr, Ibeq, Ibne, Ibltz, Ibgtz, Iblez, Ibgez
};

struct Lower {
    LKind kind = LKind::Nop;
    const char* name = "NOP";
    uint8_t dest = 0;
    uint8_t ft = 0, fs = 0, fd = 0;
    int32_t imm = 0;
    uint8_t fsf = 0, ftf = 0;
};

Upper decodeUpper(uint32_t word);
Lower decodeLower(uint32_t word);

// Micromemoria decodificada uma vez e compartilhada entre execucoes.
class Program {
public:
    explicit Program(const MicroPair* micro);  // kMicroInstructions pares
    const MicroPair& raw(int pc) const { return raw_[pc]; }
    const Upper& upper(int pc) const { return upper_[pc]; }
    const Lower& lower(int pc) const { return lower_[pc]; }

private:
    std::vector<MicroPair> raw_;
    std::vector<Upper> upper_;
    std::vector<Lower> lower_;
};

// --- estado e resultados -----------------------------------------------------------------------------------
struct Registers {
    uint32_t vf[32][4] = {};
    uint32_t vi[32] = {};  // 0..15 inteiros; 16 status, 17 MAC, 18 clip, 20 R, 21 I, 22 Q (como o savestate)
    uint32_t acc[4] = {};
    uint32_t top = 0, itop = 0;
};

struct Xgkick {
    int pc = 0;
    int64_t cycle = 0;
    int address = 0;                // quadword no VU1
    std::vector<uint8_t> data;      // pacote GIF ate o EOP (vazio se nao fechou)
    bool closed = false;
    std::vector<uint8_t> written;   // 1 por palavra de 32 bits que o microcodigo escreveu nesta execucao
};

struct Hazards {
    int64_t stallCycles = 0;
    int64_t pendingVfReads = 0;
    int64_t pendingFlagReads = 0;
    int64_t pendingQReads = 0;
    int64_t viWrittenByPreviousReadByBranch = 0;
};

struct RunResult {
    std::vector<Xgkick> xgkicks;
    int64_t cycles = 0;
    int64_t steps = 0;
    Hazards hazards;
    std::vector<uint16_t> pcs;  // pcs executados (pares)
    bool finished = false;      // saiu pelo bit E
    std::string error;          // "" ou "Unsupported: ..." / "StepLimit: ..."
};

class Machine {
public:
    // `data`: kDataBytes bytes. `regs` pode ser nulo (tudo zero).
    Machine(const Program& program, const uint8_t* data, const Registers* regs = nullptr, Options options = {});
    RunResult run(int entryPc, int64_t maxSteps = 200000);

    // Estado depois de run(), para testes e diagnostico.
    const uint8_t* memory() const { return mem_; }
    const uint32_t (*vf() const)[4] { return vf_; }
    const uint32_t* vi() const { return vi_; }
    const uint32_t* acc() const { return acc_; }
    uint32_t mac() const { return mac_; }
    uint32_t status() const { return status_; }
    uint32_t clip() const { return clip_; }
    uint32_t q() const { return q_; }
    uint32_t i() const { return i_; }
    uint32_t r() const { return r_; }
    bool wasWritten(int word) const { return written_[word] != 0; }

private:
    enum class PKind : uint8_t { Vf, Acc, Vi, Flags, Clip, Q };
    struct Pending {
        int64_t due;
        uint64_t seq;
        PKind kind;
        uint8_t reg;
        uint8_t mask;  // bit c = componente c (0 = x)
        uint32_t v[4];
        uint32_t a, b;
    };
    struct Step {
        bool taken = false;
        int target = 0;
    };

    void enqueue(int latency, Pending p);
    void commit();
    void advanceTo(int64_t cycle);
    uint32_t* readVf(int reg, uint32_t dest);  // espera os campos de `dest` (x = 8)
    void trackVf(const Pending& p);
    uint32_t* readAcc();
    void readFlags(uint32_t& mac, uint32_t& status, uint32_t& clip);
    uint32_t readQ();
    uint32_t vi(int reg) const { return reg ? vi_[reg] : 0; }
    void loadQw(int index, uint32_t out[4]) const;
    void storeComp(int index, int comp, uint32_t bits);
    void setVi(int reg, int value, int latency = kLowerLatency);
    void vfWrite(int reg, uint8_t mask, const uint32_t values[4]);
    bool fail(const char* kind, const std::string& message);

    bool step(int pc, Step& out);  // false = erro (error_ preenchido)
    void issueLower(const Lower& low);  // esperas e leituras de VF do inferior, antes do superior
    bool execUpper(const Upper& up, int pc);
    void fmac(const Upper& up);
    void opmul(const Upper& up, bool subtract);
    bool execLower(const Lower& low, uint32_t word, int pc, Step& out);
    void divide(const Lower& low);
    void doXgkick(int address, int pc);
    void flagInstruction(const Lower& low);
    void branchRead(int a, int b);
    void branch(const Lower& low, int pc, Step& out);

    const Program& program_;
    Options options_;
    Fpu fpu_;
    uint8_t mem_[kDataBytes];
    uint32_t vf_[32][4];
    uint32_t acc_[4];
    uint32_t vi_[32];
    uint32_t status_, mac_, clip_, r_, i_, q_, top_, itop_;
    int64_t cycle_ = 0;
    std::vector<Pending> pending_;
    std::vector<Pending> ready_;  // area de trabalho de commit()
    uint64_t seq_ = 0;
    int64_t vfDue_[32][4] = {};
    int upperTarget_ = 0;  // VF escrito pelo superior do par
    int64_t accDue_ = 0, flagDue_ = 0, qDue_ = 0;
    Hazards hazards_;
    std::vector<Xgkick> xgkicks_;
    std::vector<uint8_t> written_;  // por palavra de 32 bits da memoria
    int pc_ = 0;
    uint32_t lowerFs_[4] = {}, lowerFt_[4] = {};  // VF que o inferior do par le (issueLower)
    int64_t lastViCycle_ = -1;
    int lastViReg_ = -1;
    std::string error_;
};

}  // namespace vu1
