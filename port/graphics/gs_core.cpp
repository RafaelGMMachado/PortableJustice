// GIFtag and register layouts follow public community documentation (ps2tek) and were checked
// against real dumps of the game (see port/graphics/README.md).
#include "gs_core.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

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
    // Registers with one copy per context.
    const auto context = [&](uint32_t base, uint64_t ContextRegisters::* field) {
        r.context[address - base].*field = value;
    };
    switch (address) {
        case kPRIM:
            r.prim = value & 0x7FF;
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
        case kXYZF2: kick(value, true, true); break;
        case kXYZ2: kick(value, false, true); break;
        case kXYZF3: kick(value, true, false); break;
        case kXYZ3: kick(value, false, false); break;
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
        case kPRMODECONT: r.prmodecont = value & 1; break;
        case kPRMODE: r.prmode = value & 0x7F8; break;
        case kTEXCLUT: r.texclut = value; break;
        case kSCANMSK: r.scanmsk = value; break;
        case kTEXA: r.texa = value; break;
        case kFOGCOL: r.fogcol = value; break;
        case kDIMX: r.dimx = value; break;
        case kDTHE: r.dthe = value; break;
        case kCOLCLAMP: r.colclamp = value; break;
        case kPABE: r.pabe = value; break;
        case kBITBLTBUF: r.bitbltbuf = value; break;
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
    registers_.context[context].tex0 = value;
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
    if (bits(tex0, 55, 1)) {
        report_.note("CLUT CSM2 (não carregada)");
        return;
    }
    if (cpsm != PSMCT32 && cpsm != PSMCT16 && cpsm != PSMCT16S) {
        report_.note("formato de CLUT não suportado");
        return;
    }
    submit();  // pending primitives use the CLUT as it was
    const unsigned entries = bits(tex0, 20, 6) == PSMT4 || bits(tex0, 20, 6) == 0x24 ||
                             bits(tex0, 20, 6) == 0x2C ? 16 : 256;
    const PageSet source = Memory::pages(cpsm, cbp, 1, 0, 0, 16, entries == 16 ? 2 : 16);
    if (bound_ && (targetPages(dirty_) & source).any()) writeback();
    clut_.load(memory_, cbp, cpsm, csa, entries);
}

void Gs::kick(uint64_t xyz, bool withFog, bool drawing) {
    Vertex v = vertex_;
    v.x = bits(xyz, 0, 16);
    v.y = bits(xyz, 16, 16);
    v.z = withFog ? bits(xyz, 32, 24) : bits(xyz, 32, 32);

    const unsigned kind = registers_.prim & 7;
    const unsigned needed = kVerticesPerPrimitive[kind];
    if (!needed) {
        if (drawing) {
            ++report_.kicked;
            ++report_.discarded["tipo de primitiva reservado"];
        }
        return;
    }
    queue_[queued_++] = v;
    if (queued_ < needed) return;

    const Vertex* vertices[3] = {&queue_[0], &queue_[1], &queue_[2]};
    if (drawing) emit(kind, vertices, needed);

    if (kind == kLineStrip) {
        queue_[0] = queue_[1];
        queued_ = 1;
    } else if (kind == kTriangleStrip) {
        queue_[0] = queue_[1];
        queue_[1] = queue_[2];
        queued_ = 2;
    } else if (kind == kTriangleFan) {
        queue_[1] = queue_[2];
        queued_ = 2;
    } else {
        queued_ = 0;
    }
}

