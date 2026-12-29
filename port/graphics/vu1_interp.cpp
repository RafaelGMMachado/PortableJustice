// Interpretador do VU1: porta de tools/vu1_interp.py (mesmas regras, mesmos resultados).
#include "vu1_interp.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace vu1 {

// ---------------------------------------------------------------------------------------------
// Inteiro grande de largura fixa (N palavras de 32 bits, sem sinal). So o que a aritmetica do VU
// precisa: o Python usa inteiros sem limite (exatos), aqui os mesmos valores cabem em 512 bits.
// ---------------------------------------------------------------------------------------------
namespace {

template <int N>
struct Big {
    uint32_t w[N];

    Big() { std::memset(w, 0, sizeof w); }
    static Big from(uint64_t v) {
        Big b;
        b.w[0] = static_cast<uint32_t>(v);
        b.w[1] = static_cast<uint32_t>(v >> 32);
        return b;
    }
    bool isZero() const {
        for (int i = 0; i < N; ++i)
            if (w[i]) return false;
        return true;
    }
    int bitLength() const {
        for (int i = N - 1; i >= 0; --i) {
            if (w[i]) {
                int n = 32 * i;
                uint32_t v = w[i];
                while (v) {
                    ++n;
                    v >>= 1;
                }
                return n;
            }
        }
        return 0;
    }
    bool bit(int n) const { return (w[n >> 5] >> (n & 31)) & 1; }
    void setBit(int n) { w[n >> 5] |= 1u << (n & 31); }
    Big shl(int n) const {
        Big r;
        const int limbs = n >> 5, bits = n & 31;
        for (int i = N - 1; i >= limbs; --i) {
            uint32_t v = w[i - limbs] << bits;
            if (bits && i - limbs - 1 >= 0) v |= w[i - limbs - 1] >> (32 - bits);
            r.w[i] = v;
        }
        return r;
    }
    Big shr(int n) const {
        Big r;
        const int limbs = n >> 5, bits = n & 31;
        for (int i = 0; i + limbs < N; ++i) {
            uint32_t v = w[i + limbs] >> bits;
            if (bits && i + limbs + 1 < N) v |= w[i + limbs + 1] << (32 - bits);
            r.w[i] = v;
        }
        return r;
    }
    bool anyBelow(int n) const {  // algum bit em posicao < n
        const int limbs = n >> 5, bits = n & 31;
        for (int i = 0; i < limbs && i < N; ++i)
            if (w[i]) return true;
        return bits && limbs < N && (w[limbs] & ((1u << bits) - 1));
    }
    uint64_t low64() const { return static_cast<uint64_t>(w[0]) | (static_cast<uint64_t>(w[1]) << 32); }
    static int cmp(const Big& a, const Big& b) {
        for (int i = N - 1; i >= 0; --i)
            if (a.w[i] != b.w[i]) return a.w[i] < b.w[i] ? -1 : 1;
        return 0;
    }
    static Big add(const Big& a, const Big& b) {
        Big r;
        uint64_t carry = 0;
        for (int i = 0; i < N; ++i) {
            uint64_t s = static_cast<uint64_t>(a.w[i]) + b.w[i] + carry;
            r.w[i] = static_cast<uint32_t>(s);
            carry = s >> 32;
        }
        return r;
    }
    static Big sub(const Big& a, const Big& b) {  // a >= b
        Big r;
        int64_t borrow = 0;
        for (int i = 0; i < N; ++i) {
            int64_t s = static_cast<int64_t>(a.w[i]) - b.w[i] - borrow;
            borrow = s < 0;
            r.w[i] = static_cast<uint32_t>(s);
        }
        return r;
    }
};

using Wide = Big<16>;   // somas exatas (ate ~500 bits)
using Small = Big<4>;   // raiz quadrada e divisao (ate 128 bits)

struct Unpacked {
    uint32_t sign;
    uint64_t mant;
    int exp;
};

Unpacked unpack(uint32_t bits) {
    const uint32_t exponent = (bits >> 23) & 255;
    if (exponent == 0) return {bits >> 31, 0, 0};  // denormal ou zero: zero
    return {bits >> 31, (bits & 0x7FFFFFu) | 0x800000u, static_cast<int>(exponent) - 150};
}

int bitLength64(uint64_t v) {
    int n = 0;
    while (v) {
        ++n;
        v >>= 1;
    }
    return n;
}

// Arredonda a 24 bits (truncando, ou ao mais proximo com `nearest`).
FloatResult pack64(uint32_t sign, uint64_t mantissa, int exponent, bool nearest) {
    if (mantissa == 0) return {sign << 31, false, false};
    const int length = bitLength64(mantissa);
    if (length > 24) {
        const int shift = length - 24;
        const uint64_t remainder = mantissa & ((1ull << shift) - 1);
        mantissa >>= shift;
        exponent += shift;
        if (nearest) {
            const uint64_t half = 1ull << (shift - 1);
            if (remainder > half || (remainder == half && (mantissa & 1))) {
                mantissa += 1;
                if (mantissa == (1ull << 24)) {
                    mantissa >>= 1;
                    exponent += 1;
                }
            }
        }
    } else {
        mantissa <<= 24 - length;
        exponent -= 24 - length;
    }
    const int biased = exponent + 150;
    if (biased <= 0) return {sign << 31, false, true};
    if (biased > 255) return {(sign << 31) | kMaxFloatFmac, true, false};
    return {(sign << 31) | (static_cast<uint32_t>(biased) << 23) | static_cast<uint32_t>(mantissa & 0x7FFFFF), false, false};
}

// Mantissa grande: reduz a uma janela de 62 bits com o resto "colado" no bit 0 (sticky); o resultado
// de pack64 e o mesmo que o do inteiro exato (truncamento e arredondamento ao mais proximo).
template <int N>
FloatResult packBig(uint32_t sign, const Big<N>& mantissa, int exponent, bool nearest) {
    const int length = mantissa.bitLength();
    if (length <= 62) return pack64(sign, mantissa.low64(), exponent, nearest);
    const int shift = length - 62;
    const uint64_t sticky = mantissa.anyBelow(shift) ? 1 : 0;
    return pack64(sign, mantissa.shr(shift).low64() | sticky, exponent + shift, nearest);
}

// Soma exata de duas parcelas com sinal (magnitude * 2^expoente); expoentes ja alinhados em `e`.
FloatResult addSigned(uint32_t sx, uint64_t mx, int ex, uint32_t sy, uint64_t my, int ey, bool nearest) {
    const int e = std::min(ex, ey);
    const Wide a = Wide::from(mx).shl(ex - e), b = Wide::from(my).shl(ey - e);
    if (sx == sy) return packBig(sx, Wide::add(a, b), e, nearest);
    const int c = Wide::cmp(a, b);
    if (c == 0) return {0, false, false};
    return c > 0 ? packBig(sx, Wide::sub(a, b), e, nearest) : packBig(sy, Wide::sub(b, a), e, nearest);
}

Small isqrt(Small n) {
    Small res, bit;
    bit.setBit(72);  // maior potencia de 4 que cabe (n < 2^74)
    while (!bit.isZero()) {
        const Small t = Small::add(res, bit);
        if (Small::cmp(n, t) >= 0) {
            n = Small::sub(n, t);
            res = Small::add(res.shr(1), bit);
        } else {
            res = res.shr(1);
        }
        bit = bit.shr(2);
    }
    return res;
}

// a / b (b != 0), quociente que cabe em 64 bits.
uint64_t divide(const Small& a, const Small& b) {
    Small rem, quotient;
    for (int i = a.bitLength() - 1; i >= 0; --i) {
        rem = rem.shl(1);
        if (a.bit(i)) rem.w[0] |= 1;
        if (Small::cmp(rem, b) >= 0) {
            rem = Small::sub(rem, b);
            quotient.setBit(i);
        }
    }
    return quotient.low64();
}

}  // namespace

