// D3D11 renderer. The whole GS pixel pipeline (texture function, tests, blend, dither, format
// truncation) runs in the pixel shader on rasterizer ordered views, so it stays in integers and
// keeps primitive order.
#include "gs_mesh.hpp"
#include "d3d11_backend.hpp"

#include <d3d11_3.h>
#include <d3dcompiler.h>
#include <dxgi1_5.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <condition_variable>
#include <cstring>
#include <deque>
#include <map>
#include <mutex>
#include <numeric>
#include <set>
#include <stdexcept>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace jlh::gs {
namespace {

const char* const kShader = R"hlsl(
cbuffer State : register(b0) {
    uint flags;
    uint frameMask;
    uint alphaFunction;
    uint alphaReference;
    uint alphaFail;
    uint depthFunction;
    uint blendA, blendB, blendC, blendD;
    uint blendFix, textureFunction, wrapU, wrapV;
    int minU, maxU, minV, maxV;
    int textureWidth, textureHeight;
    uint depthMax;
    uint scale, imageScale;  // pixels of the surfaces and texels of the texture for one of the console, in each direction
    int4 ditherRows[4];
    int2 textureOrigin;
    float2 targetSize;
};
#ifdef FIXED
#define flags FIXED_FLAGS
#define alphaFunction FIXED_ALPHA_FUNCTION
#define alphaFail FIXED_ALPHA_FAIL
#define depthFunction FIXED_DEPTH_FUNCTION
#define blendA FIXED_BLEND_A
#define blendB FIXED_BLEND_B
#define blendC FIXED_BLEND_C
#define blendD FIXED_BLEND_D
#define textureFunction FIXED_TEXTURE_FUNCTION
#define wrapU FIXED_WRAP_U
#define wrapV FIXED_WRAP_V
#define scale FIXED_SCALE
#define imageScale FIXED_IMAGE_SCALE
#endif
Texture2D<uint> image : register(t0);
// From u1 on: the shader compiler of Wine takes u0 for the first render target, even without any.
RasterizerOrderedTexture2D<uint> colorBuffer : register(u1);
RasterizerOrderedTexture2D<uint> depthBuffer : register(u2);

struct Input {
    float2 position : POSITION;
    float z : DEPTH;
    uint flatZ : FLATZ;
    uint4 color : COLOR;
    float3 stq : STQ;
};
struct Pixel {
    float4 position : SV_Position;
    noperspective float z : DEPTH;
    nointerpolation uint flatZ : FLATZ;
    nointerpolation uint useFlatZ : USEFLATZ;
    noperspective float4 color : COLOR;
    noperspective float3 stq : STQ;
};

Pixel vertexMain(Input input) {
    Pixel output;
    // The first pixel of each cell is the one of the console: the same sample point.
    // `precise`: the meshes must land on the same pixels as the vertices that the processor transformed.
    precise float2 position = input.position + (0.5 / scale - 0.5);
    precise float4 onScreen = float4(position.x / targetSize.x * 2 - 1, 1 - position.y / targetSize.y * 2, 0, 1);
    output.position = onScreen;
    output.z = input.z;
    output.flatZ = input.flatZ;
    output.useFlatZ = input.z < 0;
    output.color = float4(input.color) / 256;
    output.stq = input.stq;
    return output;
}

int4 unpack(uint v) { return int4(v & 255, (v >> 8) & 255, (v >> 16) & 255, v >> 24); }
uint pack(int4 c) { return uint(c.r) | uint(c.g) << 8 | uint(c.b) << 16 | uint(c.a) << 24; }

int wrapCoordinate(int c, uint mode, int size, int low, int high) {
    if (mode == 0) return c & (size - 1);
    if (mode == 1) return clamp(c, 0, size - 1);
    if (mode == 2) return clamp(c, low, high);
    return (c & low) | high;
}
int4 texel(int u, int v) {
    int s = int(imageScale), shift = firstbithigh(imageScale);
    int2 whole = int2(u, v) >> shift, part = int2(u, v) & (s - 1);
    int2 at = int2(wrapCoordinate(whole.x, wrapU, textureWidth, minU, maxU), wrapCoordinate(whole.y, wrapV, textureHeight, minV, maxV));
    if ((wrapU == 1 || wrapU == 2) && at.x != whole.x) part.x = at.x > whole.x ? 0 : s - 1;
    if ((wrapV == 1 || wrapV == 2) && at.y != whole.y) part.y = at.y > whole.y ? 0 : s - 1;
    return unpack(image.Load(int3((at - textureOrigin) * s + part, 0)));
}
#ifdef PICTURED
// In the place of the texture, an image of any size: the card filters it, always, and its alpha is 255 where the console's is 128.
cbuffer Place : register(b1) {
    float2 covered;  // texels
    float2 margin;   // half a point of the image, in texels
    float second;    // the first row with the odd lines of the image; the even ones are the rows from 0 on
    uint2 around;    // the sampler repeats the image by itself
    uint lessIsMore;
};
Texture2D<float4> picture : register(t1);
SamplerState smooth : register(s0);
float wrapPicture(float c, uint mode, bool alone, float size, float edge, int low, int high) {
    if (alone) return c;
    if (mode == 0) return c - floor(c / size) * size;
    if (mode == 1) return clamp(c, edge, size - edge);
    if (mode == 2) return clamp(c, low + edge, high + 1 - edge);
    return ((int(floor(c)) & low) | high) + frac(c);
}
int4 sampled(float2 uv, float4 fence) {
#ifdef FENCED
    // How far from the center the filter reads: the points that it takes along the longer side, and half a point of the smaller level in use.
    float2 covers = abs(ddx(uv)) + abs(ddy(uv)), points = covers / (2 * margin);
    float smaller = min(points.x, points.y);
    float2 reach = (points > 1 ? covers / 2 : 0) + margin * (smaller > 1 ? 2 * smaller : 1);
    reach = min(reach, (fence.zw - fence.xy) / 2);
    float2 inside = clamp(uv, fence.xy + reach, fence.zw - reach);
#else
    float2 inside = uv;
#endif
    float2 across = ddx(uv) / covered, down = ddy(uv) / covered;
    float2 at = float2(wrapPicture(inside.x, wrapU, around.x != 0, textureWidth, margin.x, minU, maxU), wrapPicture(inside.y, wrapV, around.y != 0, textureHeight, margin.y, minV, maxV));
    if (second > 0 && at.y >= second) at.y += 0.25 - second;  // the game starts these rows a quarter of a texel before the others
    int4 color = int4(round(picture.SampleGrad(smooth, at / covered, across, down) * float4(255, 255, 255, 128)));
    if (lessIsMore) color.a = 128 - color.a;
    return color;
}
#endif

#ifdef FENCED
// Many images are a lot of small pieces side by side, as the map of the level. The console takes one texel for each pixel of these draws, and never one of the
// next piece; an image is filtered, and a smaller level of it mixes the pieces. The box of the texels of a triangle is the one of the rectangle that it halves.
struct Fenced {
    Pixel pixel;
    nointerpolation float4 fence : FENCE;
};
[maxvertexcount(3)] void fenceMain(triangle Pixel corner[3], inout TriangleStream<Fenced> output) {
    float2 at[3];
    for (int i = 0; i < 3; ++i) at[i] = (flags & 2) ? corner[i].stq.xy : corner[i].stq.xy / corner[i].stq.z;
    Fenced made;
    made.fence = float4(min(at[0], min(at[1], at[2])), max(at[0], max(at[1], at[2])));
    for (int k = 0; k < 3; ++k) made.pixel = corner[k], output.Append(made);
}
void pixelMain(Fenced fenced) {
    Pixel input = fenced.pixel;
    float4 fence = fenced.fence;
#else
void pixelMain(Pixel input) {
    float4 fence = 0;
#endif
    int2 p = int2(input.position.xy), cell = p / int(scale);
    if (flags & ((cell.y & 1) ? 131072 : 65536)) discard;
    int4 source = clamp(int4(floor(input.color + 1.0 / 256)), 0, 255);

    const bool even = (flags & 1572864) == 1572864;  // to the nearest, and nothing taken for the dither
    if (flags & 1) {
        float2 uv = ((flags & 2) ? input.stq.xy : input.stq.xy / input.stq.z) * imageScale;
        // The texels of an enlarged surface start at the corner of their cell. In a copy to half the size, the two that are averaged are the
        // neighbors, and not the ones half a cell away.
        if (imageScale > 1) uv -= (imageScale - 1) / 2.0 * saturate(abs(ddx(uv)) + abs(ddy(uv)) - 1);
        int4 t;
#ifdef PICTURED
        t = sampled(uv, fence);
#else
        if (flags & 4) {
            int2 fixedPoint = int2(floor(uv * 16 + 1.0 / 32)) - 8 * int(imageScale);
            int2 i = fixedPoint >> 4;
            int2 f = fixedPoint & 15;
            t = (texel(i.x, i.y) * ((16 - f.x) * (16 - f.y)) + texel(i.x + 1, i.y) * (f.x * (16 - f.y)) +
                 texel(i.x, i.y + 1) * ((16 - f.x) * f.y) + texel(i.x + 1, i.y + 1) * (f.x * f.y) + (even ? 128 : 0)) >> 8;
        } else {
            int2 i = int2(floor(uv + 1.0 / 512));
            t = texel(i.x, i.y);
        }
#endif
        bool tcc = (flags & 8) != 0;
        int4 f = source;
        if (textureFunction == 0) {
            source = min((t * f) >> 7, 255);
            if (!tcc) source.a = f.a;
        } else if (textureFunction == 1) {
            source = t;
            if (!tcc) source.a = f.a;
        } else {
            source.rgb = min(((t.rgb * f.rgb) >> 7) + f.a, 255);
            source.a = !tcc ? f.a : textureFunction == 2 ? min(t.a + f.a, 255) : t.a;
        }
    }

    if ((flags & 262144) && source.a == 128) source.a = int(floor(128 * saturate(1 - abs(input.stq.x)) + 1.0 / 32));

    bool writeColor = true, writeAlpha = true, writeDepth = true;
    if (flags & 32) {
        int a = source.a, reference = int(alphaReference);
        bool passed = false;
        if (alphaFunction == 1) passed = true;
        else if (alphaFunction == 2) passed = a < reference;
        else if (alphaFunction == 3) passed = a <= reference;
        else if (alphaFunction == 4) passed = a == reference;
        else if (alphaFunction == 5) passed = a >= reference;
        else if (alphaFunction == 6) passed = a > reference;
        else if (alphaFunction == 7) passed = a != reference;
        if (!passed) {
            if (alphaFail == 0) discard;
            if (alphaFail == 1) writeDepth = false;
            if (alphaFail == 2) writeColor = false;
            if (alphaFail == 3) { writeDepth = false; writeAlpha = false; }
        }
    }

    uint stored = colorBuffer[p];
    int4 destination = unpack(stored);
    if ((flags & 64) && uint(destination.a >> 7) != ((flags >> 7) & 1)) discard;

    uint z = input.useFlatZ ? input.flatZ : min(uint(max(input.z, 0) + 1.0 / 256), depthMax);
    if (flags & 256) {
        uint old = depthBuffer[p] & depthMax;
        if (depthFunction == 0) discard;
        if (depthFunction == 2 && !(z >= old)) discard;
        if (depthFunction == 3 && !(z > old)) discard;
    }

    int3 color = source.rgb;
    if ((flags & 16) && !((flags & 2048) && source.a < 128)) {
        int destinationAlpha = (flags & 32768) ? 128 : destination.a;
        int3 zero = int3(0, 0, 0);
        int3 a = blendA == 0 ? source.rgb : blendA == 1 ? destination.rgb : zero;
        int3 b = blendB == 0 ? source.rgb : blendB == 1 ? destination.rgb : zero;
        int c = blendC == 0 ? source.a : blendC == 1 ? destinationAlpha : int(blendFix);
        int3 d = blendD == 0 ? source.rgb : blendD == 1 ? destination.rgb : zero;
        color = (((a - b) * c + (even ? 64 : 0)) >> 7) + d;
    }
    int2 grain = cell + p % int(scale);  // as fine as the pixels, and the console's in the first of each cell
    if (even) {
    } else if (flags & 524288) {
        int loss = ditherRows[0].x, enough = ditherRows[0].y;
        int3 change = color - destination.rgb;
        if (enough && (flags & 16)) color = destination.rgb + (change > 0 ? (change < enough ? 0 : min((change - enough + 1) * 2, change - loss)) : change - min(-change, loss));
        else color -= loss;
    } else if (flags & 8192) color += ditherRows[grain.y & 3][grain.x & 3];
    color = (flags & 1024) ? clamp(color, 0, 255) : (color & 255);

    int alpha = source.a;
    if (flags & 4096) alpha |= 128;
    uint value = pack(int4(color, alpha));
    if (flags & 16384) value &= (flags & 524288) ? 0x80FFFFFF : 0x80F8F8F8;
    uint keep = frameMask;
    if (!writeAlpha || (flags & 32768)) keep |= 0xFF000000;
    if (writeColor) colorBuffer[p] = (value & ~keep) | (stored & keep);
    if ((flags & 512) && writeDepth) depthBuffer[p] = z;
}
)hlsl";

const char* const kCopyShader = R"hlsl(
cbuffer State : register(b0) { uint keep, fromBit, zeroIsClear, low; uint high; int2 corner; uint scale; };
Texture2D<uint> from : register(t0);
RWTexture2D<uint> to : register(u0);

[numthreads(8, 8, 1)]
void copyMain(uint3 at : SV_DispatchThreadID) {
    uint pixel = from[at.xy + corner * int(scale)];
    if (!keep) {
        uint color = pixel & 0xFFFFFF;
        bool isHigh = fromBit && (pixel >> 31);
        pixel = color | (isHigh ? high : zeroIsClear && !color ? 0 : low) << 24;
    }
    to[at.xy] = pixel;
}

Texture2D<uint> newer : register(t0);
Texture2D<uint> mask : register(t1);
RWTexture2D<uint> target : register(u0);

[numthreads(8, 8, 1)]
void patchMain(uint3 at : SV_DispatchThreadID) {
    uint2 cell = at.xy / scale;
    uint bits = mask[cell];
    if (bits) target[at.xy] = (target[at.xy] & ~bits) | (newer[cell] & bits);
}

// Between the size of the console and the one of the surfaces.
[numthreads(8, 8, 1)]
void enlargeMain(uint3 at : SV_DispatchThreadID) { to[at.xy] = from[at.xy / scale]; }

// The picture of the end of a frame. `keep`: the color that multiplies it, 10 bits each; `fromBit`: its opacity (128 is one); `zeroIsClear`: what is
// under it is what `to` has, and not `below`.
Texture2D<uint> below : register(t1);

[numthreads(8, 8, 1)]
void keepMain(uint3 at : SV_DispatchThreadID) {
    uint pixel = from[at.xy], under = zeroIsClear ? to[at.xy] : below[at.xy];
    int3 color = min((int3(pixel & 255, pixel >> 8 & 255, pixel >> 16 & 255) * int3(keep & 1023, keep >> 10 & 1023, keep >> 20) + 64) >> 7, 255);
    int3 old = int3(under & 255, under >> 8 & 255, under >> 16 & 255);
    color = clamp((((color - old) * int(fromBit) + 64) >> 7) + old, 0, 255);
    to[at.xy] = uint(color.r) | uint(color.g) << 8 | uint(color.b) << 16 | 0x80000000;
}

[numthreads(8, 8, 1)]
void reduceMain(uint3 at : SV_DispatchThreadID) { to[at.xy + corner] = from[(at.xy + corner) * scale]; }

cbuffer MendState : register(b1) { uint count, is16, texelBits, indexed, mendKeep, mendFromBit, mendZeroIsClear, mendLow; uint mendHigh, mendScale; };
struct Mend { uint to, from, shift; };
Texture2D<uint> image : register(t0);
StructuredBuffer<Mend> mends : register(t1);
StructuredBuffer<uint> palette : register(t2);
RWTexture2D<uint> mended : register(u0);

[numthreads(64, 1, 1)]
void mendMain(uint3 at : SV_DispatchThreadID) {
    if (at.x >= count) return;
    Mend m = mends[at.x];
    uint pixel = image[uint2(m.from & 0xFFFF, m.from >> 16) * mendScale];
    if (is16) pixel = (pixel >> 3 & 31) | (pixel >> 11 & 31) << 5 | (pixel >> 19 & 31) << 10 | (pixel >> 31) << 15;
    pixel >>= m.shift;
    if (texelBits < 32) pixel &= (1u << texelBits) - 1;
    if (indexed) pixel = palette[pixel];
    else if (texelBits == 16) {
        uint color = (pixel & 31) << 3 | (pixel >> 5 & 31) << 11 | (pixel >> 10 & 31) << 19;
        pixel = color | (pixel >> 15 ? mendHigh : mendZeroIsClear && !color ? 0 : mendLow) << 24;
    } else if (!mendKeep) pixel = pixel & 0xFFFFFF | (mendZeroIsClear && !(pixel & 0xFFFFFF) ? 0 : mendLow) << 24;
    mended[uint2(m.to & 0xFFFF, m.to >> 16)] = pixel;
}
)hlsl";

