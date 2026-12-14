// The GS front end: GIF packets -> registers -> vertex kick -> draw list, plus host transfers.
// Local memory is the authority; the backend holds a copy of one target, written back before the
// core reads or overwrites those pages.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "gs_backend.hpp"
#include "gs_memory.hpp"

namespace jlh::gs {

enum Register : uint32_t {
    kPRIM = 0x00, kRGBAQ = 0x01, kST = 0x02, kUV = 0x03, kXYZF2 = 0x04, kXYZ2 = 0x05, kTEX0_1 = 0x06,
    kCLAMP_1 = 0x08, kFOG = 0x0A, kXYZF3 = 0x0C, kXYZ3 = 0x0D, kAD = 0x0E, kNOP = 0x0F, kTEX1_1 = 0x14,
    kTEX2_1 = 0x16, kXYOFFSET_1 = 0x18, kPRMODECONT = 0x1A, kPRMODE = 0x1B, kTEXCLUT = 0x1C,
    kSCANMSK = 0x22, kMIPTBP1_1 = 0x34, kMIPTBP2_1 = 0x36, kTEXA = 0x3B, kFOGCOL = 0x3D,
    kTEXFLUSH = 0x3F, kSCISSOR_1 = 0x40, kALPHA_1 = 0x42, kDIMX = 0x44, kDTHE = 0x45, kCOLCLAMP = 0x46,
    kTEST_1 = 0x47, kPABE = 0x49, kFBA_1 = 0x4A, kFRAME_1 = 0x4C, kZBUF_1 = 0x4E, kBITBLTBUF = 0x50,
    kTRXPOS = 0x51, kTRXREG = 0x52, kTRXDIR = 0x53, kHWREG = 0x54, kSIGNAL = 0x60, kFINISH = 0x61,
    kLABEL = 0x62,
};

struct ContextRegisters {
    uint64_t xyoffset = 0, tex0 = 0, tex1 = 0, clamp = 0, miptbp1 = 0, miptbp2 = 0, scissor = 0,
             alpha = 0, test = 0, fba = 0, frame = 0, zbuf = 0;
};

struct Registers {
    uint64_t prim = 0, prmodecont = 1, prmode = 0, texclut = 0, scanmsk = 0, texa = 0, fogcol = 0,
             dimx = 0, dthe = 0, colclamp = 1, pabe = 0, bitbltbuf = 0, trxdir = 3, trxpos = 0, trxreg = 0;
    ContextRegisters context[2];
};

struct Vertex {
    uint32_t x = 0, y = 0, z = 0;  // 12.4 fixed point and raw depth
    uint8_t color[4] = {0, 0, 0, 0};
    float s = 0, t = 0, q = 1;
    uint32_t u = 0, v = 0;  // 10.4
};

struct Report {
    std::map<std::string, uint64_t> drawn;        // primitives drawn, by type
    std::map<std::string, uint64_t> discarded;    // primitives not drawn, by reason
    std::map<std::string, uint64_t> unsupported;  // features that were approximated or ignored
    uint64_t kicked = 0;                          // primitives completed by a drawing kick
    uint64_t batches = 0, transfers = 0, texturesDecoded = 0, writebacks = 0;
    uint64_t localCopies = 0;     // local -> local transfers done
    uint64_t feedbackSplits = 0;  // batches ended because the next primitive samples what they drew
    void note(const std::string& what, uint64_t count = 1) { unsupported[what] += count; }
};

// A rectangle [x0, x1) x [y0, y1) of a buffer in local memory.
struct Region {
    uint32_t psm, bp, bw;
    int x0, y0, x1, y1;
};

class Gs {
public:
    Gs(Memory& memory, Backend& backend, Report& report) : memory_(memory), backend_(backend), report_(report) {}

    // Initial state of a dump. `vertex` is the pending RGBAQ/ST/UV.
    void restore(const Registers& registers, const Vertex& vertex);
    // One GIF transfer of `path` (0..2); packets may span transfers.
    void transfer(unsigned path, const uint8_t* data, size_t size);
    void write(uint32_t address, uint64_t value);
    // Draws everything pending and writes the target back to local memory.
    void sync();
    bool pathBusy() const;
    // Bounding box of everything drawn so far, per color and depth buffer.
    std::vector<Region> drawnRegions() const;

    const Registers& registers() const { return registers_; }

private:
    struct Path {
        unsigned flag = 0, count = 0, index = 0;
        uint32_t loops = 0;  // PACKED/REGLIST: registers left; IMAGE: quadwords left
        uint8_t regs[16] = {};
        float q = 1;
        std::vector<uint8_t> pending;
    };
    struct Target {
        uint32_t fbp = 0, fbw = 0, fpsm = 0, zbp = 0, zpsm = 0, useZ = 0;
        bool operator==(const Target&) const = default;
    };
    struct TextureState {
        uint32_t used = 0, tbp = 0, tbw = 0, psm = 0, width = 0, height = 0, cpsm = 0, csa = 0;
        uint64_t texa = 0;
        bool operator==(const TextureState&) const = default;
    };
    struct Rect {
        int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
        bool empty() const { return x1 <= x0 || y1 <= y0; }
        void add(const Rect& other);
    };
    struct Batch {
        PixelState state{};
        Target target;
        TextureState texture;
        Rect texels, area;
        int height = 0;
        std::vector<GpuVertex> vertices;
    };
    struct Transfer {
        bool active = false;
        uint32_t bp = 0, bw = 0, psm = 0, left = 0, top = 0, width = 0, height = 0, x = 0, y = 0;
        std::vector<uint8_t> rest;
        PageSet pages;
    };
    struct CachedTexture {
        uint64_t version = 0, clut = 0;
        TextureRef ref;
    };

    void tag(Path& path, const uint8_t* quad);
    void quadword(Path& path, const uint8_t* quad);
    void packed(Path& path, uint32_t reg, uint64_t low, uint64_t high);
    void writeTex0(unsigned context, uint64_t value);
    void loadClut(uint64_t tex0);
    void kick(uint64_t xyz, bool withFog, bool drawing);
    void emit(unsigned kind, const Vertex* const* vertices, unsigned count);
    bool describe(Batch& batch, uint32_t attributes);
    void submit();
    void pushLine(const GpuVertex& a, const GpuVertex& b);
    void copyLocal();
    void writeback();
    void bindTarget(const Target& target, int height);
    PageSet targetPages(const Rect& area) const;
    TextureRef texture(const TextureState& state, const Rect& texels);
    void startTransfer(uint32_t direction);
    void transferData(const uint8_t* data, size_t size);
    void beforeMemoryWrite(const PageSet& pages);

    Memory& memory_;
    Backend& backend_;
    Report& report_;
    Registers registers_;
    Vertex vertex_;
    std::array<Vertex, 3> queue_;
    unsigned queued_ = 0;
    std::array<Path, 3> paths_;
    Clut clut_;
    int64_t cbp0_ = -1, cbp1_ = -1;
    Transfer transfer_;
    Batch batch_;

    bool bound_ = false;
    Target target_;
    int targetWidth_ = 0, targetHeight_ = 0;
    Rect dirty_;
    std::vector<uint32_t> color_, depth_;

    std::map<std::array<uint64_t, 4>, CachedTexture> textures_;
    std::map<std::array<uint32_t, 3>, Rect> drawn_;  // {psm, bp, bw}
};

}  // namespace jlh::gs
