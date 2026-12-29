// GIFtag and register layouts follow public community documentation (ps2tek) and were checked
// against real dumps of the game (see port/graphics/README.md).
#include "gs_core.hpp"

#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <smmintrin.h>

#include "vu_ops.hpp"

namespace jlh::gs {
namespace {

enum PrimitiveKind { kPoint, kLine, kLineStrip, kTriangle, kTriangleStrip, kTriangleFan, kSprite, kReserved };
const char* const kPrimitiveNames[] = {"ponto", "linha", "line_strip", "triangulo",
                                       "triangle_strip", "triangle_fan", "sprite", "reservado"};
const unsigned kVerticesPerPrimitive[] = {1, 2, 2, 3, 3, 3, 2, 0};

enum { kPacked = 0, kRegList = 1, kImage = 2 };

float asFloat(uint32_t value) {
    float result;
    std::memcpy(&result, &value, 4);
    return result;
}
uint64_t load64(const uint8_t* data) {
    uint64_t value;
    std::memcpy(&value, data, 8);
    return value;
}
bool isIndexed(uint32_t psm) {
    return psm == PSMT8 || psm == PSMT4 || psm == 0x1B || psm == 0x24 || psm == 0x2C;
}

}  // namespace

void Gs::Rect::add(const Rect& other) {
    if (other.empty()) return;
    if (empty()) {
        *this = other;
        return;
    }
    x0 = std::min(x0, other.x0);
    y0 = std::min(y0, other.y0);
    x1 = std::max(x1, other.x1);
    y1 = std::max(y1, other.y1);
}

void Gs::restore(const Registers& registers, const Vertex& vertex) {
    registers_ = registers;
    description_.valid = false;
    vertex_ = vertex;
    // The dump has no CLUT buffer: load it from the textures the two contexts point at.
    for (const ContextRegisters& context : registers_.context) {
        const uint32_t psm = bits(context.tex0, 20, 6);
        if (isIndexed(psm)) loadClut((context.tex0 & ~(7ull << 61)) | 1ull << 61);
    }
}

bool Gs::pathBusy() const {
    return std::any_of(paths_.begin(), paths_.end(),
                       [](const Path& p) { return p.loops || !p.pending.empty(); });
}

void Gs::transfer(unsigned index, const uint8_t* data, size_t size) {
    Path& path = paths_.at(index);
    path_ = index;
    if (!path.pending.empty()) {
        const size_t need = std::min(size, 16 - path.pending.size());
        path.pending.insert(path.pending.end(), data, data + need);
        data += need;
        size -= need;
        if (path.pending.size() < 16) return;
        quadword(path, path.pending.data());
        path.pending.clear();
    }
    while (size >= 16) {
        if (path.loops && path.flag == kImage) {  // image data goes in one run
            const size_t quads = std::min<size_t>(path.loops, size / 16);
            transferData(data, quads * 16);
            path.loops -= static_cast<uint32_t>(quads);
            data += quads * 16;
            size -= quads * 16;
            continue;
        }
        if (path.loops && path.flag == kPacked) {
            const size_t used = 16 * packedRun(path, data, std::min<size_t>(path.loops, size / 16));
            data += used;
            size -= used;
            continue;
        }
        quadword(path, data);
        data += 16;
        size -= 16;
    }
    path.pending.assign(data, data + size);
}

void Gs::tag(Path& path, const uint8_t* quad) {
    const uint64_t low = load64(quad), high = load64(quad + 8);
    const uint32_t loops = bits(low, 0, 15);
    path.flag = std::min<uint32_t>(bits(low, 58, 2), kImage);
    path.count = bits(low, 60, 4) ? bits(low, 60, 4) : 16;
    for (unsigned i = 0; i < 16; ++i) path.regs[i] = static_cast<uint8_t>((high >> (4 * i)) & 15);
    path.index = 0;
    path.q = 1;
    path.loops = path.flag == kImage ? loops : loops * path.count;
    if (path.flag == kPacked && loops && bits(low, 46, 1)) write(kPRIM, bits(low, 47, 11));
}

void Gs::quadword(Path& path, const uint8_t* quad) {
    if (!path.loops) {
        tag(path, quad);
        return;
    }
    if (path.flag == kImage) {
        transferData(quad, 16);
        --path.loops;
        return;
    }
    auto next = [&path]() {
        const uint32_t reg = path.regs[path.index];
        path.index = (path.index + 1) % path.count;
        --path.loops;
        return reg;
    };
    if (path.flag == kPacked) {
        packed(path, next(), load64(quad), load64(quad + 8));
        return;
    }
    for (unsigned half = 0; half < 2 && path.loops; ++half) {  // an odd count leaves padding
        const uint32_t reg = next();
        if (reg < kAD) write(reg, load64(quad + 8 * half));
    }
}

// The registers of a vertex are almost everything the game sends, so they skip the general path.
size_t Gs::packedRun(Path& path, const uint8_t* data, size_t quads) {
    const auto word = [&data](unsigned i) {
        uint32_t value;
        std::memcpy(&value, data + 4 * i, 4);
        return value;
    };
    if (const size_t whole = quads / path.count; strip(path, data, whole)) {
        path.loops -= static_cast<uint32_t>(whole * path.count);
        return whole * path.count;
    }
    for (size_t left = quads; left; --left, data += 16) {
        const uint32_t reg = path.regs[path.index];
        if (++path.index == path.count) path.index = 0;
        --path.loops;
        switch (reg) {
            case kRGBAQ:
                for (unsigned i = 0; i < 4; ++i) vertex_.color[i] = data[4 * i];
                vertex_.q = path.q;
                break;
            case kST:
                std::memcpy(&vertex_.s, data, 8);
                std::memcpy(&path.q, data + 8, 4);
                break;
            case kXYZF2: kick(word(0) & 0xFFFF, word(1) & 0xFFFF, word(2) >> 4 & 0xFFFFFF, !(word(3) & 0x8000)); break;
            case kXYZ2: kick(word(0) & 0xFFFF, word(1) & 0xFFFF, word(2), !(word(3) & 0x8000)); break;
            default: packed(path, reg, load64(data), load64(data + 8)); break;
        }
    }
    return quads;
}

void Gs::packed(Path& path, uint32_t reg, uint64_t low, uint64_t high) {
    switch (reg) {
        case kRGBAQ: {
            uint32_t q;
            std::memcpy(&q, &path.q, 4);
            write(kRGBAQ, bits(low, 0, 8) | static_cast<uint64_t>(bits(low, 32, 8)) << 8 |
                              static_cast<uint64_t>(bits(high, 0, 8)) << 16 |
                              static_cast<uint64_t>(bits(high, 32, 8)) << 24 | static_cast<uint64_t>(q) << 32);
            break;
        }
        case kST:
            path.q = asFloat(bits(high, 0, 32));
            write(kST, low);
            break;
        case kUV: write(kUV, bits(low, 0, 14) | static_cast<uint64_t>(bits(low, 32, 14)) << 16); break;
        case kXYZF2: {  // ADC (bit 111) turns the kick into XYZF3
            const uint64_t value = bits(low, 0, 16) | static_cast<uint64_t>(bits(low, 32, 16)) << 16 |
                                   static_cast<uint64_t>(bits(high, 4, 24)) << 32 |
                                   static_cast<uint64_t>(bits(high, 36, 8)) << 56;
            write(bits(high, 47, 1) ? kXYZF3 : kXYZF2, value);
            break;
        }
        case kXYZ2: {
            const uint64_t value = bits(low, 0, 16) | static_cast<uint64_t>(bits(low, 32, 16)) << 16 |
                                   static_cast<uint64_t>(bits(high, 0, 32)) << 32;
            write(bits(high, 47, 1) ? kXYZ3 : kXYZ2, value);
            break;
        }
        case kFOG: write(kFOG, static_cast<uint64_t>(bits(high, 36, 8)) << 56); break;
        case kAD: write(bits(high, 0, 8), low); break;
        case kNOP: break;
        default: write(reg, low); break;
    }
}

void Gs::write(uint32_t address, uint64_t value) {
    Registers& r = registers_;
    const auto change = [this](uint64_t& field, uint64_t to) {
        if (field == to) return;
        field = to;
        description_.valid = false;
    };
    // Registers with one copy per context.
    const auto context = [&](uint32_t base, uint64_t ContextRegisters::* field) { change(r.context[address - base].*field, value); };
    switch (address) {
        case kPRIM:
            change(r.prim, value & 0x7FF);
            queued_ = 0;
            break;
        case kRGBAQ:
            for (unsigned i = 0; i < 4; ++i) vertex_.color[i] = static_cast<uint8_t>(value >> (8 * i));
            vertex_.q = asFloat(bits(value, 32, 32));
            break;
        case kST:
            vertex_.s = asFloat(bits(value, 0, 32));
            vertex_.t = asFloat(bits(value, 32, 32));
            break;
        case kUV:
            vertex_.u = bits(value, 0, 14);
            vertex_.v = bits(value, 16, 14);
            break;
        case kXYZF2: kick(bits(value, 0, 16), bits(value, 16, 16), bits(value, 32, 24), true); break;
        case kXYZ2: kick(bits(value, 0, 16), bits(value, 16, 16), bits(value, 32, 32), true); break;
        case kXYZF3: kick(bits(value, 0, 16), bits(value, 16, 16), bits(value, 32, 24), false); break;
        case kXYZ3: kick(bits(value, 0, 16), bits(value, 16, 16), bits(value, 32, 32), false); break;
        case kFOG: break;  // only used with PRIM.FGE, which is reported at draw time
        case kTEX0_1:
        case kTEX0_1 + 1: writeTex0(address - kTEX0_1, value); break;
        case kTEX2_1:
        case kTEX2_1 + 1: {  // replaces only the pixel format and the CLUT fields of TEX0
            const uint64_t mask = (0x3Full << 20) | (~0ull << 37);
            writeTex0(address - kTEX2_1, (r.context[address - kTEX2_1].tex0 & ~mask) | (value & mask));
            break;
        }
        case kCLAMP_1:
        case kCLAMP_1 + 1: context(kCLAMP_1, &ContextRegisters::clamp); break;
        case kTEX1_1:
        case kTEX1_1 + 1: context(kTEX1_1, &ContextRegisters::tex1); break;
        case kXYOFFSET_1:
        case kXYOFFSET_1 + 1: context(kXYOFFSET_1, &ContextRegisters::xyoffset); break;
        case kMIPTBP1_1:
        case kMIPTBP1_1 + 1: context(kMIPTBP1_1, &ContextRegisters::miptbp1); break;
        case kMIPTBP2_1:
        case kMIPTBP2_1 + 1: context(kMIPTBP2_1, &ContextRegisters::miptbp2); break;
        case kSCISSOR_1:
        case kSCISSOR_1 + 1: context(kSCISSOR_1, &ContextRegisters::scissor); break;
        case kALPHA_1:
        case kALPHA_1 + 1: context(kALPHA_1, &ContextRegisters::alpha); break;
        case kTEST_1:
        case kTEST_1 + 1: context(kTEST_1, &ContextRegisters::test); break;
        case kFBA_1:
        case kFBA_1 + 1: context(kFBA_1, &ContextRegisters::fba); break;
        case kFRAME_1:
        case kFRAME_1 + 1: context(kFRAME_1, &ContextRegisters::frame); break;
        case kZBUF_1:
        case kZBUF_1 + 1: context(kZBUF_1, &ContextRegisters::zbuf); break;
        case kPRMODECONT: change(r.prmodecont, value & 1); break;
        case kPRMODE: change(r.prmode, value & 0x7F8); break;
        case kTEXCLUT: change(r.texclut, value); break;
        case kSCANMSK: change(r.scanmsk, value); break;
        case kTEXA: change(r.texa, value); break;
        case kFOGCOL: change(r.fogcol, value); break;
        case kDIMX: change(r.dimx, value); break;
        case kDTHE: change(r.dthe, value); break;
        case kCOLCLAMP: change(r.colclamp, value); break;
        case kPABE: change(r.pabe, value); break;
        case kBITBLTBUF: r.bitbltbuf = value, sameTexture_ = false; break;
        case kTRXPOS: r.trxpos = value; break;
        case kTRXREG: r.trxreg = value; break;
        case kTRXDIR:
            r.trxdir = value & 3;
            startTransfer(value & 3);
            break;
        case kHWREG: {
            uint8_t data[8];
            std::memcpy(data, &value, 8);
            transferData(data, 8);
            break;
        }
        case kTEXFLUSH:  // textures are re-read whenever their pages change
        case kSIGNAL:
        case kFINISH:
        case kLABEL: break;
        default: {
            char name[40];
            std::snprintf(name, sizeof name, "registrador desconhecido 0x%02X", address);
            report_.note(name);
            break;
        }
    }
}

void Gs::writeTex0(unsigned context, uint64_t value) {
    if (registers_.context[context].tex0 != value) {
        registers_.context[context].tex0 = value;
        description_.valid = false;
    }
    if (isIndexed(bits(value, 20, 6))) loadClut(value);
}

void Gs::loadClut(uint64_t tex0) {
    const uint32_t cbp = bits(tex0, 37, 14), cpsm = bits(tex0, 51, 4), csa = bits(tex0, 56, 5);
    bool load = false;
    switch (bits(tex0, 61, 3)) {
        case 1: load = true; break;
        case 2: load = true; cbp0_ = cbp; break;
        case 3: load = true; cbp1_ = cbp; break;
        case 4: load = cbp0_ != cbp; cbp0_ = cbp; break;
        case 5: load = cbp1_ != cbp; cbp1_ = cbp; break;
        default: break;
    }
    if (!load) return;
    spill();
    if (bits(tex0, 55, 1)) {
        report_.note("CLUT CSM2 (não carregada)");
        return;
    }
    if (cpsm != PSMCT32 && cpsm != PSMCT16 && cpsm != PSMCT16S) {
        report_.note("formato de CLUT não suportado");
        return;
    }
    const unsigned entries = bits(tex0, 20, 6) == PSMT4 || bits(tex0, 20, 6) == 0x24 ||
                             bits(tex0, 20, 6) == 0x2C ? 16 : 256;
    Span source = spanOf(cpsm, cbp, 1, entries == 16 ? Rect{0, 0, 8, 2} : Rect{0, 0, 16, 16});
    if (!batch_.empty() && (drawnPages() & source.pages).any()) submit();
    writeback(source);
    settle(source);
    Clut next = clut_;
    next.load(memory_, cbp, cpsm, csa, entries);
    if (next.generation() == clut_.generation()) return;
    submit();  // pending primitives use the CLUT as it was
    clut_ = next;
}

bool Gs::narrowed(unsigned count) {
    const ContextRegisters& context = registers_.context[bits(registers_.prim, 9, 1)];
    if (path_ != 1 || bits(context.frame, 0, 9)) return false;
    const int offset = static_cast<int>(bits(context.xyoffset, 0, 16)), width = static_cast<int>(bits(context.frame, 16, 6)) * 64 * 16;
    int low = width, high = 0;
    for (unsigned i = 0; i < count; ++i) {
        const Queued& v = queue_[slot_[i]];
        const bool shape = v.z == 400 && !bits(registers_.prim, 4, 1);  // the outlines and areas of the Flash menus
        if (v.z != 0 && v.z != 10 && v.z != 0xFFFFFFFF && !shape) return false;
        low = std::min(low, static_cast<int>(v.x) - offset), high = std::max(high, static_cast<int>(v.x) - offset);
    }
    if (low <= 0 && high >= width) return false;
    float center = static_cast<float>(width / 2);
    if (hudSides_) {  // what stands on the two pedestals of the background, which has the whole width
        const int middle = (low + high) / 2, top = static_cast<int>(bits(context.xyoffset, 32, 16));
        int y = 0;
        for (unsigned i = 0; i < count; ++i) y += (static_cast<int>(queue_[slot_[i]].y) - top) / static_cast<int>(count);
        const bool level = y > 448 * 16 * 13 / 100 && y < 448 * 16 * 88 / 100;  // neither the title nor the buttons
        if (level && middle < width * 32 / 100) center = static_cast<float>(width) * 0.155f;
        if (level && middle > width * 68 / 100) center = static_cast<float>(width) * 0.845f;
    }
    for (unsigned i = 0; i < count; ++i) {
        narrow_[i] = queue_[slot_[i]];
        narrow_[i].x = static_cast<uint32_t>(offset + std::lround(center + (static_cast<float>(static_cast<int>(narrow_[i].x) - offset) - center) * hudAcross_));
        narrow_[i].serial = 0;
    }
    return true;
}

// The game draws the scene, and then the map, the bars and the texts, each with one depth, in front of everything, and narrower than the picture (what
// has the whole width is a fade or a copy of the picture). `low` and `high` as XYZ has them.
bool Gs::overScene(uint32_t z, int low, int high) const {
    const ContextRegisters& context = registers_.context[bits(registers_.prim, 9, 1)];
    if (path_ == 2 || bits(context.frame, 0, 9) || bits(context.test, 17, 2) != 1 || (z != 0 && z != 10 && z != 0xFFFFFFFF)) return false;
    const int offset = static_cast<int>(bits(context.xyoffset, 0, 16)), width = static_cast<int>(bits(context.frame, 16, 6)) * 64 * 16;
    return low > offset || high < offset + width;
}

void Gs::light() {
    submit();
    if (!scene_) return;
    spill();
    lit_ = true;
    const auto find = [&](uint32_t psm, bool (*other)(const Surface&)) {
        return std::find_if(surfaces_.begin(), surfaces_.end(), [&](const Surface& s) { return s.psm == psm && s.bw == 20 && other(s); });
    };
    const auto color = find(PSMCT16, [](const Surface& s) { return s.bp == 0; });
    const auto depth = find(PSMZ16, [](const Surface&) { return true; });
    if (color == surfaces_.end() || depth == surfaces_.end() || color->width != depth->width || color->height != depth->height) return;
    backend_.light(color->id, depth->id, lens_);
    color->serial = ++serials_;
    const Rect whole{0, 0, color->width, color->height};
    color->dirty.add(whole);
    drawn_[{color->psm, color->bp, color->bw}].add(whole);
    ++report_.lit;
}

void Gs::kick(uint32_t x, uint32_t y, uint32_t z, bool drawing) {
    const unsigned kind = registers_.prim & 7;
    const unsigned needed = kVerticesPerPrimitive[kind];
    if (!needed) {
        if (drawing) {
            ++report_.kicked;
            ++report_.discarded["tipo de primitiva reservado"];
        }
        return;
    }
    Queued& v = queue_[slot_[queued_++]];
    static_cast<Vertex&>(v) = vertex_;
    v.x = x, v.y = y, v.z = z;
    v.serial = 0;
    if (queued_ < needed) return;

    if (drawing && lens_.distance > 0 && !lit_ && path_ != 2) {
        int low = INT32_MAX, high = INT32_MIN;
        for (unsigned i = 0; i < needed; ++i) low = std::min(low, static_cast<int>(queue_[slot_[i]].x)), high = std::max(high, static_cast<int>(queue_[slot_[i]].x));
        if (overScene(z, low, high)) light();
    }
    if (drawing && hudAcross_ != 1 && narrowed(needed)) {
        const Vertex* const vertices[2] = {&narrow_[0], &narrow_[1]};
        if (needed == 3) triangle(narrow_[0], narrow_[1], narrow_[2]);
        else emit(kind, vertices, needed);
    } else if (drawing && needed == 3) {
        triangle(queue_[slot_[0]], queue_[slot_[1]], queue_[slot_[2]]);
    } else if (drawing) {
        const Vertex* const vertices[2] = {&queue_[slot_[0]], &queue_[slot_[1]]};
        emit(kind, vertices, needed);
    }

    if (kind == kLineStrip) {
        std::swap(slot_[0], slot_[1]);
        queued_ = 1;
    } else if (kind == kTriangleStrip) {
        const uint8_t oldest = slot_[0];
        slot_[0] = slot_[1], slot_[1] = slot_[2], slot_[2] = oldest;
        queued_ = 2;
    } else if (kind == kTriangleFan) {
        std::swap(slot_[1], slot_[2]);
        queued_ = 2;
    } else {
        queued_ = 0;
    }
}

namespace {

// Texels of one axis that sampling between `low` and `high` can touch, after wrapping.
void texelRange(float low, float high, int size, uint32_t wrap, int minimum, int maximum, int& first, int& last) {
    if (wrap == 3) {  // region repeat: (u & MIN) | MAX
        first = maximum;
        last = (maximum | minimum) + 1;
        return;
    }
    const int bottom = wrap == 2 ? minimum : 0;
    const int top = wrap == 2 ? maximum : size - 1;
    if (!(low > -65536.0f) || !(high < 65536.0f)) {
        first = bottom;
        last = top + 1;
        return;
    }
    int a = static_cast<int>(std::floor(low - 0.5f));
    int b = static_cast<int>(std::floor(high + 0.5f));
    if (wrap == 0 && (a < 0 || b >= size)) {
        a = 0;
        b = size - 1;
    }
    first = std::clamp(a, bottom, std::max(bottom, top));
    last = std::clamp(b, first, std::max(first, top)) + 1;
}

constexpr size_t kMostMends = 1 << 14;
constexpr uint32_t kPageBits = 8192 * 8;

// The pixel of a page, x | y << 8, that is at a position of local memory.
uint32_t placeInPage(uint32_t psm, uint32_t position) {
    static std::map<uint32_t, std::vector<uint16_t>> tables;
    std::vector<uint16_t>& table = tables[psm];
    if (table.empty()) {
        const uint32_t height = psmIs16(psm) ? 64 : 32;
        table.resize(64 * height);
        for (uint32_t y = 0; y < height; ++y)
            for (uint32_t x = 0; x < 64; ++x) table[Memory::address(psm, 0, 1, x, y)] = static_cast<uint16_t>(x | y << 8);
    }
    return table[position];
}

}  // namespace

// What the current registers mean for a primitive, or why it cannot be drawn.
void Gs::describe() {
    Description& d = description_;
    if (d.valid) return;
    d.valid = true;
    d.serial = ++serial_;
    d.notes.clear();
    d.drawn.clear();
    d.discard = d.coarseDepth = nullptr;
    d.mayFeedback = false;
    d.attributes = static_cast<uint32_t>(registers_.prmodecont ? registers_.prim : (registers_.prmode | (registers_.prim & 7)));
    describeNow(d);
}

void Gs::describeNow(Description& d) {
    const Registers& r = registers_;
    const uint32_t attributes = d.attributes;
    const ContextRegisters& c = r.context[bits(attributes, 9, 1)];
    const auto discard = [&](const std::string& why) { d.discard = &report_.discarded[why]; };
    const auto note = [&](const char* what) { d.notes.push_back(&report_.unsupported[what]); };
    PixelState& s = d.state;
    std::memset(&s, 0, sizeof s);

    Target& target = d.target;
    target = Target{};
    target.fbp = bits(c.frame, 0, 9) * 32;
    target.fbw = bits(c.frame, 16, 6);
    target.fpsm = bits(c.frame, 24, 6);
    if (!target.fbw) {
        discard("FRAME com largura zero");
        return;
    }
    if (target.fpsm != PSMCT32 && target.fpsm != PSMCT24 && target.fpsm != PSMCT16 && target.fpsm != PSMCT16S) {
        discard("formato de framebuffer não suportado: " + std::to_string(target.fpsm));
        return;
    }
    if (psmIs16(target.fpsm)) s.flags |= kTarget16;
    if (target.fpsm == PSMCT24) s.flags |= kTarget24;
    s.frameMask = bits(c.frame, 32, 32);

    s.scissor[0] = static_cast<int32_t>(bits(c.scissor, 0, 11));
    s.scissor[1] = static_cast<int32_t>(bits(c.scissor, 32, 11));
    s.scissor[2] = std::min<int32_t>(static_cast<int32_t>(bits(c.scissor, 16, 11)) + 1,
                                     static_cast<int32_t>(target.fbw * 64));
    s.scissor[3] = static_cast<int32_t>(bits(c.scissor, 48, 11)) + 1;
    d.height = s.scissor[3];
    d.offsetX = static_cast<int>(bits(c.xyoffset, 0, 16)), d.offsetY = static_cast<int>(bits(c.xyoffset, 32, 16));
    d.gouraud = bits(attributes, 3, 1) != 0;

    const uint64_t test = c.test;
    if (bits(test, 0, 1)) {
        s.flags |= kAlphaTest;
        s.alphaFunction = bits(test, 1, 3);
        s.alphaReference = bits(test, 4, 8);
        s.alphaFail = bits(test, 12, 2);
    }
    if (bits(test, 14, 1) && target.fpsm != PSMCT24) {
        s.flags |= kDestAlphaTest;
        if (bits(test, 15, 1)) s.flags |= kDestAlphaMode;
    }
    s.depthFunction = bits(test, 16, 1) ? bits(test, 17, 2) : 1;
    // With alpha test NEVER only AFAIL=ZB_ONLY still writes depth.
    const bool neverWritesZ = (s.flags & kAlphaTest) && s.alphaFunction == 0 && s.alphaFail != 2;
    const bool depthWrite = !bits(c.zbuf, 32, 1) && s.depthFunction != 0 && !neverWritesZ;
    const bool depthRead = s.depthFunction != 1;
    if (depthWrite || depthRead) {
        target.useZ = 1;
        target.zbp = bits(c.zbuf, 0, 9) * 32;
        target.zpsm = 0x30 | bits(c.zbuf, 24, 4);
        if (!psmSupported(target.zpsm)) {
            discard("formato de Z não suportado: " + std::to_string(target.zpsm));
            return;
        }
        s.flags |= kDepth;
        if (depthWrite) s.flags |= kDepthWrite;
        s.depthMax = target.zpsm == PSMZ32 ? 0xFFFFFFFFu : target.zpsm == PSMZ24 ? 0xFFFFFFu : 0xFFFFu;
    }

    if (bits(attributes, 6, 1)) {
        s.flags |= kBlend;
        s.blendA = bits(c.alpha, 0, 2);
        s.blendB = bits(c.alpha, 2, 2);
        s.blendC = bits(c.alpha, 4, 2);
        s.blendD = bits(c.alpha, 6, 2);
        s.blendFix = bits(c.alpha, 32, 8);
        if (r.pabe & 1) s.flags |= kPerPixelAlphaBlend;
    }
    if (r.colclamp & 1) s.flags |= kColorClamp;
    if (r.scanmsk & 2) s.flags |= r.scanmsk & 1 ? kSkipOdd : kSkipEven;
    if (c.fba & 1) s.flags |= kForceAlpha;
    if ((r.dthe & 1) && psmIs16(target.fpsm)) {
        s.flags |= kDither | (r.dimx & 8 ? kEven : 0);
        for (unsigned i = 0; i < 16; ++i) {
            const int value = static_cast<int>(bits(r.dimx, 4 * i, 3));
            s.dither[i] = value >= 4 ? value - 8 : value;
        }
    }

    TextureState& t = d.texture;
    t = TextureState{};
    if (bits(attributes, 4, 1)) {
        t.used = 1;
        t.tbp = bits(c.tex0, 0, 14);
        t.tbw = bits(c.tex0, 14, 6);
        t.psm = bits(c.tex0, 20, 6);
        t.width = 1u << std::min(bits(c.tex0, 26, 4), 10u);
        t.height = 1u << std::min(bits(c.tex0, 30, 4), 10u);
        if (!psmSupported(t.psm)) {
            discard("formato de textura não suportado: " + std::to_string(t.psm));
            return;
        }
        if (isIndexed(t.psm)) {
            t.cpsm = bits(c.tex0, 51, 4);
            t.csa = bits(c.tex0, 56, 5);
        }
        if (isIndexed(t.psm) || t.psm == PSMCT24 || psmIs16(t.psm)) t.texa = r.texa;
        s.flags |= kTextured;
        if (bits(attributes, 8, 1)) s.flags |= kTexelCoords;
        if (bits(c.tex0, 34, 1)) s.flags |= kTextureAlpha;
        s.textureFunction = bits(c.tex0, 35, 2);
        s.textureWidth = static_cast<int32_t>(t.width);
        s.textureHeight = static_cast<int32_t>(t.height);
        const uint32_t magnify = bits(c.tex1, 5, 1), minify = bits(c.tex1, 6, 3);
        if (magnify) s.flags |= kBilinear;
        if ((minify == 1 || minify >= 4) != (magnify != 0))
            note("filtro de redução diferente do de ampliação (usado o de ampliação)");
        if (bits(c.tex1, 2, 3)) note("mipmap (usado só o nível 0)");
        s.wrapU = bits(c.clamp, 0, 2);
        s.wrapV = bits(c.clamp, 2, 2);
        s.minU = static_cast<int32_t>(bits(c.clamp, 4, 10));
        s.maxU = static_cast<int32_t>(bits(c.clamp, 14, 10));
        s.minV = static_cast<int32_t>(bits(c.clamp, 24, 10));
        s.maxV = static_cast<int32_t>(bits(c.clamp, 34, 10));
    }

    const auto drawnNote = [&](const char* what) { d.drawn.push_back(&report_.unsupported[what]); };
    if (bits(attributes, 5, 1)) drawnNote("névoa (fog) ignorada");
    if (bits(attributes, 7, 1)) {  // the game only has it in blended lines without a texture
        const uint32_t kind = attributes & 7;
        if ((kind == kLine || kind == kLineStrip) && (s.flags & (kBlend | kTextured)) == kBlend) s.flags = (s.flags | kCoverage) & ~kDepthWrite;
        else drawnNote("antialias (AA1) ignorado");
    }
    if (target.useZ && target.zbp == target.fbp) drawnNote("cor e Z no mesmo endereço");
    if ((s.flags & kDepth) && s.depthMax > 0xFFFF)
        d.coarseDepth = &report_.unsupported["Z de 24/32 bits interpolado em float (precisão reduzida)"];

    if (s.flags & kTextured) {
        Rect all;
        texelRange(-INFINITY, INFINITY, s.textureWidth, s.wrapU, s.minU, s.maxU, all.x0, all.x1);
        texelRange(-INFINITY, INFINITY, s.textureHeight, s.wrapV, s.minV, s.maxV, all.y0, all.y1);
        PageSet drawn = Memory::pages(target.fpsm, target.fbp, target.fbw, s.scissor[0], s.scissor[1], s.scissor[2], s.scissor[3]);
        if (s.flags & kDepthWrite)
            drawn |= Memory::pages(target.zpsm, target.zbp, target.fbw, s.scissor[0], s.scissor[1], s.scissor[2], s.scissor[3]);
        d.allTexels = all;
        d.mayFeedback = (drawn & Memory::pages(t.psm, t.tbp, t.tbw, all.x0, all.y0, all.x1, all.y1)).any();
    }
}

// Whether the texels, in the pages `source`, are where the current target has the pixels of `drawn`.
bool Gs::reads(const PageSet& source, const Rect& texels, const Rect& drawn) const {
    const TextureState& t = description_.texture;
    const Target& target = description_.target;
    const bool writesZ = (description_.state.flags & kDepthWrite) != 0;
    PageSet pages = Memory::pages(target.fpsm, target.fbp, target.fbw, drawn.x0, drawn.y0, drawn.x1, drawn.y1);
    if (writesZ) pages |= Memory::pages(target.zpsm, target.zbp, target.fbw, drawn.x0, drawn.y0, drawn.x1, drawn.y1);
    if (!(source & pages).any()) return false;
    const std::shared_ptr<const BlockSet> sampled = blocksOf(t.psm, t.tbp, t.tbw, texels);  // the next one may take its place
    const PageSet both = source & pages;
    return shareBlock(*sampled, *blocksOf(target.fpsm, target.fbp, target.fbw, drawn), both) ||
           (writesZ && shareBlock(*sampled, *blocksOf(target.zpsm, target.zbp, target.fbw, drawn), both));
}

// Puts a primitive that draws on `area` and samples `texels` in the pending batch, or starts another.
void Gs::join(const Rect& area, const Rect& texels, bool mesh) {
    const Description& next = description_;
    bool compatible = !(mesh ? batch_.meshes.empty() : batch_.vertices.empty()) &&
                      (batch_.serial == next.serial ||
                       (batch_.target == next.target && batch_.texture == next.texture && batch_.height == next.height &&
                        std::memcmp(&batch_.state, &next.state, sizeof(PixelState)) == 0));
    if (next.mayFeedback) {
        const PageSet source = Memory::pages(next.texture.psm, next.texture.tbp, next.texture.tbw, texels.x0, texels.y0, texels.x1, texels.y1);
        // Pages are a cheap first test; blocks decide (an unaligned texture can share a page with
        // the target without sharing a pixel).
        if (reads(source, texels, area)) report_.note("primitiva que lê como textura o que ela mesma desenha (vê a imagem anterior a ela)");
        if (compatible && reads(source, texels, batch_.area)) {
            compatible = false;
            ++report_.feedbackSplits;
        }
    }
    if (!compatible) {
        submit();
        batch_.state = next.state;
        batch_.target = next.target;
        batch_.texture = next.texture;
        batch_.height = next.height;
    }
    batch_.serial = next.serial;
    batch_.area.add(area);
    batch_.texels.add(texels);
}

void Gs::triangle(Queued& a, Queued& b, Queued& c) {
    ++report_.kicked;
    describe();
    const Description& next = description_;
    for (uint64_t* note : next.notes) ++*note;
    if (next.discard) {
        ++*next.discard;
        return;
    }
    const PixelState& s = next.state;
    const bool textured = (s.flags & kTextured) != 0;
    // Pixels whose sample point is inside the bounding box.
    const Rect area{std::max(s.scissor[0], (static_cast<int>(std::min(std::min(a.x, b.x), c.x)) - next.offsetX + 15) >> 4),
                    std::max(s.scissor[1], (static_cast<int>(std::min(std::min(a.y, b.y), c.y)) - next.offsetY + 15) >> 4),
                    std::min(s.scissor[2], (static_cast<int>(std::max(std::max(a.x, b.x), c.x)) - next.offsetX + 15) >> 4),
                    std::min(s.scissor[3], (static_cast<int>(std::max(std::max(a.y, b.y), c.y)) - next.offsetY + 15) >> 4)};
    if (area.empty()) {
        if (!noPixels_) noPixels_ = &report_.discarded["sem pixel dentro do scissor"];
        ++*noPixels_;
        return;
    }
    const auto convert = [&](Queued& v) {
        if (v.serial == next.serial) return;
        v.serial = next.serial, v.batch = ~0ull;
        GpuVertex& g = v.gpu;
        g.x = static_cast<float>(static_cast<int>(v.x) - next.offsetX) / 16.0f + 0.5f;
        g.y = static_cast<float>(static_cast<int>(v.y) - next.offsetY) / 16.0f + 0.5f;
        g.flatZ = s.depthMax ? std::min(v.z, s.depthMax) : v.z;
        g.z = static_cast<float>(g.flatZ);
        for (unsigned i = 0; i < 4; ++i) g.color[i] = static_cast<uint16_t>(v.color[i] << 8);
        if (!textured)
            g.s = g.t = 0, g.q = 1;
        else if (s.flags & kTexelCoords)
            g.s = static_cast<float>(v.u) / 16.0f, g.t = static_cast<float>(v.v) / 16.0f, g.q = 1;
        else
            g.s = v.s * static_cast<float>(s.textureWidth), g.t = v.t * static_cast<float>(s.textureHeight), g.q = v.q;
        v.texelU = g.s / g.q, v.texelV = g.t / g.q;
        v.texelValid = g.q > 0 && v.texelU == v.texelU && v.texelV == v.texelV;
    };
    convert(a), convert(b), convert(c);
    const bool flatZ = a.z == b.z && a.z == c.z;

    Rect texels;
    if (textured) {
        const Rect& all = next.allTexels;
        const Rect& have = batch_.texels;
        if (!next.mayFeedback && batch_.serial == next.serial && !batch_.vertices.empty() && have.x0 <= all.x0 && have.y0 <= all.y0 && have.x1 >= all.x1 &&
            have.y1 >= all.y1) {
            texels = all;  // nothing more to find out
        } else {
            float lowU = -INFINITY, highU = INFINITY, lowV = -INFINITY, highV = INFINITY;
            if (a.texelValid && b.texelValid && c.texelValid) {
                lowU = std::min(std::min(a.texelU, b.texelU), c.texelU), highU = std::max(std::max(a.texelU, b.texelU), c.texelU);
                lowV = std::min(std::min(a.texelV, b.texelV), c.texelV), highV = std::max(std::max(a.texelV, b.texelV), c.texelV);
            }
            texelRange(lowU, highU, s.textureWidth, s.wrapU, s.minU, s.maxU, texels.x0, texels.x1);
            texelRange(lowV, highV, s.textureHeight, s.wrapV, s.minV, s.maxV, texels.y0, texels.y1);
        }
    }
    for (uint64_t* note : next.drawn) ++*note;
    if (next.coarseDepth && !flatZ) ++*next.coarseDepth;
    join(area, texels);
    // Below 2^24 a float holds the depth, and three equal ones interpolate to the same: the vertices can serve the next triangles too.
    const bool exact = flatZ && c.gpu.flatZ >= 1u << 24;
    uint32_t* const index = batch_.indices.grow(3);
    if (next.gouraud && !exact) {
        const auto place = [this](Queued& v) {
            if (v.batch != clock_) {
                v.batch = clock_, v.index = static_cast<uint32_t>(batch_.vertices.size());
                batch_.vertices.push_back(v.gpu);
            }
            return v.index;
        };
        index[0] = place(a), index[1] = place(b), index[2] = place(c);
    } else {
        for (uint32_t i = 0; i < 3; ++i) index[i] = static_cast<uint32_t>(batch_.vertices.size()) + i;
        GpuVertex* const out = batch_.vertices.grow(3);
        out[0] = a.gpu, out[1] = b.gpu, out[2] = c.gpu;
        if (exact) out[0].z = out[1].z = out[2].z = -1;
        if (!next.gouraud) std::memcpy(out[0].color, c.gpu.color, sizeof c.gpu.color), std::memcpy(out[1].color, c.gpu.color, sizeof c.gpu.color);
    }
    const unsigned kind = registers_.prim & 7;
    if (!drawnByKind_[kind]) drawnByKind_[kind] = &report_.drawn[kPrimitiveNames[kind]];
    ++*drawnByKind_[kind];
}

// A triangle strip that the graphics card transforms. Where its vertices will be is not known here: the batch covers the whole scissor.
void Gs::mesh(const MeshPiece& asked) {
    const std::vector<MeshVertex> kept = hudAcross_ < 0.5f ? keepGuarded(asked) : std::vector<MeshVertex>{};  // up to 21:9 nothing is missing in sight
    const MeshPiece piece{asked.run, asked.matrices, asked.matrixCount, kept.empty() ? asked.vertices : kept.data(), kept.empty() ? asked.count : kept.size()};
    const auto& [run, matrices, matrixCount, vertices, count] = piece;
    path_ = 0;
    write(kPRIM, run.prim);
    describe();
    const Description& next = description_;
    const PixelState& s = next.state;
    const bool known = backend_.drawsMeshes() && !next.discard && next.gouraud && (s.flags & kTextured) && (s.flags & kTexelCoords) &&
                       s.depthMax && s.depthMax < 1u << 24 && (run.prim & 7) == kTriangleStrip;
    const auto here = [&] {
        const std::vector<uint8_t> packet = meshPacket(piece);
        transfer(0, packet.data(), packet.size());
    };
    if (!known) return here();
    stripIndices_.clear();
    uint32_t* const indices = stripIndices_.grow(3 * count);
    size_t drawn = 0;
    static_assert(offsetof(MeshVertex, u) == 6 && offsetof(MeshVertex, v) == 14);
    // SSE2 only compares signed halves: moved by 0x8000 they keep the order.
    const __m128i middle = _mm_set1_epi16(-0x8000);
    __m128i low = _mm_set1_epi16(0x7FFF), high = middle;
    for (size_t i = 0; i < count; ++i) {
        const __m128i half = _mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(&vertices[i])), middle);
        low = _mm_min_epi16(low, half), high = _mm_max_epi16(high, half);
        if (i < 2) continue;
        uint32_t* const index = indices + 3 * drawn;  // the next one goes over it when this vertex does not finish a triangle
        index[0] = static_cast<uint32_t>(i - 2), index[1] = static_cast<uint32_t>(i - 1), index[2] = static_cast<uint32_t>(i);
        drawn += !(vertices[i].run & kNoTriangle);
    }
    if (!drawn) return;
    low = _mm_xor_si128(low, middle), high = _mm_xor_si128(high, middle);
    int lowU = _mm_extract_epi16(low, 3), highU = _mm_extract_epi16(high, 3), lowV = _mm_extract_epi16(low, 7), highV = _mm_extract_epi16(high, 7);
    Rect texels;
    if (run.reflection != kNoReflection) lowU = lowV = 0, highU = highV = 0x3FFF;  // only the graphics card knows
    texelRange(lowU / 16.0f, highU / 16.0f, s.textureWidth, s.wrapU, s.minU, s.maxU, texels.x0, texels.x1);
    texelRange(lowV / 16.0f, highV / 16.0f, s.textureHeight, s.wrapV, s.minV, s.maxV, texels.y0, texels.y1);
    const Rect area{s.scissor[0], s.scissor[1], s.scissor[2], s.scissor[3]};
    // It could sample what the batch draws: that depends on where each triangle is.
    if (next.mayFeedback && reads(Memory::pages(next.texture.psm, next.texture.tbp, next.texture.tbw, texels.x0, texels.y0, texels.x1, texels.y1), texels, area)) return here();
    join(area, texels, true);
    const uint32_t base = static_cast<uint32_t>(batch_.meshes.size()), place = static_cast<uint32_t>(batch_.runs.size()), first = static_cast<uint32_t>(batch_.matrices.size());
    MeshRun& own = *batch_.runs.grow(1);
    own = run;
    own.offsetX = next.offsetX, own.offsetY = next.offsetY, own.depthMax = s.depthMax;
    std::memcpy(batch_.matrices.grow(matrixCount), matrices, matrixCount * sizeof *matrices);
    MeshVertex* const to = batch_.meshes.grow(count);
    for (size_t i = 0; i < count; ++i) {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&to[i]), _mm_loadu_si128(reinterpret_cast<const __m128i*>(&vertices[i])));
        to[i].run = place, to[i].matrix = vertices[i].matrix + first;
    }
    uint32_t* const out = batch_.indices.grow(3 * drawn);
    for (size_t i = 0; i < 3 * drawn; ++i) out[i] = base + indices[i];
    for (uint64_t* note : next.drawn) *note += drawn;
    for (uint64_t* note : next.notes) *note += drawn;
    if (!drawnByKind_[kTriangleStrip]) drawnByKind_[kTriangleStrip] = &report_.drawn[kPrimitiveNames[kTriangleStrip]];
    *drawnByKind_[kTriangleStrip] += drawn, report_.kicked += drawn;
    ++report_.meshes;
}

