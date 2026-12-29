"""What is between the GS core and the graphics card changes nothing: the thread that makes the calls (queued_backend.cpp) and the pixel shaders with the state
already decided (d3d11_backend.cpp)."""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
GRAPHICS = ROOT / "port/graphics"
sys.path.insert(0, str(ROOT / "tools"))
import build_port  # noqa: E402

QUEUE = r"""
#include "gs_memory.hpp"
#include "gs_mesh.hpp"
#include "queued_backend.hpp"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
#include <stdexcept>
#include <thread>
using namespace jlh::gs;

constexpr int kSlow = 777;

// Notes each call and everything that it is given. Its ids are never used twice, unlike those of the queue.
struct Notes final : Backend {
    uint64_t& sum;
    std::atomic<int>& shown;
    std::map<int, int> targets, textures;  // -> when it was made
    std::map<int, std::pair<int, int>> sizes;
    int next = 100, made = 0, failAt = -1, calls = 0;
    Notes(uint64_t& s, std::atomic<int>& p) : sum(s), shown(p) {}
    void add(const void* data, size_t size) {
        for (size_t i = 0; i < size; ++i) sum = (sum ^ static_cast<const uint8_t*>(data)[i]) * 0x100000001B3ull;
    }
    template <class... T> void note(T... v) {
        if (++calls == failAt) throw std::runtime_error("de propósito");
        (add(&v, sizeof v), ...);
    }
    int target(int id) { return id < 0 ? id : targets.at(id); }
    int texture(const TextureRef& t) { return t.id < 0 ? t.id : textures.at(t.id); }
    int newTexture() { textures[++next] = ++made; return next; }
    int createTarget(int w, int h, const uint32_t* p) override { if (w == kSlow) std::this_thread::sleep_for(std::chrono::milliseconds(300)); note(1, w, h), add(p, size_t(w) * h * 4), targets[++next] = ++made, sizes[next] = {w, h}; return next; }
    void destroyTarget(int id) override { note(2, target(id)), targets.erase(id); }
    void readTarget(int id, int x0, int y0, int x1, int y1, uint32_t* out) override { note(3, target(id), x0, y0, x1, y1), *out = static_cast<uint32_t>(sum); }
    int createTexture(int w, int h, const uint32_t* p) override { note(4, w, h), add(p, size_t(w) * h * 4); return newTexture(); }
    void destroyTexture(int id) override { note(5, textures.at(id)), textures.erase(id); }
    int textureFromTarget(int id, int x, int y, int w, int h, const Alpha& a) override { note(6, target(id), x, y, w, h, a.low, a.high, a.keep); return newTexture(); }
    void copyTarget(int f, int x, int y, int t, int tx, int ty, int w, int h) override { note(7, target(f), x, y, target(t), tx, ty, w, h); }
    void patchTarget(int id, const uint32_t* p, const uint32_t* m) override {
        note(8, target(id));
        const size_t size = size_t(sizes[id].first) * sizes[id].second * 4;
        add(p, size), add(m, size);
    }
    int mendedTexture(int w, int h, const uint32_t* p, const std::vector<MendSource>& s, const Texels& t) override {
        note(9, w, h, t.bits), add(p, size_t(w) * h * 4);
        if (t.palette) add(t.palette, size_t(4) << t.bits);
        for (const MendSource& one : s) note(target(one.target), one.is16), add(one.mends.data(), one.mends.size() * sizeof(Mend));
        return newTexture();
    }
    void present(void* window, int id, int w, int h, Fit fit) override { std::this_thread::sleep_for(std::chrono::milliseconds(2)), note(10, window, target(id), w, h, fit.aspect), ++shown; }
    std::vector<uint32_t> screenshot(int id, int w, int h, int, int, Fit) override { note(11, target(id), w, h); return {static_cast<uint32_t>(sum)}; }
    void setSync(Sync sync) override { note(12, sync); }
    void setSharpness(float s) override { note(13, s); }
    int scale() const override { return 4; }
    void setFullColor(bool on) override { note(14, on); }
    void keep(int f, int b, int t, const uint32_t (&tone)[3], uint32_t a) override { note(15, target(f), target(b), target(t), tone[0], tone[1], tone[2], a); }
    std::vector<uint32_t> picture(int id, int w, int h) override { note(16, target(id), w, h); return {static_cast<uint32_t>(sum)}; }
    void draw(const PixelState& s, int c, int d, const TextureRef& t, const GpuVertex* v, size_t n, const uint32_t* i, size_t m) override {
        note(17, s, target(c), target(d), texture(t), t.originX, t.originY, n, m), add(v, n * sizeof *v), add(i, m * sizeof *i);
    }
    bool drawsMeshes() override { return true; }  // asked only once through the queue
    void drawMesh(const PixelState& s, int c, int d, const TextureRef& t, const MeshVertex* v, size_t n, const MeshRun* r, size_t rn, const MeshMatrix* x, size_t xn, const uint32_t* i, size_t m) override {
        note(19, s, target(c), target(d), texture(t), t.originX, n, rn, xn, m), add(v, n * sizeof *v), add(r, rn * sizeof *r), add(x, xn * sizeof *x), add(i, m * sizeof *i);
    }
};

// The same calls for any backend; what it answers counts too. The memory of each call is written over right after it.
uint64_t play(Backend& b, unsigned seed, size_t& bytes, const std::atomic<int>& shown, int& late) {
    std::mt19937 random(seed);
    const auto below = [&](int n) { return static_cast<int>(random() % n); };
    std::vector<uint32_t> data(1 << 21);
    for (uint32_t& v : data) v = random();
    uint64_t answers = 0;
    int presents = 0;
    std::vector<std::pair<int, std::pair<int, int>>> targets;
    std::vector<int> textures;
    const auto some = [&](size_t count) { bytes += count * 4, data[below(1 << 20)] = random(); return data.data() + below(static_cast<int>(data.size() - count)); };
    const auto target = [&] { return targets[below(static_cast<int>(targets.size()))].first; };
    const auto texture = [&] { return TextureRef{textures.empty() || !below(4) ? -1 : textures[below(static_cast<int>(textures.size()))], below(9), below(9)}; };
    PixelState state{};
    for (int step = 0; step < 6000; ++step) {
        const int w = 1 + below(200), h = 1 + below(200), kind = targets.size() < 3 ? 0 : below(40);
        reinterpret_cast<uint32_t*>(&state)[below(sizeof state / 4)] = random();
        if (kind == 0 && targets.size() < 9) targets.push_back({b.createTarget(w, h, some(w * h)), {w, h}});
        else if (kind == 1 && targets.size() > 3) b.destroyTarget(targets.back().first), targets.pop_back();
        else if (kind < 8) textures.push_back(b.createTexture(w, h, some(w * h)));
        else if (kind < 14) {
            const bool wide = below(2);
            const Backend::Blocks where{wide ? PSMT8 : PSMT4, below(40), below(40), 41 + below(300), 41 + below(300)};
            const size_t words = Memory::blockCount(where.psm, where.x0, where.y0, where.x1, where.y1) * 64;
            textures.push_back(b.createTexture(where, reinterpret_cast<const uint8_t*>(some(words)), some(256)));
        }
        else if (kind < 20) { if (textures.size() > 5) { const int at = below(static_cast<int>(textures.size())); b.destroyTexture(textures[at]), textures.erase(textures.begin() + at); } }
        else if (kind == 20) b.draw(state, target(), -1, {b.textureFromTarget(target(), below(9), below(9), 64, 64 << below(2), {below(2) != 0, false, true, random(), random()}), 0, 0}, nullptr, 0, nullptr, 0);
        else if (kind == 21) b.copyTarget(target(), 1, 2, target(), 3, 4, w, h);
        else if (kind == 22) { const auto& t = targets[below(static_cast<int>(targets.size()))]; const size_t n = size_t(t.second.first) * t.second.second; b.patchTarget(t.first, some(n), some(n)); }
        else if (kind == 23) {
            std::vector<Backend::MendSource> from{{target(), below(2) != 0, {{random(), random(), random()}, {1, 2, 3}}}, {target(), false, {{random(), 5, 6}}}};
            b.draw(state, target(), target(), {b.mendedTexture(w, h, some(w * h), from, {below(2) ? 8u : 4u, below(3) ? some(256) : nullptr, {}}), 0, 0}, nullptr, 0, nullptr, 0);
        }
        else if (kind == 24 && !below(4)) { b.present(&data, target(), w, h, 1.5), ++presents; late = std::max(late, presents - shown.load()); }
        else if (kind == 25) b.setSync(static_cast<Sync>(below(3))), b.setSharpness(static_cast<float>(below(100))), b.setFullColor(below(2));
        else if (kind == 26) { const uint32_t tone[3] = {random(), random(), random()}; b.keep(target(), target(), target(), tone, random()); }
        else if (kind == 27 && !below(8)) { uint32_t out = 0; b.readTarget(target(), 1, 2, 3, 4, &out), answers = answers * 31 + out; }
        else if (kind == 28 && !below(8)) answers = answers * 31 + b.picture(target(), w, h)[0] + b.screenshot(target(), w, h, 1, 1, 1)[0];
        else if (kind == 29) answers += b.drawsMeshes();
        else if (kind < 35) b.draw(state, target(), below(2) ? target() : -1, texture(), reinterpret_cast<const GpuVertex*>(some(9 * w)), w, some(3 * h), 3 * h);
        else b.drawMesh(state, target(), target(), texture(), reinterpret_cast<const MeshVertex*>(some(sizeof(MeshVertex) / 4 * w)), w, reinterpret_cast<const MeshRun*>(some(sizeof(MeshRun) / 4 * 3)), 3,
                        reinterpret_cast<const MeshMatrix*>(some(sizeof(MeshMatrix) / 4 * h)), h, some(3 * w), 3 * w);
    }
    // The card stands still while more than the ring holds arrives.
    b.createTarget(kSlow, 1, some(kSlow));
    for (int i = 0; i < 400; ++i) data[below(1 << 21)] = random(), b.createTexture(200, 200, some(200 * 200));
    answers = answers * 31 + b.picture(target(), 1, 1)[0];
    return answers;
}

int main() {
    for (unsigned seed = 1; seed <= 4; ++seed) {
        uint64_t sums[2] = {}, answers[2] = {};
        size_t bytes = 0;
        for (int way = 0; way < 2; ++way) {
            std::atomic<int> shown{0};
            int late = 0;
            std::unique_ptr<Backend> b = std::make_unique<Notes>(sums[way], shown);
            if (way) b = queued(std::move(b));
            bytes = 0, answers[way] = play(*b, seed, bytes, shown, late);
            if (late > 1 || (way && !late)) return std::printf("%d imagens esperando\n", late), 1;
        }
        if (bytes < 80u << 20) return std::printf("só %zu bytes: o anel não deu a volta\n", bytes), 1;
        if (sums[0] != sums[1] || answers[0] != answers[1]) return std::printf("semente %u: outras chamadas\n", seed), 1;
    }
    // What fails there arrives here, and closing still works.
    uint64_t sum = 0;
    std::atomic<int> shown{0};
    auto notes = std::make_unique<Notes>(sum, shown);
    notes->failAt = 500;
    const auto b = queued(std::move(notes));
    size_t bytes = 0;
    int late = 0;
    try {
        play(*b, 1, bytes, shown, late);
    } catch (const std::runtime_error& error) {
        return std::strcmp(error.what(), "de propósito") != 0;
    }
    return std::printf("o erro sumiu\n"), 1;
}
"""

