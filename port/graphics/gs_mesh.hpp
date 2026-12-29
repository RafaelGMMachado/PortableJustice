// Pieces of scenery and of characters that the graphics card transforms and lights itself, instead of the VU1 programs that did it (entries 66, 68, 70
// and 72 of the game's microcode). The shader (d3d11_backend.cpp) and transform() below give the same bits as the programs.
#pragma once

#include <array>
#include <cstdint>
#include <vector>

#include "gs_backend.hpp"

namespace jlh::gs {

struct MeshMatrix {
    float column[4][4];  // clip = x * c[0] + y * c[1] + z * c[2] + c[3]
};

enum MeshLight : uint32_t {
    kLamps,  // at a point: they fade with the distance, and some care about the normal
    kDark,   // only the ambient color
    kSuns,   // from a direction, given in the space of the picture (characters)
};
enum MeshReflection : uint32_t {
    kNoReflection,  // the texture is where the vertex says
    kSheen,         // where the normal points to (68)
    kGlaze,         // the same, and it slides with the place in the picture (72)
};

// Everything that is the same for a whole piece. The shader reads it as it is, in rows of 16 bytes.
struct MeshRun {
    float leastLight[4];     // of each lamp
    float reach[4];          // the radius of each lamp, squared; all zero: no lamp
    float lampX[4], lampY[4], lampZ[4];  // the place, or the direction of a sun
    float lampColor[4][4];   // of each lamp
    float falloff[4];        // -1 / reach
    float ambient[4];        // plus 2^23
    uint32_t facing;         // lamps that care about the normal: bit 7 is the first one, bit 4 the last
    uint32_t light;          // MeshLight
    uint32_t mayBeNegative;  // some lamp takes light away
    uint32_t guarded;        // a triangle with a vertex too far from the picture is not drawn
    int32_t offsetX, offsetY;  // XYOFFSET, 12.4; the core fills in these three
    uint32_t depthMax;
    uint32_t prim;           // PRIM of the strip
    float reflect[2][4];     // kSheen: the scale in x and y. kGlaze: VF14 and VF17 of the program
    uint32_t reflection;     // MeshReflection
    uint32_t unfloored;      // the color may go below zero, and then wraps
    uint32_t unused[2];
};
static_assert(sizeof(MeshRun) == 16 * 16);

// A vertex as the game has it.
struct MeshVertex {
    int16_t place[3];   // 12.4
    uint16_t u;         // 10.4
    int16_t normal[3];  // 1.15
    uint16_t v;
    uint32_t run;       // bit 31 (kNoTriangle): in the strip, does not finish a triangle
    uint32_t matrix;    // its place in the list of matrices
};
static_assert(sizeof(MeshVertex) == 24);
constexpr uint32_t kNoTriangle = 1u << 31;

// What a program would draw at once.
struct MeshPiece {
    const MeshRun& run;
    const MeshMatrix* matrices;
    size_t matrixCount;
    const MeshVertex* vertices;
    size_t count;
};

struct MeshPoint {
    uint32_t color[4], place[3];  // as the program writes them in RGBAQ and XYZF2
    uint32_t texel[2];            // 10.4
    bool outside;                 // of what `guarded` accepts
};
// The same as the shader, on the processor. It must run inside a vu::Rounding.
MeshPoint transform(const MeshRun& run, const MeshMatrix& matrix, const MeshVertex& vertex);
// `guarded` drops a whole triangle when one vertex is behind the camera or far to the side, even if a very wide picture would show part of it (the sky).
// The strip with that part at the end: the polygon that is left of each of those triangles inside the limits, unless its vertices use different matrices.
// Empty: no triangle is dropped.
std::vector<MeshVertex> keepGuarded(const MeshPiece& piece);
// The GIF packet that the program would send.
std::vector<uint8_t> meshPacket(const MeshPiece& piece);

}  // namespace jlh::gs
