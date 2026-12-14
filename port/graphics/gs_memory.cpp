#include "gs_memory.hpp"

#include <cstring>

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

}  // namespace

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
    const uint32_t zFlip = psm >= PSMZ32 ? 24 : 0;  // Z formats use the mirrored block order
    switch (psm) {
        case PSMCT16:
        case PSMCT16S:
        case PSMZ16:
        case PSMZ16S: {
            const uint32_t bx = (x >> 4) & 3, by = (y >> 3) & 7;
            const uint32_t block = (psm == PSMCT16 || psm == PSMZ16 ? blockTall(bx, by) : blockTallS(bx, by)) ^ zFlip;
            const uint32_t page = (y >> 6) * bw + (x >> 6);
            return ((bp + page * 32 + block) * 128 + column16(x & 15, y & 7)) & (kVramSize / 2 - 1);
        }
        case PSMT8: {
            const uint32_t block = blockWide((x >> 4) & 7, (y >> 4) & 3);
            const uint32_t page = (y >> 6) * (bw >> 1) + (x >> 7);
            return ((bp + page * 32 + block) * 256 + column8(x & 15, y & 15)) & (kVramSize - 1);
        }
        case PSMT4: {
            const uint32_t block = blockTall((x >> 5) & 3, (y >> 4) & 7);
            const uint32_t page = (y >> 7) * (bw >> 1) + (x >> 7);
            return ((bp + page * 32 + block) * 512 + column4(x & 31, y & 15)) & (kVramSize * 2 - 1);
        }
        default: {
            const uint32_t block = blockWide((x >> 3) & 7, (y >> 3) & 3) ^ zFlip;
            const uint32_t page = (y >> 5) * bw + (x >> 6);
            return ((bp + page * 32 + block) * 64 + column32(x & 7, y & 7)) & (kVramSize / 4 - 1);
        }
    }
}

uint32_t Memory::read(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y) const {
    const uint32_t at = address(psm, bp, bw, x, y);
    if (psm == PSMT8) return data_[at];
    if (psm == PSMT4) return (data_[at >> 1] >> ((at & 1) * 4)) & 15;
    if (psmIs16(psm)) {
        uint16_t value;
        std::memcpy(&value, &data_[at * 2], 2);
        return value;
    }
    uint32_t value;
    std::memcpy(&value, &data_[at * 4], 4);
    return psm == PSMCT24 || psm == PSMZ24 ? value & 0xFFFFFF : value;
}

void Memory::write(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint32_t value) {
    const uint32_t at = address(psm, bp, bw, x, y);
    if (psm == PSMT8) {
        data_[at] = static_cast<uint8_t>(value);
    } else if (psm == PSMT4) {
        const unsigned shift = (at & 1) * 4;
        data_[at >> 1] = static_cast<uint8_t>((data_[at >> 1] & ~(15u << shift)) | (value & 15u) << shift);
    } else if (psmIs16(psm)) {
        const uint16_t half = static_cast<uint16_t>(value);
        std::memcpy(&data_[at * 2], &half, 2);
    } else {
        std::memcpy(&data_[at * 4], &value, psm == PSMCT24 || psm == PSMZ24 ? 3 : 4);
    }
}

PageSet Memory::pages(uint32_t psm, uint32_t bp, uint32_t bw, int x0, int y0, int x1, int y1) {
    PageSet set;
    if (x1 <= x0 || y1 <= y0) return set;
    const PageShape shape = pageShape(psm);
    const uint32_t perRow = psm == PSMT8 || psm == PSMT4 ? bw >> 1 : bw;
    for (int py = y0 / shape.height; py <= (y1 - 1) / shape.height; ++py) {
        for (int px = x0 / shape.width; px <= (x1 - 1) / shape.width; ++px) {
            const uint32_t block = bp + (static_cast<uint32_t>(py) * perRow + static_cast<uint32_t>(px)) * 32;
            set.set((block / 32) % kPages);
            if (block % 32) set.set((block / 32 + 1) % kPages);
        }
    }
    return set;
}

BlockSet Memory::blocks(uint32_t psm, uint32_t bp, uint32_t bw, int x0, int y0, int x1, int y1) {
    BlockSet set;
    if (x1 <= x0 || y1 <= y0) return set;
    // Pixels per block, and address units per block.
    const int width = psm == PSMT4 ? 32 : psm == PSMT8 || psmIs16(psm) ? 16 : 8;
    const int height = psm == PSMT4 || psm == PSMT8 ? 16 : 8;
    const uint32_t units = psm == PSMT4 ? 512 : psm == PSMT8 ? 256 : psmIs16(psm) ? 128 : 64;
    for (int y = y0 - y0 % height; y < y1; y += height)
        for (int x = x0 - x0 % width; x < x1; x += width) set.set(address(psm, bp, bw, x, y) / units);
    return set;
}

void Memory::touch(const PageSet& pages) {
    ++clock_;
    for (uint32_t i = 0; i < kPages; ++i)
        if (pages[i]) version_[i] = clock_;
}

uint64_t Memory::version(const PageSet& pages) const {
    uint64_t newest = 0;
    for (uint32_t i = 0; i < kPages; ++i)
        if (pages[i] && version_[i] > newest) newest = version_[i];
    return newest;
}

void Clut::load(const Memory& memory, uint32_t cbp, uint32_t cpsm, uint32_t csa, unsigned entries) {
    const std::array<uint16_t, 512> before = buffer_;
    for (unsigned i = 0; i < entries; ++i) {
        uint32_t x = i & 7, y = i >> 3;
        if (entries == 256) {  // CSM1: bits 3 and 4 of the index are swapped in memory
            const unsigned j = (i & 0xE7) | (i & 0x08) << 1 | (i & 0x10) >> 1;
            x = j & 15;
            y = j >> 4;
        }
        const uint32_t value = memory.read(cpsm, cbp, 1, x, y);
        if (cpsm == PSMCT32 || cpsm == PSMCT24) {
            const unsigned at = (csa * 16 + i) & 255;
            buffer_[at] = static_cast<uint16_t>(value);
            buffer_[at + 256] = static_cast<uint16_t>(value >> 16);
        } else {
            buffer_[(csa * 16 + i) & 511] = static_cast<uint16_t>(value);
        }
    }
    if (buffer_ != before) ++generation_;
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
