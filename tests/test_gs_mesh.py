"""Meshes (port/graphics/gs_mesh.hpp): the vertex shader puts in memory the same picture as the vertices that the processor transforms."""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

MAIN = r"""
#include "d3d11_backend.hpp"
#include "gs_core.hpp"
#include <cstdio>
#include <random>
using namespace jlh::gs;

std::mt19937 random_(11);
float between(float low, float high) { return low + (high - low) * (random_() % 100001) / 100000.0f; }

struct Screen {
    Memory memory;
    Report report;
    std::unique_ptr<Backend> backend = createD3D11Backend(true, 1);
    Gs gs{memory, *backend, report};
};
constexpr int kTexture = 8192, kDepthAt = 4480;  // in blocks

void start(Screen& s, int texture) {
    std::mt19937 noise(5);
    for (size_t i = 0; i < kVramSize; ++i) s.memory.data()[i] = static_cast<uint8_t>(noise());
    s.memory.touch(PageSet{}.set());
    s.gs.write(kPRMODECONT, 1);
    s.gs.write(kFRAME_1, 10ull << 16);                                       // 640 pixels, 32 bits
    s.gs.write(kZBUF_1, kDepthAt / 32 | 1ull << 24);                           // 24 bits
    s.gs.write(kSCISSOR_1, 639ull << 16 | 223ull << 48);
    s.gs.write(kXYOFFSET_1, (2048 - 320) * 16ull | (2048 - 112) * 16ull << 32);
    s.gs.write(kTEST_1, 1ull << 16 | 2ull << 17);                            // the nearest one stays
    s.gs.write(kTEX0_1, texture | 4ull << 14 | 8ull << 26 | 8ull << 30 | 1ull << 34);  // 256 x 256, 32 bits
    s.gs.write(kTEX1_1, 1 << 5 | 1 << 6);
    s.gs.write(kALPHA_1, 1 << 2 | 1 << 6);
    s.gs.write(kCOLCLAMP, 1);
}

struct Piece {
    MeshRun run;
    std::vector<MeshMatrix> matrices;
    std::vector<MeshVertex> vertices;
    MeshPiece all() const { return {run, matrices.data(), matrices.size(), vertices.data(), vertices.size()}; }
};
// `lamps`: 0 to 4, or 5 for suns; `most`: the largest texture coordinate.
void piece(Piece& made, int lamps, bool guarded, int most, uint32_t reflection) {
    auto& [run, matrices, vertices] = made;
    run = MeshRun{};
    const bool suns = lamps == 5;
    if (suns) lamps = 4;
    const float wide = between(250, 500), high = between(100, 250), turn = between(-0.5f, 0.5f);
    const float matrix[4][4] = {{wide, turn * high, 1e16f, turn}, {turn * 50, -high, 2e16f, 0.1f}, {turn * wide, 9, 1.5e17f, 1}, {between(-9000, 9000), between(-4000, 4000), between(-4e21f, 8e21f), between(60, 130)}};
    matrices.resize(1 + random_() % 4);
    for (MeshMatrix& one : matrices) {  // bones: near each other
        std::memcpy(one.column, matrix, sizeof matrix);
        if (&one != &matrices[0])
            for (auto& column : one.column) for (float& value : column) value *= between(0.9f, 1.1f);
    }
    run.light = suns ? kSuns : lamps ? kLamps : kDark, run.reflection = reflection, run.unfloored = random_() % 2;
    for (int i = 0; i < 2; ++i) run.reflect[0][i] = reflection == kSheen ? between(-1, 1) : between(-0.05f, 0.05f), run.reflect[0][i + 2] = between(-0.05f, 0.05f);
    for (float& value : run.reflect[1]) value = between(-0.05f, 0.05f);
    run.guarded = guarded, run.prim = 0x15C;
    for (int i = 0; i < 4; ++i) {
        run.ambient[i] = 8388608.0f + (i == 3 ? 128 : random_() % 90);
        run.leastLight[i] = i < lamps && random_() % 4 ? 0 : 1;
        if (i >= lamps) continue;
        const float reach = between(30, 150);
        run.reach[i] = reach * reach, run.falloff[i] = -1 / run.reach[i];
        run.lampX[i] = between(-60, 60), run.lampY[i] = between(-60, 60), run.lampZ[i] = between(-60, 60);
        for (int c = 0; c < 4; ++c) run.lampColor[i][c] = random_() % 5 ? between(0, 200) : between(-600, 0);
        if (!run.leastLight[i]) run.facing |= 0x80 >> i;
        if (run.lampColor[i][3] < 0) run.mayBeNegative = 1;
        if (suns) run.lampX[i] = between(-0.01f, 0.01f), run.lampY[i] = between(-0.01f, 0.01f), run.lampZ[i] = between(-1e-17f, 1e-17f);
    }
    vertices.resize(3 + random_() % 60);
    for (size_t i = 0; i < vertices.size(); ++i) {
        MeshVertex& v = vertices[i];
        for (int c = 0; c < 3; ++c) v.place[c] = static_cast<int16_t>(between(-60, 60) * 16), v.normal[c] = static_cast<int16_t>(between(-18000, 18000));
        v.u = 16 + random_() % (16 * (most - 2)), v.v = 16 + random_() % (16 * (most - 2)), v.run = i < 2 || (i > 2 && random_() % 5 == 0) ? kNoTriangle : 0, v.matrix = random_() % matrices.size();
    }
}

// What the texture is of: nothing that was drawn, the picture itself, or another surface (in a format of its own).
enum Of { kNothing, kPicture, kSurface };
int compare(const char* what, int texture, int most, Of of) {
    Screen card, processor;
    if (!card.backend->drawsMeshes()) return std::printf("no doubles\n"), 0;
    start(card, texture), start(processor, texture);
    for (int round = 0; round < 240; ++round) {
        if (of == kSurface && round % 8 < 2)  // the first of every eight goes to the texture
            for (Screen* s : {&card, &processor}) s->gs.write(kFRAME_1, (round % 8 ? 0 : texture / 32) | 10ull << 16);
        Piece made;
        piece(made, round % 6, round % 4 == 0, most, most == 256 ? round / 6 % 3 : 0);
        card.gs.mesh(made.all());
        const std::vector<uint8_t> packet = meshPacket(made.all());
        processor.gs.transfer(0, packet.data(), packet.size());
        if (round % 40 == 39) card.gs.flush(), processor.gs.flush();
    }
    card.gs.sync(), processor.gs.sync();
    int different = 0, drawn = 0;
    std::mt19937 noise(5);
    for (size_t i = 0; i < kVramSize; ++i) different += card.memory.data()[i] != processor.memory.data()[i], drawn += card.memory.data()[i] != static_cast<uint8_t>(noise());
    if (different || drawn < 80000) return std::printf("%s: %d bytes differ, %d drawn\n", what, different, drawn), 1;
    const uint64_t meshes = card.report.meshes, flattened = card.report.flattened;
    if (processor.report.meshes || (of == kNothing ? meshes != 240 || flattened : of == kPicture ? meshes == 240 : meshes != 210 || !flattened))
        return std::printf("%s: %d meshes, %d flattened\n", what, int(meshes), int(flattened)), 1;
    return 0;
}

// A wall that starts at the left and passes beside the camera, with two vertices behind it: the programs drop it, and only a picture wider than 21:9 shows
// what is in front. Halfway up, the wall goes from the pixel 120 to the right edge.
int wall() {
    for (const float across : {1.0f, 0.5625f, 0.375f}) {
        Screen s;
        start(s, kTexture);
        for (size_t i = 0; i < kVramSize; ++i) s.memory.data()[i] = i < kTexture * 256 ? 0 : 255;
        s.memory.touch(PageSet{}.set());
        s.gs.write(kTEST_1, 1 << 16 | 1 << 17);
        s.gs.narrowHud(across);
        Piece made{};
        made.matrices = {{{{300, 0, 0, 0}, {0, 100, 0, 0}, {0, 0, 0, 1}, {0, 0, 1e19f, 0}}}, {{{300, 0, 0, 0}, {0, 100, 0, 0}, {0, 0, 0, 1}, {0, 0, 1e19f, 0}}}};
        made.run.light = kDark, made.run.guarded = 1, made.run.prim = 0x15C;
        for (float& value : made.run.ambient) value = 8388608 + 128;
        for (int i = 0; i < 4; ++i) made.vertices.push_back({{int16_t(i < 2 ? -640 : 640), int16_t(i % 2 ? 2000 : -2000), int16_t(i < 2 ? 960 : -480)}, 64, {}, 64, i < 2 ? kNoTriangle : 0, uint32_t(i % 2)});
        s.gs.mesh(made.all());
        const std::vector<uint32_t> seen = s.gs.screenshot({PSMCT32, 0, 10, 0, 0, 640, 224}, 640, 480);
        int first = 640, holes = 0;
        for (int x = 639; x >= 0; --x) {
            if (seen[240 * 640 + x] & 0xFFFFFF) first = x;
            else holes += x > 125;
        }
        if (across > 0.5f ? first != 640 : first < 118 || first > 122 || holes) return std::printf("wall at %g: from %d, %d holes\n", across, first, holes), 1;
    }
    return 0;
}

int main() {
    return wall() | compare("apart", kTexture, 256, kNothing) | compare("the texture is what was drawn", 0, 256, kPicture) |
           compare("only the unused part of the texture is", kDepthAt - 512, 64, kNothing) | compare("the texture is another surface", kTexture, 256, kSurface);
}
"""