// Can a triangle of the pending meshes reach a texel of `span` that a surface has and memory lacks? Only the texture coordinates say: it may answer yes
// for a triangle that is not in the picture.
bool Gs::meshesSample(const Span& span) const {
    constexpr int kCell = 8;  // no block is smaller
    BlockSet live, late;
    for (const Surface& s : surfaces_)
        if (!s.dirty.empty()) live |= s.blocks;
    for (const Surface& l : late_) late |= l.blocks;
    const Rect& r = span.r;
    const int left = r.x0 / kCell, top = r.y0 / kCell, across = (r.x1 - 1) / kCell - left + 1, down = (r.y1 - 1) / kCell - top + 1;
    std::vector<uint8_t> marked(static_cast<size_t>(across) * down);
    const uint32_t width = psmTransferBits(span.psm), perBlock = 2048 / (width == 24 ? 32 : width);
    for (int y = 0; y < down; ++y)
        for (int x = 0; x < across; ++x) {
            const int px = (left + x) * kCell, py = (top + y) * kCell;
            const uint32_t block = Memory::address(span.psm, span.bp, span.bw, px, py) / perBlock;
            marked[y * across + x] = live[block] || (late[block] && !written_->full(span.psm, span.bp, span.bw, px, py, px + kCell, py + kCell, late));
        }
    const PixelState& s = batch_.state;
    const uint32_t* const index = batch_.indices.data();
    for (size_t i = 0; i < batch_.indices.size(); i += 3) {
        const MeshVertex &a = batch_.meshes.data()[index[i]], &b = batch_.meshes.data()[index[i + 1]], &c = batch_.meshes.data()[index[i + 2]];
        if (batch_.runs.data()[a.run].reflection != kNoReflection) {
            if (std::find(marked.begin(), marked.end(), 1) != marked.end()) return true;
            continue;
        }
        Rect t;
        texelRange(std::min({a.u, b.u, c.u}) / 16.0f, std::max({a.u, b.u, c.u}) / 16.0f, s.textureWidth, s.wrapU, s.minU, s.maxU, t.x0, t.x1);
        texelRange(std::min({a.v, b.v, c.v}) / 16.0f, std::max({a.v, b.v, c.v}) / 16.0f, s.textureHeight, s.wrapV, s.minV, s.maxV, t.y0, t.y1);
        const int x0 = std::max(t.x0 / kCell - left, 0), x1 = std::min((t.x1 - 1) / kCell - left, across - 1);
        const int y0 = std::max(t.y0 / kCell - top, 0), y1 = std::min((t.y1 - 1) / kCell - top, down - 1);
        for (int y = y0; y <= y1; ++y)
            for (int x = x0; x <= x1; ++x)
                if (marked[y * across + x]) return true;
    }
    return false;
}

