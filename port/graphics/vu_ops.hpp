// As contas da VU em SSE, para os microprogramas que tools/vu_translate.py traduz para C++. Dão o mesmo resultado de vu1::Fpu.
// Valem com o processador cortando em direção a zero e tratando denormal como zero (Rounding, abaixo). O que o PC faria diferente (expoente 255,
// que na VU é um número comum, e estouro) cai numa versão exata, lenta e rara.
#pragma once

#include <cstdint>
#include <cstring>
#include <smmintrin.h>

#include "vu1_interp.hpp"

namespace vu {

using V = __m128;
using Kick = void (*)(void* context, int address);

// Um conjunto de microprogramas traduzido.
struct Translated {
    const char* name;
    int first, count;  // os pares da micromemória que ele ocupa
    uint64_t digest;   // delas; ver digestOf
    // Roda a partir do par `pc` até o bit E e devolve o par seguinte ao último; -1 se a entrada não foi traduzida.
    int (*run)(vu1::Registers& registers, uint8_t* memory, int pc, Kick kick, void* context);
};
extern const Translated kVu1, kFloor, kMap, kSwoosh, kCape;

inline uint64_t digestOf(const vu1::MicroPair* micro, int count) {
    uint64_t value = 0xCBF29CE484222325ull;
    for (int i = 0; i < count; ++i) value = (value ^ micro[i].lower) * 0x100000001B3ull, value = (value ^ micro[i].upper) * 0x100000001B3ull;
    return value;
}

class Rounding {
public:
    Rounding() : before_(_mm_getcsr()) { _mm_setcsr(0x1F80 | 0x6000 | 0x8040); }
    ~Rounding() { _mm_setcsr(before_); }
    Rounding(const Rounding&) = delete;
    Rounding& operator=(const Rounding&) = delete;

private:
    unsigned before_;
};

}  // namespace vu