// Light from what shines in the picture, on a grid of 640 x 448 cells: gather (the light and the distance of each cell), spread (what falls on each one, by
// how far and on which side the light is, and how closed its corner is), blur, and glow on a smaller grid; apply puts it over the picture.
const char* const kLightShader = R"hlsl(
cbuffer State : register(b0) { uint scale; float lens, across, sigma; int2 along; int2 grid; };
Texture2D<uint> picture : register(t0);
Texture2D<float4> image : register(t0);
Texture2D<float4> other : register(t1);
Texture2D<uint> depths : register(t1);
RWTexture2D<float4> to : register(u0);
RWTexture2D<uint> target : register(u0);

static const float kNear = 18, kFar = 1800, kDeepest = 4095.9375;  // of the projection of the game

float3 colorOf(uint v) { return float3(v & 255, v >> 8 & 255, v >> 16 & 255) / 255; }

float distanceOf(uint depth) {
    float k = (kDeepest - 1) * kFar / (kFar - kNear), z = (depth & 0xFFFF) / 16.0 - (kDeepest - k);
    return z > k * kNear / kFar ? k * kNear / z : kFar;
}

[numthreads(8, 8, 1)]
void gatherMain(uint3 at : SV_DispatchThreadID) {
    uint2 size = uint2(2, 1) * scale, first = at.xy * size, step = max(size / 4, 1);
    float3 sum = 0;
    float count = 0;
    for (uint y = 0; y < size.y; y += step.y)
        for (uint x = 0; x < size.x; x += step.x) sum += colorOf(picture[first + uint2(x, y)]), ++count;
    sum /= count;
    float most = max(sum.r, max(sum.g, sum.b));
    to[at.xy] = float4(sum * saturate((most - 0.6) / 0.4), distanceOf(depths[first + size / 2]));
}

float3 placeOf(int2 cell, float far) { return float3(((cell + 0.5) / grid - 0.5) * float2(640 / across, 480) / lens * far, far); }
float3 placeAt(int2 cell) { cell = clamp(cell, 0, grid - 1); return placeOf(cell, image[cell].a); }

static const float kTurns[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};

[numthreads(8, 8, 1)]
void spreadMain(uint3 at : SV_DispatchThreadID) {
    int2 cell = at.xy;
    float3 here = placeAt(cell);
    if (here.z > 0.99 * kFar) { to[at.xy] = 0; return; }
    float3 right = placeAt(cell + int2(1, 0)) - here, left = here - placeAt(cell - int2(1, 0));
    float3 below = placeAt(cell + int2(0, 1)) - here, above = here - placeAt(cell - int2(0, 1));
    float3 normal = normalize(cross(abs(below.z) < abs(above.z) ? below : above, abs(right.z) < abs(left.z) ? right : left));
    if (normal.z > 0) normal = -normal;
    float turn = kTurns[(cell.y & 3) * 4 + (cell.x & 3)] / 16, start = kTurns[(cell.x & 3) * 4 + (cell.y + 1 & 3)] / 16;
    float2 unit = lens / here.z * float2(across / 640, 1.0 / 480) * grid;  // cells of one unit of the game
    float3 light = 0;
    float closed = 0;
    const float reach = 170, corner = 40;
    for (int i = 0; i < 12; ++i) {
        float2 way;
        sincos(6.2831853 * (i + turn) / 12, way.y, way.x);
        for (int j = 0; j < 8; ++j) {
            int2 there = cell + int2(round(way * unit * reach * pow((j + start) / 8, 1.3)));
            if (any(there < 0) || any(there >= grid)) break;
            float4 seen = image[there];
            float3 toward = placeOf(there, seen.a) - here;
            float far = length(toward) + 1e-6;
            float falls = saturate(dot(toward, normal) / far * 0.6 + 0.4) * saturate(1 - far / reach);
            light += seen.rgb * (falls * saturate(1 - far / reach) * (j + 1) / 8);
        }
        float most = 0;
        for (int k = 0; k < 4; ++k) {
            float3 toward = placeAt(cell + int2(round(way * unit * corner * (k + 0.3 + 0.7 * start) / 4))) - here;
            float far = length(toward) + 1e-6;
            most = max(most, saturate((dot(toward, normal) / far - 0.2) / 0.8) * saturate(1 - far * far / (corner * corner)));
        }
        closed += most / 12;
    }
    to[at.xy] = float4(light * (2.6 / 12), closed);
}

// Without crossing from one thing to another: `other` has the distances.
[numthreads(8, 8, 1)]
void blurMain(uint3 at : SV_DispatchThreadID) {
    float here = other[at.xy].a, total = 0;
    float4 sum = 0;
    for (int i = -6; i <= 6; ++i) {
        int2 there = clamp(int2(at.xy) + i * along, 0, grid - 1);
        float apart = (other[there].a - here) / (0.02 * here + 0.5);
        float weight = exp(-0.5 * i * i / 9.0 - apart * apart);
        sum += weight * image[there], total += weight;
    }
    to[at.xy] = sum / total;
}

[numthreads(8, 8, 1)]
void shrinkMain(uint3 at : SV_DispatchThreadID) {
    float4 sum = 0;
    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 4; ++x) sum += image[at.xy * 4 + uint2(x, y)];
    to[at.xy] = sum / 16;
}

[numthreads(8, 8, 1)]
void glowMain(uint3 at : SV_DispatchThreadID) {
    int reach = int(ceil(2.5 * sigma));
    float3 sum = 0;
    float total = 0;
    for (int i = -reach; i <= reach; ++i) {
        float weight = exp(-0.5 * i * i / (sigma * sigma));
        sum += weight * image[clamp(int2(at.xy) + i * along, 0, grid - 1)].rgb, total += weight;
    }
    to[at.xy] = float4(sum / total, 0);
}

float4 between(Texture2D<float4> from, float2 at) {
    uint2 size;
    from.GetDimensions(size.x, size.y);
    at = at * size - 0.5;
    int2 first = int2(floor(at)), last = int2(size) - 1;
    float2 part = at - first;
    return lerp(lerp(from[clamp(first, 0, last)], from[clamp(first + int2(1, 0), 0, last)], part.x),
                lerp(from[clamp(first + int2(0, 1), 0, last)], from[clamp(first + 1, 0, last)], part.x), part.y);
}

Texture2D<float4> glowNear : register(t1);
Texture2D<float4> glowWide : register(t2);

[numthreads(8, 8, 1)]
void applyMain(uint3 at : SV_DispatchThreadID) {
    float2 place = (at.xy + 0.5) / (float2(1280, 448) * scale);
    uint pixel = target[at.xy];
    float3 color = colorOf(pixel);
    float4 spread = between(image, place);
    float3 glow = 0.35 * between(glowNear, place).rgb + 0.55 * between(glowWide, place).rgb;
    float dim = 1 - saturate((max(color.r, max(color.g, color.b)) - 0.6) / 0.35);  // what shines stays as it is
    color = color * (1 - min(0.7 * spread.a, 0.3) * dim) + (2.2 * color + 0.04) * spread.rgb * dim;
    color = 1 - (1 - saturate(color)) * (1 - saturate(glow));
    float grain = (kTurns[(at.y & 3) * 4 + (at.x & 3)] + 0.5) / 16;
    uint3 whole = uint3(min(color * 255 + (any(spread) || any(glow) ? grain : 0.5), 255));
    target[at.xy] = whole.r | whole.g << 8 | whole.b << 16 | pixel & 0xFF000000;
}
)hlsl";

const char* const kPresentShader = R"hlsl(
cbuffer State : register(b0) { float2 size; float2 screen; float sharpness; float2 corner; float part; };
Texture2D<uint> image : register(t0);
Texture2D<float4> resized : register(t1);

float4 presentVertex(uint i : SV_VertexID) : SV_Position { return float4(i == 1 ? 3 : -1, i == 2 ? -3 : 1, 0, 1); }