// The line after the last one that the pending meshes can touch.
int Gs::meshBottom() const {
    const vu::Rounding rounding;
    int bottom = INT_MIN;
    for (size_t i = 0; i < batch_.meshes.size(); ++i) {
        const MeshVertex& vertex = batch_.meshes.data()[i];
        const MeshRun& run = batch_.runs.data()[vertex.run & ~kNoTriangle];
        const MeshPoint point = transform(run, batch_.matrices.data()[vertex.matrix], vertex);
        if (!point.outside) bottom = std::max(bottom, (static_cast<int>(point.place[1] & 0xFFFF) - run.offsetY + 15) >> 4);
    }
    return bottom;
}

// Transforms the pending meshes here after all: what they sample depends on where they are.
void Gs::flatten() {
    const vu::Rounding rounding;
    std::vector<bool> outside(batch_.meshes.size());
    GpuVertex* const out = batch_.vertices.grow(batch_.meshes.size());
    for (size_t i = 0; i < batch_.meshes.size(); ++i) {
        const MeshVertex& from = batch_.meshes.data()[i];
        const MeshRun& run = batch_.runs.data()[from.run];
        const MeshPoint point = transform(run, batch_.matrices.data()[from.matrix], from);
        GpuVertex& v = out[i];
        v.x = static_cast<float>(static_cast<int>(point.place[0] & 0xFFFF) - run.offsetX) / 16 + 0.5f;
        v.y = static_cast<float>(static_cast<int>(point.place[1] & 0xFFFF) - run.offsetY) / 16 + 0.5f;
        v.flatZ = std::min(point.place[2] >> 4 & 0xFFFFFF, run.depthMax), v.z = static_cast<float>(v.flatZ);
        for (int c = 0; c < 4; ++c) v.color[c] = static_cast<uint16_t>((point.color[c] & 255) << 8);
        v.s = point.texel[0] / 16.0f, v.t = point.texel[1] / 16.0f, v.q = 1;
        outside[i] = point.outside;
    }
    std::vector<uint32_t> kept;
    const uint32_t* const index = batch_.indices.data();
    for (size_t i = 0; i < batch_.indices.size(); i += 3)
        if (!outside[index[i]] && !outside[index[i + 1]] && !outside[index[i + 2]]) kept.insert(kept.end(), index + i, index + i + 3);
    batch_.indices.clear();
    std::copy(kept.begin(), kept.end(), batch_.indices.grow(kept.size()));
    batch_.meshes.clear(), batch_.runs.clear(), batch_.matrices.clear();
    ++report_.flattened;
}

