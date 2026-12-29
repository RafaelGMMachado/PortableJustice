// Contas em ponto flutuante das bibliotecas do console. As em double lá são por software e arredondam para o mais próximo; o código do jogo
// roda cortando em direção a zero.
#include "../../decomp/include/function_names.h"
#include <cfenv>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include <xmmintrin.h>

namespace {
template <class F> auto nearest(F work) {
    const unsigned mode = _MM_GET_ROUNDING_MODE();
    const int fpu = std::fegetround();
    std::fesetround(FE_TONEAREST);
    _MM_SET_ROUNDING_MODE(_MM_ROUND_NEAREST);
    volatile auto result = work();
    std::fesetround(fpu);
    _MM_SET_ROUNDING_MODE(mode);
    return result;
}
}  // namespace

extern "C" {
float lib_ceilf(float value) { return std::ceil(value); }
float lib_floorf(float value) { return std::floor(value); }
double lib_sqrt(double value) { return nearest([=] { volatile double in = value; return std::sqrt(in); }); }
double lib_dpadd(double a, double b) { return nearest([=] { volatile double x = a, y = b; return x + y; }); }
int32_t lib_dptoli(double value) { return static_cast<int32_t>(value); }
int32_t lib_dpcmp(double a, double b) { return a > b ? 1 : a < b ? -1 : a == b ? 0 : 1; }
double lib_litodp(int32_t value) { return value; }
double lib_fptodp(float value) { return value; }
int64_t FUN_003448b8(float value) { return static_cast<int64_t>(value); }
float lib_floatdisf(int64_t value) {
    // A libgcc passa por double e arredonda duas vezes; o bit que ela liga antes para isso não atrapalhar é repetido.
    constexpr int64_t kLimit = int64_t{1} << 53;
    if (!(-kLimit < value && value < kLimit) && value & 0x7FF) value |= 0x800;
    return nearest([=] { volatile double wide = static_cast<double>(value); return static_cast<float>(wide); });
}
int lib_atexit(void (*)()) { return 0; }  // atexit: os dados do jogo morrem com o processo
const char* lib_strrchr(const char* text, int letter) { return std::strrchr(text, static_cast<char>(letter)); }
int32_t lib_memcmp(const void* a, const void* b, uint32_t size) { return std::memcmp(a, b, size); }
void* lib_memmove(void* to, const void* from, uint32_t size) { return std::memmove(to, from, size); }

double lib_dpsub(double a, double b) { return nearest([=] { volatile double x = a, y = b; return x - y; }); }
double lib_dpmul(double a, double b) { return nearest([=] { volatile double x = a, y = b; return x * y; }); }
double lib_dpdiv(double a, double b) { return nearest([=] { volatile double x = a, y = b; return x / y; }); }
double lib_cos(double value) { return nearest([=] { return std::cos(value); }); }
double lib_floor(double value) { return std::floor(value); }
double lib_sin(double value) { return nearest([=] { return std::sin(value); }); }
double lib_tan(double value) { return nearest([=] { return std::tan(value); }); }
double lib_log(double value) { return nearest([=] { return std::log(value); }); }
double lib_log10(double value) { return nearest([=] { return std::log10(value); }); }
double lib_pow(double base, double power) { return nearest([=] { return std::pow(base, power); }); }
float lib_fmodf(float value, float step) { return step == 0.0f ? value : std::fmod(value, step); }
double lib_strtod(const char* text, char** end) { return std::strtod(text, end); }
int32_t lib_tolower(int32_t letter) { return letter >= 'A' && letter <= 'Z' ? letter + 0x20 : letter; }
int32_t lib_wcslen(const int32_t* text) {  // wcslen com letras de 32 bits
    int32_t size = 0;
    while (text[size]) ++size;
    return size;
}
float lib_tanf(float value) { return static_cast<float>(nearest([=] { return std::tan(static_cast<double>(value)); })); }  // tanf

// Um ângulo do script em radianos: 1 é em graus e 2 em grados.
float amx_float_to_radians(float angle, int32_t unit) {
    const double half = unit == 1 ? 180.0 : 200.0;
    return unit != 1 && unit != 2 ? angle : nearest([=] { return static_cast<float>(angle * 3.1415926535897932384626433 / half); });
}
void lib_free() {}  // free: ver FUN_00376ce8 em boot.cpp
}