// Fills the state, target and texture of a primitive; false (with a reason) if it cannot be drawn.
bool Gs::describe(Batch& batch, uint32_t attributes) {
    const Registers& r = registers_;
    const ContextRegisters& c = r.context[bits(attributes, 9, 1)];
    PixelState& s = batch.state;
    std::memset(&s, 0, sizeof s);

    Target& target = batch.target;
    target.fbp = bits(c.frame, 0, 9) * 32;
    target.fbw = bits(c.frame, 16, 6);
    target.fpsm = bits(c.frame, 24, 6);
    if (!target.fbw) {
        ++report_.discarded["FRAME com largura zero"];
        return false;
    }
    if (target.fpsm != PSMCT32 && target.fpsm != PSMCT24 && target.fpsm != PSMCT16 && target.fpsm != PSMCT16S) {
        ++report_.discarded["formato de framebuffer não suportado: " + std::to_string(target.fpsm)];
        return false;
    }
    if (psmIs16(target.fpsm)) s.flags |= kTarget16;
    if (target.fpsm == PSMCT24) s.flags |= kTarget24;
    s.frameMask = bits(c.frame, 32, 32);

    s.scissor[0] = static_cast<int32_t>(bits(c.scissor, 0, 11));
    s.scissor[1] = static_cast<int32_t>(bits(c.scissor, 32, 11));
    s.scissor[2] = std::min<int32_t>(static_cast<int32_t>(bits(c.scissor, 16, 11)) + 1,
                                     static_cast<int32_t>(target.fbw * 64));
    s.scissor[3] = static_cast<int32_t>(bits(c.scissor, 48, 11)) + 1;
    batch.height = s.scissor[3];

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
            ++report_.discarded["formato de Z não suportado: " + std::to_string(target.zpsm)];
            return false;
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
    if (c.fba & 1) s.flags |= kForceAlpha;
    if ((r.dthe & 1) && psmIs16(target.fpsm)) {
        s.flags |= kDither;
        for (unsigned i = 0; i < 16; ++i) {
            const int value = static_cast<int>(bits(r.dimx, 4 * i, 3));
            s.dither[i] = value >= 4 ? value - 8 : value;
        }
    }

    TextureState& t = batch.texture;
    t = TextureState{};
    if (bits(attributes, 4, 1)) {
        t.used = 1;
        t.tbp = bits(c.tex0, 0, 14);
        t.tbw = bits(c.tex0, 14, 6);
        t.psm = bits(c.tex0, 20, 6);
        t.width = 1u << std::min(bits(c.tex0, 26, 4), 10u);
        t.height = 1u << std::min(bits(c.tex0, 30, 4), 10u);
        if (!psmSupported(t.psm)) {
            ++report_.discarded["formato de textura não suportado: " + std::to_string(t.psm)];
            return false;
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
            report_.note("filtro de redução diferente do de ampliação (usado o de ampliação)");
        if (bits(c.tex1, 2, 3)) report_.note("mipmap (usado só o nível 0)");
        s.wrapU = bits(c.clamp, 0, 2);
        s.wrapV = bits(c.clamp, 2, 2);
        s.minU = static_cast<int32_t>(bits(c.clamp, 4, 10));
        s.maxU = static_cast<int32_t>(bits(c.clamp, 14, 10));
        s.minV = static_cast<int32_t>(bits(c.clamp, 24, 10));
        s.maxV = static_cast<int32_t>(bits(c.clamp, 34, 10));
    }
    return true;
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

}  // namespace

void Gs::emit(unsigned kind, const Vertex* const* vertices, unsigned count) {
    ++report_.kicked;
    const uint32_t attributes = static_cast<uint32_t>(
        registers_.prmodecont ? registers_.prim : (registers_.prmode | (registers_.prim & 7)));
    Batch next;
    if (!describe(next, attributes)) return;
    const PixelState& s = next.state;
    const ContextRegisters& c = registers_.context[bits(attributes, 9, 1)];
    const bool sprite = kind == kSprite;
    const bool line = kind == kLine || kind == kLineStrip;
    const bool gouraud = bits(attributes, 3, 1) && !sprite;
    const bool texelCoords = (s.flags & kTexelCoords) != 0;
    const float offsetX = static_cast<float>(bits(c.xyoffset, 0, 16));
    const float offsetY = static_cast<float>(bits(c.xyoffset, 32, 16));
    const Vertex& last = *vertices[count - 1];

    const bool flatZ = sprite || count == 1 ||
                       (vertices[0]->z == vertices[1]->z && (line || vertices[0]->z == vertices[2]->z));
    GpuVertex out[3];
    for (unsigned i = 0; i < count; ++i) {
        const Vertex& v = *vertices[i];
        GpuVertex& g = out[i];
        g.x = (static_cast<float>(v.x) - offsetX) / 16.0f + 0.5f;
        g.y = (static_cast<float>(v.y) - offsetY) / 16.0f + 0.5f;
        const uint32_t depth = flatZ ? last.z : v.z;
        g.flatZ = s.depthMax ? std::min(depth, s.depthMax) : depth;
        g.z = static_cast<float>(g.flatZ);
        g.useFlatZ = flatZ;
        const Vertex& shade = gouraud ? v : last;
        for (unsigned channel = 0; channel < 4; ++channel) g.color[channel] = shade.color[channel];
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
        texelRange(lowU, highU, s.textureWidth, s.wrapU, s.minU, s.maxU, texels.x0, texels.x1);
        texelRange(lowV, highV, s.textureHeight, s.wrapV, s.minV, s.maxV, texels.y0, texels.y1);
    }

    if (bits(attributes, 5, 1)) report_.note("névoa (fog) ignorada");
    if (bits(attributes, 7, 1)) report_.note("antialias (AA1) ignorado");
    if (registers_.scanmsk & 3) report_.note("SCANMSK ignorado");
    if (next.target.useZ && next.target.zbp == next.target.fbp)
        report_.note("cor e Z no mesmo endereço");
    if ((s.flags & kDepth) && !flatZ && s.depthMax > 0xFFFF)
        report_.note("Z de 24/32 bits interpolado em float (precisão reduzida)");

    bool compatible = !batch_.vertices.empty() && batch_.target == next.target &&
                      batch_.texture == next.texture && batch_.height == next.height &&
                      std::memcmp(&batch_.state, &next.state, sizeof(PixelState)) == 0;
    if (s.flags & kTextured) {
        const TextureState& t = next.texture;
        const Target& target = next.target;
        const bool writesZ = (s.flags & kDepthWrite) != 0;
        const auto destinationPages = [&](const Rect& r) {
            PageSet set = Memory::pages(target.fpsm, target.fbp, target.fbw, r.x0, r.y0, r.x1, r.y1);
            if (writesZ) set |= Memory::pages(target.zpsm, target.zbp, target.fbw, r.x0, r.y0, r.x1, r.y1);
            return set;
        };
        const PageSet source = Memory::pages(t.psm, t.tbp, t.tbw, texels.x0, texels.y0, texels.x1, texels.y1);
        // Pages are a cheap first test; blocks decide (an unaligned texture can share a page with
        // the target without sharing a pixel).
        if ((source & destinationPages(area)).any() || (compatible && (source & destinationPages(batch_.area)).any())) {
            const BlockSet sampled = Memory::blocks(t.psm, t.tbp, t.tbw, texels.x0, texels.y0, texels.x1, texels.y1);
            const auto overlaps = [&](const Rect& r) {
                BlockSet set = Memory::blocks(target.fpsm, target.fbp, target.fbw, r.x0, r.y0, r.x1, r.y1);
                if (writesZ) set |= Memory::blocks(target.zpsm, target.zbp, target.fbw, r.x0, r.y0, r.x1, r.y1);
                return (sampled & set).any();
            };
            if (overlaps(area))
                report_.note("primitiva que lê como textura o que ela mesma desenha (vê a imagem anterior a ela)");
            if (compatible && overlaps(batch_.area)) {
                compatible = false;
                ++report_.feedbackSplits;
            }
        }
    }
    if (!compatible) {
        submit();
        batch_.state = next.state;
        batch_.target = next.target;
        batch_.texture = next.texture;
        batch_.height = next.height;
    }
    batch_.area.add(area);
    batch_.texels.add(texels);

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
        for (unsigned i : {0u, 1u, 2u, 2u, 1u, 3u}) batch_.vertices.push_back(corner[i]);
    } else if (line) {
        pushLine(out[0], out[1]);
    } else if (kind == kPoint) {
        GpuVertex corner[4] = {out[0], out[0], out[0], out[0]};
        for (unsigned i = 0; i < 4; ++i) {
            corner[i].x += (i & 1) ? 0.5f : -0.5f;
            corner[i].y += (i & 2) ? 0.5f : -0.5f;
        }
        for (unsigned i : {0u, 1u, 2u, 2u, 1u, 3u}) batch_.vertices.push_back(corner[i]);
    } else {
        batch_.vertices.insert(batch_.vertices.end(), out, out + 3);
    }
    ++report_.drawn[kPrimitiveNames[kind]];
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
        for (unsigned i = 0; i < 4; ++i) v.color[i] = mix(a.color[i], b.color[i]);
        v.s = mix(a.s, b.s);
        v.t = mix(a.t, b.t);
        v.q = mix(a.q, b.q);
        return v;
    };
    const GpuVertex start = at(shift), end = at(1 + shift);
    GpuVertex corner[4] = {start, end, start, end};
    for (unsigned i = 0; i < 4; ++i) (xMajor ? corner[i].y : corner[i].x) += (i & 2) ? 0.5f : -0.5f;
    for (unsigned i : {0u, 1u, 2u, 2u, 1u, 3u}) batch_.vertices.push_back(corner[i]);
}

