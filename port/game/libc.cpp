// As funções da libc do console que o C de decomp/src chama pelo endereço.
#include "libc.hpp"

#include <algorithm>
#include <cfenv>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace {

using Compare = int (*)(const void*, const void*);

void insertion_sort(uint8_t* first, uint8_t* end, uint32_t size, Compare compare) {
    for (uint8_t* item = first + size; item < end; item += size)
        for (uint8_t* at = item; at > first && compare(at - size, at) > 0; at -= size)
            std::swap_ranges(at, at + size, at - size);
}

uint8_t* median(uint8_t* a, uint8_t* b, uint8_t* c, Compare compare) {
    if (compare(a, b) < 0) return compare(b, c) < 0 ? b : compare(a, c) < 0 ? c : a;
    return compare(b, c) > 0 ? b : compare(a, c) < 0 ? a : c;
}

// As contas em double da biblioteca do console são por software e arredondam para o mais próximo; o port corta.
class RoundToNearest {
public:
    RoundToNearest() { std::fesetround(FE_TONEAREST); }
    ~RoundToNearest() { std::fesetround(mode_); }

private:
    int mode_ = std::fegetround();
};

// "%f" e "%g" do sprintf do console (0x003790F0): um algarismo por vez, multiplicando por 10 e por 0.1 em double. O erro dessas
// contas aparece no texto, e por isso elas são repetidas aqui na mesma ordem. No "%g" as 6 casas são as depois da vírgula.
std::string written(double value, bool general) {
    constexpr int kPlaces = 6;
    const RoundToNearest nearest;
    std::string sign, digits;
    if (value < 0) sign = "-", value = -value;
    const double size = value != 0 ? std::log10(value) : 1;
    const bool scientific = general && (size < -4 || size >= kPlaces);

    int exponent = 0;  // quantos algarismos antes da vírgula; negativo: quantas casas até o primeiro
    int places = kPlaces;
    if (value >= 1) {
        double whole = std::floor(value);
        value -= whole;
        do {
            const int digit = static_cast<int>(std::fmod(whole, 10));
            digits.insert(digits.begin(), static_cast<char>('0' + digit));
            whole = (whole - digit) * 0.1;
        } while (whole >= 1);
        exponent = static_cast<int>(digits.size());
    } else if (!scientific) {
        digits = "0";
    } else {
        for (; value < 1; --exponent) value *= 10;
        value *= 0.1;
        ++places;
    }

    // `last` é a posição do algarismo que só serve para arredondar.
    const size_t last = exponent < 0 ? places : scientific ? places + 1 : places + std::max(exponent, 1);
    int digit;
    for (double error = 0x1p-54;; digits += static_cast<char>('0' + digit)) {
        value *= 10;
        digit = static_cast<int>(value);
        value -= digit;
        error *= 10;
        if (digits.size() >= last || value < error || value > 1 - error) break;
    }
    digits += static_cast<char>('0' + digit + (value >= 0.5));
    digits.resize(last + 1, '0');  // no "%g" a parte inteira pode ter mais algarismos do que cabem

    if (digits.back() >= '5') {
        size_t i = digits.size() - 1;
        digits[i] = '0';
        for (--i; i > 0 && digits[i] == '9'; --i) digits[i] = '0';
        if (digits[i] == '9') {
            digits[0] = '1';
            digits += '0';
            ++exponent;
        } else {
            ++digits[i];
        }
    }
    digits.pop_back();
    digits.insert(scientific ? 1 : std::max(exponent, 1), ".");
    if (general) {
        while (digits.back() == '0') digits.pop_back();
        if (digits.back() == '.') digits.pop_back();
    }
    if (scientific) {
        if (exponent > 0) --exponent;
        char tail[8];
        std::snprintf(tail, sizeof tail, "e%c%02d", exponent < 0 ? '-' : '+', std::abs(exponent));
        digits += tail;
    }
    return sign + digits;
}

bool is_space(char c) { return c == ' ' || (c >= '\t' && c <= '\r'); }
bool is_digit(char c) { return c >= '0' && c <= '9'; }

}  // namespace