// A whole triangle strip as the VU1 programs send it: UV, RGBAQ and XYZF2, in this order, with or without empty registers between them. The same
// as kick() and triangle() with each vertex, four numbers at a time. False, with nothing done, when it is not such a strip or when its triangles
// may need one another's pixels.
__attribute__((target("sse4.1"))) bool Gs::strip(const Path& path, const uint8_t* data, size_t count) {
    if (count < 3 || path.index || queued_ || (registers_.prim & 7) != kTriangleStrip || (hudAcross_ != 1 && path_ == 1)) return false;
    size_t places[3] = {}, found = 0;
    const uint8_t order[3] = {kUV, kRGBAQ, kXYZF2};
    for (unsigned i = 0; i < path.count; ++i) {
        if (path.regs[i] == kNOP) continue;
        if (found == 3 || path.regs[i] != order[found]) return false;
        places[found++] = 16 * i;
    }
    if (found != 3) return false;
    if (lens_.distance > 0 && !lit_) {  // a piece of the HUD goes to kick(), which knows where it is
        uint32_t depth;
        std::memcpy(&depth, data + places[2] + 8, sizeof depth);
        if (overScene(depth >> 4 & 0xFFFFFF, INT32_MAX, INT32_MIN)) return false;
    }
    describe();
    const Description& next = description_;
    const PixelState& s = next.state;
    // Below 2^24 a float holds the depth: see triangle().
    if (next.discard || !next.gouraud || !(s.flags & kTextured) || !(s.flags & kTexelCoords) || !s.depthMax || s.depthMax >= 1u << 24) return false;

    stripVertices_.clear(), stripIndices_.clear();
    GpuVertex* const vertices = stripVertices_.grow(count);
    uint32_t* const indices = stripIndices_.grow(3 * count);
    const size_t stride = 16 * path.count;
    const __m128i offset = _mm_setr_epi32(next.offsetX, next.offsetY, 0, 0), low16 = _mm_setr_epi32(0xFFFF, 0xFFFF, 0, 0), round = _mm_set1_epi32(15);
    const __m128i topLeft = _mm_setr_epi32(s.scissor[0], s.scissor[1], 0, 0), bottomRight = _mm_setr_epi32(s.scissor[2], s.scissor[3], 1, 1);
    const __m128 sixteenth = _mm_set1_ps(1.0f / 16), half = _mm_setr_ps(0.5f, 0.5f, 0, 0);
    __m128i corner[3] = {}, low = _mm_set1_epi32(INT32_MAX), high = _mm_set1_epi32(INT32_MIN);
    __m128 texel[3] = {}, lowTexel = _mm_set1_ps(INFINITY), highTexel = _mm_set1_ps(-INFINITY);
    size_t received = 0, drawn = 0, sloped = 0;
    for (size_t i = 0; i < count; ++i, data += stride) {
        const __m128i position = _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + places[2]));
        const uint32_t depth = std::min(static_cast<uint32_t>(_mm_extract_epi32(position, 2)) >> 4 & 0xFFFFFF, s.depthMax);
        const __m128i shifted = _mm_sub_epi32(_mm_and_si128(position, low16), offset);
        const __m128i color = _mm_slli_epi32(_mm_and_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(data + places[1])), _mm_set1_epi32(255)), 8);
        const __m128i uv = _mm_and_si128(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(data + places[0])), _mm_set1_epi32(0x3FFF));
        GpuVertex& v = vertices[i];
        _mm_storel_pi(reinterpret_cast<__m64*>(&v.x), _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(shifted), sixteenth), half));
        v.z = static_cast<float>(static_cast<int>(depth)), v.flatZ = depth;
        _mm_storel_epi64(reinterpret_cast<__m128i*>(v.color), _mm_packus_epi32(color, color));
        texel[i % 3] = _mm_mul_ps(_mm_cvtepi32_ps(uv), sixteenth);
        _mm_storel_pi(reinterpret_cast<__m64*>(&v.s), texel[i % 3]);
        v.q = 1;
        corner[i % 3] = _mm_srai_epi32(_mm_add_epi32(shifted, round), 4);
        if (i < 2 || _mm_extract_epi32(position, 3) & 0x8000) continue;
        ++received;
        // Pixels whose sample point is inside the bounding box.
        const __m128i first = _mm_max_epi32(topLeft, _mm_min_epi32(_mm_min_epi32(corner[0], corner[1]), corner[2]));
        const __m128i last = _mm_min_epi32(bottomRight, _mm_max_epi32(_mm_max_epi32(corner[0], corner[1]), corner[2]));
        if ((_mm_movemask_epi8(_mm_cmpgt_epi32(last, first)) & 0xFF) != 0xFF) continue;
        low = _mm_min_epi32(low, first), high = _mm_max_epi32(high, last);
        lowTexel = _mm_min_ps(lowTexel, _mm_min_ps(_mm_min_ps(texel[0], texel[1]), texel[2]));
        highTexel = _mm_max_ps(highTexel, _mm_max_ps(_mm_max_ps(texel[0], texel[1]), texel[2]));
        sloped += vertices[i].flatZ != vertices[i - 1].flatZ || vertices[i].flatZ != vertices[i - 2].flatZ;
        uint32_t* const index = indices + 3 * drawn++;
        index[0] = static_cast<uint32_t>(i - 2), index[1] = static_cast<uint32_t>(i - 1), index[2] = static_cast<uint32_t>(i);
    }

    if (drawn) {
        const Rect area{_mm_extract_epi32(low, 0), _mm_extract_epi32(low, 1), _mm_extract_epi32(high, 0), _mm_extract_epi32(high, 1)};
        float least[4], most[4];
        _mm_storeu_ps(least, lowTexel), _mm_storeu_ps(most, highTexel);
        Rect texels;
        texelRange(least[0], most[0], s.textureWidth, s.wrapU, s.minU, s.maxU, texels.x0, texels.x1);
        texelRange(least[1], most[1], s.textureHeight, s.wrapV, s.minV, s.maxV, texels.y0, texels.y1);
        if (next.mayFeedback &&
            reads(Memory::pages(next.texture.psm, next.texture.tbp, next.texture.tbw, texels.x0, texels.y0, texels.x1, texels.y1), texels, area))
            return false;
        join(area, texels);
        const uint32_t base = static_cast<uint32_t>(batch_.vertices.size());
        std::memcpy(batch_.vertices.grow(count), vertices, count * sizeof *vertices);
        uint32_t* const out = batch_.indices.grow(3 * drawn);
        for (size_t i = 0; i < 3 * drawn; ++i) out[i] = base + indices[i];
        for (uint64_t* note : next.drawn) *note += drawn;
        if (next.coarseDepth) *next.coarseDepth += sloped;
        if (!drawnByKind_[kTriangleStrip]) drawnByKind_[kTriangleStrip] = &report_.drawn[kPrimitiveNames[kTriangleStrip]];
        *drawnByKind_[kTriangleStrip] += drawn;
    }
    ++report_.strips;
    report_.kicked += received;
    for (uint64_t* note : next.notes) *note += received;
    if (received != drawn) {
        if (!noPixels_) noPixels_ = &report_.discarded["sem pixel dentro do scissor"];
        *noPixels_ += received - drawn;
    }
    // The last two stay in the queue, for whatever comes next.
    for (const uint8_t* v = data - 2 * stride; v != data; v += stride) {
        uint32_t word[4];
        std::memcpy(word, v + places[0], 8);
        vertex_.u = word[0] & 0x3FFF, vertex_.v = word[1] & 0x3FFF;
        for (unsigned i = 0; i < 4; ++i) vertex_.color[i] = v[places[1] + 4 * i];
        vertex_.q = path.q;
        std::memcpy(word, v + places[2], 16);
        kick(word[0] & 0xFFFF, word[1] & 0xFFFF, word[2] >> 4 & 0xFFFFFF, false);
    }
    return true;
}

// Points, lines and sprites.
void Gs::emit(unsigned kind, const Vertex* const* vertices, unsigned count) {
    ++report_.kicked;
    describe();
    const Description& next = description_;
    for (uint64_t* note : next.notes) ++*note;
    if (next.discard) {
        ++*next.discard;
        return;
    }
    const uint32_t attributes = next.attributes;
    const PixelState& s = next.state;
    const bool sprite = kind == kSprite;
    const bool line = kind == kLine || kind == kLineStrip;
    const bool gouraud = bits(attributes, 3, 1) && !sprite;
    const bool texelCoords = (s.flags & kTexelCoords) != 0;
    const float offsetX = static_cast<float>(next.offsetX), offsetY = static_cast<float>(next.offsetY);
    const Vertex& last = *vertices[count - 1];

    const bool flatZ = sprite || count == 1 || vertices[0]->z == vertices[1]->z;
    GpuVertex out[3];
    for (unsigned i = 0; i < count; ++i) {
        const Vertex& v = *vertices[i];
        GpuVertex& g = out[i];
        g.x = (static_cast<float>(v.x) - offsetX) / 16.0f + 0.5f;
        g.y = (static_cast<float>(v.y) - offsetY) / 16.0f + 0.5f;
        const uint32_t depth = flatZ ? last.z : v.z;
        g.flatZ = s.depthMax ? std::min(depth, s.depthMax) : depth;
        g.z = flatZ ? -1.0f : static_cast<float>(g.flatZ);
        const Vertex& shade = gouraud ? v : last;
        for (unsigned channel = 0; channel < 4; ++channel) g.color[channel] = static_cast<uint16_t>(shade.color[channel] << 8);
        if (!(s.flags & kTextured)) {
            g.s = g.t = 0;
            g.q = 1;
        } else if (texelCoords) {
            g.s = static_cast<float>(v.u) / 16.0f;
            g.t = static_cast<float>(v.v) / 16.0f;
            g.q = 1;
        } else {
            g.s = v.s * static_cast<float>(s.textureWidth);
            g.t = v.t * static_cast<float>(s.textureHeight);
            g.q = sprite ? last.q : v.q;
        }
    }

    // Screen bounds, clipped by the scissor.
    float minX = out[0].x, maxX = out[0].x, minY = out[0].y, maxY = out[0].y;
    for (unsigned i = 1; i < count; ++i) {
        minX = std::min(minX, out[i].x);
        maxX = std::max(maxX, out[i].x);
        minY = std::min(minY, out[i].y);
        maxY = std::max(maxY, out[i].y);
    }
    if (count == 1 || line) {  // one pixel wide
        maxX += 1;
        maxY += 1;
        if (s.flags & kCoverage) minX -= 1, minY -= 1;
    }
    Rect area{std::max(s.scissor[0], static_cast<int>(std::floor(minX - 0.5f))),
              std::max(s.scissor[1], static_cast<int>(std::floor(minY - 0.5f))),
              std::min(s.scissor[2], static_cast<int>(std::ceil(maxX))),
              std::min(s.scissor[3], static_cast<int>(std::ceil(maxY)))};
    if (area.empty()) {
        ++report_.discarded["fora do scissor"];
        return;
    }
    if (line && out[0].x == out[1].x && out[0].y == out[1].y) {
        ++report_.discarded["linha de comprimento zero"];
        return;
    }

    Rect texels;
    if (s.flags & kTextured) {
        float lowU = INFINITY, highU = -INFINITY, lowV = INFINITY, highV = -INFINITY;
        for (unsigned i = 0; i < count; ++i) {
            const float q = out[i].q;
            const float u = q > 0 ? out[i].s / q : NAN, v = q > 0 ? out[i].t / q : NAN;
            if (std::isnan(u) || std::isnan(v)) {
                lowU = lowV = -INFINITY;
                highU = highV = INFINITY;
                break;
            }
            lowU = std::min(lowU, u);
            highU = std::max(highU, u);
            lowV = std::min(lowV, v);
            highV = std::max(highV, v);
        }
        // A sprite samples its texture at the pixels, and the last one is before the edge.
        if (sprite && out[0].q > 0 && out[0].x != out[1].x && out[0].y != out[1].y) {
            const float q = out[0].q;
            const auto narrow = [](float from, float to, float a, float b, int first, int last, float& low, float& high) {
                // Pixel centers inside the primitive, in the units of `from` and `to`.
                const float begin = std::max(static_cast<float>(first) + 0.5f, std::min(from, to));
                const float end = std::min(static_cast<float>(last) - 0.5f, std::max(from, to));
                const float s = a + (begin - from) / (to - from) * (b - a), t = a + (end - from) / (to - from) * (b - a);
                low = std::max(low, std::min(s, t) - 1.0f / 64), high = std::min(high, std::max(s, t) + 1.0f / 64);
            };
            narrow(out[0].x, out[1].x, out[0].s / q, out[1].s / q, area.x0, area.x1, lowU, highU);
            narrow(out[0].y, out[1].y, out[0].t / q, out[1].t / q, area.y0, area.y1, lowV, highV);
        }
        texelRange(lowU, highU, s.textureWidth, s.wrapU, s.minU, s.maxU, texels.x0, texels.x1);
        texelRange(lowV, highV, s.textureHeight, s.wrapV, s.minV, s.maxV, texels.y0, texels.y1);
    }

    for (uint64_t* note : next.drawn) ++*note;
    if (next.coarseDepth && !flatZ) ++*next.coarseDepth;

    if (count > 1 && !line) {  // a pixel whose center is on the right or on the bottom edge is not drawn: the fades end just where the depth begins in memory
        area.x1 = std::max(area.x0 + 1, std::min(area.x1, static_cast<int>(std::ceil(maxX - 0.5f))));
        area.y1 = std::max(area.y0 + 1, std::min(area.y1, static_cast<int>(std::ceil(maxY - 0.5f))));
    }
    join(area, texels);

    if (sprite) {
        // Two triangles; color, Z and Q come from the second vertex.
        const GpuVertex &a = out[0], &b = out[1];
        GpuVertex corner[4] = {b, b, b, b};
        for (unsigned i = 0; i < 4; ++i) {
            const bool right = i & 1, bottom = (i & 2) != 0;
            corner[i].x = right ? b.x : a.x;
            corner[i].s = right ? b.s : a.s;
            corner[i].y = bottom ? b.y : a.y;
            corner[i].t = bottom ? b.t : a.t;
        }
        pushQuad(corner);
    } else if (line) {
        pushLine(out[0], out[1]);
    } else if (kind == kPoint) {
        GpuVertex corner[4] = {out[0], out[0], out[0], out[0]};
        for (unsigned i = 0; i < 4; ++i) {
            corner[i].x += (i & 1) ? 0.5f : -0.5f;
            corner[i].y += (i & 2) ? 0.5f : -0.5f;
        }
        pushQuad(corner);
    }
    if (!drawnByKind_[kind]) drawnByKind_[kind] = &report_.drawn[kPrimitiveNames[kind]];
    ++*drawnByKind_[kind];
}