std::vector<Region> Gs::drawnRegions() const {
    std::vector<Region> regions;
    for (const auto& [key, area] : drawn_)
        regions.push_back(Region{key[0], key[1], key[2], area.x0, area.y0, area.x1, area.y1});
    return regions;
}

PageSet Gs::targetPages(const Rect& area) const {
    PageSet set = Memory::pages(target_.fpsm, target_.fbp, target_.fbw, area.x0, area.y0, area.x1, area.y1);
    if (target_.useZ)
        set |= Memory::pages(target_.zpsm, target_.zbp, target_.fbw, area.x0, area.y0, area.x1, area.y1);
    return set;
}

void Gs::writeback() {
    if (!bound_ || dirty_.empty()) return;
    backend_.readTarget(color_.data(), target_.useZ ? depth_.data() : nullptr);
    const bool half = psmIs16(target_.fpsm);
    for (int y = dirty_.y0; y < dirty_.y1; ++y) {
        for (int x = dirty_.x0; x < dirty_.x1; ++x) {
            const size_t at = static_cast<size_t>(y) * targetWidth_ + x;
            uint32_t value = color_[at];
            if (half)
                value = (value >> 3 & 31) | (value >> 11 & 31) << 5 | (value >> 19 & 31) << 10 | (value >> 31) << 15;
            memory_.write(target_.fpsm, target_.fbp, target_.fbw, x, y, value);
            if (target_.useZ) memory_.write(target_.zpsm, target_.zbp, target_.fbw, x, y, depth_[at]);
        }
    }
    memory_.touch(targetPages(dirty_));
    dirty_ = Rect{};
    ++report_.writebacks;
}