// ---------------------------------------------------------------------------------------------
// Fpu
// ---------------------------------------------------------------------------------------------
FloatResult Fpu::add(uint32_t a, uint32_t b) const {
    const Unpacked x = unpack(a), y = unpack(b);
    if (x.mant == 0 && y.mant == 0) return {(x.sign & y.sign) << 31, false, false};
    if (x.mant == 0) return pack64(y.sign, y.mant, y.exp, nearest_);
    if (y.mant == 0) return pack64(x.sign, x.mant, x.exp, nearest_);
    const int e = std::min(x.exp, y.exp);
    const int dx = x.exp - e, dy = y.exp - e;
    if (dx <= 38 && dy <= 38) {  // cabe em 64 bits com sinal
        const int64_t px = static_cast<int64_t>(x.mant << dx), py = static_cast<int64_t>(y.mant << dy);
        const int64_t total = (x.sign ? -px : px) + (y.sign ? -py : py);
        if (total == 0) return {0, false, false};
        return pack64(total < 0 ? 1 : 0, static_cast<uint64_t>(total < 0 ? -total : total), e, nearest_);
    }
    return addSigned(x.sign, x.mant, x.exp, y.sign, y.mant, y.exp, nearest_);
}

FloatResult Fpu::mul(uint32_t a, uint32_t b) const {
    const Unpacked x = unpack(a), y = unpack(b);
    if (x.mant && y.mant) return pack64(x.sign ^ y.sign, x.mant * y.mant, x.exp + y.exp, nearest_);
    return {(x.sign ^ y.sign) << 31, false, false};
}

FloatResult Fpu::fma(uint32_t acc, uint32_t a, uint32_t b, bool subtract) const {
    const Unpacked c = unpack(acc), x = unpack(a), y = unpack(b);
    const uint32_t sp = x.sign ^ y.sign ^ (subtract ? 1u : 0u);
    const uint64_t mp = x.mant * y.mant;
    const int ep = x.exp + y.exp;
    if (mp == 0) return add(acc, 0);
    if (c.mant == 0) return pack64(sp, mp, ep, nearest_);
    return addSigned(c.sign, c.mant, c.exp, sp, mp, ep, nearest_);
}

DivResult Fpu::div(uint32_t a, uint32_t b) const {
    const Unpacked x = unpack(a), y = unpack(b);
    const uint32_t sign = x.sign ^ y.sign;
    if (y.mant == 0) return {(sign << 31) | kMaxFloatDiv, x.mant == 0 ? kStatusI : kStatusD};
    if (x.mant == 0) return {sign << 31, 0};
    const FloatResult r = pack64(sign, (x.mant << 30) / y.mant, x.exp - y.exp - 30, nearest_);
    return {r.over ? ((r.bits & 0x80000000u) | kMaxFloatDiv) : r.bits, 0};
}

DivResult Fpu::sqrt(uint32_t b) const {
    Unpacked y = unpack(b);
    const uint32_t status = (y.sign && y.mant) ? kStatusI : 0;
    if (y.mant == 0) return {0, status};
    if (y.exp & 1) {
        y.mant <<= 1;
        y.exp -= 1;
    }
    const Small root = isqrt(Small::from(y.mant).shl(48));
    return {pack64(0, root.low64(), (y.exp - 48) / 2, nearest_).bits, status};
}

DivResult Fpu::rsqrt(uint32_t a, uint32_t b) const {
    const Unpacked x = unpack(a);
    Unpacked y = unpack(b);
    if (y.mant == 0) return {(x.sign << 31) | kMaxFloatDiv, x.mant == 0 ? kStatusI : kStatusD};
    const uint32_t status = y.sign ? kStatusI : 0;
    if (x.mant == 0) return {x.sign << 31, status};
    if (y.exp & 1) {
        y.mant <<= 1;
        y.exp -= 1;
    }
    const Small root = isqrt(Small::from(y.mant).shl(48));
    const uint64_t quotient = divide(Small::from(x.mant).shl(54), root);
    const FloatResult r = pack64(x.sign, quotient, x.exp - (y.exp - 48) / 2 - 54, nearest_);
    return {r.over ? ((r.bits & 0x80000000u) | kMaxFloatDiv) : r.bits, status};
}

uint32_t Fpu::itof(uint32_t value, int shift) const {
    const int64_t signedValue = static_cast<int32_t>(value);
    if (signedValue == 0) return 0;
    const uint64_t magnitude = static_cast<uint64_t>(signedValue < 0 ? -signedValue : signedValue);
    return pack64(signedValue < 0 ? 1 : 0, magnitude, -shift, nearest_).bits;
}

uint32_t Fpu::ftoi(uint32_t bits, int shift) {
    const Unpacked x = unpack(bits);
    if (x.mant == 0) return 0;
    const int exponent = x.exp + shift;
    uint64_t value;
    if (exponent >= 8) {
        value = 0x80000000ull;  // a mantissa tem 24 bits com o 1 na frente: ja satura
    } else if (exponent >= 0) {
        value = x.mant << exponent;
    } else {
        value = -exponent >= 32 ? 0 : x.mant >> -exponent;
    }
    if (x.sign) return value >= 0x80000000ull ? 0x80000000u : static_cast<uint32_t>(-static_cast<int64_t>(value));
    return value > 0x7FFFFFFFull ? 0x7FFFFFFFu : static_cast<uint32_t>(value);
}

int64_t Fpu::key(uint32_t bits) {
    const Unpacked x = unpack(bits);
    const int64_t magnitude = x.mant ? (bits & 0x7FFFFFFFu) : 0;
    return x.sign ? -magnitude : magnitude;
}

