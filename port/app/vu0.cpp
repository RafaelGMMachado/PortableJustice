// A simulação da capa (FUN_00319dd0) usa a VU0: aqui ficam os registradores dela e as funções do jogo que só mexem neles.
// PROVISÓRIO: os microprogramas da capa são a tradução automática deles para C++ (tools/vu_translate.py), e não código escrito para o port.
// O microcódigo original, nos dados do jogo, só é lido com --check-vu. No console a capa roda em paralelo com o processador; aqui cada chamada termina na hora, o
// que dá o mesmo resultado porque o jogo alterna dois bancos de registradores e só lê o de uma chamada depois da seguinte começar.
#include "../../decomp/include/function_names.h"
#include <cstring>
#include <vector>

#include "console.hpp"
#include "vu.hpp"

namespace jlh::app {
namespace {

constexpr uint32_t kUpload = 0x003A3D20;  // lista de DMA com o microcódigo da capa
constexpr int kMemory = 4096;             // a VU0 tem 4 KB de dados

vu1::Registers g_registers;
alignas(16) uint8_t g_data[vu1::kDataBytes];
std::vector<vu1::MicroPair> g_micro;
VuProgram g_program{vu::kCape};

void loadProgram() {
    if (!VuProgram::checking || !g_micro.empty()) return;
    g_micro.assign(vu1::kMicroInstructions, {0x8000033C, 0x000002FF});
    const uint32_t* from = &at<uint32_t>(kUpload + 8);
    const uint32_t* const end = &at<uint32_t>(kUpload) + 4 * (1 + (word(kUpload) & 0xFFFF));
    while (from < end) {
        const uint32_t code = *from++, command = code >> 24 & 0x7F, count = (code >> 16 & 0xFF) ? code >> 16 & 0xFF : 256;
        if (!command) continue;
        if (command != 0x4A || (code & 0xFFFF) + count > 512 || from + 2 * count > end) fail("cape microcode: command %08x", code);
        std::memcpy(&g_micro[code & 0xFFFF], from, 8 * count);
        from += 2 * count;
    }
    g_program.load(g_micro);
}

uint32_t* reg(int n) { return g_registers.vf[n]; }
void set(int n, uint32_t x, uint32_t y, uint32_t z, uint32_t w) { reg(n)[0] = x, reg(n)[1] = y, reg(n)[2] = z, reg(n)[3] = w; }
void set(int n, float x, float y, float z, float w) {
    const float values[] = {x, y, z, w};
    std::memcpy(reg(n), values, 16);
}
void loadNext(int n, int index) { std::memcpy(reg(n), g_data + 16 * index % kMemory, 16); }

int32_t& pairBank() { return word(0x003F9E98); }

}  // namespace
}  // namespace jlh::app

using namespace jlh::app;