extern "C" {

// qsort da newlib (Bentley e McIlroy). Não é std::sort nem o qsort do PC porque a ordem dos empates
// faz parte do resultado: dela depende a ordem de desenho.
void FUN_00377160(void* base, uint32_t count, uint32_t size, Compare compare) {
    auto* first = static_cast<uint8_t*>(base);
    while (true) {
        uint8_t* const end = first + count * size;
        if (count < 7) return insertion_sort(first, end, size, compare);
        uint8_t* middle = first + count / 2 * size;
        if (count > 7) {
            uint8_t *low = first, *high = end - size;
            if (count > 40) {
                const uint32_t step = count / 8 * size;
                low = median(low, low + step, low + 2 * step, compare);
                middle = median(middle - step, middle, middle + step, compare);
                high = median(high - 2 * step, high - step, high, compare);
            }
            middle = median(low, middle, high, compare);
        }
        std::swap_ranges(first, first + size, middle);

        // Iguais ao pivô vão para as pontas: [first, a) e (d, end); menores em [a, b), maiores em (c, d].
        uint8_t *a = first + size, *b = a, *c = end - size, *d = c;
        bool swapped = false;
        while (true) {
            int order;
            for (; b <= c && (order = compare(b, first)) <= 0; b += size)
                if (order == 0) {
                    swapped = true;
                    std::swap_ranges(a, a + size, b);
                    a += size;
                }
            for (; b <= c && (order = compare(c, first)) >= 0; c -= size)
                if (order == 0) {
                    swapped = true;
                    std::swap_ranges(c, c + size, d);
                    d -= size;
                }
            if (b > c) break;
            std::swap_ranges(b, b + size, c);
            swapped = true;
            b += size;
            c -= size;
        }
        if (!swapped) return insertion_sort(first, end, size, compare);

        auto length = std::min(a - first, b - a);
        std::swap_ranges(first, first + length, b - length);
        length = std::min(d - c, end - d - static_cast<std::ptrdiff_t>(size));
        std::swap_ranges(b, b + length, end - length);
        const auto smaller = static_cast<uint32_t>(b - a), larger = static_cast<uint32_t>(d - c);
        if (smaller > size) FUN_00377160(first, smaller / size, size, compare);
        if (larger <= size) return;
        first = end - larger;
        count = larger / size;
    }
}

char* FUN_003750c0(char* to, const char* from) { return std::strcpy(to, from); }

void* FUN_00374bec(void* memory, int value, uint32_t size) { return std::memset(memory, value, size); }

int FUN_00375cc8(char* to, const char* form, ...) {  // sprintf
    va_list values;
    va_start(values, form);
    if (form[0] == '%' && (form[1] == 'g' || form[1] == 'f') && !form[2]) {  // é como o jogo escreve um float
        const double value = va_arg(values, double);
        va_end(values);
        const std::string text = value != value ? "NaN" : written(value, form[1] == 'g');
        std::strcpy(to, text.c_str());
        return static_cast<int>(text.size());
    }
    const int size = std::vsprintf(to, form, values);
    va_end(values);
    return size;
}

// stricmp
int FUN_00378d18(const char* a, const char* b) {
    const auto lower = [](char c) { return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : static_cast<unsigned char>(c); };
    while (*a && lower(*a) == lower(*b)) ++a, ++b;
    return lower(*a) - lower(*b);
}

int FUN_003754d8(const char* a, const char* b, uint32_t size) { return std::strncmp(a, b, size); }
char* FUN_003756a0(char* to, const char* from, uint32_t size) { return std::strncpy(to, from, size); }
char* FUN_00378eb8(const char* text, const char* part) { return const_cast<char*>(std::strstr(text, part)); }
char* FUN_00374ca4(char* to, const char* from) { return std::strcat(to, from); }
char* FUN_00375320(char* to, const char* from, uint32_t size) { return std::strncat(to, from, size); }

// atoi: o strtol do console é de 64 bits, e do resultado ficam os 32 de baixo.
int FUN_00376cc0(const char* text) {
    while (is_space(*text)) ++text;
    const bool negative = *text == '-';
    if (*text == '-' || *text == '+') ++text;
    int64_t value = 0;
    for (; is_digit(*text); ++text)
        if (__builtin_mul_overflow(value, 10, &value) || __builtin_add_overflow(value, *text - '0', &value)) {
            value = negative ? INT64_MIN : INT64_MAX;
            return static_cast<int>(value);
        }
    return static_cast<int>(negative ? -value : value);
}
// atof: strtod da newlib, que só conhece números decimais (o do PC também aceita hexadecimal, "inf" e "nan"). atoff é o mesmo,
// passado para float. Os dois arredondam para o mais próximo.
double FUN_00376c80(const char* text) {
    while (is_space(*text)) ++text;
    std::string number;
    if (*text == '-' || *text == '+') number += *text++;
    bool digits = false;
    for (; is_digit(*text); digits = true) number += *text++;
    if (*text == '.') number += *text++;
    for (; is_digit(*text); digits = true) number += *text++;
    if (!digits) return 0.0;
    if (*text == 'e' || *text == 'E') {
        const char* end = text + 1;
        if (*end == '-' || *end == '+') ++end;
        if (is_digit(*end)) {
            while (is_digit(*end)) ++end;
            number.append(text, end);
        }
    }
    const RoundToNearest nearest;
    const double value = std::strtod(number.c_str(), nullptr);
    return value == 0 ? 0.0 : value;  // "-0" dá zero sem sinal
}
// De double para float, com o arredondamento da libgcc, que não depende do modo da FPU.
float FUN_00345798(double value) {
    const RoundToNearest nearest;
    const volatile double wide = value;
    const volatile float result = static_cast<float>(wide);
    return result;
}
float FUN_00376ca0(const char* text) { return FUN_00345798(FUN_00376c80(text)); }

}