// ---------------------------------------------------------------------------------------------
// Decodificacao (espelha tools/vu_isa.py)
// ---------------------------------------------------------------------------------------------
namespace {

struct Mnemonic {
    const char* name;
    LKind kind;
};

Lower makeLower(uint32_t word, const Mnemonic& m, int32_t imm) {
    Lower l;
    l.kind = m.kind;
    l.name = m.name;
    l.dest = (word >> 21) & 15;
    l.ft = (word >> 16) & 31;
    l.fs = (word >> 11) & 31;
    l.fd = (word >> 6) & 31;
    l.imm = imm;
    l.fsf = (word >> 21) & 3;
    l.ftf = (word >> 23) & 3;
    return l;
}

int32_t sext(uint32_t value, int bits) {
    return (value & (1u << (bits - 1))) ? static_cast<int32_t>(value) - (1 << bits) : static_cast<int32_t>(value);
}

const Mnemonic kNopLower = {"NOP", LKind::Nop};
const Mnemonic kUnknownLower = {"?", LKind::Unknown};

const Mnemonic* mainLower(uint32_t op7) {
    static const Mnemonic table[] = {
        {"LQ", LKind::Lq}, {"SQ", LKind::Sq}, {"ILW", LKind::Ilw}, {"ISW", LKind::Isw},
        {"IADDIU", LKind::Iaddiu}, {"ISUBIU", LKind::Isubiu}, {"FCEQ", LKind::Fceq}, {"FCSET", LKind::Fcset},
        {"FCAND", LKind::Fcand}, {"FCOR", LKind::Fcor}, {"FSEQ", LKind::Fseq}, {"FSSET", LKind::Fsset},
        {"FSAND", LKind::Fsand}, {"FSOR", LKind::Fsor}, {"FMEQ", LKind::Fmeq}, {"FMAND", LKind::Fmand},
        {"FMOR", LKind::Fmor}, {"FCGET", LKind::Fcget}, {"B", LKind::B}, {"BAL", LKind::Bal},
        {"JR", LKind::Jr}, {"JALR", LKind::Jalr}, {"IBEQ", LKind::Ibeq}, {"IBNE", LKind::Ibne},
        {"IBLTZ", LKind::Ibltz}, {"IBGTZ", LKind::Ibgtz}, {"IBLEZ", LKind::Iblez}, {"IBGEZ", LKind::Ibgez}};
    switch (op7) {
        case 0x00: return &table[0];  case 0x01: return &table[1];  case 0x04: return &table[2];
        case 0x05: return &table[3];  case 0x08: return &table[4];  case 0x09: return &table[5];
        case 0x10: return &table[6];  case 0x11: return &table[7];  case 0x12: return &table[8];
        case 0x13: return &table[9];  case 0x14: return &table[10]; case 0x15: return &table[11];
        case 0x16: return &table[12]; case 0x17: return &table[13]; case 0x18: return &table[14];
        case 0x1A: return &table[15]; case 0x1B: return &table[16]; case 0x1C: return &table[17];
        case 0x20: return &table[18]; case 0x21: return &table[19]; case 0x24: return &table[20];
        case 0x25: return &table[21]; case 0x28: return &table[22]; case 0x29: return &table[23];
        case 0x2C: return &table[24]; case 0x2D: return &table[25]; case 0x2E: return &table[26];
        case 0x2F: return &table[27];
        default: return nullptr;
    }
}

const Mnemonic* specialLower(uint32_t index, uint32_t column) {
    static const Mnemonic move[] = {{"MOVE", LKind::Move}, {"MR32", LKind::Mr32}};
    static const Mnemonic memq[] = {{"LQI", LKind::Lqi}, {"SQI", LKind::Sqi}, {"LQD", LKind::Lqd}, {"SQD", LKind::Sqd}};
    static const Mnemonic divs[] = {{"DIV", LKind::Div}, {"SQRT", LKind::Sqrt}, {"RSQRT", LKind::Rsqrt}, {"WAITQ", LKind::Waitq}};
    static const Mnemonic ints[] = {{"MTIR", LKind::Mtir}, {"MFIR", LKind::Mfir}, {"ILWR", LKind::Ilwr}, {"ISWR", LKind::Iswr}};
    static const Mnemonic rnd[] = {{"RNEXT", LKind::Other}, {"RGET", LKind::Other}, {"RINIT", LKind::Other}, {"RXOR", LKind::Other}};
    static const Mnemonic mfp = {"MFP", LKind::Other};
    static const Mnemonic xtop = {"XTOP", LKind::Xtop}, xitop = {"XITOP", LKind::Xitop};
    static const Mnemonic xgkick = {"XGKICK", LKind::Xgkick};
    static const Mnemonic e1c[] = {{"ESADD", LKind::Other}, {"ERSADD", LKind::Other}, {"ELENG", LKind::Other}, {"ERLENG", LKind::Other}};
    static const Mnemonic e1d[] = {{"EATANxy", LKind::Other}, {"EATANxz", LKind::Other}, {"ESUM", LKind::Other}};
    static const Mnemonic e1e[] = {{"ESQRT", LKind::Other}, {"ERSQRT", LKind::Other}, {"ERCPR", LKind::Other}, {"WAITP", LKind::Other}};
    static const Mnemonic e1f[] = {{"ESIN", LKind::Other}, {"EATAN", LKind::Other}, {"EEXP", LKind::Other}};
    switch (index) {
        case 0x0C: return column < 2 ? &move[column] : nullptr;
        case 0x0D: return &memq[column];
        case 0x0E: return &divs[column];
        case 0x0F: return &ints[column];
        case 0x10: return &rnd[column];
        case 0x19: return column == 0 ? &mfp : nullptr;
        case 0x1A: return column == 0 ? &xtop : column == 1 ? &xitop : nullptr;
        case 0x1B: return column == 0 ? &xgkick : nullptr;
        case 0x1C: return &e1c[column];
        case 0x1D: return column < 3 ? &e1d[column] : nullptr;
        case 0x1E: return &e1e[column];
        case 0x1F: return column < 3 ? &e1f[column] : nullptr;
        default: return nullptr;
    }
}

}  // namespace

