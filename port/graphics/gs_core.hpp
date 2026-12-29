// The GS front end: GIF packets -> registers -> vertex kick -> draw list, plus host transfers.
// Local memory is the authority; the backend holds copies of the buffers being drawn (surfaces), written back
// before the core reads or overwrites their pages. Two surfaces never cover the same page.
#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <list>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "gs_backend.hpp"
#include "gs_memory.hpp"
#include "gs_mesh.hpp"
#include "gs_pictures.hpp"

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
    uint64_t batches = 0, transfers = 0, texturesDecoded = 0, wholeTextures = 0, writebacks = 0, targetTextures = 0;
    uint64_t mendedTextures = 0;  // with texels taken from targets by the graphics card
    uint64_t localCopies = 0;     // local -> local transfers done
    uint64_t lit = 0;             // frames that Gs::light found the scene of
    uint64_t strips = 0;          // triangle strips taken whole, by strip()
    uint64_t meshes = 0;          // that the graphics card transformed
    uint64_t flattened = 0;       // batches of them that the processor had to transform after all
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
    // A strip of path 0 still to be transformed; the `run` of its vertices only has kNoTriangle or not.
    void mesh(const MeshPiece& piece);
    void write(uint32_t address, uint64_t value);
    // Draws everything pending.
    void flush() { submit(); }
    // The same, and writes the surfaces back to local memory.
    void sync();
    // The same, only for what `region` shows.
    void sync(const Region& region);
    // Shows a region that starts at the top left corner of a PSMCT32 or PSMCT24 buffer.
    // Keeps the whole picture that the game is about to reduce and put in the display buffer at `shown`: `present` and `screenshot` show it instead of
    // that buffer. `tone` and `alpha` as in Backend::keep; what is under it is the last one that was kept.
    void keep(const Region& whole, uint32_t shown, const uint32_t (&tone)[3], uint32_t alpha);
    void setPictures(PictureSource* pictures) { pictures_ = pictures; }  // null: only the textures of the game
    void setFullColor(bool on) { fullColor_ = on, backend_.setFullColor(on); }
    void present(void* window, const Region& region, Fit fit = {});
    // The same region, with all the pixels of the renderer.
    std::vector<uint32_t> picture(const Region& region);
    // The same region as a window of this size shows it.
    std::vector<uint32_t> screenshot(const Region& region, int across, int down, Fit fit = {});
    // For a picture wider than 4:3, `across` times narrower around its center: the flat primitives of path 2 at the depths of the game's HUD (0, 10,
    // the maximum and, without a texture, 400) on the screen it draws (page 0), except those of the whole width.
    void narrowHud(float across, bool sides = false) { hudAcross_ = across, hudSides_ = sides; }
    // Lights the scene of each frame (Backend::light) before the first flat piece of the HUD over it or, without one, in keep(). A distance of 0: never.
    void lightScene(const Backend::Lens& lens) { lens_ = lens; }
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
    // Grows without filling what is new, and keeps its space when emptied.
    template <class T>
    class List {
    public:
        T* grow(size_t count) {
            if (size_ + count > capacity_) {
                capacity_ = std::max<size_t>(2 * (size_ + count), 4096);
                std::unique_ptr<T[]> larger(new T[capacity_]);
                if (size_) std::memcpy(larger.get(), data_.get(), size_ * sizeof(T));
                data_ = std::move(larger);
            }
            size_ += count;
            return &data_[size_ - count];
        }
        void push_back(const T& v) { *grow(1) = v; }
        bool empty() const { return !size_; }
        size_t size() const { return size_; }
        const T* data() const { return data_.get(); }
        void clear() { size_ = 0; }

    private:
        std::unique_ptr<T[]> data_;
        size_t size_ = 0, capacity_ = 0;
    };
    // A vertex waiting for its primitive; `gpu` is what the description `serial` makes of it.
    struct Queued : Vertex {
        uint64_t serial = 0;
        float texelU = 0, texelV = 0;
        bool texelValid = false;
        uint64_t batch = ~0ull;  // the one that has it, at `index`
        uint32_t index = 0;
        GpuVertex gpu;
    };
    struct Batch {
        PixelState state{};
        Target target;
        TextureState texture;
        Rect texels, area;
        int height = 0;
        uint64_t serial = 0;  // of the description
        List<GpuVertex> vertices;
        List<uint32_t> indices;  // three per triangle
        List<MeshVertex> meshes;  // instead of `vertices`
        List<MeshRun> runs;       // of the meshes
        List<MeshMatrix> matrices;
        bool empty() const { return vertices.empty() && meshes.empty(); }
    };
    // A rectangle of local memory. Pages are a cheap first test; blocks decide, because buffers that do not start on a page share pages without
    // sharing a pixel.
    struct Span {
        uint32_t psm = 0, bp = 0, bw = 0;
        Rect r;
        PageSet pages;
        std::shared_ptr<const BlockSet> blocks;  // when somebody asks
        bool replaces = false;  // every bit of the blocks is about to be written
    };
    struct Transfer {
        bool active = false;
        uint32_t bp = 0, bw = 0, psm = 0, left = 0, top = 0, width = 0, height = 0, x = 0, y = 0;
        std::vector<uint8_t> rest;
        std::array<uint32_t, 2048> row;
        uint32_t blocks = 0;        // it can go to memory this many rows at a time: 8, 16 or, if not at all, 0
        bool whole = false;         // it covers whole blocks and does not wrap
        std::vector<uint8_t> held;  // the first of the next ones
        Span span;
        uint64_t clock = 0;  // batches drawn when the memory was last made ready
    };
    // What the registers say about the next primitives; kept until one of them changes.
    struct Description {
        bool valid = false;
        uint64_t serial = 0;
        uint32_t attributes = 0;
        PixelState state{};
        Target target;
        TextureState texture;
        int height = 0;
        int offsetX = 0, offsetY = 0;
        bool gouraud = false;
        Rect allTexels;                       // that the wrap mode can reach
        bool mayFeedback = false;             // the texture and the target share a page
        uint64_t* discard = nullptr;          // why nothing is drawn
        std::vector<uint64_t*> notes, drawn;  // counted per primitive received and drawn
        uint64_t* coarseDepth = nullptr;
    };
    // A buffer of local memory that the backend holds a copy of.
    struct Surface {
        uint32_t psm = 0, bp = 0, bw = 0;
        int width = 0, height = 0, id = -1;
        PageSet pages;
        BlockSet blocks;
        Rect dirty;
        uint64_t used = 0;
        uint64_t serial = 0;  // changes with every draw
    };
    // The game uses the same places every frame: the blocks of each are kept.
    struct KnownBlocks {
        std::array<uint32_t, 7> place;
        std::shared_ptr<const BlockSet> blocks;
    };
    const std::shared_ptr<const BlockSet>& blocksOf(uint32_t psm, uint32_t bp, uint32_t bw, const Rect& r) const;
    mutable std::array<KnownBlocks, 512> knownBlocks_;
    static Span spanOf(uint32_t psm, uint32_t bp, uint32_t bw, const Rect& r);
    bool overlap(const Surface& surface, Span& span) const;
    struct SeenTexture {  // the last answer for a place in memory
        uint64_t version = 0, clut = 0;
        std::array<uint64_t, 6> content{};
        TextureRef ref;
    };
    struct StoredTexture {  // by content
        TextureRef ref;
        uint64_t used = 0;
    };

    void tag(Path& path, const uint8_t* quad);
    void quadword(Path& path, const uint8_t* quad);
    void packed(Path& path, uint32_t reg, uint64_t low, uint64_t high);
    void writeTex0(unsigned context, uint64_t value);
    void loadClut(uint64_t tex0);
    size_t packedRun(Path& path, const uint8_t* data, size_t quads);
    bool strip(const Path& path, const uint8_t* data, size_t count);
    bool narrowed(unsigned count);
    bool overScene(uint32_t z, int low, int high) const;
    void light();
    void kick(uint32_t x, uint32_t y, uint32_t z, bool drawing);
    void triangle(Queued& a, Queued& b, Queued& c);
    bool reads(const PageSet& source, const Rect& texels, const Rect& drawn) const;
    void join(const Rect& area, const Rect& texels, bool mesh = false);
    bool newer(Span& span) const;
    int meshBottom() const;
    void flatten();
    bool meshesSample(const Span& span) const;
    void emit(unsigned kind, const Vertex* const* vertices, unsigned count);
    void describe();
    void describeNow(Description& d);
    void submit();
    void pushLine(const GpuVertex& a, const GpuVertex& b);
    void pushQuad(const GpuVertex (&corner)[4]);
    void copyLocal();
    bool copySurface(Span& from, Span& to);
    void roundTo5Bits(uint32_t psm);  // the colors in pixels_
    void writeback(Surface& surface);
    void writeback(Span& span);
    void store(uint32_t psm, uint32_t bp, uint32_t bw, const Rect& r, const Surface* late);
    void settle(Span& span);
    bool holds(const Surface& late, Span& span) const;
    void demote(std::list<Surface>::iterator surface);
    void newerRow(const Surface& late, int x, int y, uint32_t count, uint32_t* bits) const;
    void forget(std::list<Surface>::iterator late);
    bool covers(int width, int height) const;
    bool revive(uint32_t psm, uint32_t bp, uint32_t bw, int height);
    enum class Sampled { none, listed, unknown };  // `sampled_` has them, or they are too many to list
    Sampled samples(const Batch& batch, Span& span);
    bool pixelsSample(const Batch& batch, size_t first, const BlockSet& live, const BlockSet& late, size_t& budget);
    bool mendedTexture(const TextureState& state, const Rect& texels, TextureRef& ref);
    uint32_t paletteOf(const TextureState& state, uint32_t (&palette)[256]) const;  // how many colors
    void decode(const TextureState& state, const Rect& area, const uint32_t* palette, std::vector<uint32_t>& image) const;
    void drop(std::list<Surface>::iterator surface);
    Surface& surface(uint32_t psm, uint32_t bp, uint32_t bw, int height, const Surface* keep, bool drawing = false);
    const PageSet& drawnPages();  // by the pending batch
    bool textureOfSurface(const TextureState& state, const Rect& texels, TextureRef& ref);
    TextureRef texture(const TextureState& state, const Rect& texels, bool stored);
    static Rect rounded(const TextureState& t, const Rect& texels);
    void startTransfer(uint32_t direction);
    void remember();
    bool pictured(const TextureState& state, bool stored, TextureRef& ref);
    void transferData(const uint8_t* data, size_t size);
    void spill();
    void beforeMemoryWrite(Span& span, bool transfer);

    Memory& memory_;
    Backend& backend_;
    Report& report_;
    Registers registers_;
    Vertex vertex_;
    std::array<Queued, 3> queue_;
    Queued narrow_[3];  // copies of queue_, by narrowed()
    float hudAcross_ = 1;
    bool hudSides_ = false;
    Backend::Lens lens_{0, 1};
    bool scene_ = false, lit_ = false;  // of this frame: something that tests the depth is in the picture; light() was there
    bool fullColor_ = false;
    struct Kept {
        uint32_t shown;
        int id, width, height;
        bool valid;
    };
    std::vector<Kept> kept_;
    int lastKept_ = -1;
    struct Shown { int id, width, height; };
    Shown shownAt(const Region& region);
    unsigned path_ = 0;  // of the data being read
    std::array<uint8_t, 3> slot_{0, 1, 2};  // of queue_, from the oldest vertex to the newest
    unsigned queued_ = 0;
    std::array<Path, 3> paths_;
    Clut clut_;
    int64_t cbp0_ = -1, cbp1_ = -1;
    Transfer transfer_;
    Batch batch_;

    Description description_;
    uint64_t serial_ = 0;
    std::array<uint64_t*, 8> drawnByKind_{};
    List<GpuVertex> stripVertices_;  // of strip(), until it knows the batch
    List<uint32_t> stripIndices_;
    uint64_t* noPixels_ = nullptr;
    std::list<Surface> surfaces_;
    std::map<std::array<uint32_t, 3>, int> heights_;  // the tallest that each buffer {psm, bp, bw} was
    Rect drawnArea_;                                  // of drawnPages_
    PageSet drawnPages_;
    uint64_t drawnSerial_ = 0;
    struct {  // the last copy of a surface used as a texture
        uint64_t serial = 0;
        int x = 0, y = 0, width = 0, height = 0;
        Backend::Alpha alpha{};
        int texture = -1;
    } copy_;
    uint64_t clock_ = 0;  // batches drawn
    uint64_t serials_ = 0;
    std::vector<uint32_t> pixels_;
    std::vector<uint8_t> blocks_;
    std::vector<uint32_t> sampled_;     // texels, x | y << 16
    std::vector<uint64_t> sampledBits_;  // the same, one bit each
    // Surfaces that a transfer, or another surface, took the place of, in part. Memory gets their pixels only if somebody reads them: usually the game just draws there
    // again, and waiting for the graphics card costs a lot. `blocks` are the ones that nothing else took whole (no two of these
    // surfaces have the same one); in them, `written_` marks what came after.
    std::list<Surface> late_;
    std::unique_ptr<Memory> written_;

    struct Used {  // of one texture, in all the draws so far
        Rect area;
        int misses = 0;  // times it was decoded without having grown: what is around changes, and the piece alone may not
    };
    std::map<std::array<uint64_t, 3>, Used> used_;  // by format, size and the content of the first corner
    std::map<std::array<uint64_t, 4>, SeenTexture> seen_;
    std::map<std::array<uint64_t, 6>, StoredTexture> textures_;
    std::map<std::array<uint32_t, 3>, Rect> drawn_;  // {psm, bp, bw}

    // Only with pictures_. A texture is known by all that the game sent to its place, and not by the part that a draw uses.
    struct Named {
        TextureName name;
        uint64_t generation = 0;  // of the answer
        PictureSource::Entry* entry = nullptr;
        bool taken = false;
        int height = 0;  // of an image with the lines of the two fields apart, when a draw has told
    };
    struct Sent {
        uint32_t psm = 0, bw = 0;
        std::vector<Rect> parts;
        uint64_t version = 0, clut = 0;  // of the answer
        uint32_t asked = 0;              // where its colors are, plus 1
        Named* named = nullptr;
    };
    PictureSource* pictures_ = nullptr;
    std::map<uint32_t, Sent> sent_;  // by the place in memory
    bool sameTexture_ = false;       // nobody wrote BITBLTBUF since the last transfer: one more piece of the same texture
    std::map<std::array<uint64_t, 2>, Named> named_;  // by a quick digest of the blocks and of the colors
    std::vector<uint32_t> row_;
};

}  // namespace jlh::gs