// DDA of the GS: one pixel per step of the major axis, the first point drawn and the last one not,
// attributes linear along that axis. A quad one pixel thick in the minor axis covers exactly that
// with the triangle rules (left/top edge in, right/bottom out).
void Gs::pushLine(const GpuVertex& a, const GpuVertex& b) {
    const bool xMajor = std::fabs(b.x - a.x) >= std::fabs(b.y - a.y);
    const float length = xMajor ? b.x - a.x : b.y - a.y;
    // Drawn towards smaller coordinates, the excluded end is the low one: move both ends 1/64 pixel
    // up the major axis (along the line, attributes included).
    const float shift = length < 0 ? (1.0f / 64) / length : 0.0f;
    const auto at = [&](float t) {
        GpuVertex v = b;
        const auto mix = [t](float from, float to) { return from + (to - from) * t; };
        v.x = mix(a.x, b.x);
        v.y = mix(a.y, b.y);
        v.z = mix(a.z, b.z);
        for (unsigned i = 0; i < 4; ++i) v.color[i] = static_cast<uint16_t>(std::clamp(mix(a.color[i], b.color[i]) + 0.5f, 0.0f, 65535.0f));
        v.s = mix(a.s, b.s);
        v.t = mix(a.t, b.t);
        v.q = mix(a.q, b.q);
        return v;
    };
    const GpuVertex start = at(shift), end = at(1 + shift);
    GpuVertex corner[4] = {start, end, start, end};
    const bool smooth = (batch_.state.flags & kCoverage) != 0;  // the two pixels nearest to the line, instead of one
    for (unsigned i = 0; i < 4; ++i) {
        const float side = (i & 2) ? 1.0f : -1.0f;
        (xMajor ? corner[i].y : corner[i].x) += smooth ? side : side / 2;
        if (smooth) corner[i].s = side;
    }
    pushQuad(corner);
}

void Gs::pushQuad(const GpuVertex (&corner)[4]) {
    const uint32_t first = static_cast<uint32_t>(batch_.vertices.size());
    std::memcpy(batch_.vertices.grow(4), corner, sizeof corner);
    uint32_t* const index = batch_.indices.grow(6);
    static constexpr uint32_t kOrder[] = {0, 1, 2, 2, 1, 3};
    for (int i = 0; i < 6; ++i) index[i] = first + kOrder[i];
}

std::vector<Region> Gs::drawnRegions() const {
    std::vector<Region> regions;
    for (const auto& [key, area] : drawn_)
        regions.push_back(Region{key[0], key[1], key[2], area.x0, area.y0, area.x1, area.y1});
    return regions;
}

Gs::Span Gs::spanOf(uint32_t psm, uint32_t bp, uint32_t bw, const Rect& r) {
    return Span{psm, bp, bw, r, Memory::pages(psm, bp, bw, r.x0, r.y0, r.x1, r.y1), nullptr};
}

const std::shared_ptr<const BlockSet>& Gs::blocksOf(uint32_t psm, uint32_t bp, uint32_t bw, const Rect& r) const {
    const std::array<uint32_t, 7> place{psm, bp, bw, static_cast<uint32_t>(r.x0), static_cast<uint32_t>(r.y0), static_cast<uint32_t>(r.x1), static_cast<uint32_t>(r.y1)};
    uint32_t hash = 0;
    for (const uint32_t v : place) hash = (hash ^ v) * 0x9E3779B1u, hash ^= hash >> 15;
    KnownBlocks& known = knownBlocks_[hash % knownBlocks_.size()];
    if (!known.blocks || known.place != place) known = {place, std::make_shared<const BlockSet>(Memory::blocks(psm, bp, bw, r.x0, r.y0, r.x1, r.y1))};
    return known.blocks;
}

bool Gs::overlap(const Surface& s, Span& span) const {
    const PageSet both = s.pages & span.pages;
    if (both.none()) return false;
    if (!span.blocks) span.blocks = blocksOf(span.psm, span.bp, span.bw, span.r);
    return shareBlock(s.blocks, *span.blocks, both);
}


const PageSet& Gs::drawnPages() {
    const Target& t = batch_.target;
    const Rect& r = batch_.area;
    if (drawnSerial_ != clock_ || std::memcmp(&r, &drawnArea_, sizeof r) != 0) {
        drawnSerial_ = clock_, drawnArea_ = r;
        drawnPages_ = Memory::pages(t.fpsm, t.fbp, t.fbw, r.x0, r.y0, r.x1, r.y1);
        if (batch_.state.flags & kDepthWrite) drawnPages_ |= Memory::pages(t.zpsm, t.zbp, t.fbw, r.x0, r.y0, r.x1, r.y1);
    }
    return drawnPages_;
}

// Local memory takes 5 bits per color: with more than that on the surface, cutting would darken the picture.
void Gs::roundTo5Bits(uint32_t psm) {
    if (!fullColor_ || !psmIs16(psm) || psm >= PSMZ32) return;
    for (uint32_t& p : pixels_) p = (p & 0xFF000000) | std::min((p & 0xFF) + 4, 0xFFu) | std::min((p >> 8 & 0xFF) + 4, 0xFFu) << 8 | std::min((p >> 16 & 0xFF) + 4, 0xFFu) << 16;
}

void Gs::writeback(Surface& s) {
    if (s.dirty.empty()) return;
    const Rect& r = s.dirty;
    const uint32_t width = static_cast<uint32_t>(r.x1 - r.x0), height = static_cast<uint32_t>(r.y1 - r.y0);
    pixels_.resize(static_cast<size_t>(width) * height);
    backend_.readTarget(s.id, r.x0, r.y0, r.x1, r.y1, pixels_.data());
    roundTo5Bits(s.psm);
    store(s.psm, s.bp, s.bw, r, nullptr);
    s.dirty = Rect{};
    ++report_.writebacks;
}

// The bits of a row of a late surface that are not its own anymore.
void Gs::newerRow(const Surface& l, int x, int y, uint32_t count, uint32_t* bits) const {
    written_->readRow(l.psm, l.bp, l.bw, x, y, count, bits);
    const uint32_t perBlock = psmIs16(l.psm) ? 128 : 64;
    for (uint32_t i = 0; i < count;) {
        const uint32_t next = std::min(count, i + 8 - (x + i) % 8);  // no block is narrower
        if (l.blocks[Memory::address(l.psm, l.bp, l.bw, x + i, y) / perBlock]) i = next;
        else while (i < next) bits[i++] = ~0u;
    }
}

// Writes `pixels_`; if they are of a late surface, except where there is something newer.
void Gs::store(uint32_t psm, uint32_t bp, uint32_t bw, const Rect& r, const Surface* late) {
    const uint32_t width = static_cast<uint32_t>(r.x1 - r.x0), height = static_cast<uint32_t>(r.y1 - r.y0);
    if (psmIs16(psm) && psm < PSMZ32)
        for (uint32_t& value : pixels_)
            value = (value >> 3 & 31) | (value >> 11 & 31) << 5 | (value >> 19 & 31) << 10 | (value >> 31) << 15;
    std::vector<uint32_t> newer(late ? width : 0), now(newer.size());
    for (uint32_t y = 0; y < height; ++y) {
        uint32_t* const row = &pixels_[static_cast<size_t>(y) * width];
        if (late) {
            newerRow(*late, r.x0, r.y0 + static_cast<int>(y), width, newer.data());
            memory_.readRow(psm, bp, bw, r.x0, r.y0 + y, width, now.data());
            for (uint32_t x = 0; x < width; ++x) row[x] = (row[x] & ~newer[x]) | (now[x] & newer[x]);
        }
        memory_.writeRow(psm, bp, bw, r.x0, r.y0 + y, width, row);
    }
    memory_.touch(Memory::pages(psm, bp, bw, r.x0, r.y0, r.x1, r.y1));
}

// Does `span` have a pixel that only the late surface knows?
bool Gs::holds(const Surface& late, Span& span) const {
    return overlap(late, span) && !written_->full(span.psm, span.bp, span.bw, span.r.x0, span.r.y0, span.r.x1, span.r.y1, late.blocks);
}

// Puts in memory the late pixels of what is about to be read.
void Gs::settle(Span& span) {
    for (auto next = late_.begin(); next != late_.end();) {
        const auto l = next++;
        if (!holds(*l, span)) continue;
        const Rect& r = l->dirty;
        pixels_.resize(static_cast<size_t>(r.x1 - r.x0) * (r.y1 - r.y0));
        backend_.readTarget(l->id, r.x0, r.y0, r.x1, r.y1, pixels_.data());
        roundTo5Bits(l->psm);
        store(l->psm, l->bp, l->bw, r, &*l);
        forget(l);
        ++report_.writebacks;
    }
}

// Something is about to take the place of a part of the surface: it becomes a late one.
void Gs::demote(std::list<Surface>::iterator s) {
    if (!written_) written_ = std::make_unique<Memory>();
    for (uint32_t block = 0; block < s->blocks.size(); ++block)
        if (s->blocks[block]) std::memset(written_->data() + block * 256, 0, 256);
    late_.splice(late_.end(), surfaces_, s);
}

// A late surface is no longer needed.
void Gs::forget(std::list<Surface>::iterator l) {
    if (l->id >= 0) backend_.destroyTarget(l->id);
    late_.erase(l);
}

// The game draws again on a late surface: it comes back, with what the transfers changed.
bool Gs::revive(uint32_t psm, uint32_t bp, uint32_t bw, int height) {
    const auto l = std::find_if(late_.begin(), late_.end(), [&](const Surface& s) { return s.psm == psm && s.bp == bp && s.bw == bw && s.height >= height; });
    if (l == late_.end()) return false;
    const BlockSet whole = Memory::blocks(psm, bp, bw, 0, 0, l->width, l->height);
    if (std::any_of(surfaces_.begin(), surfaces_.end(), [&](const Surface& s) { return (s.blocks & whole).any(); })) return false;  // below the height asked for
    Surface back = *l;
    Span others = spanOf(psm, bp, bw, Rect{0, 0, back.width, back.height});
    late_.erase(l);
    settle(others);  // what took its place may be late too
    const size_t count = static_cast<size_t>(back.width) * back.height;
    std::vector<uint32_t> mask(count);
    pixels_.resize(count);
    const bool expands = psmIs16(psm) && psm < PSMZ32;
    for (int y = 0; y < back.height; ++y) {
        uint32_t* const row = &pixels_[static_cast<size_t>(y) * back.width];
        uint32_t* const bitsOfRow = &mask[static_cast<size_t>(y) * back.width];
        memory_.readRow(psm, bp, bw, 0, y, back.width, row);
        newerRow(back, 0, y, back.width, bitsOfRow);
        for (int x = 0; expands && x < back.width; ++x)
            row[x] = expand16(static_cast<uint16_t>(row[x]), 0x80ull << 32), bitsOfRow[x] = expand16(static_cast<uint16_t>(bitsOfRow[x]), 0x80ull << 32);
    }
    backend_.patchTarget(back.id, pixels_.data(), mask.data());
    back.used = clock_, back.serial = ++serials_;
    back.blocks = whole;
    surfaces_.push_back(back);
    return true;
}

// Lists in `sampled_` the texels of a block of `live`, or of one of `late` that no transfer wrote, that pixels of the triangle at `first` sample; false
// if it is too much to look at. Same arithmetic as the shader: a
// texel with no weight does not count. The game sends only the blocks its triangles use, so a rectangle around the triangle is not enough.
bool Gs::pixelsSample(const Batch& batch, size_t first, const BlockSet& live, const BlockSet& late, size_t& budget) {
    const PixelState& s = batch.state;
    const TextureState& t = batch.texture;
    const GpuVertex* v[3];
    for (size_t k = 0; k < 3; ++k) v[k] = &batch.vertices.data()[batch.indices.data()[first + k]];
    const double ax = v[1]->x - v[0]->x, ay = v[1]->y - v[0]->y, bx = v[2]->x - v[0]->x, by = v[2]->y - v[0]->y, area = ax * by - ay * bx;
    if (area == 0) return true;
    const auto low = [](float a, float b, float c) { return static_cast<int>(std::floor(std::min(std::min(a, b), c) - 0.5f)); };
    const auto high = [](float a, float b, float c) { return static_cast<int>(std::ceil(std::max(std::max(a, b), c) + 0.5f)); };
    const int x0 = std::max(s.scissor[0], low(v[0]->x, v[1]->x, v[2]->x)), x1 = std::min(s.scissor[2], high(v[0]->x, v[1]->x, v[2]->x));
    const int y0 = std::max(s.scissor[1], low(v[0]->y, v[1]->y, v[2]->y)), y1 = std::min(s.scissor[3], high(v[0]->y, v[1]->y, v[2]->y));
    if (x0 >= x1 || y0 >= y1) return true;
    const size_t pixels = static_cast<size_t>(x1 - x0) * (y1 - y0);
    if (pixels > budget) return false;
    budget -= pixels;

    const unsigned width = psmTransferBits(t.psm);
    const uint32_t whole = width == 32 ? ~0u : (1u << width) - 1, perBlock = 2048 / (width == 24 ? 32 : width);
    const auto wrap = [](int c, uint32_t mode, int size, int minimum, int maximum) {
        if (mode == 0) return c & (size - 1);
        if (mode == 1) return std::clamp(c, 0, size - 1);
        return mode == 2 ? std::min(std::max(c, minimum), maximum) : (c & minimum) | maximum;
    };
    const auto look = [&](int u, int w) {
        const uint32_t x = static_cast<uint32_t>(wrap(u, s.wrapU, s.textureWidth, s.minU, s.maxU)), y = static_cast<uint32_t>(wrap(w, s.wrapV, s.textureHeight, s.minV, s.maxV));
        const uint32_t block = Memory::address(t.psm, t.tbp, t.tbw, x, y) / perBlock;
        if (!live[block] && !(late[block] && written_->read(t.psm, t.tbp, t.tbw, x, y) != whole)) return;
        uint64_t& seen = sampledBits_[(y << 10 | x) / 64];
        const uint64_t bit = uint64_t{1} << (x & 63);
        if (!(seen & bit)) seen |= bit, sampled_.push_back(x | y << 16);
    };
    const bool bilinear = (s.flags & kBilinear) != 0;
    // First and last texel with weight around a coordinate, with room for how the card interpolates.
    const auto range = [&](double c, int& from, int& to) {
        const double room = 1.0 / 128;
        if (bilinear) from = (static_cast<int>(std::floor(c * 16 + 1.0 / 32 - room)) - 8) >> 4, to = (static_cast<int>(std::floor(c * 16 + 1.0 / 32 + room)) - 8 + 15) >> 4;
        else from = static_cast<int>(std::floor(c + 1.0 / 512 - room / 8)), to = static_cast<int>(std::floor(c + 1.0 / 512 + room / 8));
    };
    const double inside = -1e-4;
    int lastU0 = INT_MIN, lastU1 = 0, lastV0 = 0, lastV1 = 0;
    for (int y = y0; y < y1; ++y)
        for (int x = x0; x < x1; ++x) {
            const double px = x + 0.5 - v[0]->x, py = y + 0.5 - v[0]->y, b = (px * by - py * bx) / area, c = (ax * py - ay * px) / area;
            if (b < inside || c < inside || b + c > 1 - inside) continue;
            const auto mix = [&](float GpuVertex::* field) { return v[0]->*field + b * (v[1]->*field - v[0]->*field) + c * (v[2]->*field - v[0]->*field); };
            const double q = mix(&GpuVertex::q), u = mix(&GpuVertex::s) / q, w = mix(&GpuVertex::t) / q;
            if (!(q > 0) || !(std::fabs(u) < 1e6) || !(std::fabs(w) < 1e6)) return false;
            int u0, u1, v0, v1;
            range(u, u0, u1), range(w, v0, v1);
            if (u0 == lastU0 && u1 == lastU1 && v0 == lastV0 && v1 == lastV1) continue;
            lastU0 = u0, lastU1 = u1, lastV0 = v0, lastV1 = v1;
            for (int j = v0; j <= v1; ++j)
                for (int i = u0; i <= u1; ++i)
                    look(i, j);
            if (sampled_.size() > kMostMends) return false;
        }
    return true;
}