TEXTURES = r"""
#include "gs_core.hpp"
#include "gs_memory.hpp"
#include "gs_mesh.hpp"
#include <algorithm>
#include <cstdio>
#include <map>
#include <memory>
#include <random>
using namespace jlh::gs;

struct Pictures final : Backend {  // keeps the textures and says which one was drawn
    struct Image { int width; std::vector<uint32_t> pixels; };
    std::map<int, Image> images;
    TextureRef drawn;
    int next = 0, draws = 0;
    std::map<int, std::pair<int, int>> sizes;
    int createTarget(int w, int h, const uint32_t*) override { sizes[++next] = {w, h}; return next; }
    void destroyTarget(int) override {}
    void readTarget(int, int x0, int y0, int x1, int y1, uint32_t* out) override { std::fill_n(out, size_t(x1 - x0) * (y1 - y0), 0u); }
    int createTexture(int w, int h, const uint32_t* p) override { images[++next] = {w, {p, p + size_t(w) * h}}; return next; }
    void destroyTexture(int id) override { images.erase(id); }
    int textureFromTarget(int, int, int, int, int, const Alpha&) override { return -1; }
    void copyTarget(int, int, int, int, int, int, int, int) override {}
    void patchTarget(int, const uint32_t*, const uint32_t*) override {}
    int mendedTexture(int, int, const uint32_t*, const std::vector<MendSource>&, const Texels&) override { return -1; }
    void present(void*, int, int, int, Fit) override {}
    std::vector<uint32_t> screenshot(int, int, int, int, int, Fit) override { return {}; }
    void setSync(Sync) override {}
    void setSharpness(float) override {}
    int scale() const override { return 1; }
    void setFullColor(bool) override {}
    void keep(int, int, int, const uint32_t (&)[3], uint32_t) override {}
    std::vector<uint32_t> picture(int, int, int) override { return {}; }
    void draw(const PixelState&, int, int, const TextureRef& t, const GpuVertex*, size_t, const uint32_t*, size_t) override { drawn = t, ++draws; }
};

int main() {
    std::mt19937 random(9);
    const auto below = [&](int n) { return static_cast<int>(random() % n); };
    auto memory = std::make_unique<Memory>();
    Report report;
    Pictures card;
    Gs gs(*memory, card, report);
    for (const auto& [reg, value] : {std::pair<int, uint64_t>{kFRAME_1, 2 << 16}, {kZBUF_1, 1ull << 32}, {kSCISSOR_1, 127ull << 16 | 63ull << 48}, {kXYOFFSET_1, 0}, {kTEST_1, 0x30000}, {kCOLCLAMP, 1}, {kPRMODECONT, 1}, {kTEX1_1, 0}, {kCLAMP_1, 0}})
        gs.write(reg, value);
    constexpr int kTextures = 6, kWidth = 128, kHeight = 160;
    struct Texture { uint32_t psm; std::vector<uint8_t> texels; } all[kTextures];
    for (int i = 0; i < kTextures; ++i) {
        all[i] = {i % 3 ? PSMT8 : PSMT4, std::vector<uint8_t>(kWidth * kHeight)};
        for (uint8_t& v : all[i].texels) v = static_cast<uint8_t>(random() >> 7) & (i % 3 ? 255 : 15);
        // Two with the same corner.
        if (i == 5) for (int y = 0; y < 64; ++y) std::copy_n(&all[4].texels[y * kWidth], kWidth, &all[5].texels[y * kWidth]);
    }
    std::vector<uint32_t> palettes[3];
    for (auto& palette : palettes) for (int i = 0; i < 256; ++i) palette.push_back(random());
    int pieces = 0;
    uint32_t places[kTextures];
    for (int frame = 0; frame < 60; ++frame) {
        gs.sync();
        // Everything changes place, among things that are not the same as before.
        for (uint32_t i = 32 * 8192; i < kVramSize; ++i) memory->data()[i] = static_cast<uint8_t>(random());
        // Or, now and then, two textures take each other's place, which is the same as before.
        const bool swap = frame % 4 == 3;
        if (swap) std::swap(all[1].texels, all[2].texels);
        for (int i = 0; i < kTextures; ++i) {
            if (!swap) places[i] = 32 * (64 + 40 * i + below(20)) + below(32);
            for (int y = 0; y < kHeight; ++y) for (int x = 0; x < kWidth; ++x) memory->write(all[i].psm, places[i], 2, x, y, all[i].texels[y * kWidth + x]);
        }
        for (int p = 0; p < 3; ++p) for (int i = 0; i < 256; ++i) memory->write(PSMCT32, 32 * (400 + p), 1, i & 15, i >> 4, palettes[p][i]);
        memory->touch(PageSet{}.set());
        for (int piece = 0; piece < 18; ++piece, ++pieces) {
            const int which = below(kTextures), p = below(4) ? which % 3 : below(3);
            const uint32_t psm = all[which].psm, cbp = 32 * (400 + p);
            // One texel away from the edges, like the game: the filter reaches the next one.
            const int u0 = 1 + below(100), v0 = 1 + below(130), u1 = u0 + 1 + below(kWidth - 1 - u0), v1 = v0 + 1 + below(std::min(60, kHeight - 1 - v0));
            gs.write(kTEX0_1, places[which] | 2ull << 14 | uint64_t(psm) << 20 | 8ull << 26 | 9ull << 30 | 1ull << 34 | 1ull << 35 | uint64_t(cbp) << 37 | 1ull << 61);
            gs.write(kPRIM, 6 | 1 << 4 | 1 << 8);
            gs.write(kRGBAQ, 0x80808080);
            gs.write(kUV, u0 * 16 | uint64_t(v0 * 16) << 16), gs.write(kXYZ2, 0);
            gs.write(kUV, u1 * 16 | uint64_t(v1 * 16) << 16), gs.write(kXYZ2, (u1 - u0) * 16 | uint64_t((v1 - v0) * 16) << 16);
            const int before = card.draws;
            gs.sync(Region{PSMCT32, 0, 2, 0, 0, 8, 8});
            if (card.draws != before + 1) return std::printf("%d desenhos\n", card.draws - before), 1;
            Clut clut;
            clut.load(*memory, cbp, PSMCT32, 0, psm == PSMT8 ? 256 : 16);
            const auto& image = card.images.at(card.drawn.id);
            const int height = static_cast<int>(image.pixels.size()) / image.width;
            for (int v = v0; v < v1; ++v)
                for (int u = u0; u < u1; ++u) {
                    const int x = u - card.drawn.originX, y = v - card.drawn.originY;
                    if (x < 0 || y < 0 || x >= image.width || y >= height || image.pixels[y * image.width + x] != clut.entry32(0, all[which].texels[v * kWidth + u]))
                        return std::printf("quadro %d, textura %d, texel %d %d\n", frame, which, u, v), 1;
                }
        }
    }
    std::printf("%d pedaços, %d texturas lidas, %d inteiras\n", pieces, (int)report.texturesDecoded, (int)report.wholeTextures);
    return report.wholeTextures > 300 && report.texturesDecoded < 200 ? 0 : 2;
}
"""

