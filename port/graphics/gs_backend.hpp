// What the GS core asks of a renderer. The core owns local memory; a backend only rasterizes into
// a copy of the current target (one uint32 per pixel: RGBA8 color, raw depth) that the core reads back.
#pragma once

#include <cstddef>
#include <cstdint>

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

struct GpuVertex {
    float x, y;  // target pixels, already shifted so that pixel centers match GS sample points
    float z;
    uint32_t flatZ;
    uint32_t useFlatZ;
    float color[4];
    float s, t, q;  // texels (UV) or S*width, T*height, Q
};

// A decoded texture rectangle; `originX/Y` is its position in texel space.
struct TextureRef {
    int id = -1;
    int originX = 0, originY = 0;
};

class Backend {
public:
    virtual ~Backend() = default;
    virtual void setTarget(int width, int height, const uint32_t* color, const uint32_t* depth) = 0;
    virtual void readTarget(uint32_t* color, uint32_t* depth) = 0;
    virtual int createTexture(int width, int height, const uint32_t* rgba) = 0;
    virtual void destroyTexture(int id) = 0;
    virtual void draw(const PixelState& state, const TextureRef& texture, const GpuVertex* vertices, size_t count) = 0;
};

}  // namespace jlh::gs