// Catmull-Rom, as wide as a pixel of the window when that is larger than one of the picture: every pixel of the picture counts.
float weight(float x) {
    x = abs(x);
    return x < 1 ? (1.5 * x - 2.5) * x * x + 1 : x < 2 ? ((-0.5 * x + 2.5) * x - 4) * x + 2 : 0;
}

float4 resizePixel(float4 position : SV_Position) : SV_Target {
    float2 step = float2(1, part) * size / screen, wide = max(step, 1), at = position.xy * step - 0.5;
    at.y += size.y * (1 - part) / 2;
    int2 first = int2(ceil(at - 2 * wide)), last = int2(floor(at + 2 * wide));
    float3 sum = 0;
    float total = 0;
    for (int y = first.y; y <= last.y; ++y) {
        float down = weight((y - at.y) / wide.y);
        for (int x = first.x; x <= last.x; ++x) {
            float w = down * weight((x - at.x) / wide.x);
            uint v = image.Load(int3(clamp(int2(x, y), int2(0, 0), int2(size) - 1), 0));
            sum += w * float3(v & 255, (v >> 8) & 255, (v >> 16) & 255);
            total += w;
        }
    }
    return float4(saturate(sum / (total * 255)), 1);
}

// Sharpening after RCAS, of AMD FidelityFX Super Resolution 1.0 (Copyright (c) 2021 Advanced Micro Devices, Inc., MIT license): each pixel against
// its four neighbors, as much as possible without leaving the range they have.
float4 sharpenPixel(float4 position : SV_Position) : SV_Target {
    int2 p = int2(position.xy) - int2(corner), edge = int2(screen) - 1;
    float3 e = resized[p].rgb;
    if (sharpness <= 0) return float4(e, 1);
    float3 b = resized[clamp(p + int2(0, -1), int2(0, 0), edge)].rgb, d = resized[clamp(p + int2(-1, 0), int2(0, 0), edge)].rgb;
    float3 f = resized[clamp(p + int2(1, 0), int2(0, 0), edge)].rgb, h = resized[clamp(p + int2(0, 1), int2(0, 0), edge)].rgb;
    float3 low = min(min(b, d), min(f, h)), high = max(max(b, d), max(f, h));
    float3 room = max(-min(low, e) / max(4 * high, 1e-5), (1 - max(high, e)) / min(4 * low - 4, -1e-5));
    float lobe = max(-0.1875, min(max(room.r, max(room.g, room.b)), 0)) * sharpness;
    return float4(saturate((lobe * (b + d + f + h) + e) / (4 * lobe + 1)), 1);
}

// The sides of a picture that does not fill the window: a tiny copy of it (t1), which covers `screen`, with a cubic B-spline between its pixels.
float4 sidesPixel(float4 position : SV_Position) : SV_Target {
    float2 at = 0.5 + ((position.xy - corner) / screen - 0.5) * float2(1, part);
    at = at * size - 0.5;
    int2 first = int2(floor(at));
    float2 x = at - first;
    float2 w[4] = {(1 - x) * (1 - x) * (1 - x) / 6, (3 * x * x * x - 6 * x * x + 4) / 6, (-3 * x * x * x + 3 * x * x + 3 * x + 1) / 6, x * x * x / 6};
    float3 sum = 0;
    for (int j = 0; j < 4; ++j)
        for (int i = 0; i < 4; ++i) sum += w[i].x * w[j].y * resized[clamp(first + int2(i, j) - 1, int2(0, 0), int2(size) - 1)].rgb;
    return float4(0.6 * sum, 1);
}
)hlsl";

// The vertex shader of the meshes (gs_mesh.hpp): entry 70 of the VU1 microcode, with the same bits as transform().
const char* const kMeshShader = R"hlsl(
struct Run {
    float4 leastLight, reach, lampX, lampY, lampZ, lamp0, lamp1, lamp2, lamp3, falloff, ambient;
    uint facing, light, mayBeNegative, guarded;
    int2 offset;
    uint depthMax, prim;
    float4 reflect0, reflect1;
    uint reflection, unfloored;
    uint2 unused;
};
struct Matrix { float4 column0, column1, column2, column3; };
StructuredBuffer<Run> runs : register(t0);
StructuredBuffer<Matrix> matrices : register(t1);
cbuffer First : register(b1) { uint firstRun, notANumber, firstMatrix; };
struct MeshInput {
    int4 place : PLACE;  // w: u
    int4 normal : NORMAL;  // w: v
    uint2 run : RUN;  // y: the matrix
};
// The arithmetic of the VU: every result is cut toward zero, there are no denormals, and it stops at the largest number.
uint cut(uint lo, uint hi) {
    int e = int(hi >> 20 & 2047) - 896;
    uint s = hi & 0x80000000;
    if (e <= 0) return s;
    if (e > 254) return s | 0x7F7FFFFF;
    return s | uint(e) << 23 | (hi & 0xFFFFF) << 3 | lo >> 29;
}
float mul1(float a, float b) { precise double p = double(a) * double(b); uint lo, hi; asuint(p, lo, hi); return asfloat(cut(lo, hi)); }
float add1(float a, float b) {
    precise double x = a, y = b, s = x + y, t = s - x, err = (x - (s - t)) + (y - t);
    uint lo, hi; asuint(s, lo, hi);
    if (err != 0 && (err < 0) != (s < 0)) { hi -= lo == 0; lo -= 1; }
    return asfloat(cut(lo, hi));
}
float div1(float a, float b) { precise double q = double(a) / double(b); uint lo, hi; asuint(q, lo, hi); return asfloat(cut(lo, hi)); }
float4 mul4(float4 a, float4 b) { return float4(mul1(a.x, b.x), mul1(a.y, b.y), mul1(a.z, b.z), mul1(a.w, b.w)); }
float4 add4(float4 a, float4 b) { return float4(add1(a.x, b.x), add1(a.y, b.y), add1(a.z, b.z), add1(a.w, b.w)); }
float4 madd(float4 acc, float4 a, float4 b) { return add4(acc, mul4(a, b)); }
float rsqrt1(float a, float b) {
    // The root cut to 36 bits, then the quotient cut: see vu::inverseRoot.
    if (b == 0) return asfloat(0x7F7FFFFF);
    uint bits = asuint(b) & 0x7FFFFFFF, e = bits >> 23, odd = ~e & 1;
    double m = double(((bits & 0x7FFFFF) | 0x800000) << (odd ^ 1)) * 281474976710656.0L;
    precise double x = double(sqrt(float(m)));
    x = 0.5L * (x + m / x); x = 0.5L * (x + m / x);
    precise double f = (x + 4503599627370496.0L) - 4503599627370496.0L;
    if (f > x) f -= 1.0L;
    precise double q = double(a) / f;
    int up = (150 + 48 - int(e - (odd ^ 1))) / 2;
    precise double r = q * asdouble(0u, uint(up + 1023) << 20);
    uint lo, hi; asuint(r, lo, hi); return asfloat(cut(lo, hi));
}

Pixel meshMain(MeshInput input) {
    const Run c = runs[firstRun + input.run.x];
    const Matrix m = matrices[firstMatrix + input.run.y];
    const float3 p = float3(input.place.xyz) / 16;
    const float4 clip = madd(madd(madd(mul4(m.column0, p.x), m.column1, p.y), m.column2, p.z), m.column3, 1);
    const float3 middle = float3(asfloat(0x49008000u), asfloat(0x49008000u), asfloat(0x60000000u));
    const float4 flat = mul4(clip, div1(1, clip.w));
    const float3 place = add4(flat, float4(middle, 0)).xyz;

    const float3 normal = float3(input.normal.xyz) / 32768;
    float4 turned = 0;
    if (c.light == 2 || c.reflection == 1) turned = madd(madd(mul4(m.column0, normal.x), m.column1, normal.y), m.column2, normal.z);
    float4 color = c.ambient;
    if (c.light == 2) {
        const float4 light = max(madd(madd(mul4(c.lampX, turned.x), c.lampY, turned.y), c.lampZ, turned.z), 0);
        color = min(add4(madd(madd(madd(mul4(c.lamp0, light.x), c.lamp1, light.y), c.lamp2, light.z), c.lamp3, light.w), color), asfloat(0x4B0000FFu));
    } else if (c.light == 0) {
        const float4 toX = add4(c.lampX, -p.x), toY = add4(c.lampY, -p.y), toZ = add4(c.lampZ, -p.z);
        const float4 distance = madd(madd(mul4(toX, toX), toY, toY), toZ, toZ), past = add4(distance, -c.reach);
        float4 light = max(mul4(past, c.falloff), 0);
        const uint4 near = asuint(past) >> 31;
        const bool facing = ((near.x << 7 | near.y << 6 | near.z << 5 | near.w << 4) & c.facing) != 0 || c.mayBeNegative;
        if (facing) {
            const float4 scale = float4(rsqrt1(255, distance.x), rsqrt1(255, distance.y), rsqrt1(255, distance.z), rsqrt1(255, distance.w));
            const float4 angle = madd(madd(mul4(mul4(toX, scale), normal.x), mul4(toY, scale), normal.y), mul4(toZ, scale), normal.z);
            light = mul4(light, min(max(angle, c.leastLight), 1));
        }
        light = min(light, 1);
        color = add4(madd(madd(madd(mul4(c.lamp0, light.x), c.lamp1, light.y), c.lamp2, light.z), c.lamp3, light.w), color);
        if (facing && !c.unfloored) color = max(color, 8388608.0);
        color = min(color, asfloat(0x4B0000FFu));
    }

    int2 texel = int2(input.place.w, input.normal.w);
    if (c.reflection == 1) texel = int2(asuint(add4(mul4(turned, c.reflect0), asfloat(0x49000C00u)).xy) & 0x3FFF);
    if (c.reflection == 2) {
        const float3 along = float3(input.normal.xyz) / 16;
        const float4 facing = madd(madd(madd(c.reflect1.zwzw, c.reflect0, along.x), c.reflect1, along.z), c.reflect0.zwzw, along.y);
        texel = int2(add4(facing, mul4(flat, asfloat(0x3D8F5C29u))).xy * 16) & 0x3FFF;
    }

    Input vertex;
    precise float2 position = float2(int2(asuint(place.xy) & 0xFFFF) - c.offset) / 16 + 0.5;
    vertex.position = position;
    vertex.flatZ = min(asuint(place.z) >> 4 & 0xFFFFFF, c.depthMax);
    vertex.z = float(vertex.flatZ);
    vertex.color = (asuint(color) & 255) << 8;
    vertex.stq = float3(float2(texel) / 16, 1);
    Pixel output = vertexMain(vertex);
    const float3 away = place - middle;
    // One vertex that is not a number takes its triangles away.
    if (c.guarded && (any(abs(away.xy) > 1000) || away.z < -1000)) output.position = asfloat(notANumber);
    return output;
}
)hlsl";

// Mirrors the cbuffer above (HLSL packing: 16-byte rows).
struct Constants {
    uint32_t flags, frameMask, alphaFunction, alphaReference;
    uint32_t alphaFail, depthFunction, blendA, blendB;
    uint32_t blendC, blendD, blendFix, textureFunction;
    uint32_t wrapU, wrapV;
    int32_t minU, maxU;
    int32_t minV, maxV, textureWidth, textureHeight;
    uint32_t depthMax, scale, imageScale, padding;
    int32_t dither[16];
    int32_t originX, originY;
    float targetWidth, targetHeight;
};
// HLSL does not let a member straddle a 16-byte row, which fixes these offsets.
static_assert(offsetof(Constants, blendA) == 24);
static_assert(offsetof(Constants, blendC) == 32);
static_assert(offsetof(Constants, wrapU) == 48);
static_assert(offsetof(Constants, minV) == 64);
static_assert(offsetof(Constants, depthMax) == 80);
static_assert(offsetof(Constants, dither) == 96);
static_assert(offsetof(Constants, originX) == 160);

template <class T>
class Com {
public:
    Com() = default;
    Com(const Com&) = delete;
    Com& operator=(const Com&) = delete;
    Com(Com&& other) noexcept : pointer_(other.pointer_) { other.pointer_ = nullptr; }
    Com& operator=(Com&& other) noexcept {
        if (this != &other) {
            reset();
            pointer_ = other.pointer_;
            other.pointer_ = nullptr;
        }
        return *this;
    }
    ~Com() { reset(); }
    void reset() {
        if (pointer_) pointer_->Release();
        pointer_ = nullptr;
    }
    T** out() {
        reset();
        return &pointer_;
    }
    T* get() const { return pointer_; }
    T* operator->() const { return pointer_; }

private:
    T* pointer_ = nullptr;
};

