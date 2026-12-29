// What the GS core asks of a renderer. The core owns local memory; a backend only rasterizes into
// copies of the color and depth buffers (one uint32 per pixel: RGBA8 color, raw depth) that the core reads back.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace jlh::gs {

enum DrawFlags : uint32_t {
    kTextured = 1u << 0,
    kTexelCoords = 1u << 1,  // coordinates are already texels (UV); otherwise S, T are divided by Q
    kBilinear = 1u << 2,
    kTextureAlpha = 1u << 3,  // TCC
    kBlend = 1u << 4,
    kAlphaTest = 1u << 5,
    kDestAlphaTest = 1u << 6,
    kDestAlphaMode = 1u << 7,  // DATM
    kDepth = 1u << 8,          // the depth buffer takes part
    kDepthWrite = 1u << 9,
    kColorClamp = 1u << 10,
    kPerPixelAlphaBlend = 1u << 11,  // PABE
    kForceAlpha = 1u << 12,          // FBA
    kDither = 1u << 13,
    kTarget16 = 1u << 14,
    kTarget24 = 1u << 15,
    kSkipEven = 1u << 16,  // SCANMSK
    kSkipOdd = 1u << 17,
    kFullColor = 1u << 19,  // a 16-bit target that keeps 8 bits per color (setFullColor)
    kEven = 1u << 20,  // with kFullColor: copies of the picture over itself, that must not make it darker (bit 3 of DIMX, which the GS ignores)
    kCoverage = 1u << 18,  // antialiased line: `s` is the distance to it, in pixels
};

// Only 32-bit members, so two states can be compared byte by byte.
struct PixelState {
    uint32_t flags;
    uint32_t frameMask;
    uint32_t alphaFunction, alphaReference, alphaFail, depthFunction;
    uint32_t blendA, blendB, blendC, blendD;
    uint32_t blendFix, textureFunction, wrapU, wrapV;
    int32_t minU, maxU, minV, maxV;
    int32_t textureWidth, textureHeight;
    uint32_t depthMax;
    int32_t scissor[4];  // x0, y0, x1, y1 (x1 and y1 exclusive)
    int32_t dither[16];
};

constexpr uint32_t kPictured = 1u << 21;  // of the backend, in the flags: the texture is a Picture
constexpr uint32_t kFenced = 1u << 22;    // and nothing is read out of the piece of it that each triangle asked for

struct GpuVertex {
    float x, y;  // target pixels, already shifted so that pixel centers match GS sample points
    float z;  // interpolated; negative when the primitive has one depth, exactly `flatZ`
    uint32_t flatZ;
    uint16_t color[4];  // 8.8 fixed point
    float s, t, q;  // texels (UV) or S*width, T*height, Q
};

static_assert(sizeof(GpuVertex) == 36);

struct Picture;  // of a backend: an image of any size, with its mipmaps, to be used in the place of a texture

// A decoded texture rectangle; `originX/Y` is its position in texel space.
struct TextureRef {
    int id = -1;
    int originX = 0, originY = 0;
    const Picture* picture = nullptr;  // instead of `id`: it covers `across` x `down` texels from the first one on
    float across = 0, down = 0;
    float second = 0;  // the even lines of the picture are the rows of the texture from 0 on, and the odd ones the rows from here on; 0: it is not like this
    bool lessIsMore = false;  // for the console, in this draw, the alpha is 0 where the picture is opaque and 128 where it is clear
};

// All the levels of a picture, the largest first, one after the other.
struct PictureData {
    enum Format { rgba8, bc1, bc3, bc7 } format = rgba8;  // alpha: 255 is opaque
    int width = 0, height = 0, levels = 1;
    std::vector<uint8_t> bytes;
    static size_t rowOf(Format f, int width) { return f == rgba8 ? size_t{4} * width : size_t{f == bc1 ? 8u : 16u} * ((width + 3) / 4); }
    static size_t sizeOf(Format f, int width, int height) { return rowOf(f, width) * (f == rgba8 ? height : (height + 3) / 4); }
};

struct MeshRun;  // gs_mesh.hpp
struct MeshVertex;
struct MeshMatrix;

// How a picture goes on the screen: the proportion of what is shown, how much of the height that is, around the middle, and up to which proportion the
// sides that are left have the same picture, larger, darker and out of focus, instead of black.
struct Fit {
    double aspect, tall, sides;
    Fit(double aspect = 4.0 / 3, double tall = 1, double sides = 0) : aspect(aspect), tall(tall), sides(sides) {}
};

// How present() goes with the screen: not waiting, but only whole pictures appear; waiting for it; or not waiting for anything, with the picture cut in two
// if it changes in the middle of the screen.
enum class Sync { none, wait, tear };