// Does a surface have something that memory lacks there?
bool Gs::newer(Span& span) const {
    return std::any_of(surfaces_.begin(), surfaces_.end(), [&](const Surface& s) { return !s.dirty.empty() && overlap(s, span); }) ||
           std::any_of(late_.begin(), late_.end(), [&](const Surface& l) { return holds(l, span); });
}

// The rectangle of a batch's texels may touch a surface that no primitive of it samples.
Gs::Sampled Gs::samples(const Batch& batch, Span& span) {
    if (!newer(span)) return Sampled::none;
    sampled_.clear();
    sampledBits_.assign(1024 * 1024 / 64, 0);
    BlockSet live, late;
    for (const Surface& s : surfaces_)
        if (!s.dirty.empty()) live |= s.blocks;
    for (const Surface& l : late_) late |= l.blocks;
    size_t budget = 1 << 18;  // pixels to look at before giving up
    const PixelState& s = batch.state;
    for (size_t i = 0; i < batch.indices.size(); i += 3) {
        float lowU = INFINITY, highU = -INFINITY, lowV = INFINITY, highV = -INFINITY;
        for (size_t k = i; k < i + 3; ++k) {
            const GpuVertex& v = batch.vertices.data()[batch.indices.data()[k]];
            const float u = v.s / v.q, w = v.t / v.q;
            if (!(v.q > 0) || u != u || w != w) return Sampled::unknown;
            lowU = std::min(lowU, u), highU = std::max(highU, u), lowV = std::min(lowV, w), highV = std::max(highV, w);
        }
        Rect r;
        texelRange(lowU, highU, s.textureWidth, s.wrapU, s.minU, s.maxU, r.x0, r.x1);
        texelRange(lowV, highV, s.textureHeight, s.wrapV, s.minV, s.maxV, r.y0, r.y1);
        Span one = spanOf(span.psm, span.bp, span.bw, r);
        if (newer(one) && !pixelsSample(batch, i, live, late, budget)) return Sampled::unknown;
    }
    return sampled_.empty() ? Sampled::none : Sampled::listed;
}

void Gs::writeback(Span& span) {
    for (Surface& s : surfaces_)
        if (!s.dirty.empty() && overlap(s, span)) writeback(s);
}

void Gs::drop(std::list<Surface>::iterator s) {
    writeback(*s);
    backend_.destroyTarget(s->id);
    surfaces_.erase(s);
}

// Does the pending batch write every pixel of a surface of this size, whatever was there? Typical: the sprites side by side that clear a buffer.
bool Gs::covers(int width, int height) const {
    const PixelState& s = batch_.state;
    constexpr uint32_t kReads = kBlend | kDestAlphaTest | kDepth | kSkipEven | kSkipOdd | kCoverage | kTarget24;
    if (s.flags & kReads || s.frameMask || s.depthFunction != 1 || !batch_.meshes.empty()) return false;
    if (s.flags & kAlphaTest && s.alphaFunction != 1 && !(s.alphaFunction == 0 && s.alphaFail == 1)) return false;  // never passes, and then writes the color
    if (s.scissor[0] > 0 || s.scissor[1] > 0 || s.scissor[2] < width || s.scissor[3] < height) return false;
    const size_t quads = batch_.vertices.size() / 4;
    if (batch_.vertices.size() % 4 || batch_.indices.size() != quads * 6) return false;
    float reach = 0.5f;  // from the left, all the height
    for (size_t i = 0; i < quads; ++i) {
        const GpuVertex* const v = batch_.vertices.data() + 4 * i;
        const uint32_t* const index = batch_.indices.data() + 6 * i;
        static constexpr uint32_t kOrder[] = {0, 1, 2, 2, 1, 3};  // pushQuad
        for (int k = 0; k < 6; ++k)
            if (index[k] != 4 * i + kOrder[k]) return false;
        if (v[0].x != v[2].x || v[1].x != v[3].x || v[0].y != v[1].y || v[2].y != v[3].y) return false;
        if (v[0].x <= reach && v[0].y <= 0.5f && v[2].y >= static_cast<float>(height) + 0.5f) reach = std::max(reach, v[1].x);
    }
    return reach >= static_cast<float>(width) + 0.5f;
}

// The copy of a buffer, made from local memory if there is none. `keep` may share its pages (color and depth of one draw). `drawing`: the pending batch,
// on it.
Gs::Surface& Gs::surface(uint32_t psm, uint32_t bp, uint32_t bw, int height, const Surface* keep, bool drawing) {
    if (psm == PSMCT24) psm = PSMCT32;  // the shader keeps the upper byte
    int& tallest = heights_[{psm, bp, bw}];
    for (auto s = surfaces_.begin(); s != surfaces_.end(); ++s) {
        if (s->psm != psm || s->bp != bp || s->bw != bw) continue;
        if (s->height >= height) {
            s->used = clock_, s->serial = ++serials_;
            return *s;
        }
        drop(s);
        break;
    }
    Surface made;
    made.psm = psm, made.bp = bp, made.bw = bw, made.height = height, made.used = clock_;
    made.width = static_cast<int>(bw * 64), made.serial = ++serials_;
    if (tallest > height) {  // it was taller once: that is not worth driving out another surface, which would come back with the pixels of the console
        const BlockSet taller = Memory::blocks(psm, bp, bw, 0, 0, made.width, tallest);
        if (std::any_of(surfaces_.begin(), surfaces_.end(), [&](const Surface& s) { return &s != keep && (s.blocks & taller).any(); })) tallest = height;
    }
    made.height = height = tallest = std::max(tallest, height);
    Span span = spanOf(psm, bp, bw, Rect{0, 0, made.width, height});
    made.pages = span.pages;
    made.blocks = Memory::blocks(psm, bp, bw, 0, 0, made.width, height);
    const bool fresh = drawing && height % 8 == 0 && covers(made.width, height);  // nobody will see what was there
    for (auto s = surfaces_.begin(); s != surfaces_.end();) {
        const auto current = s++;
        if (&*current == keep || (current->blocks & made.blocks).none()) continue;
        if (fresh && (current->blocks & ~made.blocks).none()) current->dirty = Rect{};
        if (fresh && !current->dirty.empty()) demote(current);
        else drop(current);
    }
    for (auto l = late_.begin(); fresh && l != late_.end();) {
        const auto current = l++;
        current->blocks &= ~made.blocks;
        if (current->blocks.none()) forget(current);
    }
    if (surfaces_.size() >= 24) {
        auto oldest = surfaces_.end();
        for (auto s = surfaces_.begin(); s != surfaces_.end(); ++s)
            if (&*s != keep && (oldest == surfaces_.end() || s->used < oldest->used)) oldest = s;
        drop(oldest);
    }
    if (!fresh && revive(psm, bp, bw, height)) return surfaces_.back();
    settle(span);
    pixels_.resize(static_cast<size_t>(made.width) * height);
    for (int y = 0; y < height; ++y) memory_.readRow(psm, bp, bw, 0, y, made.width, &pixels_[static_cast<size_t>(y) * made.width]);
    if (psmIs16(psm) && psm < PSMZ32)
        for (uint32_t& value : pixels_) value = expand16(static_cast<uint16_t>(value), 0x80ull << 32);
    made.id = backend_.createTarget(made.width, height, pixels_.data());
    surfaces_.push_back(made);
    return surfaces_.back();
}

// A texture that is just what was drawn on a surface never leaves the graphics card.
bool Gs::textureOfSurface(const TextureState& t, const Rect& texels, TextureRef& ref) {
    const uint32_t psm = t.psm == PSMCT24 ? PSMCT32 : t.psm;
    if (psm != PSMCT32 && psm != PSMCT16 && psm != PSMCT16S) return false;
    for (const Surface& s : surfaces_) {
        if (s.psm != psm || s.bw != t.tbw || s.dirty.empty() || t.tbp < s.bp || (t.tbp - s.bp) % 32) continue;
        // It may start at another page of the surface.
        const uint32_t page = (t.tbp - s.bp) / 32;
        const int x = static_cast<int>(page % s.bw * 64), y = static_cast<int>(page / s.bw * (psmIs16(psm) ? 64 : 32));
        if (texels.x0 < 0 || texels.y0 < 0 || x + texels.x1 > s.width || y + texels.y1 > s.height) continue;
        const int width = std::min<int>(s.width - x, t.width), height = std::min<int>(s.height - y, t.height);
        const bool is16 = psmIs16(psm);
        const Backend::Alpha alpha{t.psm == PSMCT32, is16, bits(t.texa, 15, 1) != 0, bits(t.texa, 0, 8), bits(t.texa, 32, 8)};
        if (copy_.serial != s.serial || copy_.x != x || copy_.y != y || copy_.width != width || copy_.height != height || !(copy_.alpha == alpha)) {
            copy_.texture = backend_.textureFromTarget(s.id, x, y, width, height, alpha);
            copy_.serial = s.serial, copy_.x = x, copy_.y = y, copy_.width = width, copy_.height = height, copy_.alpha = alpha;
            ++report_.targetTextures;
        }
        ref = TextureRef{copy_.texture, 0, 0};
        return true;
    }
    return false;
}

uint32_t Gs::paletteOf(const TextureState& t, uint32_t (&palette)[256]) const {
    const uint32_t entries = t.psm == PSMT8 ? 256 : 16;
    for (uint32_t i = 0; i < entries; ++i) palette[i] = t.cpsm == PSMCT32 ? clut_.entry32(t.csa, i) : expand16(clut_.entry16(t.csa, i), t.texa);
    return entries;
}

// The colors of a rectangle of texels, from local memory.
void Gs::decode(const TextureState& t, const Rect& area, const uint32_t* palette, std::vector<uint32_t>& image) const {
    const int width = area.x1 - area.x0, height = area.y1 - area.y0;
    image.resize(static_cast<size_t>(width) * height);
    for (int y = 0; y < height; ++y) {
        uint32_t* const row = &image[static_cast<size_t>(y) * width];
        memory_.readRow(t.psm, t.tbp, t.tbw, area.x0, area.y0 + y, width, row);
        if (palette) {
            for (int x = 0; x < width; ++x) row[x] = palette[row[x]];
        } else if (psmIs16(t.psm)) {
            for (int x = 0; x < width; ++x) row[x] = expand16(static_cast<uint16_t>(row[x]), t.texa);
        } else if (t.psm == PSMCT24 || t.psm == PSMZ24) {
            const bool zeroIsClear = bits(t.texa, 15, 1) != 0;
            const uint32_t alpha = bits(t.texa, 0, 8) << 24;
            for (int x = 0; x < width; ++x) row[x] |= zeroIsClear && !row[x] ? 0 : alpha;
        }
    }
}

// A texture from memory in which the texels of `sampled_` come straight from the surfaces. Typical: the filter of the first row of a texture reaches,
// around the end of memory, a line of the frame. False if one of them cannot be fetched like this.
bool Gs::mendedTexture(const TextureState& t, const Rect& texels, TextureRef& ref) {
    const bool indexed = t.psm == PSMT8 || t.psm == PSMT4;
    if (!indexed && t.psm != PSMCT32 && t.psm != PSMCT24 && t.psm != PSMCT16 && t.psm != PSMCT16S) return false;
    const uint32_t width = psmTransferBits(t.psm), stored = width == 24 ? 32 : width;
    std::vector<Backend::MendSource> sources;
    std::vector<const Surface*> from;
    for (const uint32_t texel : sampled_) {
        const uint32_t x = texel & 0xFFFF, y = texel >> 16;
        if (static_cast<int>(x) < texels.x0 || static_cast<int>(x) >= texels.x1 || static_cast<int>(y) < texels.y0 || static_cast<int>(y) >= texels.y1) return false;
        const uint32_t bit = Memory::address(t.psm, t.tbp, t.tbw, x, y) * stored, block = bit / 2048;
        const Surface* owner = nullptr;
        for (const Surface& s : surfaces_)
            if (!s.dirty.empty() && s.blocks[block]) owner = &s;
        if (!owner) {  // a late one: only if nothing was written over this texel
            if (written_->read(t.psm, t.tbp, t.tbw, x, y)) return false;
            for (const Surface& l : late_)
                if (l.blocks[block]) {
                    if (owner) return false;
                    owner = &l;
                }
        }
        if (!owner || owner->bp % 32) return false;
        const uint32_t unit = psmIs16(owner->psm) ? 16 : 32;
        if (stored > unit) return false;
        // Where the pixel is in the surface: the page, and the place inside it.
        const uint32_t page = (block / 32 + kPages - owner->bp / 32) % kPages, inside = bit % (kPageBits) / unit;
        const uint32_t place = placeInPage(owner->psm, inside);
        const uint32_t px = page % owner->bw * 64 + (place & 0xFF), py = page / owner->bw * (unit == 16 ? 64 : 32) + (place >> 8);
        if (static_cast<int>(px) >= owner->width || static_cast<int>(py) >= owner->height) return false;
        size_t at = static_cast<size_t>(std::find(from.begin(), from.end(), owner) - from.begin());
        if (at == from.size()) from.push_back(owner), sources.push_back({owner->id, unit == 16 && owner->psm < PSMZ32, {}});
        sources[at].mends.push_back({(x - texels.x0) | (y - texels.y0) << 16, px | py << 16, bit % unit});
    }
    uint32_t palette[256];
    if (indexed) paletteOf(t, palette);
    decode(t, texels, indexed ? palette : nullptr, pixels_);
    const Backend::Texels kind{width, indexed ? palette : nullptr, {t.psm == PSMCT32, psmIs16(t.psm), bits(t.texa, 15, 1) != 0, bits(t.texa, 0, 8), bits(t.texa, 32, 8)}};
    ref = TextureRef{backend_.mendedTexture(texels.x1 - texels.x0, texels.y1 - texels.y0, pixels_.data(), sources, kind), texels.x0, texels.y0};
    ++report_.mendedTextures;
    return true;
}

// The rectangle a batch touches changes with the camera; a rounder one is found again more often. Not more than a block: what is beside a texture in
// memory is another one, and not the same in every frame.
Gs::Rect Gs::rounded(const TextureState& t, const Rect& texels) {
    return {texels.x0 & ~15, texels.y0 & ~15, std::max(texels.x1, std::min((texels.x1 + 15) & ~15, static_cast<int>(t.width))),
            std::max(texels.y1, std::min((texels.y1 + 15) & ~15, static_cast<int>(t.height)))};
}

int Backend::createTexture(const Blocks& where, const uint8_t* blocks, const uint32_t* palette) {
    const int width = where.x1 - where.x0, height = where.y1 - where.y0;
    std::vector<uint32_t> image(static_cast<size_t>(width) * height);
    Memory::decodeBlocks(where.psm, where.x0, where.y0, where.x1, where.y1, blocks, palette, image.data());
    return createTexture(width, height, image.data());
}