extern "C" {

void vu0_load(int n, const void* from) { std::memcpy(reg(n), from, 16); }
void vu0_store(int n, void* to) { std::memcpy(to, reg(n), 16); }
void vu0_start(int address) {
    loadProgram();
    g_program.run(g_registers, g_data, address / 8, [](void*, int) { fail("XGKICK na VU0"); }, nullptr);
}

// Dois vértices da malha, um de cada linha, com os campos intercalados como o microprograma pede.
void vu0_first(const void* first, const void* second) {
    uint32_t p[4], q[4];
    std::memcpy(p, first, 16), std::memcpy(q, second, 16);
    set(2, p[0], q[0], p[1], q[1]), set(3, p[1], q[1], p[1], q[1]), set(4, p[2], q[2], p[3], q[3]);
    set(9, q[0], p[0], q[0], p[0]), set(10, q[1], p[1], q[1], p[1]), set(11, q[2], p[2], q[2], p[2]);
}
void vu0_load3(const void* first, const void* second, int a, int b, int c) {
    uint32_t p[4], q[4];
    std::memcpy(p, first, 16), std::memcpy(q, second, 16);
    set(a, p[0], p[1], p[0], q[0]), set(b, p[0], q[0], p[1], q[1]), set(c, p[0], q[0], p[2], q[2]);
}
void vu0_store3(void* first, void* second, int a, int b, int c) {
    const uint32_t p[] = {reg(a)[0], reg(b)[0], reg(c)[0], reg(c)[0]}, q[] = {reg(a)[1], reg(b)[1], reg(c)[1], reg(c)[1]};
    std::memcpy(first, p, 16), std::memcpy(second, q, 16);
}

void FUN_0031a200() { loadProgram(); }
void FUN_0031a268() {}  // devolve à VU0 os programas da pose, que no port são C++ (port/game/pose_vu0.cpp)

void vu0_load_vector_and_matrix(const float* m, float a, float b, float c, float d) {
    set(27, a, c, b, d);
    for (int row = 0; row < 3; ++row) set(28 + row, m[3 * row], m[3 * row + 1], m[3 * row + 2], 0.0f);
    set(31, m[9], m[10], m[10], 0.0f);  // o original repete o Y no lugar do Z
}
void vu0_load_morph_pair(const uint8_t* a, const uint8_t* b) { vu0_load(1, a), vu0_load(2, b), vu0_load(3, a + 16), vu0_load(4, b + 16); }
void vu0_load_morph_pair_b(const uint8_t* a, const uint8_t* b) { vu0_load(5, a), vu0_load(6, b), vu0_load(7, a + 16), vu0_load(8, b + 16); }
void vu0_store_morph_pair(uint8_t* a, uint8_t* b) { vu0_store(1, a), vu0_store(2, b), vu0_store(3, a + 16), vu0_store(4, b + 16); }
void vu0_store_morph_pair_b(uint8_t* a, uint8_t* b) { vu0_store(5, a), vu0_store(6, b), vu0_store(7, a + 16), vu0_store(8, b + 16); }

void vu0_begin_strip(const float* m, const void* a, const void* b, const void* c) {
    set(25, m[0], m[1], m[2], 0.0f);
    pairBank() = 0;
    vu0_load(26, a), vu0_load(27, b), vu0_load(28, c), vu0_load(29, a), vu0_load(30, b), vu0_load(31, c);
}
void FUN_0039ef40(const void* a, const void* b, const void* c, const void* d, const void* e, const void* f) {
    const void* const from[] = {a, b, c, d, e, f};
    for (int i = 0; i < 6; ++i) vu0_load((pairBank() ? 7 : 1) + i, from[i]);
}
void vu0_run_strip_buffer() {
    vu0_start(pairBank() ? 0x6F0 : 0x520);
    pairBank() = !pairBank();
}
// Dois vértices prontos: posição em 0x00, normal (s16) em 0x1C e cor em 0x22.
void vu0_read_strip_vertices(uint8_t* a, uint8_t* b) {
    const int bank = pairBank() ? 7 : 1;
    vu0_store(bank + 2, a), vu0_store(bank + 3, b);
    for (int i = 0; i < 3; ++i) {
        std::memcpy(a + 0x1C + 2 * i, &reg(bank)[i], 2), std::memcpy(b + 0x1C + 2 * i, &reg(bank + 1)[i], 2);
        a[0x22 + i] = static_cast<uint8_t>(reg(bank + 4)[i]), b[0x22 + i] = static_cast<uint8_t>(reg(bank + 5)[i]);
    }
}

void FUN_0039ed68(uint32_t* end) {
    end[0] = end[1] = end[2] = 0;
    end[4] = end[5] = end[6] = 0;
}
void vu0_load_matrix(const float* m) {
    set(27, 0.5f, -0.5f, 1.5f, 1598029824.0f);
    for (int row = 0; row < 4; ++row) set(28 + row, m[3 * row], m[3 * row + 1], m[3 * row + 2], 0.0f);
    set(26, 1.0f, 1.0f, 1.0f, 1.0f);
}
void vu0_store_group_matrix(const uint8_t* m, int32_t to) {
    g_registers.vi[2] = to;
    vu0_load(1, m), vu0_load(2, m + 16), vu0_load(3, m + 32);
    vu0_start(0x8C8);
}
void vu0_start_strip(const void* a, const void* b, const void* c, const void* d, int32_t groups, int32_t results) {
    g_registers.vi[2] = results, g_registers.vi[15] = groups;
    vu0_load(1, a), vu0_load(2, b), vu0_load(3, c), vu0_load(4, d);
    vu0_start(0xA88);
}
// Entrega o resultado dos quatro vértices anteriores e começa os quatro seguintes.
void FUN_0031b000(const void* a, const void* b, const void* c, const void* d, int32_t results, void* out) {
    vu0_load(1, a), vu0_load(2, b), vu0_load(3, c), vu0_load(4, d);
    for (int i = 0; i < 16; ++i) loadNext(16 + i, results + i);
    std::memcpy(out, reg(16), 16 * 16);
    g_registers.vi[3] = results + 16, g_registers.vi[2] = results;
    vu0_start(0xA88);
}
// Põe na lista de cada grupo os vértices que o teste do grupo marcou com zero.
void FUN_0031b0a8(const uint32_t (*outside)[4], int32_t groups, void* (*rows)[0x110], int32_t* counts, void* a, void* b, void* c, void* d) {
    void* const vertices[] = {a, b, c, d};
    for (int g = 0; g < groups || !g; ++g)
        for (int i = 0; i < 4; ++i) {
            rows[g][counts[g]] = outside[g][i] ? nullptr : vertices[i];
            counts[g] += !outside[g][i];
        }
}
void FUN_0031b278(int32_t group) {
    for (int i = 0; i < 5; ++i) loadNext(9 + i, 9 * group + i);
    g_registers.vi[1] = 9 * group + 5;
    set(31, 1.0f, 1.0f, 1.0f, 1.0f), set(30, 0.5f, 0.5f, 0.5f, 0.5f);
}
// Entrega quatro vértices calculados e começa outros quatro: na VU0 eles ficam deitados, um campo por registrador.
void FUN_0031b2e0(uint8_t* const* next, uint8_t* const* ready) {
    uint32_t done[2][4][4];
    for (int half = 0; half < 2; ++half)
        for (int vertex = 0; vertex < 4; ++vertex)
            for (int field = 0; field < 4; ++field) done[half][vertex][field] = field < 3 ? reg(1 + 4 * half + field)[vertex] : 0;
    for (int i = 0; i < 4; ++i) vu0_load(1 + i, next[i]), vu0_load(5 + i, next[i] + 16);
    vu0_start(0xBE8);
    for (int i = 0; i < 4; ++i) std::memcpy(ready[i], done[0][i], 16);
    for (int i = 0; i < 4; ++i) std::memcpy(ready[i] + 16, done[1][i], 16);
}
}
