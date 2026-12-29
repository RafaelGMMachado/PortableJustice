#include "gs_memory.hpp"

#include <algorithm>
#include <bit>
#include <cstring>
#include <emmintrin.h>

namespace jlh::gs {
namespace {

// Block number inside a page. Wide pages (8x4 blocks): CT32 and PSMT8.
uint32_t blockWide(uint32_t bx, uint32_t by) {
    return (bx & 1) | (by & 1) << 1 | (bx & 2) << 1 | (by & 2) << 2 | (bx & 4) << 2;
}
// Tall pages (4x8 blocks): CT16 and PSMT4.
uint32_t blockTall(uint32_t bx, uint32_t by) {
    return (by & 1) | (bx & 1) << 1 | (by & 2) << 1 | (bx & 2) << 2 | (by & 4) << 2;
}
uint32_t blockTallS(uint32_t bx, uint32_t by) {
    return (by & 1) | (bx & 1) << 1 | (by & 4) | (by & 2) << 2 | (bx & 2) << 3;
}

// Position inside a block.
uint32_t column32(uint32_t x, uint32_t y) {
    return (x & 1) | (y & 1) << 1 | ((x >> 1) & 3) << 2 | ((y >> 1) & 3) << 4;
}
uint32_t column16(uint32_t x, uint32_t y) {
    return ((x >> 3) & 1) | (x & 1) << 1 | (x & 6) << 2 | (y & 1) << 2 | ((y >> 1) & 3) << 5;
}
uint32_t column8(uint32_t x, uint32_t y) {
    const uint32_t column = (y >> 2) & 3;
    const uint32_t flip = ((y >> 1) ^ column) & 1;
    return column * 64 + ((x & 1) << 2 | (x & 2) << 3 | (((x >> 2) ^ flip) & 1) << 5 |
                          ((x >> 3) & 1) << 1 | (y & 1) << 3 | ((y >> 1) & 1));
}
uint32_t column4(uint32_t x, uint32_t y) {
    const uint32_t column = (y >> 2) & 3;
    const uint32_t flip = ((y >> 1) ^ column) & 1;
    return column * 128 + ((x & 1) << 3 | (x & 2) << 4 | (((x >> 2) ^ flip) & 1) << 6 |
                           ((x >> 3) & 3) << 1 | (y & 1) << 4 | ((y >> 1) & 1));
}

struct PageShape {
    int width, height;
};
PageShape pageShape(uint32_t psm) {
    switch (psm) {
        case PSMCT16:
        case PSMCT16S:
        case PSMZ16:
        case PSMZ16S: return {64, 64};
        case PSMT8: return {128, 64};
        case PSMT4: return {128, 128};
        default: return {64, 32};
    }
}

// Where each pixel of a page is, in units of the format, from the start of the page.
struct Layout {
    uint32_t width, height, shiftX, shiftY;  // of a page
    int blockWidth, blockHeight;
    uint32_t units;  // per block
    uint32_t mask;   // of the whole memory
    bool halfWidth;  // the buffer width counts 64 pixels and the page has 128
    std::vector<uint16_t> places;