SHADERS = r"""
#include "d3d11_backend.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
using namespace jlh::gs;
int main(int, char** arguments) {
    const int scale = std::atoi(arguments[1]);
    std::mt19937 random(static_cast<unsigned>(std::atoi(arguments[2])));
    const auto below = [&](int n) { return static_cast<int>(random() % n); };
    std::atomic<uint64_t> used[3] = {};
    std::unique_ptr<Backend> b[3];
    const Fixed ways[3] = {Fixed::never, Fixed::always, Fixed::ready};
    constexpr int kSide = 64;
    std::vector<uint32_t> start(kSide * kSide), deep(kSide * kSide), image(32 * 32);
    for (uint32_t& v : start) v = random();
    for (uint32_t& v : deep) v = random() & 0xFFFFFF;
    for (uint32_t& v : image) v = random();
    int colors[3], depths[3], textures[3];
    for (int i = 0; i < 3; ++i) {
        b[i] = createD3D11Backend(true, scale, ways[i], &used[i]);
        colors[i] = b[i]->createTarget(kSide, kSide, start.data()), depths[i] = b[i]->createTarget(kSide, kSide, deep.data());
        textures[i] = b[i]->createTexture(32, 32, image.data());
    }
    int changed = 0, draws = 0;
    std::vector<uint32_t> last = start;
    for (int round = 0; round < 90; ++round) {
        PixelState s{};
        // Every flag but the ones of the 16-bit targets, half of the times each.
        s.flags = random() & 0x3FFFF & ~(kSkipEven | kSkipOdd | kTarget16) | (below(8) ? kTextured | kColorClamp : 0) | (below(6) ? 0 : kSkipEven << below(2));
        if (!below(5)) s.flags = s.flags & ~kTarget24 | kTarget16 | kDither, b[0]->setFullColor(round & 1), b[1]->setFullColor(round & 1), b[2]->setFullColor(round & 1);
        if (!below(6)) s.flags |= kCoverage;
        s.frameMask = below(3) ? 0 : random(), s.alphaFunction = below(8), s.alphaReference = below(256), s.alphaFail = below(4), s.depthFunction = 1 + below(3);
        s.blendA = below(3), s.blendB = below(3), s.blendC = below(3), s.blendD = below(3), s.blendFix = below(256), s.textureFunction = below(4);
        s.wrapU = below(4), s.wrapV = below(4), s.minU = below(8), s.maxU = 8 + below(24), s.minV = below(8), s.maxV = 8 + below(24);
        s.textureWidth = s.textureHeight = 32, s.depthMax = 0xFFFFFF;
        s.scissor[2] = s.scissor[3] = kSide;
        for (int32_t& d : s.dither) d = below(8) - 4;
        GpuVertex v[12];
        uint32_t index[12];
        for (int i = 0; i < 12; ++i) {
            index[i] = i;
            v[i] = {below(kSide * 16) / 16.0f + 0.5f, below(kSide * 16) / 16.0f + 0.5f, static_cast<float>(below(1 << 24)), 0, {}, below(31 * 16) / 16.0f, below(31 * 16) / 16.0f, s.flags & kTexelCoords ? 1.0f : 1.0f + below(16) / 16.0f};
            v[i].flatZ = static_cast<uint32_t>(v[i].z);
            if (i / 3 == 3) v[i].z = -1, v[i].flatZ = v[9].flatZ;
            for (uint16_t& c : v[i].color) c = static_cast<uint16_t>(below(256) << 8);
        }
        std::vector<uint32_t> out[3][2];
        for (int i = 0; i < 3; ++i) {
            // A piece of an enlarged target too: it has its own number of texels.
            const TextureRef image = round % 3 ? TextureRef{textures[i], 0, 0} : TextureRef{b[i]->textureFromTarget(colors[i], 8, 8, 32, 32, {true, false, false, 0, 0}), 0, 0};
            b[i]->draw(s, colors[i], depths[i], image, v, 12, index, 12);
            out[i][0] = b[i]->picture(colors[i], kSide, kSide), out[i][1] = b[i]->picture(depths[i], kSide, kSide);
        }
        ++draws, changed += out[0][0] != last, last = out[0][0];
        for (int i = 1; i < 3; ++i)
            for (int k = 0; k < 2; ++k)
                if (out[i][k] != out[0][k]) return std::printf("rodada %d, estado %x: %s diferente\n", round, s.flags, k ? "profundidade" : "cor"), 1;
    }
    std::printf("%d desenhos, %d mudaram a imagem, %d/%d/%d com shader próprio\n", draws, changed, (int)used[0], (int)used[1], (int)used[2]);
    return used[0] == 0 && used[1] == static_cast<uint64_t>(draws) && changed > draws / 3 ? 0 : 2;
}
"""