// `stored`: all of the rounded rectangle is in memory as the game sent it.
TextureRef Gs::texture(const TextureState& t, const Rect& texels, bool stored) {
    if (TextureRef ref; textureOfSurface(t, texels, ref)) return ref;
    Rect area = rounded(t, texels);
    if (!stored) {
        Span needed = spanOf(t.psm, t.tbp, t.tbw, texels);
        const Sampled sampled = batch_.meshes.empty() ? samples(batch_, needed) : Sampled::none;  // submit() already looked at the meshes
        if (TextureRef ref; sampled == Sampled::listed && mendedTexture(t, texels, ref)) return ref;
        if (sampled != Sampled::none) {
            writeback(needed);
            settle(needed);
        }
        if (Span wide = spanOf(t.psm, t.tbp, t.tbw, area); newer(wide)) area = texels;
    }
    const bool indexed = isIndexed(t.psm);
    const uint64_t format = t.tbw | static_cast<uint64_t>(t.psm) << 24 | static_cast<uint64_t>(t.cpsm) << 32 | static_cast<uint64_t>(t.csa) << 40;
    const auto corner = [](int x, int y) { return static_cast<uint32_t>(x) | static_cast<uint64_t>(static_cast<uint32_t>(y)) << 32; };
    const uint64_t clut = indexed ? clut_.generation() : 0;
    ++clock_;
    // The same place, with nothing written there since: null if not.
    uint64_t version = 0;
    const auto known = [&](const Rect& r) -> SeenTexture* {
        version = memory_.version(Memory::pages(t.psm, t.tbp, t.tbw, r.x0, r.y0, r.x1, r.y1));
        const auto seen = seen_.find({format | static_cast<uint64_t>(t.tbp) << 48, t.texa, corner(r.x0, r.y0), corner(r.x1, r.y1)});
        if (seen == seen_.end() || seen->second.version != version || seen->second.clut != clut) return nullptr;
        const auto stored = textures_.find(seen->second.content);
        if (stored == textures_.end()) return nullptr;
        stored->second.used = clock_;
        return &seen->second;
    };
    const auto see = [&](const Rect& r, const SeenTexture& seen) { 
        if (seen_.size() >= 32768) seen_.clear();
        seen_[{format | static_cast<uint64_t>(t.tbp) << 48, t.texa, corner(r.x0, r.y0), corner(r.x1, r.y1)}] = seen;
    };
    if (const SeenTexture* const seen = known(area)) return seen->ref;

    // With the camera moving, one piece of a texture after another would be decoded. All that was ever used of it, instead.
    Used* used = nullptr;
    if (stored) {
        constexpr int kTexels = 1 << 19;  // more than that costs more than the pieces
        if (used_.size() >= 8192) used_.clear();  // the corner of a small texture has what is beside it too: always another one
        used = &used_[{format, t.width | static_cast<uint64_t>(t.height) << 32, memory_.digest(t.psm, t.tbp, t.tbw, 0, 0, 64, 32)}];
        Rect all = area;
        all.add(used->area);
        if (used->misses < 8 && (all.x1 - all.x0) * (all.y1 - all.y0) <= kTexels) {
            const bool grew = all.x0 != used->area.x0 || all.y0 != used->area.y0 || all.x1 != used->area.x1 || all.y1 != used->area.y1;
            const bool wider = all.x0 != area.x0 || all.y0 != area.y0 || all.x1 != area.x1 || all.y1 != area.y1;
            used->area = all;
            if (Span wide = spanOf(t.psm, t.tbp, t.tbw, all); wider && !newer(wide)) {
                const Rect piece = std::exchange(area, all);
                const uint64_t here = version;
                ++report_.wholeTextures;
                if (const SeenTexture* const seen = known(area)) {
                    SeenTexture same = *seen;
                    same.version = here;
                    see(piece, same);
                    return same.ref;
                }
            }
            if (grew || !wider) used = nullptr;  // decoding is no waste
        } else {
            used = nullptr;
        }
    }

    // The game sends its textures again every frame: the same content is the same texture, wherever it is.
    uint32_t palette[256];
    uint64_t colors = 0;
    if (indexed) {
        const uint32_t entries = paletteOf(t, palette);
        colors = 0xCBF29CE484222325ull;
        for (uint32_t i = 0; i < entries; ++i) {
            colors = (colors ^ palette[i]) * 0x100000001B3ull;
            colors ^= colors >> 31;
        }
    }
    const std::array<uint64_t, 6> content{t.tbw | static_cast<uint64_t>(t.psm) << 24, t.texa, corner(area.x0, area.y0), corner(area.x1, area.y1),
                                          memory_.digest(t.psm, t.tbp, t.tbw, area.x0, area.y0, area.x1, area.y1), colors};
    const auto found = textures_.find(content);
    if (found != textures_.end()) {
        found->second.used = clock_;
        see(area, {version, clut, content, found->second.ref});
        return found->second.ref;
    }

    TextureRef ref{-1, area.x0, area.y0};
    ++report_.texturesDecoded;
    if (used) ++used->misses;

    if (textures_.size() >= 3000) {
        uint64_t limit = clock_ > 4000 ? clock_ - 4000 : 0;  // keeps what the last batches used
        for (int pass = 0; pass < 2 && textures_.size() >= 3000; ++pass, limit = clock_)
            for (auto entry = textures_.begin(); entry != textures_.end();) {
                const auto current = entry++;
                if (current->second.used >= limit) continue;
                backend_.destroyTexture(current->second.ref.id);
                textures_.erase(current);
            }
        seen_.clear(), used_.clear();
    }
    if (indexed) {
        blocks_.resize(Memory::blockCount(t.psm, area.x0, area.y0, area.x1, area.y1) * 256);
        memory_.copyBlocks(t.psm, t.tbp, t.tbw, area.x0, area.y0, area.x1, area.y1, blocks_.data());
        ref.id = backend_.createTexture({t.psm, area.x0, area.y0, area.x1, area.y1}, blocks_.data(), palette);
    } else {
        std::vector<uint32_t> image;
        decode(t, area, nullptr, image);
        ref.id = backend_.createTexture(area.x1 - area.x0, area.y1 - area.y0, image.data());
    }
    textures_[content] = StoredTexture{ref, clock_};
    see(area, {version, clut, content, ref});
    return ref;
}

void Gs::submit() {
    if (batch_.empty()) return;
    spill();
    ++clock_;
    TextureRef ref;
    if (batch_.texture.used) {
        // The texture is read before the batch draws, from memory as it is now. emit() ends the
        // batch before a primitive that samples what the batch already drew.
        const TextureState& t = batch_.texture;
        Span wide = spanOf(t.psm, t.tbp, t.tbw, rounded(t, batch_.texels));
        const bool stored = !newer(wide);  // nothing that was drawn is there, nor in the part that is sampled
        if (!stored && !batch_.meshes.empty())
            if (Span source = spanOf(t.psm, t.tbp, t.tbw, batch_.texels); newer(source) && meshesSample(source)) flatten();
        if (!pictures_ || !pictured(t, stored, ref)) ref = texture(t, batch_.texels, stored);
    }
    const Target& target = batch_.target;
    const bool writesZ = (batch_.state.flags & kDepthWrite) != 0;
    // The scissor may be much taller than the buffer: what is drawn says how much of it exists. A mesh only says the scissor; when that is more than the
    // surface has, its vertices are asked. Growing would drive out the depth, which comes next in memory, and bring both back with the console's pixels.
    if (!batch_.meshes.empty() && std::none_of(surfaces_.begin(), surfaces_.end(), [&](const Surface& s) {
            return s.psm == (target.fpsm == PSMCT24 ? PSMCT32 : target.fpsm) && s.bp == target.fbp && s.bw == target.fbw && s.height >= batch_.area.y1;
        }))
        batch_.area.y1 = std::clamp(meshBottom(), batch_.area.y0 + 1, batch_.area.y1);
    const int height = std::min((batch_.area.y1 + 63) & ~63, batch_.height);
    Surface& color = surface(target.fpsm, target.fbp, target.fbw, height, nullptr, !target.useZ);
    Surface* const depth = target.useZ ? &surface(target.zpsm, target.zbp, target.fbw, height, &color) : nullptr;
    const int depthId = depth ? depth->id : -1;
    if (batch_.meshes.empty())
        backend_.draw(batch_.state, color.id, depthId, ref, batch_.vertices.data(), batch_.vertices.size(), batch_.indices.data(), batch_.indices.size());
    else
        backend_.drawMesh(batch_.state, color.id, depthId, ref, batch_.meshes.data(), batch_.meshes.size(), batch_.runs.data(), batch_.runs.size(), batch_.matrices.data(), batch_.matrices.size(),
                          batch_.indices.data(), batch_.indices.size());
    scene_ |= !target.fbp && batch_.state.depthFunction > 1;
    color.dirty.add(batch_.area);
    drawn_[{target.fpsm, target.fbp, target.fbw}].add(batch_.area);
    if (writesZ) {
        depth->dirty.add(batch_.area);
        drawn_[{target.zpsm, target.zbp, target.fbw}].add(batch_.area);
    }
    ++report_.batches;
    batch_.vertices.clear();
    batch_.indices.clear();
    batch_.meshes.clear();
    batch_.runs.clear();
    batch_.matrices.clear();
    batch_.area = Rect{};
    batch_.texels = Rect{};
    if (depth && (color.blocks & depth->blocks).any()) {  // two copies of the same pages cannot stay
        const auto place = [this](const Surface* s) {
            return std::find_if(surfaces_.begin(), surfaces_.end(), [s](const Surface& other) { return &other == s; });
        };
        // Só este lote passa do fim da superfície: lembrar da altura faria todos os seguintes brigarem pela mesma memória.
        heights_.erase({color.psm, color.bp, color.bw});
        heights_.erase({depth->psm, depth->bp, depth->bw});
        drop(place(&color));
        drop(place(depth));
    }
}

void Gs::sync() {
    submit();
    spill();
    for (Surface& s : surfaces_) writeback(s);
    Span all = spanOf(PSMCT32, 0, 32, Rect{0, 0, 2048, 512});
    settle(all);
}

void Gs::sync(const Region& r) {
    submit();
    spill();
    Span span = spanOf(r.psm, r.bp, r.bw, Rect{r.x0, r.y0, r.x1, r.y1});
    writeback(span);
    settle(span);
}

Gs::Shown Gs::shownAt(const Region& r) {
    for (const Kept& k : kept_)
        if (k.shown == r.bp && k.valid) return {k.id, k.width, k.height};
    return {surface(PSMCT32, r.bp, r.bw, r.y1, nullptr).id, r.x1, r.y1};
}

void Gs::keep(const Region& whole, uint32_t shown, const uint32_t (&tone)[3], uint32_t alpha) {
    submit();
    if (lens_.distance > 0 && !lit_) light();
    scene_ = lit_ = false;
    spill();
    auto kept = std::find_if(kept_.begin(), kept_.end(), [&](const Kept& k) { return k.shown == shown; });
    const auto from = std::find_if(surfaces_.begin(), surfaces_.end(), [&](const Surface& s) {
        return s.psm == whole.psm && s.bp == whole.bp && s.bw == whole.bw && s.height == whole.y1;
    });
    if (from == surfaces_.end()) {
        if (kept != kept_.end()) kept->valid = false;
        lastKept_ = -1;
        return;
    }
    if (kept == kept_.end()) {
        const std::vector<uint32_t> black(static_cast<size_t>(from->width) * from->height);
        kept_.push_back({shown, backend_.createTarget(from->width, from->height, black.data()), from->width, from->height, false});
        kept = kept_.end() - 1;
    }
    backend_.keep(from->id, lastKept_ < 0 ? from->id : lastKept_, kept->id, tone, lastKept_ < 0 ? 128 : alpha);
    kept->valid = true, lastKept_ = kept->id;
}

void Gs::present(void* window, const Region& r, Fit fit) {
    submit();
    spill();
    const Shown s = shownAt(r);
    backend_.present(window, s.id, s.width, s.height, fit);
}

std::vector<uint32_t> Gs::picture(const Region& r) {
    submit();
    spill();
    return backend_.picture(surface(PSMCT32, r.bp, r.bw, r.y1, nullptr).id, r.x1, r.y1);
}

std::vector<uint32_t> Gs::screenshot(const Region& r, int across, int down, Fit fit) {
    submit();
    spill();
    const Shown s = shownAt(r);
    return backend_.screenshot(s.id, s.width, s.height, across, down, fit);
}

void Gs::startTransfer(uint32_t direction) {
    spill();
    transfer_.active = false;
    transfer_.rest.clear();
    if (direction == 3) return;
    if (direction == 1) {
        report_.note("transferência local -> host ignorada");
        return;
    }
    if (direction == 2) {
        copyLocal();
        return;
    }
    const Registers& r = registers_;
    Transfer& t = transfer_;
    t.bp = bits(r.bitbltbuf, 32, 14);
    t.bw = bits(r.bitbltbuf, 48, 6);
    t.psm = bits(r.bitbltbuf, 56, 6);
    t.left = bits(r.trxpos, 32, 11);
    t.top = bits(r.trxpos, 48, 11);
    t.width = bits(r.trxreg, 0, 12);
    t.height = bits(r.trxreg, 32, 12);
    t.x = t.y = 0;
    if (!psmSupported(t.psm)) {
        report_.note("upload em formato não suportado: " + std::to_string(t.psm));
        return;
    }
    if (!t.width || !t.height) return;
    const auto side = [](uint32_t v) { return static_cast<int>(v); };
    t.span = spanOf(t.psm, t.bp, t.bw, Rect{side(t.left), side(t.top), side(t.left + t.width), side(t.top + t.height)});
    const auto whole = [](uint32_t v, uint32_t unit) { return v % unit == 0; };  // no format has a block side over 32
    t.span.replaces = psmTransferBits(t.psm) != 24 && whole(t.left, 32) && whole(t.top, 32) && whole(t.width, 32) && whole(t.height, 32);
    t.clock = ~0ull;
    const bool fits = t.left + t.width <= 2048 && t.top + t.height <= 2048;
    t.blocks = fits && t.psm == PSMCT32 && !((t.left | t.width | t.top) & 7) ? 8 : fits && t.psm == PSMT4 && !((t.left | t.width) & 31) && !(t.top & 15) ? 16 : 0;
    t.whole = fits && (t.span.replaces || (t.blocks && t.height % t.blocks == 0));
    t.active = true;
    ++report_.transfers;
    if (pictures_ && pictures_->listening()) remember();
}

void Gs::remember() {
    const Transfer& t = transfer_;
    if (sent_.size() >= 4096) sent_.clear();
    Sent& s = sent_[t.bp];
    if (!std::exchange(sameTexture_, true)) s = Sent{};
    s.psm = t.psm, s.bw = t.bw, s.named = nullptr;
    if (s.parts.size() < 4096) s.parts.push_back(t.span.r);
}