void Gs::bindTarget(const Target& target, int height) {
    if (bound_ && target_ == target && height <= targetHeight_) return;
    writeback();
    target_ = target;
    targetWidth_ = static_cast<int>(target.fbw * 64);
    targetHeight_ = height;
    const size_t pixels = static_cast<size_t>(targetWidth_) * height;
    color_.assign(pixels, 0);
    depth_.assign(pixels, 0);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < targetWidth_; ++x) {
            const size_t at = static_cast<size_t>(y) * targetWidth_ + x;
            uint32_t value = memory_.read(target.fpsm, target.fbp, target.fbw, x, y);
            if (psmIs16(target.fpsm)) value = expand16(static_cast<uint16_t>(value), 0x80ull << 32);
            // The upper byte of a 24-bit target is kept by Memory::write.
            color_[at] = value;
            if (target.useZ) depth_[at] = memory_.read(target.zpsm, target.zbp, target.fbw, x, y);
        }
    }
    backend_.setTarget(targetWidth_, height, color_.data(), target.useZ ? depth_.data() : nullptr);
    bound_ = true;
    dirty_ = Rect{};
}

TextureRef Gs::texture(const TextureState& t, const Rect& texels) {
    const PageSet pages = Memory::pages(t.psm, t.tbp, t.tbw, texels.x0, texels.y0, texels.x1, texels.y1);
    if (bound_ && (targetPages(dirty_) & pages).any()) writeback();

    const std::array<uint64_t, 4> key{
        t.tbp | static_cast<uint64_t>(t.tbw) << 16 | static_cast<uint64_t>(t.psm) << 24 |
            static_cast<uint64_t>(t.cpsm) << 32 | static_cast<uint64_t>(t.csa) << 40,
        t.texa,
        static_cast<uint64_t>(texels.x0) | static_cast<uint64_t>(texels.y0) << 32,
        static_cast<uint64_t>(texels.x1) | static_cast<uint64_t>(texels.y1) << 32};
    const uint64_t version = memory_.version(pages);
    const uint64_t clut = isIndexed(t.psm) ? clut_.generation() : 0;
    const auto found = textures_.find(key);
    if (found != textures_.end() && found->second.version == version && found->second.clut == clut)
        return found->second.ref;

    const int width = texels.x1 - texels.x0, height = texels.y1 - texels.y0;
    std::vector<uint32_t> image(static_cast<size_t>(width) * height);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            uint32_t value = memory_.read(t.psm, t.tbp, t.tbw, texels.x0 + x, texels.y0 + y);
            if (isIndexed(t.psm)) {
                value = t.cpsm == PSMCT32 ? clut_.entry32(t.csa, value) : expand16(clut_.entry16(t.csa, value), t.texa);
            } else if (psmIs16(t.psm)) {
                value = expand16(static_cast<uint16_t>(value), t.texa);
            } else if (t.psm == PSMCT24 || t.psm == PSMZ24) {
                const bool transparent = bits(t.texa, 15, 1) && !value;
                value |= (transparent ? 0u : bits(t.texa, 0, 8)) << 24;
            }
            image[static_cast<size_t>(y) * width + x] = value;
        }
    }
    ++report_.texturesDecoded;

    if (found != textures_.end()) {
        backend_.destroyTexture(found->second.ref.id);
        textures_.erase(found);
    }
    if (textures_.size() >= 512) {
        for (const auto& entry : textures_) backend_.destroyTexture(entry.second.ref.id);
        textures_.clear();
    }
    const TextureRef ref{backend_.createTexture(width, height, image.data()), texels.x0, texels.y0};
    textures_[key] = CachedTexture{version, clut, ref};
    return ref;
}