Upper decodeUpper(uint32_t word) {
    Upper u;
    const uint32_t op6 = word & 0x3F;
    u.dest = (word >> 21) & 15;
    u.ft = (word >> 16) & 31;
    u.fs = (word >> 11) & 31;
    u.fd = (word >> 6) & 31;
    u.kind = UKind::Fmac;
    static const Family families[] = {Family::Add, Family::Sub, Family::Madd, Family::Msub, Family::Max, Family::Mini, Family::Mul};
    static const Suffix bc[] = {Suffix::X, Suffix::Y, Suffix::Z, Suffix::W};
    if (op6 < 0x1C) {
        u.family = families[op6 >> 2];
        u.suffix = bc[op6 & 3];
        return u;
    }
    if (op6 < 0x30) {
        struct Entry {
            Family family;
            Suffix suffix;
        };
        static const Entry table[] = {
            {Family::Mul, Suffix::Q},  {Family::Max, Suffix::I},  {Family::Mul, Suffix::I},  {Family::Mini, Suffix::I},
            {Family::Add, Suffix::Q},  {Family::Madd, Suffix::Q}, {Family::Add, Suffix::I},  {Family::Madd, Suffix::I},
            {Family::Sub, Suffix::Q},  {Family::Msub, Suffix::Q}, {Family::Sub, Suffix::I},  {Family::Msub, Suffix::I},
            {Family::Add, Suffix::None}, {Family::Madd, Suffix::None}, {Family::Mul, Suffix::None}, {Family::Max, Suffix::None},
            {Family::Sub, Suffix::None}, {Family::Msub, Suffix::None}, {Family::Add, Suffix::None}, {Family::Mini, Suffix::None}};
        if (op6 == 0x2E) {
            u.kind = UKind::OpMsub;
            return u;
        }
        const Entry& e = table[op6 - 0x1C];
        u.family = e.family;
        u.suffix = e.suffix;
        return u;
    }
    u.kind = UKind::Unknown;
    if (op6 < 0x3C) return u;
    const uint32_t row = u.fd, col = op6 & 3;
    u.toAcc = true;
    u.kind = UKind::Fmac;
    switch (row) {
        case 0x0: case 0x1: case 0x2: case 0x3: case 0x6: {
            static const Family f[] = {Family::Add, Family::Sub, Family::Madd, Family::Msub, Family::Add, Family::Add, Family::Mul};
            u.family = f[row];
            u.suffix = bc[col];
            return u;
        }
        case 0x4: case 0x5:
            u.toAcc = false;
            u.kind = row == 4 ? UKind::Itof : UKind::Ftoi;
            u.shift = col == 0 ? 0 : col == 1 ? 4 : col == 2 ? 12 : 15;
            return u;
        case 0x7:
            if (col == 0) { u.family = Family::Mul; u.suffix = Suffix::Q; return u; }
            if (col == 2) { u.family = Family::Mul; u.suffix = Suffix::I; return u; }
            u.toAcc = false;
            u.kind = col == 1 ? UKind::Abs : UKind::Clip;
            return u;
        case 0x8: {
            static const Family f[] = {Family::Add, Family::Madd, Family::Add, Family::Madd};
            u.family = f[col];
            u.suffix = col < 2 ? Suffix::Q : Suffix::I;
            return u;
        }
        case 0x9: {
            static const Family f[] = {Family::Sub, Family::Msub, Family::Sub, Family::Msub};
            u.family = f[col];
            u.suffix = col < 2 ? Suffix::Q : Suffix::I;
            return u;
        }
        case 0xA:
            if (col == 3) { u.toAcc = false; u.kind = UKind::Unknown; return u; }
            u.family = col == 0 ? Family::Add : col == 1 ? Family::Madd : Family::Mul;
            return u;
        case 0xB:
            if (col == 3) { u.toAcc = false; u.kind = UKind::Nop; return u; }
            if (col == 2) { u.kind = UKind::OpMula; return u; }
            u.family = col == 0 ? Family::Sub : Family::Msub;
            return u;
        default:
            u.toAcc = false;
            u.kind = UKind::Unknown;
            return u;
    }
}

Lower decodeLower(uint32_t word) {
    const uint32_t op7 = word >> 25;
    int32_t imm = 0;
    const Mnemonic* m = nullptr;
    if (op7 == 0x40) {
        const uint32_t op6 = word & 0x3F;
        const uint32_t fd = (word >> 6) & 31;
        switch (op6) {
            case 0x30: { static const Mnemonic x = {"IADD", LKind::Iadd}; m = &x; break; }
            case 0x31: { static const Mnemonic x = {"ISUB", LKind::Isub}; m = &x; break; }
            case 0x32: { static const Mnemonic x = {"IADDI", LKind::Iaddi}; m = &x; imm = sext(fd, 5); break; }
            case 0x34: { static const Mnemonic x = {"IAND", LKind::Iand}; m = &x; break; }
            case 0x35: { static const Mnemonic x = {"IOR", LKind::Ior}; m = &x; break; }
            default:
                if (op6 >= 0x3C) m = specialLower(fd, op6 & 3);
                if (m && m->kind == LKind::Move && ((word >> 21) & 15) == 0) m = &kNopLower;  // o NOP do montador
                break;
        }
    } else {
        m = mainLower(op7);
        if (m) {
            switch (m->kind) {
                case LKind::Lq: case LKind::Sq: case LKind::Ilw: case LKind::Isw:
                    imm = sext(word & 0x7FF, 11);
                    break;
                case LKind::Iaddiu: case LKind::Isubiu:
                    imm = static_cast<int32_t>(((word >> 10) & 0x7800) | (word & 0x7FF));
                    break;
                case LKind::Fceq: case LKind::Fcset: case LKind::Fcand: case LKind::Fcor:
                    imm = static_cast<int32_t>(word & 0xFFFFFF);
                    break;
                case LKind::Fseq: case LKind::Fsset: case LKind::Fsand: case LKind::Fsor:
                    imm = static_cast<int32_t>(((word >> 10) & 0x800) | (word & 0x7FF));
                    break;
                case LKind::B: case LKind::Bal: case LKind::Ibeq: case LKind::Ibne: case LKind::Ibltz:
                case LKind::Ibgtz: case LKind::Iblez: case LKind::Ibgez:
                    imm = sext(word & 0x7FF, 11);
                    break;
                default: break;
            }
        }
    }
    return makeLower(word, m ? *m : kUnknownLower, imm);
}

Program::Program(const MicroPair* micro)
    : raw_(micro, micro + kMicroInstructions), upper_(kMicroInstructions), lower_(kMicroInstructions) {
    for (int pc = 0; pc < kMicroInstructions; ++pc) {
        upper_[pc] = decodeUpper(micro[pc].upper);
        lower_[pc] = decodeLower(micro[pc].lower);
    }
}

// ---------------------------------------------------------------------------------------------
// Maquina
// ---------------------------------------------------------------------------------------------
Machine::Machine(const Program& program, const uint8_t* data, const Registers* regs, Options options)
    : program_(program), options_(options), fpu_(options.roundNearest) {
    std::memcpy(mem_, data, kDataBytes);
    std::memset(vf_, 0, sizeof vf_);
    std::memset(acc_, 0, sizeof acc_);
    std::memset(vi_, 0, sizeof vi_);  // so 0..15 existem no hardware; 16..31 ficam zerados (indice nunca fora)
    status_ = mac_ = clip_ = r_ = i_ = q_ = top_ = itop_ = 0;
    if (regs) {
        std::memcpy(vf_, regs->vf, sizeof vf_);
        std::memcpy(acc_, regs->acc, sizeof acc_);
        for (int k = 0; k < 16; ++k) vi_[k] = regs->vi[k] & 0xFFFF;
        status_ = regs->vi[16] & 0xFFF;
        mac_ = regs->vi[17] & 0xFFFF;
        clip_ = regs->vi[18] & 0xFFFFFF;
        r_ = regs->vi[20];
        i_ = regs->vi[21];
        q_ = regs->vi[22];
        top_ = regs->top & 0x3FF;
        itop_ = regs->itop & 0x3FF;
    }
    vf_[0][0] = vf_[0][1] = vf_[0][2] = 0;
    vf_[0][3] = kVfOne;
    vi_[0] = 0;
    written_.assign(kDataBytes / 4, 0);
}

