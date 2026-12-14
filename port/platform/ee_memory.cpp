#include "ee_memory.hpp"

namespace jlh::platform {

Translation classify(uint32_t va) {
    Translation t;
    auto in_ram = [&](uint32_t base, Segment seg) {
        if (va - base < kEeRamSize) {
            t.segment = seg;
            t.offset = va - base;
            return true;
        }
        return false;
    };
    if (in_ram(0x00000000u, Segment::Kuseg) || in_ram(0x20000000u, Segment::Uncached) ||
        in_ram(0x30000000u, Segment::UncachedAccel) || in_ram(0x80000000u, Segment::Kseg0) ||
        in_ram(0xA0000000u, Segment::Kseg1)) {
        return t;
    }
    if (va - kScratchpadBase < kScratchpadSize) {
        t.segment = Segment::Scratchpad;
        t.scratchpad = true;
        t.offset = va - kScratchpadBase;
    }
    return t;
}

const char* segment_name(Segment segment) {
    switch (segment) {
        case Segment::Kuseg: return "kuseg";
        case Segment::Uncached: return "uncached";
        case Segment::UncachedAccel: return "uncached-accel";
        case Segment::Scratchpad: return "scratchpad";
        case Segment::Kseg0: return "kseg0";
        case Segment::Kseg1: return "kseg1";
        case Segment::Invalid: break;
    }
    return "invalid";
}

EeMemory::EeMemory() : ram_(kEeRamSize, 0), spr_(kScratchpadSize, 0) {}

const uint8_t* EeMemory::ptr(uint32_t va, uint32_t len) const {
    if (len == 0) return nullptr;
    const Translation t = classify(va);
    if (t.segment == Segment::Invalid) return nullptr;
    const uint64_t limit = t.scratchpad ? kScratchpadSize : kEeRamSize;
    if (uint64_t(t.offset) + len > limit) return nullptr;
    return (t.scratchpad ? spr_.data() : ram_.data()) + t.offset;
}

uint8_t* EeMemory::ptr(uint32_t va, uint32_t len) {
    return const_cast<uint8_t*>(static_cast<const EeMemory*>(this)->ptr(va, len));
}

bool EeMemory::read(uint32_t va, void* dst, uint32_t len) const {
    if (len == 0) return true;
    const uint8_t* p = ptr(va, len);
    if (!p) return false;
    std::memcpy(dst, p, len);
    return true;
}

bool EeMemory::write(uint32_t va, const void* src, uint32_t len) {
    if (len == 0) return true;
    uint8_t* p = ptr(va, len);
    if (!p) return false;
    std::memmove(p, src, len);
    return true;
}

bool EeMemory::fill(uint32_t va, uint8_t value, uint32_t len) {
    if (len == 0) return true;
    uint8_t* p = ptr(va, len);
    if (!p) return false;
    std::memset(p, value, len);
    return true;
}

uint32_t EeMemory::to_ps2(const void* host) const {
    const uint8_t* p = static_cast<const uint8_t*>(host);
    // Comparação por std::less não é necessária aqui: os dois vetores são objetos distintos e a
    // igualdade/ordem entre ponteiros de alocações diferentes é tratada via uintptr_t.
    const uintptr_t v = reinterpret_cast<uintptr_t>(p);
    const uintptr_t r = reinterpret_cast<uintptr_t>(ram_.data());
    const uintptr_t s = reinterpret_cast<uintptr_t>(spr_.data());
    if (v >= r && v - r < kEeRamSize) return uint32_t(v - r);
    if (v >= s && v - s < kScratchpadSize) return kScratchpadBase + uint32_t(v - s);
    return kInvalidAddress;
}

bool EeMemory::read_cstring(uint32_t va, uint32_t max, std::vector<char>& out) const {
    out.clear();
    for (uint32_t i = 0; i < max; ++i) {
        const uint8_t* p = ptr(va + i, 1);
        if (!p) return false;
        out.push_back(char(*p));
        if (*p == 0) return true;
    }
    return false;
}

uint64_t EeMemory::hash(uint32_t va, uint32_t len) const {
    uint64_t h = 1469598103934665603ull;
    const uint8_t* p = ptr(va, len);
    if (!p) return 0;
    for (uint32_t i = 0; i < len; ++i) h = (h ^ p[i]) * 1099511628211ull;
    return h;
}

}  // namespace jlh::platform