    const uint16_t* row(uint32_t y) const { return &places[(y & (height - 1)) * width]; }
    uint32_t page(uint32_t bp, uint32_t bw, uint32_t x, uint32_t y) const {
        return (bp + ((y >> shiftY) * (halfWidth ? bw >> 1 : bw) + (x >> shiftX)) * 32) * units;
    }
};

uint32_t placeInPage(uint32_t psm, uint32_t x, uint32_t y) {
    const uint32_t zFlip = psm >= PSMZ32 ? 24 : 0;  // Z formats use the mirrored block order
    if (psmIs16(psm)) {
        const uint32_t bx = x >> 4, by = y >> 3;
        const uint32_t block = (psm == PSMCT16 || psm == PSMZ16 ? blockTall(bx, by) : blockTallS(bx, by)) ^ zFlip;
        return block * 128 + column16(x & 15, y & 7);
    }
    if (psm == PSMT8) return blockWide(x >> 4, y >> 4) * 256 + column8(x & 15, y & 15);
    if (psm == PSMT4) return blockTall(x >> 5, y >> 4) * 512 + column4(x & 31, y & 15);
    return (blockWide(x >> 3, y >> 3) ^ zFlip) * 64 + column32(x & 7, y & 7);
}

Layout makeLayout(uint32_t psm) {
    const PageShape shape = pageShape(psm);
    Layout l;
    l.width = shape.width, l.height = shape.height;
    l.shiftX = shape.width == 128 ? 7 : 6, l.shiftY = shape.height == 128 ? 7 : shape.height == 64 ? 6 : 5;
    l.blockWidth = psm == PSMT4 ? 32 : psm == PSMT8 || psmIs16(psm) ? 16 : 8;
    l.blockHeight = psm == PSMT4 || psm == PSMT8 ? 16 : 8;
    l.units = psm == PSMT4 ? 512 : psm == PSMT8 ? 256 : psmIs16(psm) ? 128 : 64;
    l.mask = kPages * 32 * l.units - 1;
    l.halfWidth = shape.width == 128;
    l.places.resize(l.width * l.height);
    for (uint32_t y = 0; y < l.height; ++y)
        for (uint32_t x = 0; x < l.width; ++x) l.places[y * l.width + x] = static_cast<uint16_t>(placeInPage(psm, x, y));
    return l;
}

const Layout kLayouts[] = {makeLayout(PSMCT32), makeLayout(PSMZ32), makeLayout(PSMCT16), makeLayout(PSMCT16S),
                                    makeLayout(PSMZ16), makeLayout(PSMZ16S), makeLayout(PSMT8), makeLayout(PSMT4)};

const Layout& layout(uint32_t psm) {
    switch (psm) {
        case PSMZ32:
        case PSMZ24: return kLayouts[1];
        case PSMCT16: return kLayouts[2];
        case PSMCT16S: return kLayouts[3];
        case PSMZ16: return kLayouts[4];
        case PSMZ16S: return kLayouts[5];
        case PSMT8: return kLayouts[6];
        case PSMT4: return kLayouts[7];
        default: return kLayouts[0];
    }
}

enum class Kind { k32, k24, k16, k8, k4 };
Kind kindOf(uint32_t psm) {
    if (psmIs16(psm)) return Kind::k16;
    if (psm == PSMT8) return Kind::k8;
    if (psm == PSMT4) return Kind::k4;
    return psm == PSMCT24 || psm == PSMZ24 ? Kind::k24 : Kind::k32;
}

template <class Action> void eachSet(const PageSet& pages, const Action& action) {
    uint32_t words[kPages / 32];
    std::memcpy(words, &pages, sizeof words);
    for (uint32_t i = 0; i < kPages / 32; ++i)
        for (uint32_t word = words[i]; word; word &= word - 1) action(i * 32 + static_cast<uint32_t>(std::countr_zero(word)));
}

// The 32 blocks of a page.
uint32_t blocksOf(const BlockSet& blocks, uint32_t page) {
    static_assert(sizeof blocks == kPages * 4);
    uint32_t word;
    std::memcpy(&word, reinterpret_cast<const char*>(&blocks) + page * 4, 4);
    return word;
}
// Is there a page for which `test` is true?
template <class Test> bool anyPage(const PageSet& pages, const Test& test) {
    uint32_t words[kPages / 32];
    std::memcpy(words, &pages, sizeof words);
    for (uint32_t i = 0; i < kPages / 32; ++i)
        for (uint32_t word = words[i]; word; word &= word - 1)
            if (test(i * 32 + static_cast<uint32_t>(std::countr_zero(word)))) return true;
    return false;
}

// Splits a row at the page borders: action(places of the pixels, address of the page, mask, pixels).
template <class Action>
void eachPage(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint32_t count, const Action& action) {
    const Layout& l = layout(psm);
    const uint16_t* const row = l.row(y);
    while (count) {
        const uint32_t first = x & (l.width - 1), length = std::min(count, l.width - first);
        action(row + first, l.page(bp, bw, x, y), l.mask, length);
        x += length, count -= length;
    }
}

}  // namespace

bool shareBlock(const BlockSet& a, const BlockSet& b, const PageSet& pages) {
    return anyPage(pages, [&](uint32_t page) { return (blocksOf(a, page) & blocksOf(b, page)) != 0; });
}
bool allInside(const BlockSet& inner, const BlockSet& outer, const PageSet& pages) {
    return !anyPage(pages, [&](uint32_t page) { return (blocksOf(inner, page) & ~blocksOf(outer, page)) != 0; });
}

bool psmSupported(uint32_t psm) {
    switch (psm) {
        case PSMCT32:
        case PSMCT24:
        case PSMCT16:
        case PSMCT16S:
        case PSMT8:
        case PSMT4:
        case PSMZ32:
        case PSMZ24:
        case PSMZ16:
        case PSMZ16S: return true;
        default: return false;
    }
}

bool psmIs16(uint32_t psm) {
    return psm == PSMCT16 || psm == PSMCT16S || psm == PSMZ16 || psm == PSMZ16S;
}

unsigned psmTransferBits(uint32_t psm) {
    if (psmIs16(psm)) return 16;
    if (psm == PSMT8) return 8;
    if (psm == PSMT4) return 4;
    if (psm == PSMCT24 || psm == PSMZ24) return 24;
    return 32;
}

uint32_t Memory::address(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y) {
    const Layout& l = layout(psm);
    return (l.page(bp, bw, x, y) + l.row(y)[x & (l.width - 1)]) & l.mask;
}

uint32_t Memory::read(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y) const {
    uint32_t value;
    readRow(psm, bp, bw, x, y, 1, &value);
    return value;
}

void Memory::write(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint32_t value) {
    writeRow(psm, bp, bw, x, y, 1, &value);
}

void Memory::readRow(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint32_t count, uint32_t* out) const {
    const uint8_t* const data = data_.data();
    const uint32_t* const words = reinterpret_cast<const uint32_t*>(data);
    const uint16_t* const halves = reinterpret_cast<const uint16_t*>(data);
    eachPage(psm, bp, bw, x, y, count, [&](const uint16_t* places, uint32_t base, uint32_t mask, uint32_t length) {
        switch (kindOf(psm)) {
            case Kind::k32: for (uint32_t i = 0; i < length; ++i) out[i] = words[(base + places[i]) & mask]; break;
            case Kind::k24: for (uint32_t i = 0; i < length; ++i) out[i] = words[(base + places[i]) & mask] & 0xFFFFFF; break;
            case Kind::k16: for (uint32_t i = 0; i < length; ++i) out[i] = halves[(base + places[i]) & mask]; break;
            case Kind::k8: for (uint32_t i = 0; i < length; ++i) out[i] = data[(base + places[i]) & mask]; break;
            case Kind::k4:
                for (uint32_t i = 0; i < length; ++i) {
                    const uint32_t at = (base + places[i]) & mask;
                    out[i] = data[at >> 1] >> ((at & 1) * 4) & 15;
                }
                break;
        }
        out += length;
    });
}

void Memory::writeRow(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint32_t count, const uint32_t* in) {
    uint8_t* const data = data_.data();
    uint32_t* const words = reinterpret_cast<uint32_t*>(data);
    uint16_t* const halves = reinterpret_cast<uint16_t*>(data);
    eachPage(psm, bp, bw, x, y, count, [&](const uint16_t* places, uint32_t base, uint32_t mask, uint32_t length) {
        switch (kindOf(psm)) {
            case Kind::k32: for (uint32_t i = 0; i < length; ++i) words[(base + places[i]) & mask] = in[i]; break;
            case Kind::k24:
                for (uint32_t i = 0; i < length; ++i) {
                    uint32_t& word = words[(base + places[i]) & mask];
                    word = (word & 0xFF000000) | (in[i] & 0xFFFFFF);
                }
                break;
            case Kind::k16: for (uint32_t i = 0; i < length; ++i) halves[(base + places[i]) & mask] = static_cast<uint16_t>(in[i]); break;
            case Kind::k8: for (uint32_t i = 0; i < length; ++i) data[(base + places[i]) & mask] = static_cast<uint8_t>(in[i]); break;
            case Kind::k4:
                for (uint32_t i = 0; i < length; ++i) {
                    const uint32_t at = (base + places[i]) & mask, shift = (at & 1) * 4;
                    data[at >> 1] = static_cast<uint8_t>((data[at >> 1] & ~(15u << shift)) | (in[i] & 15u) << shift);
                }
                break;
        }
        in += length;
    });
}

void Memory::writeBlocks32(uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint32_t count, const uint8_t* in) {
    const size_t stride = count * 4;
    for (uint32_t column = 0; column < count; column += 8) {
        __m128i* to = reinterpret_cast<__m128i*>(&data_[address(PSMCT32, bp, bw, x + column, y) * 4]);
        const uint8_t* from = in + column * 4;
        for (int pair = 0; pair < 4; ++pair, from += 2 * stride, to += 4) {
            const auto load = [](const uint8_t* p) { return _mm_loadu_si128(reinterpret_cast<const __m128i*>(p)); };
            const __m128i a = load(from), b = load(from + stride), c = load(from + 16), d = load(from + stride + 16);
            _mm_storeu_si128(to, _mm_unpacklo_epi64(a, b)), _mm_storeu_si128(to + 1, _mm_unpackhi_epi64(a, b));
            _mm_storeu_si128(to + 2, _mm_unpacklo_epi64(c, d)), _mm_storeu_si128(to + 3, _mm_unpackhi_epi64(c, d));
        }
    }
}

bool Memory::full(uint32_t psm, uint32_t bp, uint32_t bw, int x0, int y0, int x1, int y1, const BlockSet& among) const {
    const Layout& l = layout(psm);
    const unsigned width = psmTransferBits(psm);
    const uint32_t whole = width == 32 ? ~0u : (1u << width) - 1;
    uint32_t row[64];
    for (int top = y0 - y0 % l.blockHeight; top < y1; top += l.blockHeight)
        for (int left = x0 - x0 % l.blockWidth; left < x1; left += l.blockWidth) {
            if (!among[address(psm, bp, bw, left, top) / l.units]) continue;
            const int from = std::max(left, x0), to = std::min(left + static_cast<int>(l.blockWidth), x1);
            for (int y = std::max(top, y0); y < std::min(top + static_cast<int>(l.blockHeight), y1); ++y) {
                readRow(psm, bp, bw, from, y, to - from, row);
                if (std::any_of(row, row + (to - from), [&](uint32_t value) { return value != whole; })) return false;
            }
        }
    return true;
}

// The same places as column4(): a byte of memory has a pixel of a row and, above it, one of two rows below, four pixels to the side.
void Memory::writeBlocks4(uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint32_t count, const uint8_t* in) {
    const size_t stride = count / 2;
    const __m128i low = _mm_set1_epi8(15);
    // Pixels 4 apart trade places.
    const auto flip = [](__m128i v) { return _mm_shufflehi_epi16(_mm_shufflelo_epi16(v, 0xB1), 0xB1); };
    const auto transpose = [](__m128i v) {
        v = _mm_unpacklo_epi8(v, _mm_srli_si128(v, 8));
        return _mm_unpacklo_epi8(v, _mm_srli_si128(v, 8));
    };
    const auto even = [&](__m128i a, __m128i b) { return transpose(_mm_or_si128(_mm_and_si128(a, low), _mm_slli_epi16(_mm_and_si128(b, low), 4))); };
    const auto odd = [&](__m128i a, __m128i b) { return transpose(_mm_or_si128(_mm_and_si128(_mm_srli_epi16(a, 4), low), _mm_andnot_si128(low, b))); };
    for (uint32_t block = 0; block < count; block += 32) {
        __m128i* to = reinterpret_cast<__m128i*>(&data_[address(PSMT4, bp, bw, x + block, y) / 2]);
        const uint8_t* from = in + block / 2;
        for (int column = 0; column < 4; ++column, from += 4 * stride, to += 4) {
            __m128i row[4];
            for (int i = 0; i < 4; ++i) {
                row[i] = _mm_loadu_si128(reinterpret_cast<const __m128i*>(from + i * stride));
                if ((i >> 1 ^ column) & 1) row[i] = flip(row[i]);
            }
            const __m128i a = even(row[0], row[2]), b = odd(row[0], row[2]), c = even(row[1], row[3]), d = odd(row[1], row[3]);
            const __m128i ab = _mm_unpacklo_epi32(a, b), cd = _mm_unpacklo_epi32(c, d), ab2 = _mm_unpackhi_epi32(a, b), cd2 = _mm_unpackhi_epi32(c, d);
            _mm_storeu_si128(to, _mm_unpacklo_epi64(ab, cd)), _mm_storeu_si128(to + 1, _mm_unpackhi_epi64(ab, cd));
            _mm_storeu_si128(to + 2, _mm_unpacklo_epi64(ab2, cd2)), _mm_storeu_si128(to + 3, _mm_unpackhi_epi64(ab2, cd2));
        }
    }
}
void Memory::fillBlocks(const BlockSet& blocks, const PageSet& pages) {
    eachSet(pages, [&](uint32_t page) {
        for (uint32_t word = blocksOf(blocks, page); word; word &= word - 1) std::memset(&data_[(page * 32 + static_cast<uint32_t>(std::countr_zero(word))) * 256], 0xFF, 256);
    });
}
uint64_t Memory::digest(uint32_t psm, uint32_t bp, uint32_t bw, int x0, int y0, int x1, int y1) const {
    // Eight independent lanes, so that the compiler can use vector registers.
    uint32_t lanes[8] = {0x9E3779B1, 0x85EBCA77, 0xC2B2AE3D, 0x27D4EB2F, 0x165667B1, 0x2545F491, 0xD6E8FEB8, 0xA0761D65};
    const Layout& l = layout(psm);
    for (int y = y0 - y0 % l.blockHeight; y < y1; y += l.blockHeight)
        for (int x = x0 - x0 % l.blockWidth; x < x1; x += l.blockWidth) {
            const uint32_t block = address(psm, bp, bw, x, y) / l.units;
            const uint32_t* const words = reinterpret_cast<const uint32_t*>(&data_[block * 256]);
            for (int i = 0; i < 64; i += 8)
                for (int lane = 0; lane < 8; ++lane) {
                    lanes[lane] = (lanes[lane] ^ words[i + lane]) * 0x9E3779B1u;
                    lanes[lane] ^= lanes[lane] >> 15;
                }
        }
    uint64_t result = 0xCBF29CE484222325ull;
    for (const uint32_t lane : lanes) result = (result ^ lane) * 0x100000001B3ull, result ^= result >> 29;
    return result;
}

void Memory::copyBlocks(uint32_t psm, uint32_t bp, uint32_t bw, int x0, int y0, int x1, int y1, uint8_t* out) const {
    const Layout& l = layout(psm);
    for (int y = y0 - y0 % l.blockHeight; y < y1; y += l.blockHeight)
        for (int x = x0 - x0 % l.blockWidth; x < x1; x += l.blockWidth, out += 256) std::memcpy(out, &data_[address(psm, bp, bw, x, y) / l.units * 256], 256);
}

size_t Memory::blockCount(uint32_t psm, int x0, int y0, int x1, int y1) {
    const Layout& l = layout(psm);
    const auto count = [](int low, int high, int size) { return static_cast<size_t>((high + size - 1) / size - low / size); };
    return count(x0, x1, l.blockWidth) * count(y0, y1, l.blockHeight);
}

void Memory::decodeBlocks(uint32_t psm, int x0, int y0, int x1, int y1, const uint8_t* blocks, const uint32_t* palette, uint32_t* out) {
    const Layout& l = layout(psm);
    const int width = x1 - x0;
    for (int top = y0 - y0 % l.blockHeight; top < y1; top += l.blockHeight)
        for (int left = x0 - x0 % l.blockWidth; left < x1; left += l.blockWidth, blocks += 256) {
            const int from = std::max(x0 - left, 0), to = std::min(x1 - left, l.blockWidth);
            for (int y = std::max(y0 - top, 0); y < std::min(y1 - top, l.blockHeight); ++y) {
                const uint16_t* const places = l.row(static_cast<uint32_t>(y));  // the first block of a page is the first in memory
                uint32_t* const row = out + static_cast<ptrdiff_t>(top + y - y0) * width + (left - x0);
                if (psm == PSMT8)
                    for (int x = from; x < to; ++x) row[x] = palette[blocks[places[x]]];
                else
                    for (int x = from; x < to; ++x) row[x] = palette[blocks[places[x] >> 1] >> ((places[x] & 1) * 4) & 15];
            }
        }
}

PageSet Memory::pages(uint32_t psm, uint32_t bp, uint32_t bw, int x0, int y0, int x1, int y1) {
    PageSet set;
    if (x1 <= x0 || y1 <= y0) return set;
    const Layout& l = layout(psm);
    const uint32_t perRow = l.halfWidth ? bw >> 1 : bw, first = bp >> 5, spread = bp & 31 ? 1 : 0;  // one that does not start on a page touches the next
    const uint32_t left = static_cast<uint32_t>(x0) >> l.shiftX, right = (static_cast<uint32_t>(x1 - 1) >> l.shiftX) + spread;
    uint32_t words[kPages / 32] = {};
    static_assert(sizeof set == sizeof words);
    for (uint32_t row = static_cast<uint32_t>(y0) >> l.shiftY; row <= static_cast<uint32_t>(y1 - 1) >> l.shiftY; ++row)
        for (uint32_t page = first + row * perRow + left, count = right - left + 1; count;) {  // a word at a time
            const uint32_t bit = page & 31, taken = std::min(count, 32 - bit);
            words[(page & (kPages - 1)) >> 5] |= (~0u >> (32 - taken)) << bit;
            page += taken, count -= taken;
        }
    std::memcpy(&set, words, sizeof set);
    return set;
}

BlockSet Memory::blocks(uint32_t psm, uint32_t bp, uint32_t bw, int x0, int y0, int x1, int y1) {
    BlockSet set;
    if (x1 <= x0 || y1 <= y0) return set;
    const Layout& l = layout(psm);
    const int width = l.blockWidth, height = l.blockHeight;
    const uint32_t units = l.units;
    for (int y = y0 - y0 % height; y < y1; y += height)
        for (int x = x0 - x0 % width; x < x1; x += width) set.set(((l.page(bp, bw, x, y) + l.row(y)[x & (l.width - 1)]) & l.mask) / units);
    return set;
}

void Memory::touch(const PageSet& pages) {
    ++clock_;
    eachSet(pages, [this](uint32_t page) { version_[page] = clock_; });
}

uint64_t Memory::version(const PageSet& pages) const {
    uint64_t newest = 0;
    eachSet(pages, [&](uint32_t page) { newest = std::max(newest, version_[page]); });
    return newest;
}

void Clut::load(const Memory& memory, uint32_t cbp, uint32_t cpsm, uint32_t csa, unsigned entries) {
    uint32_t values[256];
    const uint32_t width = entries == 256 ? 16 : 8;
    for (uint32_t y = 0; y < entries / width; ++y) memory.readRow(cpsm, cbp, 1, 0, y, width, values + y * width);
    uint32_t changed = 0;
    const auto put = [&](unsigned at, uint32_t value) {
        changed |= buffer_[at] ^ (value & 0xFFFF);
        buffer_[at] = static_cast<uint16_t>(value);
    };
    for (unsigned i = 0; i < entries; ++i) {
        // CSM1: with 256, bits 3 and 4 of the index are swapped in memory
        const uint32_t value = values[entries == 256 ? (i & 0xE7) | (i & 0x08) << 1 | (i & 0x10) >> 1 : i];
        if (cpsm == PSMCT32 || cpsm == PSMCT24) {
            const unsigned at = (csa * 16 + i) & 255;
            put(at, value), put(at + 256, value >> 16);
        } else {
            put((csa * 16 + i) & 511, value);
        }
    }
    if (changed) ++generation_;
}

uint32_t Clut::entry32(uint32_t csa, uint32_t index) const {
    const unsigned at = (csa * 16 + index) & 255;
    return static_cast<uint32_t>(buffer_[at]) | static_cast<uint32_t>(buffer_[at + 256]) << 16;
}

uint16_t Clut::entry16(uint32_t csa, uint32_t index) const {
    return buffer_[(csa * 16 + index) & 511];
}

uint32_t expand16(uint16_t value, uint64_t texa) {
    const uint32_t rgb = (value & 31u) << 3 | (value >> 5 & 31u) << 11 | (value >> 10 & 31u) << 19;
    uint32_t alpha;
    if (value & 0x8000)
        alpha = bits(texa, 32, 8);
    else if (bits(texa, 15, 1) && !(value & 0x7FFF))
        alpha = 0;
    else
        alpha = bits(texa, 0, 8);
    return rgb | alpha << 24;
}

}  // namespace jlh::gs