bool Machine::fail(const char* kind, const std::string& message) {
    error_ = std::string(kind) + ": " + message;
    return false;
}

void Machine::enqueue(int latency, Pending p) {
    p.due = cycle_ + latency;
    p.seq = ++seq_;
    pending_.push_back(p);
    switch (p.kind) {
        case PKind::Vf: trackVf(p); break;
        case PKind::Acc: accDue_ = std::max(accDue_, p.due); break;
        case PKind::Flags: case PKind::Clip: flagDue_ = std::max(flagDue_, p.due); break;
        case PKind::Q: qDue_ = std::max(qDue_, p.due); break;
        case PKind::Vi: break;
    }
}

void Machine::commit() {
    if (pending_.empty()) return;
    ready_.clear();
    size_t kept = 0;
    for (size_t k = 0; k < pending_.size(); ++k) {
        if (pending_[k].due <= cycle_) ready_.push_back(pending_[k]);
        else pending_[kept++] = pending_[k];
    }
    if (ready_.empty()) return;
    pending_.resize(kept);
    std::stable_sort(ready_.begin(), ready_.end(),
                     [](const Pending& a, const Pending& b) { return a.due != b.due ? a.due < b.due : a.seq < b.seq; });
    for (const Pending& p : ready_) {
        switch (p.kind) {
            case PKind::Vf:
                if (p.reg)
                    for (int c = 0; c < 4; ++c)
                        if (p.mask & (1 << c)) vf_[p.reg][c] = p.v[c];
                break;
            case PKind::Acc:
                for (int c = 0; c < 4; ++c)
                    if (p.mask & (1 << c)) acc_[c] = p.v[c];
                break;
            case PKind::Vi:
                if (p.reg) vi_[p.reg] = p.a & 0xFFFF;
                break;
            case PKind::Flags:
                mac_ = p.a;
                status_ = (status_ & ~0xFu) | p.b | (p.b << 6);
                break;
            case PKind::Clip:
                clip_ = ((clip_ << 6) | p.a) & 0xFFFFFF;
                break;
            case PKind::Q:
                q_ = p.a;
                status_ = ((status_ & ~0x30u) | p.b) | ((p.b >> 4) << 10);
                break;
        }
    }
    std::memset(vfDue_, 0, sizeof vfDue_);
    accDue_ = flagDue_ = qDue_ = 0;
    for (const Pending& p : pending_) {
        switch (p.kind) {
            case PKind::Vf: trackVf(p); break;
            case PKind::Acc: accDue_ = std::max(accDue_, p.due); break;
            case PKind::Flags: case PKind::Clip: flagDue_ = std::max(flagDue_, p.due); break;
            case PKind::Q: qDue_ = std::max(qDue_, p.due); break;
            case PKind::Vi: break;
        }
    }
}

void Machine::trackVf(const Pending& p) {
    if (!p.reg) return;
    for (int c = 0; c < 4; ++c)
        if (p.mask & (1 << c)) vfDue_[p.reg][c] = std::max(vfDue_[p.reg][c], p.due);
}

void Machine::advanceTo(int64_t cycle) {
    if (cycle > cycle_) {
        hazards_.stallCycles += cycle - cycle_;
        cycle_ = cycle;
    }
    commit();
}

uint32_t* Machine::readVf(int reg, uint32_t dest) {
    int64_t due = 0;
    for (int c = 0; c < 4; ++c)
        if (dest & (8u >> c)) due = std::max(due, vfDue_[reg][c]);
    if (due > cycle_) {
        if (!options_.interlock) {
            hazards_.pendingVfReads += 1;
            return vf_[reg];
        }
        advanceTo(due);
    }
    return vf_[reg];
}

uint32_t* Machine::readAcc() {
    if (accDue_ > cycle_) {
        if (!options_.interlock) {
            hazards_.pendingVfReads += 1;
            return acc_;
        }
        advanceTo(accDue_);
    }
    return acc_;
}

void Machine::readFlags(uint32_t& mac, uint32_t& status, uint32_t& clip) {
    if (flagDue_ > cycle_) hazards_.pendingFlagReads += 1;
    mac = mac_;
    status = status_;
    clip = clip_;
}

uint32_t Machine::readQ() {
    if (qDue_ > cycle_) hazards_.pendingQReads += 1;
    return q_;
}

void Machine::loadQw(int index, uint32_t out[4]) const {
    std::memcpy(out, mem_ + (index & 0x3FF) * 16, 16);
}

void Machine::storeComp(int index, int comp, uint32_t bits) {
    const int offset = (index & 0x3FF) * 16 + 4 * comp;
    written_[offset >> 2] = 1;
    std::memcpy(mem_ + offset, &bits, 4);
}

void Machine::setVi(int reg, int value, int latency) {
    if (!reg) return;
    Pending p{};
    p.kind = PKind::Vi;
    p.reg = static_cast<uint8_t>(reg);
    p.a = static_cast<uint32_t>(value) & 0xFFFF;
    enqueue(latency, p);
    lastViCycle_ = cycle_;
    lastViReg_ = reg;
}

void Machine::vfWrite(int reg, uint8_t mask, const uint32_t values[4]) {
    if (reg == upperTarget_) return;  // os dois lados do par no mesmo registrador: vale o superior
    Pending p{};
    p.kind = PKind::Vf;
    p.reg = static_cast<uint8_t>(reg);
    p.mask = mask;
    std::memcpy(p.v, values, 16);
    enqueue(kLoadLatency, p);
}

// --- execucao ---------------------------------------------------------------------------------
RunResult Machine::run(int entryPc, int64_t maxSteps) {
    int pc = entryPc & 0x7FF;
    int64_t steps = 0;
    RunResult result;
    bool hasJump = false;
    int jump = 0;
    bool endNext = false;
    bool finished = false;
    error_.clear();
    while (true) {
        if (steps >= maxSteps) {
            fail("StepLimit", "limite de " + std::to_string(maxSteps) + " pares sem E");
            break;
        }
        steps += 1;
        commit();
        result.pcs.push_back(static_cast<uint16_t>(pc));
        const bool inSlot = hasJump || endNext;
        Step taken;
        if (!step(pc, taken)) break;
        const bool hasE = (program_.raw(pc).upper & kUpperE) != 0;
        if (inSlot && (taken.taken || hasE)) {
            fail("Unsupported", "desvio ou bit E dentro de slot de atraso (pc " + std::to_string(pc) + ")");
            break;
        }
        if (taken.taken && hasE) {
            fail("Unsupported", "desvio no mesmo par do bit E (pc " + std::to_string(pc) + ")");
            break;
        }
        cycle_ += 1;
        if (inSlot) {
            if (endNext) {
                finished = true;
                break;
            }
            pc = jump;
            hasJump = false;
            continue;
        }
        if (taken.taken) {
            jump = taken.target & 0x7FF;
            hasJump = true;
        } else if (hasE) {
            endNext = true;
        }
        pc = (pc + 1) & 0x7FF;
    }
    if (finished) {  // esvazia o pipeline
        int64_t last = cycle_;
        for (const Pending& p : pending_) last = std::max(last, p.due);
        advanceTo(last);
    }
    result.xgkicks = std::move(xgkicks_);
    xgkicks_.clear();
    result.cycles = cycle_;
    result.steps = steps;
    result.hazards = hazards_;
    result.finished = finished;
    result.error = error_;
    return result;
}

