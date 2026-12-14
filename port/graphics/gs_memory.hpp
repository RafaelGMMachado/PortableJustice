// GS local memory (4 MiB): pixel addressing per storage format and the CLUT buffer.
// Written from public hardware documentation; the swizzle patterns are expressed as bit interleaves.
#pragma once

#include <array>
#include <bitset>
#include <cstdint>
#include <vector>

namespace jlh::gs {

enum Psm : uint32_t {
    PSMCT32 = 0x00,
    PSMCT24 = 0x01,
    PSMCT16 = 0x02,
    PSMCT16S = 0x0A,
    PSMT8 = 0x13,
    PSMT4 = 0x14,
    PSMZ32 = 0x30,
    PSMZ24 = 0x31,
    PSMZ16 = 0x32,
    PSMZ16S = 0x3A,
};

constexpr uint32_t kVramSize = 4u << 20;
constexpr uint32_t kPages = 512;  // 8 KiB each
using PageSet = std::bitset<kPages>;
using BlockSet = std::bitset<kPages * 32>;  // 256 bytes each

inline uint32_t bits(uint64_t value, unsigned low, unsigned count) {
    return static_cast<uint32_t>((value >> low) & ((1ull << count) - 1));
}

bool psmSupported(uint32_t psm);
bool psmIs16(uint32_t psm);
unsigned psmTransferBits(uint32_t psm);  // bits per pixel in a host transfer

class Memory {
public:
    Memory() : data_(kVramSize, 0) {}

    uint8_t* data() { return data_.data(); }
    const uint8_t* data() const { return data_.data(); }

    // Position of a pixel in the units of its format: words (32/24/Z), halfwords (16),
    // bytes (PSMT8) or nibbles (PSMT4). `bp` is in 256-byte blocks, `bw` in units of 64 pixels.
    static uint32_t address(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y);

    uint32_t read(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y) const;
    // PSMCT24/PSMZ24 keep the upper byte of the word.
    void write(uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y, uint32_t value);

    // Pages covered by the rectangle [x0, x1) x [y0, y1).
    static PageSet pages(uint32_t psm, uint32_t bp, uint32_t bw, int x0, int y0, int x1, int y1);
    // Exactly the blocks holding pixels of the rectangle.
    static BlockSet blocks(uint32_t psm, uint32_t bp, uint32_t bw, int x0, int y0, int x1, int y1);
    void touch(const PageSet& pages);
    // Changes whenever one of the pages was written.
    uint64_t version(const PageSet& pages) const;

private:
    std::vector<uint8_t> data_;
    std::array<uint64_t, kPages> version_{};
    uint64_t clock_ = 0;
};

// The 1 KiB CLUT buffer. 32-bit entries keep the low halves at [0, 256) and the high at [256, 512).
class Clut {
public:
    // Loads from local memory with the CSM1 arrangement. `entries` is 16 or 256.
    void load(const Memory& memory, uint32_t cbp, uint32_t cpsm, uint32_t csa, unsigned entries);
    uint32_t entry32(uint32_t csa, uint32_t index) const;
    uint16_t entry16(uint32_t csa, uint32_t index) const;
    uint64_t generation() const { return generation_; }

private:
    std::array<uint16_t, 512> buffer_{};
    uint64_t generation_ = 0;
};

// RGBA8 (R in the low byte) from a 16-bit pixel, with the alpha taken from TEXA.
uint32_t expand16(uint16_t value, uint64_t texa);

}  // namespace jlh::gs