@unittest.skipUnless(build_port.compiler(), "sem compilador (zig) no PATH")
class CardTest(unittest.TestCase):
    def build(self, tmp, source, files):
        (Path(tmp) / "main.cpp").write_text(source, encoding="utf-8")
        exe = Path(tmp) / "test.exe"
        command = [build_port.compiler(), "c++", "-target", "x86-windows-gnu", "-std=c++20", "-O1", "-w", "-I", str(GRAPHICS), str(Path(tmp) / "main.cpp"),
                   *(str(GRAPHICS / f"{name}.cpp") for name in files), *(f"-l{name}" for name in build_port.LIBRARIES), "-o", str(exe)]
        built = subprocess.run(command, capture_output=True, text=True, errors="replace")
        self.assertEqual(built.returncode, 0, built.stderr[-3000:])
        return str(exe)

    def test_the_queue_makes_the_same_calls(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = self.build(tmp, QUEUE, ("queued_backend", "gs_core", "gs_memory", "gs_mesh", "vu1_interp"))
            result = subprocess.run([exe], capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=60)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_textures_that_move_are_read_once(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = self.build(tmp, TEXTURES, ("gs_core", "gs_memory", "gs_mesh", "vu1_interp"))
            result = subprocess.run([exe], capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=60)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_the_shader_of_a_state_draws_the_same(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = self.build(tmp, SHADERS, ("d3d11_backend", "gs_core", "gs_memory", "gs_mesh", "vu1_interp"))
            running = [subprocess.Popen([exe, scale, seed], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding="utf-8", errors="replace")
                       for scale, seed in (("1", "3"), ("2", "5"), ("4", "8"))]
            for one in running:
                output = one.communicate(timeout=100)[0]
                self.assertEqual(one.returncode, 0, output)


if __name__ == "__main__":
    unittest.main()