bool Machine::step(int pc, Step& out) {
    out = Step();
    const Upper& up = program_.upper(pc);
    const uint32_t lowerWord = program_.raw(pc).lower;
    const bool lowerIsConstant = (program_.raw(pc).upper & kUpperI) != 0;
    pc_ = pc;
    if (!lowerIsConstant) issueLower(program_.lower(pc));
    if (!execUpper(up, pc)) return false;
    if (!lowerIsConstant) return execLower(program_.lower(pc), lowerWord, pc, out);
    i_ = lowerWord;  // vale a partir do par seguinte: o microcodigo do jogo encadeia constantes contando com isso
    return true;
}

// As duas metades do par saem juntas: o que o inferior espera (VF pendente, unidade de divisao, WAITQ) trava tambem o
// superior, e o inferior le os VF de antes do par.
void Machine::issueLower(const Lower& low) {
    switch (low.kind) {
        case LKind::Sq: case LKind::Sqi: case LKind::Sqd: case LKind::Move:
            std::memcpy(lowerFs_, readVf(low.fs, low.dest), 16);
            break;
        case LKind::Mr32:
            std::memcpy(lowerFs_, readVf(low.fs, low.dest >> 1 | (low.dest & 1) << 3), 16);
            break;
        case LKind::Mtir:
            std::memcpy(lowerFs_, readVf(low.fs, 8u >> low.fsf), 16);
            break;
        case LKind::Div: case LKind::Sqrt: case LKind::Rsqrt:
            readVf(low.ft, 8u >> low.ftf);
            if (low.kind != LKind::Sqrt) readVf(low.fs, 8u >> low.fsf);
            std::memcpy(lowerFs_, vf_[low.fs], 16);
            std::memcpy(lowerFt_, vf_[low.ft], 16);
            if (qDue_ > cycle_) advanceTo(qDue_);
            break;
        case LKind::Waitq:
            if (qDue_ > cycle_) advanceTo(qDue_);
            break;
        default: break;
    }
}

bool Machine::execUpper(const Upper& up, int pc) {
    upperTarget_ = up.kind == UKind::Abs || up.kind == UKind::Itof || up.kind == UKind::Ftoi ? up.ft
                 : up.kind == UKind::OpMsub || (up.kind == UKind::Fmac && !up.toAcc)         ? up.fd
                                                                                             : 0;
    switch (up.kind) {
        case UKind::Nop:
            return true;
        case UKind::Unknown:
            return fail("Unsupported", "superior desconhecido no pc " + std::to_string(pc));
        case UKind::Clip: {
            readVf(up.ft, 1);
            const uint32_t* fs = readVf(up.fs, 14);
            const uint32_t wv = vf_[up.ft][3];
            const Unpacked limit = unpack(wv);
            const int64_t magnitude = limit.mant ? (wv & 0x7FFFFFFFu) : 0;
            uint32_t bits = 0;
            for (int k = 0; k < 3; ++k) {
                const int64_t key = Fpu::key(fs[k]);
                if (key > magnitude) bits |= 1u << (2 * k);
                if (key < -magnitude) bits |= 2u << (2 * k);
            }
            Pending p{};
            p.kind = PKind::Clip;
            p.a = bits;
            enqueue(kFmacLatency, p);
            return true;
        }
        case UKind::Abs: case UKind::Itof: case UKind::Ftoi: {
            const uint32_t* fs = readVf(up.fs, up.dest);
            Pending p{};
            p.kind = PKind::Vf;
            p.reg = up.ft;
            for (int c = 0; c < 4; ++c) {
                if (!(up.dest & (8 >> c))) continue;
                p.mask |= 1 << c;
                if (up.kind == UKind::Abs) p.v[c] = fs[c] & 0x7FFFFFFFu;
                else if (up.kind == UKind::Itof) p.v[c] = fpu_.itof(fs[c], up.shift);
                else p.v[c] = Fpu::ftoi(fs[c], up.shift);
            }
            enqueue(kFmacLatency, p);
            return true;
        }
        case UKind::OpMula: opmul(up, false); return true;
        case UKind::OpMsub: opmul(up, true); return true;
        case UKind::Fmac: fmac(up); return true;
    }
    return true;
}

void Machine::fmac(const Upper& up) {
    uint32_t fs[4], ft[4], acc[4] = {0, 0, 0, 0};
    switch (up.suffix) {
        case Suffix::X: case Suffix::Y: case Suffix::Z: case Suffix::W: {
            const int c = static_cast<int>(up.suffix) - static_cast<int>(Suffix::X);
            const uint32_t v = readVf(up.ft, 8u >> c)[c];
            ft[0] = ft[1] = ft[2] = ft[3] = v;
            break;
        }
        case Suffix::I: ft[0] = ft[1] = ft[2] = ft[3] = i_; break;
        case Suffix::Q: { const uint32_t v = readQ(); ft[0] = ft[1] = ft[2] = ft[3] = v; break; }
        case Suffix::None: std::memcpy(ft, readVf(up.ft, up.dest), 16); break;
    }
    std::memcpy(fs, readVf(up.fs, up.dest), 16);
    const bool usesAcc = up.family == Family::Madd || up.family == Family::Msub;
    if (usesAcc) std::memcpy(acc, readAcc(), 16);
    const bool writesFlags = up.family != Family::Max && up.family != Family::Mini;
    uint32_t macZ = 0, macS = 0, macU = 0, macO = 0;
    Pending p{};
    p.kind = up.toAcc ? PKind::Acc : PKind::Vf;
    p.reg = up.fd;
    for (int c = 0; c < 4; ++c) {
        const uint32_t bit = 8u >> c;
        if (!(up.dest & bit)) continue;
        const uint32_t a = fs[c], b = ft[c];
        FloatResult r{0, false, false};
        uint32_t value = 0;
        switch (up.family) {
            case Family::Add: r = fpu_.add(a, b); value = r.bits; break;
            case Family::Sub: r = fpu_.sub(a, b); value = r.bits; break;
            case Family::Mul: r = fpu_.mul(a, b); value = r.bits; break;
            case Family::Madd: case Family::Msub: {
                const bool sub = up.family == Family::Msub;
                if (options_.fusedMadd) {
                    r = fpu_.fma(acc[c], a, b, sub);
                } else {
                    const FloatResult prod = fpu_.mul(a, b);
                    r = sub ? fpu_.sub(acc[c], prod.bits) : fpu_.add(acc[c], prod.bits);
                    r.over = r.over || prod.over;
                    r.under = r.under || prod.under;
                }
                value = r.bits;
                break;
            }
            case Family::Max: value = Fpu::flush(Fpu::key(a) >= Fpu::key(b) ? a : b); break;
            case Family::Mini: value = Fpu::flush(Fpu::key(a) <= Fpu::key(b) ? a : b); break;
        }
        p.mask |= 1 << c;
        p.v[c] = value;
        if ((value & 0x7FFFFFFFu) == 0) macZ |= bit;
        if (value >> 31) macS |= bit;
        if (r.under) macU |= bit;
        if (r.over) macO |= bit;
    }
    enqueue(up.toAcc ? kAccLatency : kFmacLatency, p);
    if (writesFlags) {
        Pending f{};
        f.kind = PKind::Flags;
        f.a = macZ | (macS << 4) | (macU << 8) | (macO << 12);
        f.b = (macZ ? kStatusZ : 0) | (macS ? kStatusS : 0) | (macU ? kStatusU : 0) | (macO ? kStatusO : 0);
        enqueue(kFmacLatency, f);
    }
}