void check(HRESULT result, const char* what) {
    if (SUCCEEDED(result)) return;
    char code[16];
    std::snprintf(code, sizeof code, "0x%08lX", static_cast<unsigned long>(result));
    throw std::runtime_error(std::string("D3D11: ") + what + " failed (" + code + ")");
}

struct Surface {
    int width = 0, height = 0;  // of the console
    Com<ID3D11Texture2D> texture, staging;
    Com<ID3D11UnorderedAccessView> view;
    Com<ID3D11ShaderResourceView> image;
};

// D3D11 makes the card finish each draw before the next one that writes to the same surface. The shader already keeps every pixel in order, so on
// NVIDIA cards the driver is told not to (names and numbers from the public nvapi_interface.h). On the others nothing changes.
class Overlap {
public:
    void open(ID3D11DeviceContext* context) {
        context_ = context;
        const HMODULE library = LoadLibraryA(sizeof(void*) == 8 ? "nvapi64.dll" : "nvapi.dll");
        if (!library) return;
        const auto query = reinterpret_cast<void* (__cdecl*)(uint32_t)>(reinterpret_cast<void*>(GetProcAddress(library, "nvapi_QueryInterface")));
        if (!query) return;
        const auto initialize = reinterpret_cast<int(__cdecl*)()>(query(0x0150E828));
        if (!initialize || initialize()) return;
        begin_ = reinterpret_cast<Call>(query(0x65B93CA8)), end_ = reinterpret_cast<Call>(query(0x2216A357));
        if (!end_) begin_ = nullptr;
    }
    // On only between draws on the same surfaces: whatever reads them has to wait for the draws.
    void set(bool on) {
        if (!begin_ || on == on_) return;
        if (on && begin_(context_)) begin_ = nullptr;
        else if (!on) end_(context_);
        on_ = on && begin_;
    }

private:
    using Call = int(__cdecl*)(IUnknown*);
    ID3D11DeviceContext* context_ = nullptr;
    Call begin_ = nullptr, end_ = nullptr;
    bool on_ = false;
};

}  // namespace

struct Picture {
    Com<ID3D11ShaderResourceView> view;
    int width = 0, height = 0;
};

