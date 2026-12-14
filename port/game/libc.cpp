// As funções da libc do console que o C de decomp/src chama pelo endereço.
#include "libc.hpp"

#include <algorithm>
#include <cstring>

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

void* FUN_00374bec(void* memory, int value, uint32_t size) { return std::memset(memory, value, size); }

}