void Machine::opmul(const Upper& up, bool subtract) {
    uint32_t fs[4], ft[4], acc[4] = {0, 0, 0, 0};
    std::memcpy(fs, readVf(up.fs, 14), 16);
    std::memcpy(ft, readVf(up.ft, 14), 16);
    if (subtract) std::memcpy(acc, readAcc(), 16);
    static const int pairs[3][2] = {{1, 2}, {2, 0}, {0, 1}};
    Pending p{};
    p.kind = subtract ? PKind::Vf : PKind::Acc;
    p.reg = up.fd;
    uint32_t macZ = 0, macS = 0;
    for (int c = 0; c < 3; ++c) {
        const uint32_t prod = fpu_.mul(fs[pairs[c][0]], ft[pairs[c][1]]).bits;
        const uint32_t value = subtract ? fpu_.sub(acc[c], prod).bits : prod;
        p.mask |= 1 << c;
        p.v[c] = value;
        if ((value & 0x7FFFFFFFu) == 0) macZ |= 8u >> c;
        if (value >> 31) macS |= 8u >> c;
    }
    enqueue(subtract ? kFmacLatency : kAccLatency, p);
    Pending f{};
    f.kind = PKind::Flags;
    f.a = macZ | (macS << 4);
    f.b = (macZ ? kStatusZ : 0) | (macS ? kStatusS : 0);
    enqueue(kFmacLatency, f);
}

void Machine::branchRead(int a, int b) {
    if (lastViReg_ > 0 && (lastViReg_ == a || lastViReg_ == b) && lastViCycle_ == cycle_ - 1)
        hazards_.viWrittenByPreviousReadByBranch += 1;
}

bool Machine::execLower(const Lower& low, uint32_t word, int pc, Step& out) {
    const int it = low.ft, is = low.fs, id = low.fd;
    uint8_t mask = 0;
    for (int c = 0; c < 4; ++c)
        if (low.dest & (8 >> c)) mask |= 1 << c;
    uint32_t row[4];
    switch (low.kind) {
        case LKind::Nop:
            return true;
        case LKind::Unknown:
            {
                char text[64];
                std::snprintf(text, sizeof text, "inferior desconhecido 0x%08X no pc %d", word, pc);
                return fail("Unsupported", text);
            }
        case LKind::Other:
            return fail("Unsupported", std::string("inferior nao implementado: ") + low.name + " (pc " + std::to_string(pc) + ")");
        case LKind::Lq:
            loadQw(static_cast<int>(vi(is)) + low.imm, row);
            vfWrite(it, mask, row);
            return true;
        case LKind::Sq: {
            const uint32_t* src = lowerFs_;
            const int target = static_cast<int>(vi(it)) + low.imm;
            for (int c = 0; c < 4; ++c)
                if (mask & (1 << c)) storeComp(target, c, src[c]);
            return true;
        }
        case LKind::Lqi: case LKind::Lqd: {
            const int address = static_cast<int>(vi(is)) - (low.kind == LKind::Lqd ? 1 : 0);
            loadQw(address, row);
            vfWrite(it, mask, row);
            setVi(is, address + (low.kind == LKind::Lqi ? 1 : 0));
            return true;
        }
        case LKind::Sqi: case LKind::Sqd: {
            const uint32_t* src = lowerFs_;
            const int address = static_cast<int>(vi(it)) - (low.kind == LKind::Sqd ? 1 : 0);
            for (int c = 0; c < 4; ++c)
                if (mask & (1 << c)) storeComp(address, c, src[c]);
            setVi(it, address + (low.kind == LKind::Sqi ? 1 : 0));
            return true;
        }
        case LKind::Ilw: case LKind::Ilwr: {
            const int address = static_cast<int>(vi(is)) + (low.kind == LKind::Ilw ? low.imm : 0);
            loadQw(address, row);
            for (int c = 0; c < 4; ++c) {
                if (mask & (1 << c)) {
                    setVi(it, static_cast<int>(row[c] & 0xFFFF));
                    break;
                }
            }
            return true;
        }
        case LKind::Isw: case LKind::Iswr: {
            const int address = static_cast<int>(vi(is)) + (low.kind == LKind::Isw ? low.imm : 0);
            for (int c = 0; c < 4; ++c)
                if (mask & (1 << c)) storeComp(address, c, vi(it));
            return true;
        }
        case LKind::Iaddiu: setVi(it, static_cast<int>(vi(is)) + low.imm); return true;
        case LKind::Isubiu: setVi(it, static_cast<int>(vi(is)) - low.imm); return true;
        case LKind::Iaddi: setVi(it, static_cast<int>(vi(is)) + low.imm); return true;
        case LKind::Iadd: setVi(id, static_cast<int>(vi(is) + vi(it))); return true;
        case LKind::Isub: setVi(id, static_cast<int>(vi(is)) - static_cast<int>(vi(it))); return true;
        case LKind::Iand: setVi(id, static_cast<int>(vi(is) & vi(it))); return true;
        case LKind::Ior: setVi(id, static_cast<int>(vi(is) | vi(it))); return true;
        case LKind::Move: {
            const uint32_t* src = lowerFs_;
            std::memcpy(row, src, 16);
            vfWrite(it, mask, row);
            return true;
        }
        case LKind::Mr32: {
            const uint32_t* src = lowerFs_;
            for (int c = 0; c < 4; ++c) row[c] = src[(c + 1) & 3];
            vfWrite(it, mask, row);
            return true;
        }
        case LKind::Mtir:
            setVi(it, static_cast<int>(lowerFs_[low.fsf]));
            return true;
        case LKind::Mfir: {
            const uint32_t v = vi(is);
            const uint32_t extended = (v & 0x8000) ? v - 0x10000u : v;
            row[0] = row[1] = row[2] = row[3] = extended;
            vfWrite(it, mask, row);
            return true;
        }
        case LKind::Div: case LKind::Sqrt: case LKind::Rsqrt:
            divide(low);
            return true;
        case LKind::Waitq: return true;  // a espera ja aconteceu em issueLower
        case LKind::Xtop: setVi(it, static_cast<int>(top_)); return true;
        case LKind::Xitop: setVi(it, static_cast<int>(itop_)); return true;
        case LKind::Xgkick:
            doXgkick(static_cast<int>(vi(is)), pc);
            return true;
        case LKind::Fceq: case LKind::Fcset: case LKind::Fcand: case LKind::Fcor: case LKind::Fcget:
        case LKind::Fseq: case LKind::Fsset: case LKind::Fsand: case LKind::Fsor:
        case LKind::Fmeq: case LKind::Fmand: case LKind::Fmor:
            flagInstruction(low);
            return true;
        case LKind::B: case LKind::Bal: case LKind::Jr: case LKind::Jalr: case LKind::Ibeq: case LKind::Ibne:
        case LKind::Ibltz: case LKind::Ibgtz: case LKind::Iblez: case LKind::Ibgez:
            branch(low, pc, out);
            return true;
    }
    return true;
}

