// Leitura dos casos de teste (números na entrada padrão), registro das chamadas e contagem das verificações.
#pragma once
#include <cstdint>
#include <cstdio>
#include <string>

#include "globals.hpp"

namespace jlh::game {

inline std::string g_log;  // o que os objetos, scripts e tarefas falsos receberam neste quadro
inline bool g_ok = true;   // falso se o caso acabou antes da hora ou tem valor inválido

inline int32_t next() {
    long long value = 0;
    if (g_ok && std::scanf("%lld", &value) != 1) g_ok = false;
    return static_cast<int32_t>(value);
}
inline int32_t next(int32_t low, int32_t high) {
    const int32_t value = next();
    if (value < low || value > high) g_ok = false;
    return g_ok ? value : low;
}
inline float next_float() {
    const int32_t bits = next();
    return __builtin_bit_cast(float, bits);
}
inline Vec3 next_vec3() {
    Vec3 v;
    v.x = next_float();
    v.y = next_float();
    v.z = next_float();
    return v;
}
inline uint64_t next_wide() {
    const auto low = static_cast<uint32_t>(next());
    return static_cast<uint64_t>(static_cast<uint32_t>(next())) << 32 | low;
}
// Bytes em hexadecimal, sem espaços no meio.
inline void read_bytes(uint8_t* to, size_t size) {
    char pair[3];
    for (size_t i = 0; g_ok && i < size; ++i) {
        unsigned value = 0;
        if (std::scanf("%2s", pair) != 1 || std::sscanf(pair, "%2x", &value) != 1) g_ok = false;
        to[i] = static_cast<uint8_t>(value);
    }
}
inline uint32_t bits(float value) { return __builtin_bit_cast(uint32_t, value); }

inline int g_failures = 0;

inline void check(bool ok, const char* name) {
    std::printf("%s %s\n", ok ? "ok" : "FALHOU", name);
    if (!ok) ++g_failures;
}

inline int finish() {
    std::printf("%s\n", g_failures ? "resultado: FALHA" : "resultado: ok");
    return g_failures ? 1 : 0;
}

}  // namespace jlh::game