void Gs::submit() {
    if (batch_.vertices.empty()) return;
    TextureRef ref;
    if (batch_.texture.used) {
        // The texture is read before the batch draws, from memory as it is now. emit() ends the
        // batch before a primitive that samples what the batch already drew.
        ref = texture(batch_.texture, batch_.texels);
    }
    bindTarget(batch_.target, batch_.height);
    backend_.draw(batch_.state, ref, batch_.vertices.data(), batch_.vertices.size());
    dirty_.add(batch_.area);
    const Target& target = batch_.target;
    drawn_[{target.fpsm, target.fbp, target.fbw}].add(batch_.area);
    if (batch_.state.flags & kDepthWrite) drawn_[{target.zpsm, target.zbp, target.fbw}].add(batch_.area);
    ++report_.batches;
    batch_.vertices.clear();
    batch_.area = Rect{};
    batch_.texels = Rect{};
}

void Gs::sync() {
    submit();
    writeback();
}

void Gs::startTransfer(uint32_t direction) {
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
    t.pages = Memory::pages(t.psm, t.bp, t.bw, t.left, t.top, t.left + t.width, t.top + t.height);
    t.active = true;
    ++report_.transfers;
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
        if (x + width > 2048 || y + height > 2048) return PageSet().set();  // the coordinates wrap
        return Memory::pages(psm, bp, bw, x, y, x + width, y + height);
    };
    submit();
    if (bound_ && (targetPages(dirty_) & pages(spsm, sbp, sbw, sx, sy)).any()) writeback();
    beforeMemoryWrite(pages(dpsm, dbp, dbw, dx, dy));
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

// Draws what is pending and releases the target if the pages about to be written are part of it.
void Gs::beforeMemoryWrite(const PageSet& pages) {
    submit();
    if (bound_ && (targetPages(Rect{0, 0, targetWidth_, targetHeight_}) & pages).any()) {
        writeback();
        bound_ = false;
    }
    memory_.touch(pages);
}

void Gs::transferData(const uint8_t* data, size_t size) {
    Transfer& t = transfer_;
    if (!t.active) {
        if (registers_.trxdir != 0) report_.note("bytes de imagem sem transferência ativa", size);
        return;
    }
    beforeMemoryWrite(t.pages);  // a draw may have happened since the last chunk
    const unsigned width = psmTransferBits(t.psm);
    const auto put = [&](uint32_t value) {
        memory_.write(t.psm, t.bp, t.bw, (t.left + t.x) & 2047, (t.top + t.y) & 2047, value);
        if (++t.x == t.width) {
            t.x = 0;
            if (++t.y == t.height) t.active = false;
        }
    };
    if (width == 4) {
        for (size_t i = 0; i < size && t.active; ++i) {
            put(data[i] & 15);
            if (t.active) put(data[i] >> 4);
        }
        return;
    }
    // A 24-bit pixel may be split between two chunks.
    const unsigned bytes = width / 8;
    for (size_t i = 0; i < size && t.active; ++i) {
        t.rest.push_back(data[i]);
        if (t.rest.size() < bytes) continue;
        uint32_t value = 0;
        std::memcpy(&value, t.rest.data(), bytes);
        t.rest.clear();
        put(value);
    }
}

}  // namespace jlh::gs