namespace {

// Under Wine (Proton), DXVK makes the card wait for each draw before the next one. The shaders already keep the order of the pixels (Overlap), so it need
// not. Set here, and not only in tools/run_linux.sh, so that it also holds when something else opens the game. DXVK reads it when the device is made.
void tuneForWine() {
    const HMODULE ntdll = GetModuleHandleA("ntdll.dll");
    if (!ntdll || !GetProcAddress(ntdll, "wine_get_version") || GetEnvironmentVariableA("DXVK_CONFIG", nullptr, 0)) return;
    SetEnvironmentVariableA("DXVK_CONFIG", "d3d11.relaxedGraphicsBarriers=True");
    std::fputs("Wine: DXVK_CONFIG=d3d11.relaxedGraphicsBarriers=True\n", stderr);
}

class D3D11Backend final : public Backend {
public:
    D3D11Backend(bool hardware, int scale, Fixed fixed, std::atomic<uint64_t>* fixedDraws) : fixed_(fixed), fixedDraws_(fixedDraws), scale_(scale) {
        if (scale != 1 && scale != 2 && scale != 4 && scale != 8) throw std::runtime_error("D3D11: the scale has to be 1, 2, 4 or 8");
        tuneForWine();
        check(openDevice(nullptr, hardware ? D3D_DRIVER_TYPE_HARDWARE : D3D_DRIVER_TYPE_WARP), "create the device");
        if (!ordersPixels() && !(hardware && openAnotherCard())) throw std::runtime_error("D3D11: no graphics card here has rasterizer ordered views");
        if (hardware) overlap_.open(context_.get());

        const Com<ID3DBlob> vertexCode = compile(kShader, "vertexMain", "vs_5_0");
        const Com<ID3DBlob> pixelCode = compile(kShader, "pixelMain", "ps_5_0");
        const Com<ID3DBlob> copyCode = compile(kCopyShader, "copyMain", "cs_5_0");
        check(device_->CreateComputeShader(copyCode->GetBufferPointer(), copyCode->GetBufferSize(), nullptr, copyShader_.out()), "create the copy shader");
        const Com<ID3DBlob> patchCode = compile(kCopyShader, "patchMain", "cs_5_0");
        check(device_->CreateComputeShader(patchCode->GetBufferPointer(), patchCode->GetBufferSize(), nullptr, patchShader_.out()), "create the patch shader");
        check(device_->CreateVertexShader(vertexCode->GetBufferPointer(), vertexCode->GetBufferSize(), nullptr,
                                          vertexShader_.out()), "create the vertex shader");
        check(device_->CreatePixelShader(pixelCode->GetBufferPointer(), pixelCode->GetBufferSize(), nullptr,
                                         pixelShader_.out()), "create the pixel shader");
        const Com<ID3DBlob> mendCode = compile(kCopyShader, "mendMain", "cs_5_0");
        check(device_->CreateComputeShader(mendCode->GetBufferPointer(), mendCode->GetBufferSize(), nullptr, mendShader_.out()), "create the seam shader");
        const Com<ID3DBlob> enlargeCode = compile(kCopyShader, "enlargeMain", "cs_5_0"), reduceCode = compile(kCopyShader, "reduceMain", "cs_5_0");
        check(device_->CreateComputeShader(enlargeCode->GetBufferPointer(), enlargeCode->GetBufferSize(), nullptr, enlargeShader_.out()), "create the enlarging shader");
        check(device_->CreateComputeShader(reduceCode->GetBufferPointer(), reduceCode->GetBufferSize(), nullptr, reduceShader_.out()), "create the reducing shader");
        const Com<ID3DBlob> keepCode = compile(kCopyShader, "keepMain", "cs_5_0");
        check(device_->CreateComputeShader(keepCode->GetBufferPointer(), keepCode->GetBufferSize(), nullptr, keepShader_.out()), "create the end of frame shader");
        const D3D11_INPUT_ELEMENT_DESC layout[] = {
            {"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(GpuVertex, x), D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"DEPTH", 0, DXGI_FORMAT_R32_FLOAT, 0, offsetof(GpuVertex, z), D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"FLATZ", 0, DXGI_FORMAT_R32_UINT, 0, offsetof(GpuVertex, flatZ), D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"COLOR", 0, DXGI_FORMAT_R16G16B16A16_UINT, 0, offsetof(GpuVertex, color), D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"STQ", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, offsetof(GpuVertex, s), D3D11_INPUT_PER_VERTEX_DATA, 0}};
        check(device_->CreateInputLayout(layout, 5, vertexCode->GetBufferPointer(), vertexCode->GetBufferSize(),
                                         inputLayout_.out()), "create the input layout");

        D3D11_RASTERIZER_DESC rasterizer{};
        rasterizer.FillMode = D3D11_FILL_SOLID;
        rasterizer.CullMode = D3D11_CULL_NONE;
        rasterizer.DepthClipEnable = TRUE;
        rasterizer.ScissorEnable = TRUE;
        check(device_->CreateRasterizerState(&rasterizer, rasterizer_.out()), "create the rasterizer");

        D3D11_BUFFER_DESC constants{};
        constants.ByteWidth = sizeof(Constants);
        constants.Usage = D3D11_USAGE_DEFAULT;
        constants.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        check(device_->CreateBuffer(&constants, nullptr, constants_.out()), "create the constant buffer");
        constants.ByteWidth = 32;
        check(device_->CreateBuffer(&constants, nullptr, copyConstants_.out()), "create the constant buffer of the copy");
        constants.ByteWidth = 48;
        check(device_->CreateBuffer(&constants, nullptr, mendConstants_.out()), "create the constant buffer of the seam");
        openList(palette_, 256, sizeof(uint32_t));
    }

    ~D3D11Backend() override {
        {
            const std::lock_guard lock(mutex_);
            closing_ = true;
        }
        wanted_.notify_one();
        if (compiler_.joinable()) compiler_.join();
    }

    int createTarget(int width, int height, const uint32_t* pixels) override {
        overlap_.set(false);
        const auto fits = [&](const Surface& s) { return s.width == width && s.height == height; };
        const auto spare = std::find_if(spares_.begin(), spares_.end(), fits);
        Surface surface;
        if (spare != spares_.end()) {
            surface = std::move(*spare);
            spares_.erase(spare);
        } else {
            create(surface, width, height);
        }
        if (scale_ == 1) {
            context_->UpdateSubresource(surface.texture.get(), 0, nullptr, pixels, width * 4, 0);
        } else {
            Patch& patch = patchOf(width, height);
            context_->UpdateSubresource(patch.texture[0].get(), 0, nullptr, pixels, width * 4, 0);
            setCopy({});
            compute(enlargeShader_.get(), {patch.view[0].get()}, surface.view.get(), (width * scale_ + 7) / 8, (height * scale_ + 7) / 8);
        }
        targets_[nextTarget_] = std::move(surface);
        return nextTarget_++;
    }

    void destroyTarget(int id) override {
        const auto target = targets_.find(id);
        if (target == targets_.end()) return;
        if (spares_.size() >= 16) spares_.erase(spares_.begin());
        spares_.push_back(std::move(target->second));
        targets_.erase(target);
    }

    void readTarget(int id, int x0, int y0, int x1, int y1, uint32_t* out) override {
        overlap_.set(false);
        Surface& surface = targets_.at(id);
        const D3D11_BOX box{static_cast<UINT>(x0), static_cast<UINT>(y0), 0, static_cast<UINT>(x1), static_cast<UINT>(y1), 1};
        ID3D11Texture2D* from = surface.texture.get();
        if (scale_ != 1) {
            const Copy& small = copyOf(reduced_, surface.width, surface.height, 1);
            setCopy({0, 0, 0, 0, 0, {x0, y0}, 0});
            compute(reduceShader_.get(), {surface.image.get()}, small.view.get(), (x1 - x0 + 7) / 8, (y1 - y0 + 7) / 8);
            from = small.pixels.get();
        }
        context_->CopySubresourceRegion(surface.staging.get(), 0, x0, y0, 0, from, 0, &box);
        D3D11_MAPPED_SUBRESOURCE mapped{};
        check(context_->Map(surface.staging.get(), 0, D3D11_MAP_READ, 0, &mapped), "read the target");
        const size_t width = static_cast<size_t>(x1 - x0);
        for (int y = y0; y < y1; ++y)
            std::memcpy(out + (y - y0) * width, static_cast<const uint8_t*>(mapped.pData) + static_cast<size_t>(y) * mapped.RowPitch + x0 * 4, width * 4);
        context_->Unmap(surface.staging.get(), 0);
    }

    void copyTarget(int from, int x, int y, int to, int toX, int toY, int width, int height) override {
        overlap_.set(false);
        const D3D11_BOX box{static_cast<UINT>(x * scale_), static_cast<UINT>(y * scale_), 0, static_cast<UINT>((x + width) * scale_), static_cast<UINT>((y + height) * scale_), 1};
        context_->CopySubresourceRegion(targets_.at(to).texture.get(), 0, toX * scale_, toY * scale_, 0, targets_.at(from).texture.get(), 0, &box);
    }

    void patchTarget(int id, const uint32_t* pixels, const uint32_t* mask) override {
        overlap_.set(false);
        Surface& target = targets_.at(id);
        Patch& patch = patchOf(target.width, target.height);
        context_->UpdateSubresource(patch.texture[0].get(), 0, nullptr, pixels, target.width * 4, 0);
        context_->UpdateSubresource(patch.texture[1].get(), 0, nullptr, mask, target.width * 4, 0);
        setCopy({});
        compute(patchShader_.get(), {patch.view[0].get(), patch.view[1].get()}, target.view.get(), (target.width * scale_ + 7) / 8, (target.height * scale_ + 7) / 8);
    }

    int createTexture(int width, int height, const uint32_t* rgba) override {
        D3D11_TEXTURE2D_DESC description{};
        description.Width = width;
        description.Height = height;
        description.MipLevels = 1;
        description.ArraySize = 1;
        description.Format = DXGI_FORMAT_R32_UINT;
        description.SampleDesc.Count = 1;
        description.Usage = D3D11_USAGE_IMMUTABLE;
        description.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        const D3D11_SUBRESOURCE_DATA data{rgba, static_cast<UINT>(width * 4), 0};
        Com<ID3D11Texture2D> texture;
        check(device_->CreateTexture2D(&description, &data, texture.out()), "create a texture");
        Com<ID3D11ShaderResourceView> view;
        check(device_->CreateShaderResourceView(texture.get(), nullptr, view.out()), "create the view of the texture");
        textures_.emplace(nextTexture_, std::move(view));
        return nextTexture_++;
    }

    using Backend::createTexture;

    void destroyTexture(int id) override {
        textures_.erase(id);
        if (bound_.image == id) bound_.image = -2;
    }

    // Only the device, which takes calls from any thread.
    const Picture* openPicture(const PictureData& data) override {
        static constexpr DXGI_FORMAT kFormats[] = {DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_FORMAT_BC1_UNORM, DXGI_FORMAT_BC3_UNORM, DXGI_FORMAT_BC7_UNORM};
        {
            const std::lock_guard lock(pictureMutex_);
            if (!pictureShader_.get()) openPictures();
        }
        D3D11_TEXTURE2D_DESC description{};
        description.Width = data.width, description.Height = data.height;
        description.MipLevels = data.levels, description.ArraySize = 1;
        description.Format = kFormats[data.format];
        description.SampleDesc.Count = 1;
        description.Usage = D3D11_USAGE_IMMUTABLE;
        description.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        std::vector<D3D11_SUBRESOURCE_DATA> levels;
        size_t at = 0;
        for (int i = 0; i < data.levels; ++i) {
            const int width = std::max(data.width >> i, 1), height = std::max(data.height >> i, 1);
            levels.push_back({data.bytes.data() + at, static_cast<UINT>(PictureData::rowOf(data.format, width)), 0});
            at += PictureData::sizeOf(data.format, width, height);
        }
        if (at > data.bytes.size()) return nullptr;
        auto picture = std::make_unique<Picture>();
        picture->width = data.width, picture->height = data.height;
        Com<ID3D11Texture2D> texture;
        if (FAILED(device_->CreateTexture2D(&description, levels.data(), texture.out())) || FAILED(device_->CreateShaderResourceView(texture.get(), nullptr, picture->view.out()))) return nullptr;
        return picture.release();
    }

    void closePicture(const Picture* picture) override {
        if (bound_.picture == picture) bound_.picture = nullptr;  // the next one may have the same address
        delete picture;
    }

    int textureFromTarget(int id, int x, int y, int width, int height, const Alpha& alpha) override {
        overlap_.set(false);
        Copy& copy = copyOf(copies_, width, height, scale_);
        setCopy({alpha.keep, alpha.fromBit, alpha.zeroIsClear, alpha.low, alpha.high, {x, y}, 0});
        compute(copyShader_.get(), {targets_.at(id).image.get()}, copy.view.get(), (width * scale_ + 7) / 8, (height * scale_ + 7) / 8);
        return copy.texture;
    }

    int mendedTexture(int width, int height, const uint32_t* pixels, const std::vector<MendSource>& sources, const Texels& texels) override {
        overlap_.set(false);
        Copy& copy = copyOf(mended_, width, height, 1);
        context_->UpdateSubresource(copy.pixels.get(), 0, nullptr, pixels, width * 4, 0);
        if (texels.palette) {
            const D3D11_BOX box{0, 0, 0, static_cast<UINT>(sizeof(uint32_t)) << texels.bits, 1, 1};
            context_->UpdateSubresource(palette_.buffer.get(), 0, &box, texels.palette, 0, 0);
        }
        for (const MendSource& source : sources) {
            const UINT count = static_cast<UINT>(source.mends.size());
            if (count > mends_.capacity) openList(mends_, std::max<UINT>(4096, 2 * count), sizeof(Mend));
            const D3D11_BOX box{0, 0, 0, static_cast<UINT>(count * sizeof(Mend)), 1, 1};
            context_->UpdateSubresource(mends_.buffer.get(), 0, &box, source.mends.data(), 0, 0);
            const Alpha& alpha = texels.alpha;
            const uint32_t constants[12] = {count, source.is16, texels.bits, texels.palette != nullptr, alpha.keep, alpha.fromBit, alpha.zeroIsClear, alpha.low, alpha.high, static_cast<uint32_t>(scale_)};
            context_->UpdateSubresource(mendConstants_.get(), 0, nullptr, constants, 0, 0);
            ID3D11Buffer* const buffer = mendConstants_.get();
            context_->CSSetConstantBuffers(1, 1, &buffer);
            compute(mendShader_.get(), {targets_.at(source.target).image.get(), mends_.view.get(), palette_.view.get()}, copy.view.get(), (count + 63) / 64, 1);
        }
        return copy.texture;
    }

    void draw(const PixelState& state, int color, int depth, const TextureRef& texture, const GpuVertex* vertices, size_t count, const uint32_t* indices,
              size_t indexCount) override {
        const UINT first = vertices_.upload(*this, vertices, count);
        prepare(state, color, depth, texture, inputLayout_.get(), vertexShader_.get(), vertices_.buffer.get(), sizeof(GpuVertex));
        drawIndexed(indices, indexCount, first);
    }

    bool drawsMeshes() override {
        if (!std::exchange(meshesOpen_, true)) openMeshes();
        return meshShader_.get() != nullptr;
    }

    void drawMesh(const PixelState& state, int color, int depth, const TextureRef& texture, const MeshVertex* vertices, size_t count, const MeshRun* runs,
                  size_t runCount, const MeshMatrix* matrices, size_t matrixCount, const uint32_t* indices, size_t indexCount) override {
        const UINT first = meshVertices_.upload(*this, vertices, count);
        const uint32_t constants[4] = {runs_.upload(*this, runs, runCount), 0x7FC00000, matrices_.upload(*this, matrices, matrixCount)};
        context_->UpdateSubresource(meshConstants_.get(), 0, nullptr, constants, 0, 0);
        prepare(state, color, depth, texture, meshLayout_.get(), meshShader_.get(), meshVertices_.buffer.get(), sizeof(MeshVertex));
        if (bound_.runs != runs_.view.get() || bound_.matrices != matrices_.view.get()) {
            ID3D11ShaderResourceView* const views[2] = {runs_.view.get(), matrices_.view.get()};
            ID3D11Buffer* const buffer = meshConstants_.get();
            context_->VSSetShaderResources(0, 2, views), context_->VSSetConstantBuffers(1, 1, &buffer);
            bound_.runs = views[0], bound_.matrices = views[1];
        }
        drawIndexed(indices, indexCount, first);
    }

private:
    struct PlaceConstants {
        float covered[2], margin[2], second;
        uint32_t around[2], lessIsMore;  // `around` is in the same row as `second`
    };
    void openPictures() {
        const D3D_SHADER_MACRO macros[] = {{"PICTURED", "1"}, {}}, fenced[] = {{"PICTURED", "1"}, {"FENCED", "1"}, {}};
        D3D11_BUFFER_DESC constants{};
        constants.ByteWidth = sizeof(PlaceConstants), constants.Usage = D3D11_USAGE_DEFAULT, constants.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        check(device_->CreateBuffer(&constants, nullptr, pictureConstants_.out()), "create the constant buffer of the images");
        for (int i = 0; i < 4; ++i) {
            D3D11_SAMPLER_DESC sampler{};
            sampler.Filter = D3D11_FILTER_ANISOTROPIC, sampler.MaxAnisotropy = 8;
            sampler.AddressU = i & 1 ? D3D11_TEXTURE_ADDRESS_WRAP : D3D11_TEXTURE_ADDRESS_CLAMP, sampler.AddressV = i & 2 ? D3D11_TEXTURE_ADDRESS_WRAP : D3D11_TEXTURE_ADDRESS_CLAMP;
            sampler.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP, sampler.MaxLOD = D3D11_FLOAT32_MAX;
            check(device_->CreateSamplerState(&sampler, samplers_[i].out()), "create the filter of the images");
        }
        const Com<ID3DBlob> code = compile(kShader, "pixelMain", "ps_5_0", macros);
        check(device_->CreatePixelShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, pictureShader_.out()), "create the shader of the images");
        const Com<ID3DBlob> pieces = compile(kShader, "pixelMain", "ps_5_0", fenced), fence = compile(kShader, "fenceMain", "gs_5_0", fenced);
        check(device_->CreatePixelShader(pieces->GetBufferPointer(), pieces->GetBufferSize(), nullptr, fencedShader_.out()), "create the shader of the pieces");
        check(device_->CreateGeometryShader(fence->GetBufferPointer(), fence->GetBufferSize(), nullptr, fence_.out()), "create the shader of the piece bounds");
    }
    // What a draw with a picture needs besides the rest.
    void usePicture(const TextureRef& texture, const PixelState& state) {
        const Picture& picture = *texture.picture;
        PlaceConstants place{{texture.across, texture.down}, {}, texture.second, {}, texture.lessIsMore};
        place.margin[0] = texture.across / static_cast<float>(picture.width) / 2, place.margin[1] = texture.down / static_cast<float>(picture.height) / 2;
        place.around[0] = state.wrapU == 0 && texture.across == static_cast<float>(state.textureWidth);
        place.around[1] = state.wrapV == 0 && !texture.second && texture.down == static_cast<float>(state.textureHeight);
        if (bound_.picture == &picture && !std::memcmp(&place, &lastPlace_, sizeof place)) return;
        ID3D11Buffer* const constants = pictureConstants_.get();
        ID3D11ShaderResourceView* const view = picture.view.get();
        ID3D11SamplerState* const sampler = samplers_[place.around[0] | place.around[1] << 1].get();
        context_->UpdateSubresource(constants, 0, nullptr, &place, 0, 0);
        context_->PSSetConstantBuffers(1, 1, &constants);
        context_->PSSetShaderResources(1, 1, &view);
        context_->PSSetSamplers(0, 1, &sampler);
        lastPlace_ = place, bound_.picture = &picture;
    }

    // Null if the compiler does not know the doubles, like the one of Wine.
    static Com<ID3DBlob> compileMeshes() {
        const std::string source = std::string(kShader) + kMeshShader;
        try {
            return compile(source.c_str(), "meshMain", "vs_5_0");
        } catch (const std::runtime_error&) {
            std::fputs("the processor transforms the meshes: their shader does not compile here\n", stderr);
            return {};
        }
    }

    // Without precise doubles in the shaders the processor transforms the meshes.
    void openMeshes() {
        D3D11_FEATURE_DATA_DOUBLES doubles{};
        D3D11_FEATURE_DATA_D3D11_OPTIONS options{};
        if (FAILED(device_->CheckFeatureSupport(D3D11_FEATURE_DOUBLES, &doubles, sizeof doubles)) || !doubles.DoublePrecisionFloatShaderOps) return;
        if (FAILED(device_->CheckFeatureSupport(D3D11_FEATURE_D3D11_OPTIONS, &options, sizeof options)) || !options.ExtendedDoublesShaderInstructions ||
            !options.MapNoOverwriteOnDynamicBufferSRV)
            return;
        const Com<ID3DBlob> code = compileMeshes();
        if (!code.get()) return;
        const D3D11_INPUT_ELEMENT_DESC layout[] = {
            {"PLACE", 0, DXGI_FORMAT_R16G16B16A16_SINT, 0, offsetof(MeshVertex, place), D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"NORMAL", 0, DXGI_FORMAT_R16G16B16A16_SINT, 0, offsetof(MeshVertex, normal), D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"RUN", 0, DXGI_FORMAT_R32G32_UINT, 0, offsetof(MeshVertex, run), D3D11_INPUT_PER_VERTEX_DATA, 0}};
        check(device_->CreateInputLayout(layout, 3, code->GetBufferPointer(), code->GetBufferSize(), meshLayout_.out()), "create the input layout of the meshes");
        D3D11_BUFFER_DESC constants{};
        constants.ByteWidth = 16, constants.Usage = D3D11_USAGE_DEFAULT, constants.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        check(device_->CreateBuffer(&constants, nullptr, meshConstants_.out()), "create the constant buffer of the meshes");
        check(device_->CreateVertexShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, meshShader_.out()), "create the vertex shader of the meshes");
    }

