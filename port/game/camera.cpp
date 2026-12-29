#include "camera.hpp"

#include <cstdio>
#include <string>
#include <vector>

#include "case_io.hpp"

using namespace jlh::game;

extern "C" {
void FUN_0010a8f8(void*) { g_log += " camera-livre"; }
void FUN_0015f3a0(int32_t index) { g_log += " texto" + std::to_string(index); }
void FUN_001b0ac8(int32_t x, int32_t y, int32_t width, int32_t height, int32_t layer, uint32_t colour) {
    g_log += " escuro" + std::to_string(x) + "," + std::to_string(y) + "," + std::to_string(width) + "," +
             std::to_string(height) + "," + std::to_string(layer) + "," + std::to_string(colour);
}
// scePadSetActDirect: os dois bytes dos motores.
int32_t FUN_0034b2f0(int32_t port, int32_t slot, const uint8_t* data) {
    g_log += " motor" + std::to_string(port) + ":" + std::to_string(slot) + "," + std::to_string(data[0]) + "," +
             std::to_string(data[1]);
    return 1;
}
}

namespace jlh::game {

alignas(16) uint8_t g_camera[kCameraSize];

namespace {

struct Point {
    float x, y;
    uint8_t pad[0x38];
};
struct Path {
    char* name;
    int32_t count, closed;
    uint8_t padC[8];
    Point* points;
};
static_assert(sizeof(Point) == 0x40 && sizeof(Path) == 0x18);
std::vector<Path> g_paths;
std::vector<std::vector<Point>> g_points;
std::vector<std::string> g_names;

struct Block {
    const char* name;
    void* data;
    size_t size;
};
#define BLOCK(global) {#global, &global, sizeof global}
const Block g_blocks[] = {
    BLOCK(D_003F6DF8), BLOCK(D_003F6DFC), BLOCK(D_003F6ECC), BLOCK(D_003F6ED0), BLOCK(D_003F6ED8),
    BLOCK(D_003F6F04), BLOCK(D_003F7278), BLOCK(D_003F72B4), BLOCK(D_003F72D0), BLOCK(D_003F7368),
    BLOCK(D_003F736C), BLOCK(D_003F7370), BLOCK(D_003F7850), BLOCK(D_003F786C), BLOCK(D_003F7870),
    BLOCK(D_003F7874), BLOCK(D_003F78BF), BLOCK(D_003F78C8), BLOCK(D_003F78C9), BLOCK(D_003F798C),
    BLOCK(D_003F7D52), BLOCK(D_003F7E90), BLOCK(D_003F7F30), BLOCK(D_003F8540), BLOCK(D_003F8594),
    BLOCK(D_003F9EB0), BLOCK(D_003FA97C), BLOCK(D_003FAA60), BLOCK(D_003FAB24), BLOCK(D_003FABAC),
    BLOCK(D_003FABCC), BLOCK(D_003FABE0), BLOCK(D_003FABE8), BLOCK(D_003FABF0), BLOCK(D_003FABF4),
    BLOCK(D_003FAC00), BLOCK(D_003FAC04), BLOCK(D_003FAC08), BLOCK(D_003FAC34), BLOCK(D_003FAC48),
    BLOCK(D_003FAC4C), BLOCK(D_003FAD08), BLOCK(D_003FAE29), BLOCK(D_003FB194), BLOCK(D_003FB1C8),
    BLOCK(D_003FBF60), BLOCK(D_00575A38), BLOCK(D_00575A78), BLOCK(D_005ECA28), BLOCK(D_005ECA50),
    BLOCK(D_006BC800), BLOCK(D_006BC830), BLOCK(D_006BC870), BLOCK(D_006BC8B0), BLOCK(D_006BC8F0),
    BLOCK(D_006BEF60), BLOCK(D_006BEFC0), BLOCK(D_006BF008), BLOCK(D_006BF068), BLOCK(D_006C1DC8),
    BLOCK(D_006C1DE0), BLOCK(D_006C2D60), BLOCK(D_006D1140),
};
#undef BLOCK

std::string next_word() {
    static char word[8192];
    if (!g_ok || std::scanf("%8191s", word) != 1) {
        g_ok = false;
        return {};
    }
    return word;
}
void read_hex(void* data, size_t size) {
    const std::string text = next_word();
    if (text.size() != size * 2) {
        g_ok = false;
        return;
    }
    const auto digit = [](char c) { return c <= '9' ? c - '0' : c - 'a' + 10; };
    for (size_t i = 0; i < size; ++i)
        static_cast<uint8_t*>(data)[i] = static_cast<uint8_t>(digit(text[2 * i]) << 4 | digit(text[2 * i + 1]));
}
void print_block(const char* name, const void* data, size_t size) {
    std::printf("%s ", name);
    for (size_t i = 0; i < size; ++i) std::printf("%02x", static_cast<const uint8_t*>(data)[i]);
    std::printf("\n");
}

}  // namespace

void convert_actors(void (*convert)(void*)) {
    convert(g_camera + kCameraActor);
    for (Player& player : D_006C2D60) convert(&player.actor);
}

void read_camera() {
    for (const Block& block : g_blocks) {
        if (next_word() != block.name) g_ok = false;
        read_hex(block.data, block.size);
    }
    read_hex(g_camera, sizeof g_camera);
    D_003FABF8 = reinterpret_cast<Camera*>(g_camera);
}

void read_paths() {
    const int32_t paths = next(0, 64);
    g_paths.assign(paths, Path{});
    g_points.assign(paths, {});
    g_names.assign(paths, {});
    for (int i = 0; g_ok && i < paths; ++i) {
        g_names[i] = next_word();
        const int32_t count = next(1, 4096), closed = next(0, 1);
        g_points[i].assign(count, Point{});
        for (Point& point : g_points[i]) {
            point.x = next_float();
            point.y = next_float();
        }
        g_paths[i] = {g_names[i].data(), count, closed, {}, g_points[i].data()};
        D_00575530[i] = &g_paths[i];
    }
}

void print_camera() {
    for (const Block& block : g_blocks) print_block(block.name, block.data, block.size);
    print_block("camera", g_camera, sizeof g_camera);
}

void print_block_sizes() {
    for (const Block& block : g_blocks) std::printf("%s %zu\n", block.name, block.size);
}

}  // namespace jlh::game