// The picture in the place of a texture, if there is one and it is ready. Who wants a copy of the texture gets it here too.
bool Gs::pictured(const TextureState& t, bool stored, TextureRef& ref) {
    const uint64_t generation = pictures_->generation();
    if (!generation || (t.psm != PSMT8 && t.psm != PSMT4)) return false;
    const auto found = sent_.find(t.tbp);
    if (found == sent_.end()) return false;
    Sent& s = found->second;
    // The scenery comes in 32-bit blocks: one of 8 x 8 has 16 x 16 texels.
    const bool inBlocks = s.psm == PSMCT32 && t.psm == PSMT8 && t.tbw == 2 * s.bw;
    if (!inBlocks && (s.psm != t.psm || s.bw != t.tbw)) return false;
    // Two rows of it have four of the texture, but one alone has pieces of all four: an odd one at the end is only filling.
    const auto each = [&](const auto& use) {
        for (const Rect& p : s.parts) use(inBlocks ? Rect{p.x0 * 2, p.y0 * 2, p.x1 * 2, (p.y1 & ~1) * 2} : p);
    };
    Rect all;
    each([&](const Rect& r) { all.add(r); });
    if (all.empty() || all.x1 > 1024 || all.y1 > 1024) return false;
    const uint64_t version = memory_.version(Memory::pages(t.psm, t.tbp, t.tbw, all.x0, all.y0, all.x1, all.y1)), clut = clut_.generation();
    const uint32_t asked = 1 + (t.cpsm | t.csa << 8);
    if (!s.named || s.version != version || s.clut != clut || s.asked != asked) {
        uint32_t palette[256];
        const uint32_t entries = paletteOf(t, palette);
        const auto mix = [](uint64_t& sum, uint64_t value) { sum = (sum ^ value) * 0x100000001B3ull, sum ^= sum >> 31; };
        uint64_t colors = t.psm, blocks = 0;
        for (uint32_t i = 0; i < entries; ++i) mix(colors, palette[i]);
        each([&](const Rect& r) {
            mix(blocks, static_cast<uint64_t>(r.x0 | r.y0 << 16) << 32 | static_cast<uint32_t>(r.x1 | r.y1 << 16));
            mix(blocks, memory_.digest(t.psm, t.tbp, t.tbw, r.x0, r.y0, r.x1, r.y1));
        });
        if (named_.size() >= 16384) {
            named_.clear();
            for (auto& [place, other] : sent_) other.named = nullptr;
        }
        const auto [place, fresh] = named_.try_emplace({blocks, colors});
        if (fresh) {
            bool used[256] = {};
            Digest pixels, inUse;
            each([&](const Rect& r) {
                for (const int side : {r.x0, r.y0, r.x1 - r.x0, r.y1 - r.y0}) pixels.add16(side);
                row_.resize(static_cast<size_t>(r.x1 - r.x0));
                for (int y = r.y0; y < r.y1; ++y) {
                    memory_.readRow(t.psm, t.tbp, t.tbw, r.x0, y, r.x1 - r.x0, row_.data());
                    for (const uint32_t texel : row_) pixels.add(static_cast<uint8_t>(texel)), used[texel & 255] = true;
                }
            });
            for (uint32_t i = 0; i < entries; ++i) {
                if (!used[i]) continue;
                inUse.add(static_cast<uint8_t>(i));
                for (unsigned shift = 0; shift < 32; shift += 8) inUse.add(static_cast<uint8_t>(palette[i] >> shift));
            }
            place->second.name = {pixels.value, static_cast<uint32_t>(inUse.value ^ inUse.value >> 32)};
        }
        s.version = version, s.clut = clut, s.asked = asked, s.named = &place->second;
    }
    Named& n = *s.named;
    if (n.generation != generation) n.generation = generation, n.entry = pictures_->find(n.name), n.taken = !pictures_->wants(n.name);
    if (!n.entry && n.taken) return false;
    bool whole = true;  // or something was drawn over it
    if (!stored) each([&](const Rect& r) {
        Span part = spanOf(t.psm, t.tbp, t.tbw, r);
        whole = whole && !newer(part);
    });
    if (!whole) return false;

    // The images of the HUD have the even lines in the first half of the texture and the odd ones in the second, and each half is drawn with a SCANMSK of
    // its own. CLAMP says how large the image really is and which half this is (port/app/hud.cpp); the texts use the whole texture, and leave there the
    // height of it and the first row of the second half (port/app/text.c).
    const PixelState& state = batch_.state;
    const bool fields = (state.flags & (kSkipEven | kSkipOdd)) != 0, limited = fields && state.wrapV == 2;
    if (fields && !limited && state.minV > 0) n.height = state.maxV;
    int width = all.x1, height = fields && n.height ? n.height : all.y1, second = height / 2;
    if (limited) {
        const int rows = state.maxV - state.minV + 1;
        if (state.minV > 0) n.height = state.minV + rows;
        width = std::min(state.maxU + 1, width), height = n.height ? n.height : 2 * rows, second = state.minV;
    }
    // Where a texel with no alpha keeps all its color, the alpha of the texture says how much of what is behind shows. The pictures always have it the
    // usual way, and the shader turns it around again.
    const bool lessIsMore = ((state.flags & kBlend) && state.blendC == 0 && state.blendD == 0) || ((state.flags & kAlphaTest) && (state.alphaFunction == 2 || state.alphaFunction == 3));
    if (!n.taken && (!limited || n.height)) {
        n.taken = true;
        uint32_t palette[256];
        for (uint32_t i = 0, count = paletteOf(t, palette); lessIsMore && i < count; ++i) palette[i] = (palette[i] & 0xFFFFFF) | (128 - std::min(palette[i] >> 24, 128u)) << 24;
        std::vector<uint32_t> image(static_cast<size_t>(width) * height);
        const int half = height / 2;
        each([&](const Rect& r) {
            row_.resize(static_cast<size_t>(r.x1 - r.x0));
            for (int y = r.y0; y < std::min(r.y1, height); ++y) {
                memory_.readRow(t.psm, t.tbp, t.tbw, r.x0, y, r.x1 - r.x0, row_.data());
                const auto put = [&](int line) {
                    for (int x = r.x0; line < height && x < std::min(r.x1, width); ++x) image[static_cast<size_t>(line) * width + x] = palette[row_[x - r.x0]];
                };
                if (!fields) put(y);
                else if (y >= half) put(2 * (y - half) + 1);
                if (fields && y < height - half) put(2 * y);
            }
        });
        pictures_->take(n.name, fields ? TextureUse::hud : inBlocks ? TextureUse::scenery : batch_.meshes.empty() ? TextureUse::effects : TextureUse::characters, width, height,
                        std::move(image));
    }
    const Picture* const picture = n.entry ? pictures_->picture(n.entry) : nullptr;
    if (!picture) return false;
    constexpr float kNone = 4096;  // after every row
    ref = TextureRef{-1, 0, 0, picture, static_cast<float>(width), static_cast<float>(height) / (fields ? 2 : 1), !fields ? 0 : second ? static_cast<float>(second) : kNone, lessIsMore};
    return true;
}

void Gs::copyLocal() {
    const Registers& r = registers_;
    const uint32_t sbp = bits(r.bitbltbuf, 0, 14), sbw = bits(r.bitbltbuf, 16, 6), spsm = bits(r.bitbltbuf, 24, 6);
    const uint32_t dbp = bits(r.bitbltbuf, 32, 14), dbw = bits(r.bitbltbuf, 48, 6), dpsm = bits(r.bitbltbuf, 56, 6);
    const uint32_t sx = bits(r.trxpos, 0, 11), sy = bits(r.trxpos, 16, 11);
    const uint32_t dx = bits(r.trxpos, 32, 11), dy = bits(r.trxpos, 48, 11);
    const uint32_t width = bits(r.trxreg, 0, 12), height = bits(r.trxreg, 32, 12);
    // TRXPOS.DIR: bit 0 runs bottom to top, bit 1 right to left. It matters when the areas overlap.
    const bool upwards = bits(r.trxpos, 59, 1) != 0, leftwards = bits(r.trxpos, 60, 1) != 0;
    if (!psmSupported(spsm) || !psmSupported(dpsm) || psmTransferBits(spsm) != psmTransferBits(dpsm)) {
        report_.note("cópia local -> local em formato não suportado: " + std::to_string(spsm) + " -> " +
                     std::to_string(dpsm));
        return;
    }
    if (!width || !height) return;
    const auto pages = [&](uint32_t psm, uint32_t bp, uint32_t bw, uint32_t x, uint32_t y) {
        const bool wraps = x + width > 2048 || y + height > 2048;
        const auto side = [&](uint32_t v) { return static_cast<int>(v); };
        return spanOf(psm, bp, bw, wraps ? Rect{0, 0, 2048, 2048} : Rect{side(x), side(y), side(x + width), side(y + height)});
    };
    submit();
    Span from = pages(spsm, sbp, sbw, sx, sy), to = pages(dpsm, dbp, dbw, dx, dy);
    if (spsm == dpsm && copySurface(from, to)) {
        ++report_.localCopies;
        return;
    }
    writeback(from);
    settle(from);
    beforeMemoryWrite(to, false);
    for (uint32_t row = 0; row < height; ++row) {
        const uint32_t y = upwards ? height - 1 - row : row;
        for (uint32_t column = 0; column < width; ++column) {
            const uint32_t x = leftwards ? width - 1 - column : column;
            memory_.write(dpsm, dbp, dbw, (dx + x) & 2047, (dy + y) & 2047,
                          memory_.read(spsm, sbp, sbw, (sx + x) & 2047, (sy + y) & 2047));
        }
    }
    ++report_.localCopies;
}

// A copy of what was drawn stays in the graphics card: the destination becomes a surface too.
bool Gs::copySurface(Span& from, Span& to) {
    if (from.psm != PSMCT32 && from.psm != PSMCT16 && from.psm != PSMCT16S) return false;
    const Rect &a = from.r, &b = to.r;
    if (b.x1 > static_cast<int>(to.bw * 64) || (from.pages & to.pages).any()) return false;
    const auto source = std::find_if(surfaces_.begin(), surfaces_.end(), [&](const Surface& s) {
        return s.psm == from.psm && s.bp == from.bp && s.bw == from.bw && !s.dirty.empty() && a.x1 <= s.width && a.y1 <= s.height;
    });
    if (source == surfaces_.end()) return false;
    Surface& target = surface(to.psm, to.bp, to.bw, b.y1, &*source);
    backend_.copyTarget(source->id, a.x0, a.y0, target.id, b.x0, b.y0, b.x1 - b.x0, b.y1 - b.y0);
    Rect& d = target.dirty;
    d = d.empty() ? b : Rect{std::min(d.x0, b.x0), std::min(d.y0, b.y0), std::max(d.x1, b.x1), std::max(d.y1, b.y1)};
    return true;
}

// Draws what depends on the pages about to be written and releases the surfaces on them.
void Gs::beforeMemoryWrite(Span& span, bool transfer) {
    const PageSet& pages = span.pages;
    if (!batch_.empty()) {
        PageSet used = drawnPages();
        const TextureState& t = batch_.texture;
        const Rect& r = batch_.texels;
        if (t.used) used |= Memory::pages(t.psm, t.tbp, t.tbw, r.x0, r.y0, r.x1, r.y1);
        if ((used & pages).any()) submit();
    }
    for (auto s = surfaces_.begin(); s != surfaces_.end();) {
        const auto current = s++;
        if (!overlap(*current, span)) continue;
        if (span.replaces && allInside(current->blocks, *span.blocks, current->pages)) current->dirty = Rect{};  // nothing of it will be left
        if (transfer && !current->dirty.empty()) {  // part of it stays
            demote(current);
            continue;
        }
        drop(current);
    }
    if (!transfer) {
        settle(span);
    } else if (std::any_of(late_.begin(), late_.end(), [&](const Surface& l) { return overlap(l, span); })) {
        const Transfer& t = transfer_;
        static const std::vector<uint32_t> ones(2048, ~0u);
        if (t.whole) written_->fillBlocks(*span.blocks, pages);
        for (uint32_t y = 0; !t.whole && y < t.height; ++y)
            for (uint32_t x = 0; x < t.width;) {  // the coordinates wrap at 2048
                const uint32_t from = (t.left + x) & 2047, count = std::min(t.width - x, 2048 - from);
                written_->writeRow(t.psm, t.bp, t.bw, from, (t.top + y) & 2047, count, ones.data());
                x += count;
            }
        // A block that was replaced whole is no longer of the surface.
        for (Surface& l : late_) {
            if (!overlap(l, span)) continue;
            const PageSet both = l.pages & pages;
            for (uint32_t block = 0; block < l.blocks.size(); ++block) {
                if (!both[block / 32]) {
                    block |= 31;  // the next page
                    continue;
                }
                if (!l.blocks[block] || !(*span.blocks)[block]) continue;
                const uint8_t* const mask = written_->data() + block * 256;
                if (mask[0] == 0xFF && !std::memcmp(mask, mask + 1, 255)) l.blocks.reset(block);
            }
        }
    }
    memory_.touch(pages);
}

// Writes the rows held: somebody may read them.
void Gs::spill() {
    if (transfer_.held.empty()) return;
    const std::vector<uint8_t> held = std::move(transfer_.held);
    transfer_.held.clear();
    transfer_.blocks = 0;
    transferData(held.data(), held.size());
}

void Gs::transferData(const uint8_t* data, size_t size) {
    Transfer& t = transfer_;
    if (!t.active) {
        if (registers_.trxdir != 0) report_.note("bytes de imagem sem transferência ativa", size);
        return;
    }
    if (t.clock != clock_ || !batch_.empty()) {  // something was drawn since the last chunk
        beforeMemoryWrite(t.span, true);
        t.clock = clock_;
    }
    if (t.blocks) {
        const size_t group = (t.psm == PSMT4 ? 8 : 32) * static_cast<size_t>(t.width);
        while (size && t.active && t.height - t.y >= t.blocks) {
            const uint8_t* from = data;
            const size_t taken = std::min(size, group - t.held.size());
            if (taken < group) {
                t.held.insert(t.held.end(), data, data + taken);
                from = t.held.data();
            }
            data += taken, size -= taken;
            if (taken < group && t.held.size() < group) return;
            if (t.psm == PSMT4) memory_.writeBlocks4(t.bp, t.bw, t.left, t.top + t.y, t.width, from);
            else memory_.writeBlocks32(t.bp, t.bw, t.left, t.top + t.y, t.width, from);
            t.held.clear();
            t.y += t.blocks;
            if (t.y == t.height) t.active = false;
        }
    }
    if (!t.active) return;
    const unsigned width = psmTransferBits(t.psm);
    uint32_t* const row = t.row.data();
    // Pixels of the current row that fit both the row and what is left; `next` gives each one.
    const auto fill = [&](size_t available, const auto& next) {
        const uint32_t x = t.left + t.x;
        const uint32_t count = static_cast<uint32_t>(std::min<size_t>({available, t.width - t.x, 2048 - (x & 2047), 2048}));
        for (uint32_t i = 0; i < count; ++i) row[i] = next(i);
        memory_.writeRow(t.psm, t.bp, t.bw, x & 2047, (t.top + t.y) & 2047, count, row);
        t.x += count;
        if (t.x == t.width) {
            t.x = 0;
            if (++t.y == t.height) t.active = false;
        }
        return count;
    };
    if (width == 4) {
        for (size_t at = 0; at < size * 2 && t.active;)
            at += fill(size * 2 - at, [&](uint32_t i) { return data[(at + i) / 2] >> ((at + i) % 2 * 4) & 15u; });
        return;
    }
    const unsigned bytes = width / 8;
    const auto pixel = [bytes](const uint8_t* from) {
        uint32_t value = 0;
        std::memcpy(&value, from, bytes);
        return value;
    };
    // A 24-bit pixel may be split between two chunks.
    while (size && t.active && !t.rest.empty()) {
        t.rest.push_back(*data++), --size;
        if (t.rest.size() < bytes) continue;
        fill(1, [&](uint32_t) { return pixel(t.rest.data()); });
        t.rest.clear();
    }
    while (size >= bytes && t.active) {
        const uint32_t count = fill(size / bytes, [&](uint32_t i) { return pixel(data + i * bytes); });
        data += count * bytes, size -= count * bytes;
    }
    if (t.active) t.rest.insert(t.rest.end(), data, data + size);
}

}  // namespace jlh::gs