class Backend {
public:
    virtual ~Backend() = default;
    virtual int createTarget(int width, int height, const uint32_t* pixels) = 0;
    virtual void destroyTarget(int id) = 0;
    // The rectangle [x0, x1) x [y0, y1), without padding between rows.
    virtual void readTarget(int id, int x0, int y0, int x1, int y1, uint32_t* out) = 0;
    virtual int createTexture(int width, int height, const uint32_t* rgba) = 0;
    // From the blocks of an indexed texture as local memory has them (Memory::copyBlocks). `palette` has 256 colors or, with 4 bits, 16.
    struct Blocks {
        uint32_t psm;
        int x0, y0, x1, y1;  // in texels
    };
    virtual int createTexture(const Blocks& where, const uint8_t* blocks, const uint32_t* palette);
    virtual void destroyTexture(int id) = 0;
    // The only one that any thread may call, at any time. Null if the card does not take it.
    virtual const Picture* openPicture(const PictureData&) { return nullptr; }
    virtual void closePicture(const Picture*) {}  // after the draws that were already asked for
    // A rectangle of a target as a texture, valid until the next one of the same size. `alpha` rebuilds the upper byte as TEXA does.
    struct Alpha {
        bool keep;               // the pixels as they are
        bool fromBit;            // 16-bit pixels: bit 31 picks `high` or `low`; otherwise always `low`
        bool zeroIsClear;        // AEM: a black pixel that would take `low` gets 0
        uint32_t low, high;
        bool operator==(const Alpha&) const = default;
    };
    // The rectangle starts at x, y of the target.
    virtual int textureFromTarget(int id, int x, int y, int width, int height, const Alpha& alpha) = 0;
    // The rectangle of one target, at another place of a different target.
    virtual void copyTarget(int from, int x, int y, int to, int toX, int toY, int width, int height) = 0;
    // Replaces the bits of `mask` in the whole target.
    virtual void patchTarget(int id, const uint32_t* pixels, const uint32_t* mask) = 0;
    // A texture made of `pixels`, with some of them taken from targets: the graphics card does it, and nobody waits for it. Valid until the next one
    // of the same size.
    struct Mend {
        uint32_t to, from;  // x | y << 16, in the texture and in the target
        uint32_t shift;     // of the texel in the pixel of the target, as local memory has it
    };
    struct MendSource {
        int target;
        bool is16;  // the target has a 16-bit color format
        std::vector<Mend> mends;
    };
    struct Texels {
        uint32_t bits;            // of each one
        const uint32_t* palette;  // 1 << bits colors; null if there is none
        Alpha alpha;              // for the others
    };
    virtual int mendedTexture(int width, int height, const uint32_t* pixels, const std::vector<MendSource>& sources, const Texels& texels) = 0;
    // Shows the top left corner of a target in a window (HWND), as large as fits.
    virtual void present(void* window, int id, int width, int height, Fit fit) = 0;
    // What `present` would show in a window of this size.
    virtual std::vector<uint32_t> screenshot(int id, int width, int height, int across, int down, Fit fit) = 0;
    virtual void setSync(Sync sync) = 0;
    virtual void setSharpness(float sharpness) = 0;  // of what is shown: 0 (none) to 1
    virtual int scale() const = 0;
    // 16-bit targets drawn with dither keep 8 bits per color and have no dither. They stay as bright as with it.
    virtual void setFullColor(bool on) = 0;
    // `to` = the picture of `from` in the colors of `tone` (128: as it is), over the one of `before` with the opacity `alpha` (128: only the new one).
    // The three targets have the same size.
    virtual void keep(int from, int before, int to, const uint32_t (&tone)[3], uint32_t alpha) = 0;
    // Light from what shines in the scene, over the picture of `color`. `depth`: its 16-bit depth buffer, of the same size.
    struct Lens { float distance, across; };  // of the projection matrix of the game, and how much narrower its picture is
    virtual void light(int, int, const Lens&) {}
    // The top left corner of a target with all the pixels it has: `scale` times the width and the height.
    virtual std::vector<uint32_t> picture(int id, int width, int height) = 0;
    // `depth` is -1 when the depth buffer does not take part.
    virtual void draw(const PixelState& state, int color, int depth, const TextureRef& texture, const GpuVertex* vertices, size_t count,
                      const uint32_t* indices, size_t indexCount) = 0;
    // The same with vertices that the graphics card transforms and lights; `run` and `matrix` of each one are places in the lists.
    virtual bool drawsMeshes() { return false; }  // the first call may take a second
    virtual void drawMesh(const PixelState&, int, int, const TextureRef&, const MeshVertex*, size_t, const MeshRun*, size_t, const MeshMatrix*, size_t, const uint32_t*, size_t) {}
};

}  // namespace jlh::gs