    // The pixel shader for a state: its own, or the one of all states while there is none.
    using Key = std::array<uint32_t, 13>;  // in the order of kNames
    ID3D11PixelShader* pixelsOf(const Constants& c) {
        ID3D11PixelShader* const general = c.flags & kFenced ? fencedShader_.get() : c.flags & kPictured ? pictureShader_.get() : pixelShader_.get();
        if (fixed_ == Fixed::never) return general;
        const bool textured = c.flags & kTextured, blends = c.flags & kBlend, alpha = c.flags & kAlphaTest;  // what does not count makes no other shader
        const Key key{c.flags, alpha ? c.alphaFunction : 0, alpha ? c.alphaFail : 0, c.flags & kDepth ? c.depthFunction : 0, blends ? c.blendA : 0,
                      blends ? c.blendB : 0, blends ? c.blendC : 0, blends ? c.blendD : 0, textured ? c.textureFunction : 0, textured ? c.wrapU : 0,
                      textured ? c.wrapV : 0, c.scale, textured ? c.imageScale : 1};
        if (key != lastKey_ || !lastPixels_) {
            lastKey_ = key, lastPixels_ = nullptr;
            const auto [place, fresh] = own_.try_emplace(key, nullptr);
            if (!place->second) {
                std::unique_lock lock(mutex_);
                if (fresh) {
                    asked_.push_back(key);
                    if (!compiler_.joinable()) compiler_ = std::thread([this] { compileAll(); });
                    wanted_.notify_one();
                }
                if (fixed_ == Fixed::always) made_.wait(lock, [&] { return compiled_.contains(key); });
                if (const auto found = compiled_.find(key); found != compiled_.end()) place->second = found->second.get() ? found->second.get() : general;
            }
            lastPixels_ = place->second;
        }
        if (!lastPixels_) return general;
        if (fixedDraws_ && lastPixels_ != general) fixedDraws_->fetch_add(1, std::memory_order_relaxed);
        return lastPixels_;
    }
    void compileAll() {
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);  // the game goes on meanwhile
        static const char* const kNames[std::tuple_size_v<Key>] = {"FIXED_FLAGS", "FIXED_ALPHA_FUNCTION", "FIXED_ALPHA_FAIL", "FIXED_DEPTH_FUNCTION", "FIXED_BLEND_A",
            "FIXED_BLEND_B", "FIXED_BLEND_C", "FIXED_BLEND_D", "FIXED_TEXTURE_FUNCTION", "FIXED_WRAP_U", "FIXED_WRAP_V", "FIXED_SCALE", "FIXED_IMAGE_SCALE"};
        for (;;) {
            Key key;
            {
                std::unique_lock lock(mutex_);
                wanted_.wait(lock, [&] { return closing_ || !asked_.empty(); });
                if (closing_) return;
                key = asked_.front();
                asked_.pop_front();
            }
            Com<ID3D11PixelShader> shader;  // none if it fails: the one of all states does the same
            try {
                std::array<std::string, std::tuple_size_v<Key>> values;
                std::array<D3D_SHADER_MACRO, std::tuple_size_v<Key> + 4> macros{};
                for (size_t i = 0; i < key.size(); ++i) values[i] = std::to_string(key[i]) + "u", macros[i] = {kNames[i], values[i].c_str()};
                macros[key.size()] = {"FIXED", "1"};
                if (key[0] & kPictured) macros[key.size() + 1] = {"PICTURED", "1"};
                if (key[0] & kFenced) macros[key.size() + 2] = {"FENCED", "1"};
                const Com<ID3DBlob> code = compile(kShader, "pixelMain", "ps_5_0", macros.data());
                check(device_->CreatePixelShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, shader.out()), "create a pixel shader");
            } catch (const std::exception& error) {
                std::fprintf(stderr, "%s\n", error.what());
                shader.reset();
            }
            {
                const std::lock_guard lock(mutex_);
                compiled_.emplace(key, std::move(shader));
            }
            made_.notify_one();
        }
    }

    // Everything but the vertices themselves and their order.
    void prepare(const PixelState& state, int color, int depth, const TextureRef& texture, ID3D11InputLayout* layout, ID3D11VertexShader* shader, ID3D11Buffer* buffer,
                 UINT stride) {
        const Surface& target = targets_.at(color);
        Constants c{};
        c.flags = state.flags | (!texture.picture ? 0 : (state.flags & kBilinear) || shader == meshShader_.get() ? kPictured : kPictured | kFenced);
        c.frameMask = state.frameMask;
        c.alphaFunction = state.alphaFunction;
        c.alphaReference = state.alphaReference;
        c.alphaFail = state.alphaFail;
        c.depthFunction = state.depthFunction;
        c.blendA = state.blendA;
        c.blendB = state.blendB;
        c.blendC = state.blendC;
        c.blendD = state.blendD;
        c.blendFix = state.blendFix;
        c.textureFunction = state.textureFunction;
        c.wrapU = state.wrapU;
        c.wrapV = state.wrapV;
        c.minU = state.minU;
        c.maxU = state.maxU;
        c.minV = state.minV;
        c.maxV = state.maxV;
        c.textureWidth = state.textureWidth;
        c.textureHeight = state.textureHeight;
        c.depthMax = state.depthMax ? state.depthMax : 0xFFFFFFFFu;
        c.scale = static_cast<uint32_t>(scale_);
        c.imageScale = scale_ != 1 && enlarged_.contains(texture.id) ? c.scale : 1;
        std::memcpy(c.dither, state.dither, sizeof c.dither);
        if (fullColor_ && (state.flags & kDither) && (state.flags & kTarget16)) {
            // What dither and then cutting 3 bits do to a color, on average, without the pattern: a loss. With no negative value in the matrix (the one of
            // the particles) a pixel that is drawn over with nothing stays as it is, and so does one that gets too little to reach the next step.
            const auto [low, high] = std::minmax_element(std::begin(state.dither), std::end(state.dither));
            const int sum = std::accumulate(std::begin(state.dither), std::end(state.dither), 0);
            std::fill(std::begin(c.dither), std::end(c.dither), 0);
            c.dither[0] = static_cast<int32_t>(std::floor(4 - sum / 16.0)), c.dither[1] = *low >= 0 ? 8 - *high : 0;
            c.flags |= kFullColor;
        }
        c.originX = texture.originX;
        c.originY = texture.originY;
        c.targetWidth = static_cast<float>(target.width);
        c.targetHeight = static_cast<float>(target.height);
        if (std::memcmp(&c, &last_, sizeof c) != 0) {
            context_->UpdateSubresource(constants_.get(), 0, nullptr, &c, 0, 0);
            last_ = c;
        }

        ID3D11PixelShader* const pixels = pixelsOf(c);
        // Setting again what is already set costs time in the runtime and in the driver.
        if (!bound_.fixed) {
            ID3D11Buffer* constants = constants_.get();
            context_->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
            context_->VSSetConstantBuffers(0, 1, &constants);
            context_->PSSetConstantBuffers(0, 1, &constants);
            context_->RSSetState(rasterizer_.get());
            bound_.fixed = true;
        }
        const UINT offset = 0;
        if (bound_.shader != shader) context_->IASetInputLayout(layout), context_->VSSetShader(shader, nullptr, 0), bound_.shader = shader;
        if (ID3D11GeometryShader* const fence = c.flags & kFenced ? fence_.get() : nullptr; bound_.fence != fence) {
            ID3D11Buffer* const constants = constants_.get();
            context_->GSSetShader(fence, nullptr, 0), context_->GSSetConstantBuffers(0, 1, &constants), bound_.fence = fence;
        }
        if (bound_.pixels != pixels) context_->PSSetShader(pixels, nullptr, 0), bound_.pixels = pixels;
        if (bound_.vertices != buffer) context_->IASetVertexBuffers(0, 1, &buffer, &stride, &offset), bound_.vertices = buffer;
        ID3D11ShaderResourceView* image = nullptr;
        const auto found = textures_.find(texture.id);
        if (found != textures_.end()) image = found->second.get();
        if (bound_.image != texture.id) context_->PSSetShaderResources(0, 1, &image), bound_.image = texture.id;

        if (texture.picture) usePicture(texture, state);

        const D3D11_VIEWPORT viewport{0, 0, c.targetWidth * scale_, c.targetHeight * scale_, 0, 1};
        const D3D11_RECT scissor{state.scissor[0] * scale_, state.scissor[1] * scale_, state.scissor[2] * scale_, state.scissor[3] * scale_};
        if (std::memcmp(&viewport, &bound_.viewport, sizeof viewport)) context_->RSSetViewports(1, &viewport), bound_.viewport = viewport;
        if (std::memcmp(&scissor, &bound_.scissor, sizeof scissor)) context_->RSSetScissorRects(1, &scissor), bound_.scissor = scissor;
        ID3D11UnorderedAccessView* views[2] = {target.view.get(), depth >= 0 ? targets_.at(depth).view.get() : nullptr};
        if (views[0] != bound_.views[0] || views[1] != bound_.views[1]) {
            overlap_.set(false);
            context_->OMSetRenderTargetsAndUnorderedAccessViews(0, nullptr, nullptr, 1, 2, views, nullptr);
            std::copy(views, views + 2, bound_.views);
        }
        overlap_.set(true);
    }

    void drawIndexed(const uint32_t* indices, size_t count, UINT firstVertex) {
        const UINT first = indices_.upload(*this, indices, count);
        ID3D11Buffer* const order = indices_.buffer.get();
        if (bound_.indices != order) context_->IASetIndexBuffer(order, DXGI_FORMAT_R32_UINT, 0), bound_.indices = order;
        context_->DrawIndexed(static_cast<UINT>(count), first, static_cast<INT>(firstVertex));
    }

public:
    void present(void* handle, int id, int width, int height, Fit fit) override {
        const HWND window = static_cast<HWND>(handle);
        RECT client{};
        GetClientRect(window, &client);
        const int across = client.right, down = client.bottom;
        if (across <= 0 || down <= 0) return;  // minimized
        overlap_.set(false);
        if (!swapChain_.get()) openSwapChain(window);
        if (across != shownWidth_ || down != shownHeight_) {
            shown_.reset();
            check(swapChain_->ResizeBuffers(0, across, down, DXGI_FORMAT_UNKNOWN, tears_ ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0), "change the size of the window");
            shownWidth_ = across, shownHeight_ = down;
            Com<ID3D11Texture2D> buffer;
            check(swapChain_->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(buffer.out())), "open the image of the window");
            check(device_->CreateRenderTargetView(buffer.get(), nullptr, shown_.out()), "create the view of the window");
        }
        show(shown_.get(), across, down, id, width, height, fit);
        check(swapChain_->Present(sync_ == Sync::wait ? 1 : 0, sync_ == Sync::tear && tears_ ? DXGI_PRESENT_ALLOW_TEARING : 0), "show the picture");
    }

    std::vector<uint32_t> screenshot(int id, int width, int height, int across, int down, Fit fit) override {
        overlap_.set(false);
        Screen screen;
        openScreen(screen, across, down);
        show(screen.view.get(), across, down, id, width, height, fit);
        return readTexture(screen.texture.get(), across, down);
    }

    // Waiting for the screen, one more picture may be ready: one that takes a little longer than the screen does not lose the next turn.
    void setSync(Sync sync) override {
        sync_ = sync;
        Com<IDXGIDevice1> dxgi;
        if (SUCCEEDED(device_->QueryInterface(__uuidof(IDXGIDevice1), reinterpret_cast<void**>(dxgi.out())))) dxgi->SetMaximumFrameLatency(latency());
    }
    UINT latency() const { return sync_ == Sync::wait ? 2 : 1; }

    void setSharpness(float sharpness) override { sharpness_ = sharpness; }

    int scale() const override { return scale_; }

    void setFullColor(bool on) override { fullColor_ = on; }

    void keep(int from, int before, int to, const uint32_t (&tone)[3], uint32_t alpha) override {
        overlap_.set(false);
        const Surface &target = targets_.at(to), &source = targets_.at(from);
        setCopy({tone[0] | tone[1] << 10 | tone[2] << 20, alpha, before == to});
        compute(keepShader_.get(), {source.image.get(), before == to ? nullptr : targets_.at(before).image.get()}, target.view.get(),
                (target.width * scale_ + 7) / 8, (target.height * scale_ + 7) / 8);
    }

    void light(int color, int depth, const Lens& lens) override {
        overlap_.set(false);
        if (!lightShaders_[0].get()) openLight();
        const Surface &picture = targets_.at(color), &depths = targets_.at(depth);
        enum { gather, spread, blur, shrink, glow, apply };
        const auto pass = [&](int shader, std::array<ID3D11ShaderResourceView*, 3> from, ID3D11UnorderedAccessView* to, int across, int down, int alongX = 0, float sigma = 1) {
            const struct { uint32_t scale; float lens, across, sigma; int32_t along[2], grid[2]; } state{static_cast<uint32_t>(scale_), lens.distance, lens.across, sigma, {alongX, 1 - alongX}, {across, down}};
            static_assert(sizeof state == 32);
            context_->UpdateSubresource(copyConstants_.get(), 0, nullptr, &state, 0, 0);
            ID3D11Buffer* const buffer = copyConstants_.get();
            context_->CSSetConstantBuffers(0, 1, &buffer);
            compute(lightShaders_[shader].get(), from, to, (across + 7) / 8, (down + 7) / 8);
        };
        Screen (&large)[3] = lightLarge_, (&small)[3] = lightSmall_;
        const auto image = [](const Screen& s) { return s.image.get(); };
        const auto view = [](const Screen& s) { return s.write.get(); };
        pass(gather, {picture.image.get(), depths.image.get()}, view(large[0]), 640, 448);
        pass(spread, {image(large[0])}, view(large[1]), 640, 448);
        pass(blur, {image(large[1]), image(large[0])}, view(large[2]), 640, 448, 1);
        pass(blur, {image(large[2]), image(large[0])}, view(large[1]), 640, 448, 0);
        pass(shrink, {image(large[0])}, view(small[0]), 160, 112);
        pass(glow, {image(small[0])}, view(small[1]), 160, 112, 1, 1.5f);
        pass(glow, {image(small[1])}, view(small[0]), 160, 112, 0, 1.5f);
        pass(glow, {image(small[0])}, view(small[1]), 160, 112, 1, 7);
        pass(glow, {image(small[1])}, view(small[2]), 160, 112, 0, 7);
        pass(apply, {image(large[1]), image(small[0]), image(small[2])}, picture.view.get(), picture.width * scale_, picture.height * scale_);
    }

    std::vector<uint32_t> picture(int id, int width, int height) override {
        overlap_.set(false);
        return readTexture(targets_.at(id).texture.get(), width * scale_, height * scale_);
    }