#pragma clang attribute push(__attribute__((target("sse4.1"))), apply_to = function)
namespace vu {

inline __m128i asInt(V v) { return _mm_castps_si128(v); }
inline V asFloat(__m128i v) { return _mm_castsi128_ps(v); }
inline V constant(uint32_t bits) { return asFloat(_mm_set1_epi32(static_cast<int>(bits))); }
template <int C> V splat(V v) { return _mm_shuffle_ps(v, v, C * 0x55); }
template <int C> uint32_t field(V v) { return static_cast<uint32_t>(_mm_extract_epi32(asInt(v), C)); }

inline V load(const uint8_t* memory, uint32_t index) { return _mm_load_ps(reinterpret_cast<const float*>(memory + (index & 0x3FF) * 16)); }
template <int M> void store(uint8_t* memory, uint32_t index, V v) {
    float* const to = reinterpret_cast<float*>(memory + (index & 0x3FF) * 16);
    _mm_store_ps(to, M == 15 ? v : _mm_blend_ps(_mm_load_ps(to), v, M));
}

// Algum dos campos de M (bit 0 = x) pode ter estourado ou veio de um expoente 255?
template <int M> bool odd(V v) {
    const __m128i magnitude = _mm_and_si128(asInt(v), _mm_set1_epi32(0x7FFFFFFF));
    return (_mm_movemask_ps(asFloat(_mm_cmpgt_epi32(magnitude, _mm_set1_epi32(0x7F7FFFFE)))) & M) != 0;
}
template <class Action> __attribute__((noinline, cold)) V exact(V a, V b, const Action& action) {
    alignas(16) uint32_t x[4], y[4];
    _mm_store_si128(reinterpret_cast<__m128i*>(x), asInt(a)), _mm_store_si128(reinterpret_cast<__m128i*>(y), asInt(b));
    const vu1::Fpu fpu;
    for (int c = 0; c < 4; ++c) x[c] = action(fpu, x[c], y[c]);
    return asFloat(_mm_load_si128(reinterpret_cast<const __m128i*>(x)));
}
template <int M> V add(V a, V b) {
    const V r = _mm_add_ps(a, b);
    if (__builtin_expect(odd<M>(r), 0)) return exact(a, b, [](const vu1::Fpu& f, uint32_t x, uint32_t y) { return f.add(x, y).bits; });
    return r;
}
template <int M> V sub(V a, V b) {
    const V r = _mm_sub_ps(a, b);
    if (__builtin_expect(odd<M>(r), 0)) return exact(a, b, [](const vu1::Fpu& f, uint32_t x, uint32_t y) { return f.sub(x, y).bits; });
    return r;
}
template <int M> V mul(V a, V b) {
    const V r = _mm_mul_ps(a, b);
    if (__builtin_expect(odd<M>(r), 0)) return exact(a, b, [](const vu1::Fpu& f, uint32_t x, uint32_t y) { return f.mul(x, y).bits; });
    return r;
}
template <int M> V madd(V acc, V a, V b) { return add<M>(acc, mul<M>(a, b)); }
template <int M> V msub(V acc, V a, V b) { return sub<M>(acc, mul<M>(a, b)); }

inline V flush(V v) {
    const __m128i zero = _mm_cmpeq_epi32(_mm_and_si128(asInt(v), _mm_set1_epi32(0x7F800000)), _mm_setzero_si128());
    return asFloat(_mm_and_si128(asInt(v), _mm_or_si128(_mm_xor_si128(zero, _mm_set1_epi32(-1)), _mm_set1_epi32(static_cast<int>(0x80000000)))));
}
// Inteiro com a mesma ordem do número (+0 e -0 iguais). Recebe o valor já sem denormais.
inline __m128i key(V flushed) {
    const __m128i sign = _mm_srai_epi32(asInt(flushed), 31), magnitude = _mm_and_si128(asInt(flushed), _mm_set1_epi32(0x7FFFFFFF));
    return _mm_sub_epi32(_mm_xor_si128(magnitude, sign), sign);
}
inline V maximum(V a, V b) {
    a = flush(a), b = flush(b);
    return _mm_blendv_ps(a, b, asFloat(_mm_cmpgt_epi32(key(b), key(a))));
}
inline V minimum(V a, V b) {
    a = flush(a), b = flush(b);
    return _mm_blendv_ps(a, b, asFloat(_mm_cmpgt_epi32(key(a), key(b))));
}
inline V absolute(V v) { return asFloat(_mm_and_si128(asInt(v), _mm_set1_epi32(0x7FFFFFFF))); }
template <int Shift> V toFloat(V v) { return _mm_mul_ps(_mm_cvtepi32_ps(asInt(v)), _mm_set1_ps(1.0f / (1 << Shift))); }
template <int Shift> V toInt(V v) {
    const __m128i whole = _mm_cvttps_epi32(_mm_mul_ps(v, _mm_set1_ps(float(1 << Shift))));
    // Fora do alcance o PC dá 0x80000000 com qualquer sinal; a VU satura.
    const __m128i high = _mm_andnot_si128(_mm_srai_epi32(asInt(v), 31), _mm_cmpeq_epi32(whole, _mm_set1_epi32(static_cast<int>(0x80000000))));
    return asFloat(_mm_xor_si128(whole, high));
}
inline V rotate(V v) { return _mm_shuffle_ps(v, v, 0x39); }  // MR32
inline V crossA(V v) { return _mm_shuffle_ps(v, v, 0xC9); }  // y z x
inline V crossB(V v) { return _mm_shuffle_ps(v, v, 0xD2); }  // z x y

// Seis bits: x, y e z acima (par) ou abaixo (ímpar) do limite.
inline uint32_t clipTest(V v, V limit) {
    const __m128i k = key(flush(v)), l = _mm_and_si128(asInt(flush(limit)), _mm_set1_epi32(0x7FFFFFFF));
    const int above = _mm_movemask_ps(asFloat(_mm_cmpgt_epi32(k, l)));
    const int below = _mm_movemask_ps(asFloat(_mm_cmpgt_epi32(_mm_sub_epi32(_mm_setzero_si128(), l), k)));
    const auto spread = [](int m) { return static_cast<uint32_t>((m & 1) | (m & 2) << 1 | (m & 4) << 2); };
    return spread(above) | spread(below) << 1;
}

// As flags MAC de uma conta nos campos de M: zero nos bits 0-3 e sinal nos bits 4-7, com X no mais alto. O jogo só lê essas duas.
template <int M> uint32_t flags(V v) {
    constexpr uint8_t kReverse[] = {0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15};
    const __m128i magnitude = _mm_and_si128(asInt(v), _mm_set1_epi32(0x7FFFFFFF));
    const int zero = _mm_movemask_ps(asFloat(_mm_cmpeq_epi32(magnitude, _mm_setzero_si128())));
    return kReverse[zero & M] | static_cast<uint32_t>(kReverse[_mm_movemask_ps(v) & M]) << 4;
}

inline bool plain(uint32_t bits) { const uint32_t e = bits >> 23 & 255; return e != 0 && e != 255; }
inline float number(uint32_t bits) { float f; std::memcpy(&f, &bits, 4); return f; }
inline uint32_t bitsOf(__m128 f) { return static_cast<uint32_t>(_mm_cvtsi128_si32(asInt(f))); }
inline uint32_t divide(uint32_t a, uint32_t b) {
    if (plain(a) && plain(b)) {
        const uint32_t r = bitsOf(_mm_div_ss(_mm_set_ss(number(a)), _mm_set_ss(number(b))));
        if ((r & 0x7FFFFFFF) < 0x7F7FFFFF) return r;
    }
    return vu1::Fpu().div(a, b).bits;
}
inline uint32_t squareRoot(uint32_t b) {
    if (plain(b)) return bitsOf(_mm_sqrt_ss(_mm_set_ss(number(b & 0x7FFFFFFF))));
    return vu1::Fpu().sqrt(b).bits;
}
// a / raiz de b, com a raiz cortada em 36 bits como em vu1::Fpu::rsqrt.
inline uint32_t inverseRoot(uint32_t a, uint32_t b) {
    if (!plain(a) || !plain(b)) return vu1::Fpu().rsqrt(a, b).bits;
    const uint32_t exponent = b >> 23 & 255, odd = ~exponent & 1;  // o expoente da mantissa inteira (exponent - 150) fica par
    const double whole = 4503599627370496.0;                       // 2^52: somar e tirar corta a fração
    const __m128d mantissa = _mm_set_sd(static_cast<double>(((b & 0x7FFFFF) | 0x800000) << (odd ^ 1)) * 281474976710656.0);
    volatile double root = _mm_cvtsd_f64(_mm_sqrt_sd(mantissa, mantissa)) + whole;
    root = root - whole;
    const double quotient = static_cast<double>((a & 0x7FFFFF) | 0x800000) * 18014398509481984.0 / root;
    // quotient = (mantissa de a) * 2^54 / raiz; falta o expoente.
    const int power = static_cast<int>(a >> 23 & 255) - 150 - (static_cast<int>(exponent - (odd ^ 1)) - 150 - 48) / 2 - 54;
    if (power < -900 || power > 900) return vu1::Fpu().rsqrt(a, b).bits;
    uint64_t scale = static_cast<uint64_t>(power + 1023) << 52;
    double factor;
    std::memcpy(&factor, &scale, 8);
    const uint32_t r = bitsOf(_mm_cvtsd_ss(_mm_setzero_ps(), _mm_set_sd(quotient * factor)));
    if (r >= 0x7F7FFFFF || r < 0x00800000) return vu1::Fpu().rsqrt(a, b).bits;
    return r | (a & 0x80000000);
}

}  // namespace vu
#pragma clang attribute pop