ARITHMETIC = r"""
#include <windows.h>
#include <d3d11_1.h>
#include <d3dcompiler.h>
#include <cstdio>
#include <random>
#include <string>
#include <vector>
#include "vu_ops.hpp"
const char* const kSource = R"hlsl(
@SHADER@
StructuredBuffer<float2> input : register(t0);
RWStructuredBuffer<uint4> output : register(u0);
[numthreads(64, 1, 1)] void main(uint3 id : SV_DispatchThreadID) {
    const float2 v = input[id.x];
    output[id.x] = uint4(asuint(add1(v.x, v.y)), asuint(mul1(v.x, v.y)), asuint(div1(v.x, v.y)), asuint(rsqrt1(asfloat(asuint(v.x) & 0x7FFFFFFF), asfloat(asuint(v.y) & 0x7FFFFFFF))));
}
)hlsl";
#define CHECK(x) if (FAILED(x)) return std::printf("line %d\n", __LINE__), 1
int main() {
    ID3D11Device* device;
    ID3D11DeviceContext* context;
    const D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_1;
    CHECK(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, &level, 1, D3D11_SDK_VERSION, &device, nullptr, &context));
    D3D11_FEATURE_DATA_D3D11_OPTIONS options{};
    device->CheckFeatureSupport(D3D11_FEATURE_D3D11_OPTIONS, &options, sizeof options);
    if (!options.ExtendedDoublesShaderInstructions) return 0;
    ID3DBlob *code = nullptr, *errors = nullptr;
    if (FAILED(D3DCompile(kSource, strlen(kSource), nullptr, nullptr, nullptr, "main", "cs_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &code, &errors)))
        return std::printf("%s", static_cast<const char*>(errors->GetBufferPointer())), 1;
    ID3D11ComputeShader* shader;
    CHECK(device->CreateComputeShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, &shader));

    constexpr UINT kCount = 1 << 20;
    std::mt19937 random(3);
    std::vector<uint32_t> numbers(2 * kCount);
    for (UINT i = 0; i < kCount; ++i) {  // exponents near each other, far apart, and equal numbers but for the last bits
        const uint32_t exponent = 60 + random() % 130, other = std::min(std::max<int>(exponent + static_cast<int>(random() % 161) - 80, 40), 200);
        numbers[2 * i] = (random() & 0x807FFFFF) | exponent << 23, numbers[2 * i + 1] = (random() & 0x807FFFFF) | other << 23;
        if (i % 4 == 0) numbers[2 * i] &= 0xFFFF0000;
        if (i % 7 == 0) numbers[2 * i + 1] = numbers[2 * i] ^ 0x80000000 ^ random() % 8;
    }
    const auto create = [&](UINT stride, UINT bind, D3D11_USAGE usage, UINT access, const void* data) {
        const D3D11_BUFFER_DESC description{kCount * stride, usage, bind, access, bind ? UINT(D3D11_RESOURCE_MISC_BUFFER_STRUCTURED) : 0u, bind ? stride : 0};
        const D3D11_SUBRESOURCE_DATA start{data, 0, 0};
        ID3D11Buffer* buffer = nullptr;
        device->CreateBuffer(&description, data ? &start : nullptr, &buffer);
        return buffer;
    };
    ID3D11Buffer* const in = create(8, D3D11_BIND_SHADER_RESOURCE, D3D11_USAGE_DEFAULT, 0, numbers.data());
    ID3D11Buffer* const out = create(16, D3D11_BIND_UNORDERED_ACCESS, D3D11_USAGE_DEFAULT, 0, nullptr);
    ID3D11Buffer* const back = create(16, 0, D3D11_USAGE_STAGING, D3D11_CPU_ACCESS_READ, nullptr);
    ID3D11ShaderResourceView* view;
    ID3D11UnorderedAccessView* target;
    CHECK(device->CreateShaderResourceView(in, nullptr, &view));
    CHECK(device->CreateUnorderedAccessView(out, nullptr, &target));
    context->CSSetShader(shader, nullptr, 0), context->CSSetShaderResources(0, 1, &view), context->CSSetUnorderedAccessViews(0, 1, &target, nullptr);
    context->Dispatch(kCount / 64, 1, 1), context->CopyResource(back, out);
    D3D11_MAPPED_SUBRESOURCE mapped;
    CHECK(context->Map(back, 0, D3D11_MAP_READ, 0, &mapped));
    const uint32_t* const card = static_cast<const uint32_t*>(mapped.pData);

    const vu::Rounding rounding;
    int wrong[4] = {};
    for (UINT i = 0; i < kCount; ++i) {
        const uint32_t a = numbers[2 * i], b = numbers[2 * i + 1];
        const uint32_t expected[4] = {vu::field<0>(vu::add<1>(vu::constant(a), vu::constant(b))), vu::field<0>(vu::mul<1>(vu::constant(a), vu::constant(b))), vu::divide(a, b),
                                      vu::inverseRoot(a & 0x7FFFFFFF, b & 0x7FFFFFFF)};
        for (int k = 0; k < 4; ++k) wrong[k] += (expected[k] >> 23 & 255) != 255 && expected[k] != card[4 * i + k] && (expected[k] << 1 || card[4 * i + k] << 1);  // +0 and -0 are the same; beyond the largest float of the PC the shader stops at it
    }
    if (wrong[0] | wrong[1] | wrong[2] | wrong[3]) return std::printf("add %d mul %d div %d rsqrt %d\n", wrong[0], wrong[1], wrong[2], wrong[3]), 1;
    return 0;
}
"""


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class MeshTest(unittest.TestCase):
    def run_program(self, text, names):
        with tempfile.TemporaryDirectory() as tmp:
            main, exe = Path(tmp) / "main.cpp", Path(tmp) / "t.exe"
            main.write_text(text, encoding="utf-8")
            graphics = ROOT / "port/graphics"
            subprocess.run([build_port.compiler(), "c++", "-target", "x86-windows-gnu", "-O1", "-w", "-msse4.1", "-mfpmath=sse", "-std=c++20", "-I", str(graphics), str(main),
                            *(str(graphics / f"{name}.cpp") for name in names), "-o", str(exe), *(f"-l{name}" for name in build_port.LIBRARIES)], check=True)
            result = subprocess.run([str(exe)], capture_output=True, text=True, encoding="utf-8", timeout=60)
        self.assertEqual((result.returncode, result.stdout), (0, ""))

    def test_the_card_draws_what_the_processor_would(self):
        self.run_program(MAIN, ("gs_core", "gs_memory", "gs_mesh", "d3d11_backend", "vu1_interp"))

    def test_the_arithmetic_of_the_shader_is_that_of_the_console(self):
        source = (ROOT / "port/graphics/d3d11_backend.cpp").read_text(encoding="utf-8")
        functions = source[source.index("uint cut("):source.index("Pixel meshMain(")]
        self.run_program(ARITHMETIC.replace("@SHADER@", functions), ("vu1_interp",))


if __name__ == "__main__":
    unittest.main()