private:
    // The top left corner of a texture of 32-bit pixels.
    std::vector<uint32_t> readTexture(ID3D11Texture2D* texture, int width, int height) {
        D3D11_TEXTURE2D_DESC description{};
        texture->GetDesc(&description);
        description.Usage = D3D11_USAGE_STAGING;
        description.BindFlags = 0;
        description.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        Com<ID3D11Texture2D> staging;
        check(device_->CreateTexture2D(&description, nullptr, staging.out()), "create the read buffer");
        context_->CopyResource(staging.get(), texture);
        D3D11_MAPPED_SUBRESOURCE mapped{};
        check(context_->Map(staging.get(), 0, D3D11_MAP_READ, 0, &mapped), "read the picture");
        const size_t across = static_cast<size_t>(width);
        std::vector<uint32_t> pixels(across * height);
        for (int y = 0; y < height; ++y) std::memcpy(&pixels[y * across], static_cast<const uint8_t*>(mapped.pData) + static_cast<size_t>(y) * mapped.RowPitch, across * 4);
        context_->Unmap(staging.get(), 0);
        return pixels;
    }

    struct Screen {
        int width = 0, height = 0;
        Com<ID3D11Texture2D> texture;
        Com<ID3D11RenderTargetView> view;
        Com<ID3D11UnorderedAccessView> write;  // those of light()
        Com<ID3D11ShaderResourceView> image;
    };
    void openLight() {
        const char* const names[] = {"gatherMain", "spreadMain", "blurMain", "shrinkMain", "glowMain", "applyMain"};
        for (int i = 5; i >= 0; --i) {
            const Com<ID3DBlob> code = compile(kLightShader, names[i], "cs_5_0");
            check(device_->CreateComputeShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, lightShaders_[i].out()), "create the light shader");
        }
        const auto open = [&](Screen& screen, int width, int height) {
            D3D11_TEXTURE2D_DESC description{};
            description.Width = screen.width = width;
            description.Height = screen.height = height;
            description.MipLevels = description.ArraySize = description.SampleDesc.Count = 1;
            description.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
            description.Usage = D3D11_USAGE_DEFAULT;
            description.BindFlags = D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE;
            check(device_->CreateTexture2D(&description, nullptr, screen.texture.out()), "create the light image");
            check(device_->CreateUnorderedAccessView(screen.texture.get(), nullptr, screen.write.out()), "create the view of the light");
            check(device_->CreateShaderResourceView(screen.texture.get(), nullptr, screen.image.out()), "create the view of the light");
        };
        for (Screen& screen : lightLarge_) open(screen, 640, 448);
        for (Screen& screen : lightSmall_) open(screen, 160, 112);
    }
    void openScreen(Screen& screen, int width, int height) {
        if (screen.width == width && screen.height == height) return;
        screen.width = width, screen.height = height;
        D3D11_TEXTURE2D_DESC description{};
        description.Width = width;
        description.Height = height;
        description.MipLevels = 1;
        description.ArraySize = 1;
        description.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        description.SampleDesc.Count = 1;
        description.Usage = D3D11_USAGE_DEFAULT;
        description.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        check(device_->CreateTexture2D(&description, nullptr, screen.texture.out()), "create a screen");
        check(device_->CreateRenderTargetView(screen.texture.get(), nullptr, screen.view.out()), "create the view of a screen");
        check(device_->CreateShaderResourceView(screen.texture.get(), nullptr, screen.image.out()), "create the view of a screen");
    }

    // The picture in the middle of `target`, as large as fits: first resized, then sharpened.
    void show(ID3D11RenderTargetView* target, int across, int down, int id, int width, int height, Fit fit) {
        const double aspect = fit.aspect;
        if (!presentVertex_.get()) openPresentShaders();
        const int wide = std::clamp(static_cast<int>(down * aspect + 0.5), 1, across), tall = std::clamp(static_cast<int>(wide / aspect + 0.5), 1, down);
        const int left = (across - wide) / 2, top = (down - tall) / 2;
        openScreen(resized_, wide, tall);
        const auto set = [&](double sizeX, double sizeY, int screenX, int screenY, int x, int y, double part) {
            const float constants[8] = {static_cast<float>(sizeX), static_cast<float>(sizeY), static_cast<float>(screenX), static_cast<float>(screenY), sharpness_, static_cast<float>(x), static_cast<float>(y), static_cast<float>(part)};
            context_->UpdateSubresource(copyConstants_.get(), 0, nullptr, constants, 0, 0);
        };
        ID3D11UnorderedAccessView* const none[2] = {};
        ID3D11ShaderResourceView* const noImages[2] = {};
        ID3D11Buffer* const buffer = copyConstants_.get();
        context_->PSSetShaderResources(0, 1, noImages);
        context_->OMSetRenderTargetsAndUnorderedAccessViews(0, nullptr, nullptr, 1, 2, none, nullptr);
        context_->RSSetState(nullptr);
        context_->IASetInputLayout(nullptr);
        context_->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context_->VSSetShader(presentVertex_.get(), nullptr, 0);
        context_->GSSetShader(nullptr, nullptr, 0);
        context_->PSSetConstantBuffers(0, 1, &buffer);
        const auto pass = [&](ID3D11RenderTargetView* to, ID3D11PixelShader* shader, UINT slot, ID3D11ShaderResourceView* from, int x, int y, int wide, int tall) {
            const D3D11_VIEWPORT viewport{static_cast<float>(x), static_cast<float>(y), static_cast<float>(wide), static_cast<float>(tall), 0, 1};
            context_->OMSetRenderTargets(1, &to, nullptr);
            context_->RSSetViewports(1, &viewport);
            context_->PSSetShader(shader, nullptr, 0);
            context_->PSSetShaderResources(slot, 1, &from);
            context_->Draw(3, 0);
            context_->OMSetRenderTargets(0, nullptr, nullptr);
            context_->PSSetShaderResources(0, 2, noImages);
        };
        const float black[4] = {0, 0, 0, 1};
        context_->ClearRenderTargetView(target, black);
        const int whole = std::clamp(static_cast<int>(tall * fit.sides + 0.5), wide, across);
        if (whole > wide + 1) {
            openScreen(tiny_, kTinyWide, kTinyTall);
            set(width * scale_, height * scale_, kTinyWide, kTinyTall, 0, 0, fit.tall);
            pass(tiny_.view.get(), resizePixel_.get(), 0, targets_.at(id).image.get(), 0, 0, kTinyWide, kTinyTall);
            const int side = (across - whole) / 2;
            set(kTinyWide, kTinyTall, whole, tall, side, top, static_cast<double>(wide) / whole);
            pass(target, sidesPixel_.get(), 1, tiny_.image.get(), side, top, whole, tall);
        }
        set(width * scale_, height * scale_, wide, tall, left, top, fit.tall);
        pass(resized_.view.get(), resizePixel_.get(), 0, targets_.at(id).image.get(), 0, 0, wide, tall);
        pass(target, sharpenPixel_.get(), 1, resized_.image.get(), left, top, wide, tall);
        bound_ = Bound{};
    }

    void openPresentShaders() {
        const Com<ID3DBlob> vertex = compile(kPresentShader, "presentVertex", "vs_5_0"), resize = compile(kPresentShader, "resizePixel", "ps_5_0"),
                            sharpen = compile(kPresentShader, "sharpenPixel", "ps_5_0"), sides = compile(kPresentShader, "sidesPixel", "ps_5_0");
        check(device_->CreatePixelShader(sides->GetBufferPointer(), sides->GetBufferSize(), nullptr, sidesPixel_.out()), "create the window shader");
        check(device_->CreateVertexShader(vertex->GetBufferPointer(), vertex->GetBufferSize(), nullptr, presentVertex_.out()), "create the window shader");
        check(device_->CreatePixelShader(resize->GetBufferPointer(), resize->GetBufferSize(), nullptr, resizePixel_.out()), "create the window shader");
        check(device_->CreatePixelShader(sharpen->GetBufferPointer(), sharpen->GetBufferSize(), nullptr, sharpenPixel_.out()), "create the window shader");
    }

    void openSwapChain(HWND window) {
        Com<IDXGIDevice1> dxgi;
        check(device_->QueryInterface(__uuidof(IDXGIDevice1), reinterpret_cast<void**>(dxgi.out())), "open DXGI");
        Com<IDXGIAdapter> adapter;
        check(dxgi->GetAdapter(adapter.out()), "find the graphics card");
        Com<IDXGIFactory2> factory;
        check(adapter->GetParent(__uuidof(IDXGIFactory2), reinterpret_cast<void**>(factory.out())), "open DXGI");
        Com<IDXGIFactory5> newer;
        BOOL tears = FALSE;
        if (SUCCEEDED(factory->QueryInterface(__uuidof(IDXGIFactory5), reinterpret_cast<void**>(newer.out()))) &&
            FAILED(newer->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING, &tears, sizeof tears)))
            tears = FALSE;
        tears_ = tears != FALSE;
        DXGI_SWAP_CHAIN_DESC1 description{};
        description.Flags = tears_ ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0;
        description.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        description.SampleDesc.Count = 1;
        description.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        description.BufferCount = 3;
        description.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
        check(factory->CreateSwapChainForHwnd(device_.get(), window, &description, nullptr, nullptr, swapChain_.out()), "connect the window to the graphics card");
        factory->MakeWindowAssociation(window, DXGI_MWA_NO_ALT_ENTER);
        dxgi->SetMaximumFrameLatency(latency());
    }

    struct Copy {
        int texture = -1;
        Com<ID3D11Texture2D> pixels;
        Com<ID3D11UnorderedAccessView> view;
    };
    using Copies = std::map<std::pair<int, int>, Copy>;
    // The texture of this size, times `scale`, that shaders write.
    Copy& copyOf(Copies& copies, int width, int height, int scale) {
        const auto [entry, isNew] = copies.try_emplace({width, height});
        Copy& copy = entry->second;
        if (!isNew) return copy;
        D3D11_TEXTURE2D_DESC description{};
        description.Width = width * scale;
        description.Height = height * scale;
        description.MipLevels = 1;
        description.ArraySize = 1;
        description.Format = DXGI_FORMAT_R32_UINT;
        description.SampleDesc.Count = 1;
        description.Usage = D3D11_USAGE_DEFAULT;
        description.BindFlags = D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE;
        check(device_->CreateTexture2D(&description, nullptr, copy.pixels.out()), "create a copy of a target");
        check(device_->CreateUnorderedAccessView(copy.pixels.get(), nullptr, copy.view.out()), "create the view of the copy");
        Com<ID3D11ShaderResourceView> image;
        check(device_->CreateShaderResourceView(copy.pixels.get(), nullptr, image.out()), "create the view of the copy");
        copy.texture = nextTexture_++;
        textures_.emplace(copy.texture, std::move(image));
        if (scale != 1) enlarged_.insert(copy.texture);
        return copy;
    }

    struct CopyConstants {
        uint32_t keep, fromBit, zeroIsClear, low, high;
        int32_t corner[2];
        uint32_t scale;
    };
    void setCopy(CopyConstants constants) {
        constants.scale = static_cast<uint32_t>(scale_);
        context_->UpdateSubresource(copyConstants_.get(), 0, nullptr, &constants, 0, 0);
        ID3D11Buffer* const buffer = copyConstants_.get();
        context_->CSSetConstantBuffers(0, 1, &buffer);
    }

    struct List {  // a buffer that compute shaders read
        UINT capacity = 0;
        Com<ID3D11Buffer> buffer;
        Com<ID3D11ShaderResourceView> view;
    };
    void openList(List& list, UINT capacity, UINT stride) {
        list.capacity = capacity;
        D3D11_BUFFER_DESC description{};
        description.ByteWidth = capacity * stride;
        description.Usage = D3D11_USAGE_DEFAULT;
        description.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        description.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
        description.StructureByteStride = stride;
        check(device_->CreateBuffer(&description, nullptr, list.buffer.out()), "create a list");
        check(device_->CreateShaderResourceView(list.buffer.get(), nullptr, list.view.out()), "create the view of a list");
    }

    void compute(ID3D11ComputeShader* shader, const std::array<ID3D11ShaderResourceView*, 3>& from, ID3D11UnorderedAccessView* to, int across, int down) {
        // What is written cannot stay bound to the pixel shader, and what is read cannot be a target.
        ID3D11UnorderedAccessView* const none[2] = {};
        ID3D11ShaderResourceView* const noImages[3] = {};
        context_->OMSetRenderTargetsAndUnorderedAccessViews(0, nullptr, nullptr, 1, 2, none, nullptr);
        context_->PSSetShaderResources(0, 1, noImages);
        bound_.views[0] = bound_.views[1] = nullptr, bound_.image = -2;
        context_->CSSetShader(shader, nullptr, 0);
        context_->CSSetShaderResources(0, 3, from.data());
        context_->CSSetUnorderedAccessViews(0, 1, &to, nullptr);
        context_->Dispatch(across, down, 1);
        context_->CSSetShaderResources(0, 3, noImages);
        context_->CSSetUnorderedAccessViews(0, 1, none, nullptr);
    }

    static Com<ID3DBlob> compile(const char* source, const char* entry, const char* profile, const D3D_SHADER_MACRO* macros = nullptr) {
        Com<ID3DBlob> code, errors;
        const HRESULT result = D3DCompile(source, std::strlen(source), "gs.hlsl", macros, nullptr, entry, profile,
                                          D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, code.out(), errors.out());
        if (FAILED(result))
            throw std::runtime_error(std::string("shader: ") +
                                     (errors.get() ? static_cast<const char*>(errors->GetBufferPointer()) : entry));
        return code;
    }

    HRESULT openDevice(IDXGIAdapter* adapter, D3D_DRIVER_TYPE type) {
        const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
        device_.reset(), context_.reset();
        return D3D11CreateDevice(adapter, type, nullptr, 0, levels, 2, D3D11_SDK_VERSION, device_.out(), nullptr, context_.out());
    }

    bool ordersPixels() {
        D3D11_FEATURE_DATA_D3D11_OPTIONS2 options{};
        return SUCCEEDED(device_->CheckFeatureSupport(D3D11_FEATURE_D3D11_OPTIONS2, &options, sizeof options)) && options.ROVsSupported;
    }

    // A laptop may have an old card, that is the usual one, next to a newer one in the processor.
    bool openAnotherCard() {
        Com<IDXGIFactory1> factory;
        if (FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), reinterpret_cast<void**>(factory.out())))) return false;
        for (UINT i = 0;; ++i) {
            Com<IDXGIAdapter1> adapter;
            if (FAILED(factory->EnumAdapters1(i, adapter.out()))) return false;
            DXGI_ADAPTER_DESC1 about{};
            if (FAILED(adapter->GetDesc1(&about)) || about.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) continue;
            if (SUCCEEDED(openDevice(adapter.get(), D3D_DRIVER_TYPE_UNKNOWN)) && ordersPixels()) return true;
        }
    }

    void create(Surface& surface, int width, int height) {
        surface.width = width;
        surface.height = height;
        D3D11_TEXTURE2D_DESC description{};
        description.Width = width * scale_;
        description.Height = height * scale_;
        description.MipLevels = 1;
        description.ArraySize = 1;
        description.Format = DXGI_FORMAT_R32_UINT;
        description.SampleDesc.Count = 1;
        description.Usage = D3D11_USAGE_DEFAULT;
        description.BindFlags = D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE;
        check(device_->CreateTexture2D(&description, nullptr, surface.texture.out()), "create the target");
        check(device_->CreateUnorderedAccessView(surface.texture.get(), nullptr, surface.view.out()),
              "create the view of the target");
        check(device_->CreateShaderResourceView(surface.texture.get(), nullptr, surface.image.out()), "create the view of the target");
        description.Width = width;
        description.Height = height;
        description.Usage = D3D11_USAGE_STAGING;
        description.BindFlags = 0;
        description.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        check(device_->CreateTexture2D(&description, nullptr, surface.staging.out()), "create the read buffer");
    }

    // A buffer written as a ring.
    template <class T, UINT Bind, size_t Least = 1 << 18>
    struct Ring {
        Com<ID3D11Buffer> buffer;
        Com<ID3D11ShaderResourceView> view;  // if shaders read it as a list
        size_t capacity = 0, used = 0;

        // The answer is the index of the first element.
        UINT upload(D3D11Backend& owner, const T* items, size_t count) {
            if (count > capacity) {
                capacity = std::max<size_t>(count * 2, Least);
                used = 0;
                D3D11_BUFFER_DESC description{};
                description.ByteWidth = static_cast<UINT>(capacity * sizeof(T));
                description.Usage = D3D11_USAGE_DYNAMIC;
                description.BindFlags = Bind;
                description.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
                if (Bind == D3D11_BIND_SHADER_RESOURCE) description.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, description.StructureByteStride = sizeof(T);
                check(owner.device_->CreateBuffer(&description, nullptr, buffer.out()), "create a vertex buffer");
                if (Bind == D3D11_BIND_SHADER_RESOURCE) check(owner.device_->CreateShaderResourceView(buffer.get(), nullptr, view.out()), "create the view of a list");
            }
            if (used + count > capacity) used = 0;
            D3D11_MAPPED_SUBRESOURCE mapped{};
            check(owner.context_->Map(buffer.get(), 0, used ? D3D11_MAP_WRITE_NO_OVERWRITE : D3D11_MAP_WRITE_DISCARD, 0, &mapped), "write vertices");
            std::memcpy(static_cast<T*>(mapped.pData) + used, items, count * sizeof(T));
            owner.context_->Unmap(buffer.get(), 0);
            const UINT first = static_cast<UINT>(used);
            used += count;
            return first;
        }
    };

    const Fixed fixed_;
    std::atomic<uint64_t>* const fixedDraws_;
    std::map<Key, ID3D11PixelShader*> own_;  // null: asked for
    Key lastKey_{};
    ID3D11PixelShader* lastPixels_ = nullptr;
    std::thread compiler_;
    std::mutex mutex_;  // of what follows
    std::condition_variable wanted_, made_;
    std::deque<Key> asked_;
    std::map<Key, Com<ID3D11PixelShader>> compiled_;
    bool closing_ = false;

    Overlap overlap_;
    const int scale_;
    Com<ID3D11Device> device_;
    Com<ID3D11DeviceContext> context_;
    Com<ID3D11VertexShader> vertexShader_;
    Com<ID3D11PixelShader> pixelShader_;
    Com<ID3D11InputLayout> inputLayout_;
    Com<ID3D11RasterizerState> rasterizer_;
    Com<IDXGISwapChain1> swapChain_;
    Com<ID3D11RenderTargetView> shown_;
    int shownWidth_ = 0, shownHeight_ = 0;
    Com<ID3D11VertexShader> presentVertex_;
    Com<ID3D11PixelShader> resizePixel_, sharpenPixel_, sidesPixel_;
    Screen resized_, tiny_;
    static constexpr int kTinyWide = 32, kTinyTall = 24;
    float sharpness_ = 0;
    Sync sync_ = Sync::none;
    bool tears_ = false;  // Windows can show a picture without waiting (10, 2016)
    bool fullColor_ = false;
    Com<ID3D11ComputeShader> lightShaders_[6];
    Screen lightLarge_[3], lightSmall_[3];
    Com<ID3D11ComputeShader> copyShader_, patchShader_, mendShader_, enlargeShader_, reduceShader_, keepShader_;
    Com<ID3D11Buffer> constants_, copyConstants_, mendConstants_;
    List palette_, mends_;
    Ring<GpuVertex, D3D11_BIND_VERTEX_BUFFER> vertices_;
    Ring<uint32_t, D3D11_BIND_INDEX_BUFFER> indices_;
    Ring<MeshVertex, D3D11_BIND_VERTEX_BUFFER> meshVertices_;
    Ring<MeshRun, D3D11_BIND_SHADER_RESOURCE, 1 << 13> runs_;
    Ring<MeshMatrix, D3D11_BIND_SHADER_RESOURCE, 1 << 16> matrices_;
    bool meshesOpen_ = false;  // or tried to: the shader takes a second to compile
    Com<ID3D11VertexShader> meshShader_;  // none: the card cannot do it
    Com<ID3D11InputLayout> meshLayout_;
    Com<ID3D11Buffer> meshConstants_;
    std::mutex pictureMutex_;  // of what openPictures() opens, with the first one
    Com<ID3D11PixelShader> pictureShader_, fencedShader_;
    Com<ID3D11GeometryShader> fence_;
    Com<ID3D11Buffer> pictureConstants_;
    Com<ID3D11SamplerState> samplers_[4];  // bit 0: repeats across; bit 1: down
    PlaceConstants lastPlace_{};
    Constants last_{};
    struct Bound {
        bool fixed = false;
        ID3D11VertexShader* shader = nullptr;
        ID3D11PixelShader* pixels = nullptr;
        ID3D11ShaderResourceView *runs = nullptr, *matrices = nullptr;
        ID3D11Buffer *vertices = nullptr, *indices = nullptr;
        ID3D11UnorderedAccessView* views[2] = {};
        int image = -2;
        const Picture* picture = nullptr;
        ID3D11GeometryShader* fence = nullptr;
        D3D11_VIEWPORT viewport{};
        D3D11_RECT scissor{};
    } bound_;
    std::map<int, Surface> targets_;
    std::vector<Surface> spares_;  // released, to be used again
    int nextTarget_ = 0;
    std::map<int, Com<ID3D11ShaderResourceView>> textures_;
    int nextTexture_ = 0;
    struct Patch {
        Com<ID3D11Texture2D> texture[2];
        Com<ID3D11ShaderResourceView> view[2];
    };
    std::map<std::pair<int, int>, Patch> patches_;
    Patch& patchOf(int width, int height) {
        const auto [entry, isNew] = patches_.try_emplace({width, height});
        Patch& patch = entry->second;
        if (isNew)
            for (int i = 0; i < 2; ++i) {
                D3D11_TEXTURE2D_DESC description{};
                description.Width = width;
                description.Height = height;
                description.MipLevels = 1;
                description.ArraySize = 1;
                description.Format = DXGI_FORMAT_R32_UINT;
                description.SampleDesc.Count = 1;
                description.Usage = D3D11_USAGE_DEFAULT;
                description.BindFlags = D3D11_BIND_SHADER_RESOURCE;
                check(device_->CreateTexture2D(&description, nullptr, patch.texture[i].out()), "create a patch");
                check(device_->CreateShaderResourceView(patch.texture[i].get(), nullptr, patch.view[i].out()), "create the view of the patch");
            }
        return patch;
    }
    Copies copies_, mended_, reduced_;  // of targets, of mended textures and of targets to be read, one per size
    std::set<int> enlarged_;            // the textures that have the scale of the surfaces
};

}  // namespace

static size_t cardMemory() {
    Com<IDXGIFactory1> factory;
    Com<IDXGIAdapter1> adapter;
    DXGI_ADAPTER_DESC1 card{};
    if (FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), reinterpret_cast<void**>(factory.out()))) || FAILED(factory->EnumAdapters1(0, adapter.out())) ||
        FAILED(adapter->GetDesc1(&card)))
        return 0;
    return card.DedicatedVideoMemory;
}

size_t memoryForPictures() { return std::clamp(cardMemory() / 3, size_t{128} << 20, size_t{1} << 30); }

int scaleForHeight(int height) {
    // 4 times takes about 1 GB of the card.
    const size_t memory = cardMemory();
    const int most = memory >= (size_t{3} << 30) ? 4 : memory >= (size_t{1} << 30) ? 2 : 1;
    int scale = 1;
    while (scale < most && 224 * scale < height * 4 / 5) scale *= 2;
    return scale;
}

std::unique_ptr<Backend> createD3D11Backend(bool hardware, int scale, Fixed fixed, std::atomic<uint64_t>* fixedDraws) {
    return std::make_unique<D3D11Backend>(hardware, scale, fixed, fixedDraws);
}

}  // namespace jlh::gs