void Machine::divide(const Lower& low) {
    const uint32_t fs = lowerFs_[low.fsf];
    const uint32_t ft = lowerFt_[low.ftf];
    DivResult r;
    int latency;
    if (low.kind == LKind::Div) { r = fpu_.div(fs, ft); latency = 7; }
    else if (low.kind == LKind::Sqrt) { r = fpu_.sqrt(ft); latency = 7; }
    else { r = fpu_.rsqrt(fs, ft); latency = 13; }
    Pending p{};
    p.kind = PKind::Q;
    p.a = r.bits;
    p.b = r.status;
    enqueue(latency, p);
}

void Machine::doXgkick(int address, int pc) {
    const int start = address & 0x3FF;
    int64_t position = start, taken = 0, total = 0;
    bool eop = false;
    auto qword = [&](int64_t index, void* out) { std::memcpy(out, mem_ + (index % kDataQwords) * 16, 16); };
    while (taken < kDataQwords) {
        uint32_t q[4];
        qword(position, q);
        const uint64_t lo = q[0] | (static_cast<uint64_t>(q[1]) << 32);
        const int64_t nloop = lo & 0x7FFF;
        int64_t nreg = (lo >> 60) & 15;
        if (nreg == 0) nreg = 16;
        const int flg = (lo >> 58) & 3;
        const int64_t dq = flg == 0 ? nloop * nreg : flg == 1 ? (nloop * nreg + 1) / 2 : nloop;
        const int64_t count = 1 + dq;
        position += count;
        taken += count;
        total += count;
        if ((lo >> 15) & 1) {
            eop = true;
            break;
        }
    }
    Xgkick k;
    k.pc = pc;
    k.cycle = cycle_;
    k.address = start;
    // um pacote real nunca ocupa mais que metade da memoria (o buffer e duplo): NLOOP gigante = ponteiro invalido
    if (eop && total * 16 <= kDataBytes / 2) {
        k.closed = true;
        k.data.resize(static_cast<size_t>(total) * 16);
        for (int64_t i = 0; i < total; ++i) qword(start + i, &k.data[static_cast<size_t>(i) * 16]);
        const size_t words = k.data.size() / 4;
        k.written.resize(words);
        const int firstWord = start * 4;
        for (size_t i = 0; i < words; ++i) k.written[i] = written_[(firstWord + i) % (kDataQwords * 4)];
    }
    xgkicks_.push_back(std::move(k));
}

void Machine::flagInstruction(const Lower& low) {
    uint32_t mac, status, clip;
    readFlags(mac, status, clip);
    const int it = low.ft, is = low.fs;
    const uint32_t imm = static_cast<uint32_t>(low.imm);
    switch (low.kind) {
        case LKind::Fcand: setVi(1, (clip & imm) ? 1 : 0); break;
        case LKind::Fceq: setVi(1, clip == imm ? 1 : 0); break;
        case LKind::Fcor: setVi(1, (clip | imm) == 0xFFFFFFu ? 1 : 0); break;
        case LKind::Fcset: clip_ = imm & 0xFFFFFF; break;
        case LKind::Fcget: setVi(it, static_cast<int>(clip & 0xFFF)); break;
        case LKind::Fsand: setVi(it, static_cast<int>(status & imm)); break;
        case LKind::Fseq: setVi(it, (status & 0xFFF) == imm ? 1 : 0); break;
        case LKind::Fsor: setVi(it, static_cast<int>((status | imm) & 0xFFF)); break;
        case LKind::Fsset: status_ = (status_ & 0x3F) | (imm & 0xFC0); break;
        case LKind::Fmand: setVi(it, static_cast<int>(mac & vi(is))); break;
        case LKind::Fmeq: setVi(it, mac == vi(is) ? 1 : 0); break;
        case LKind::Fmor: setVi(it, static_cast<int>(mac | vi(is))); break;
        default: break;
    }
}

void Machine::branch(const Lower& low, int pc, Step& out) {
    const int it = low.ft, is = low.fs;
    switch (low.kind) {
        case LKind::Ibeq: case LKind::Ibne: case LKind::Ibltz: case LKind::Ibgtz: case LKind::Iblez:
        case LKind::Ibgez: case LKind::Jr: case LKind::Jalr:
            branchRead(it, is);
            break;
        default: break;
    }
    const uint32_t a = vi(is), b = vi(it);
    const int32_t sa = (a & 0x8000) ? static_cast<int32_t>(a) - 0x10000 : static_cast<int32_t>(a);
    const int target = (pc + 1 + low.imm) & 0x7FF;
    bool cond = true;
    int destination = target;
    switch (low.kind) {
        case LKind::B: break;
        case LKind::Bal: setVi(it, pc + 2); break;
        case LKind::Jr: destination = static_cast<int>(a & 0x7FF); break;
        case LKind::Jalr: setVi(it, pc + 2); destination = static_cast<int>(a & 0x7FF); break;
        case LKind::Ibeq: cond = a == b; break;
        case LKind::Ibne: cond = a != b; break;
        case LKind::Ibltz: cond = sa < 0; break;
        case LKind::Ibgtz: cond = sa > 0; break;
        case LKind::Iblez: cond = sa <= 0; break;
        case LKind::Ibgez: cond = sa >= 0; break;
        default: break;
    }
    out.taken = cond;
    out.target = destination;
}

}  // namespace vu1
