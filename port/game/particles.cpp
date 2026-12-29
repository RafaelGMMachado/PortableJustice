// Partículas: a emissão pelos objetos do cenário (FUN_001bd8e0), pelo respingo da água (FUN_0018b7e0) e a tarefa
// "updateParticles" (FUN_0018bf70) são o C de decomp/src. Aqui ficam só a leitura do caso e a impressão do estado.
//
// O desenho delas está em particle_draw.cpp.
#include "particles.hpp"

#include <array>
#include <cstring>
#include <vector>

#include "case_io.hpp"
#include "globals.hpp"

namespace jlh::game {
namespace {

// Os emissores levam um número: os 16 da fase, os dois do respingo e, depois deles, os de outros sistemas.
constexpr int kMapEmitters = 16, kFixedEmitters = kMapEmitters + 2;
struct Source {  // dados de um emissor do mapa; vários objetos podem dividir um
    alignas(4) uint8_t data[0x40];
};
struct SourceUser {
    int32_t object, source;
    uint32_t original;
};
std::vector<Emitter> g_other_emitters;
std::vector<Source> g_sources;
std::vector<SourceUser> g_users;
std::vector<int32_t> g_trails;  // rastros ativos no começo do caso

Emitter* emitter_at(int32_t number) {
    if (number < 0) return nullptr;
    if (number < kMapEmitters) return reinterpret_cast<Emitter*>(D_006BC958[number]);
    if (number == kMapEmitters) return reinterpret_cast<Emitter*>(D_006BF108);
    if (number == kMapEmitters + 1) return reinterpret_cast<Emitter*>(D_006BF0B0);
    return &g_other_emitters[number - kFixedEmitters];
}
int emitter_total() { return kFixedEmitters + static_cast<int>(g_other_emitters.size()); }
int emitter_number(const Emitter* emitter) {
    for (int i = 0; i < emitter_total(); ++i)
        if (emitter == emitter_at(i)) return i;
    return -1;
}
ParticleBlock* block_at(int32_t number) { return number < 0 ? nullptr : &D_00616AF8[number]; }
int block_number(const ParticleBlock* block) { return block ? static_cast<int>(block - D_00616AF8) : -1; }
ParticleSpace& space_at(int number) { return number == 0 ? D_005ECC60 : D_005F4558[number - 1]; }
constexpr int kSpaces = 17;

void print_bytes(const void* data, size_t size) {
    for (size_t i = 0; i < size; ++i) std::printf("%02x", static_cast<const uint8_t*>(data)[i]);
}
// CRC-32 comum (o do zlib).
uint32_t crc32(const void* data, size_t size) {
    static const auto table = [] {
        std::array<uint32_t, 256> t{};
        for (uint32_t i = 0; i < 256; ++i) {
            t[i] = i;
            for (int bit = 0; bit < 8; ++bit) t[i] = t[i] >> 1 ^ (t[i] & 1 ? 0xEDB88320 : 0);
        }
        return t;
    }();
    uint32_t crc = 0xFFFFFFFF;
    for (size_t i = 0; i < size; ++i) crc = crc >> 8 ^ table[(crc ^ static_cast<const uint8_t*>(data)[i]) & 0xFF];
    return ~crc;
}
// Um emissor ou tipo sem o ponteiro para o dono, que vai como número.
template <class T>
void print_with_owner(T value) {
    std::printf("%d:", emitter_number(value.look.owner));
    value.look.owner = nullptr;
    print_bytes(&value, sizeof value);
}
struct Type {
    EmitterLook look;
};

}  // namespace

void read_particles(uint8_t* objects, int32_t count, int32_t size) {
    D_003FAFA8 = static_cast<uint16_t>(next());
    D_003F7EA4 = next();
    D_003F7EA8 = next();
    for (Vec3* side : {D_00575180, D_005751B0})
        for (int i = 0; i < 4; ++i) side[i] = next_vec3();
    g_other_emitters.assign(next(0, 32), Emitter{});
    for (int i = 0; g_ok && i < emitter_total(); ++i) {
        read_bytes(reinterpret_cast<uint8_t*>(emitter_at(i)), sizeof(Emitter));
        emitter_at(i)->look.owner = emitter_at(next(-1, emitter_total() - 1));
    }
    for (int i = 0; g_ok && i < kParticleTypes; ++i) {
        D_00656C00[i] = next();
        if (D_00656C00[i] == -1) continue;
        read_bytes(reinterpret_cast<uint8_t*>(&D_00656C80[i]), sizeof(EmitterLook));
        D_00656C80[i].owner = emitter_at(next(-1, emitter_total() - 1));
    }
    D_003FAFA4 = block_at(next(-1, kParticleBlocks - 1));
    for (ParticleBlock& block : D_00616AF8) block.next = block_at(next(-1, kParticleBlocks - 1));
    for (int32_t filled = next(0, kParticleBlocks); g_ok && filled > 0; --filled) {
        const int32_t at = next(0, kParticleBlocks - 1);
        read_bytes(reinterpret_cast<uint8_t*>(D_00616C00[at]), sizeof D_00616C00[at]);
    }
    for (int i = 0; i < kSpaces; ++i)
        for (ParticleGroup& group : space_at(i).groups) group = {nullptr, nullptr, 1, 0x101};
    for (int32_t groups = next(0, kSpaces * 256); g_ok && groups > 0; --groups) {
        ParticleSpace& space = space_at(next(0, kSpaces - 1));
        ParticleGroup& group = space.groups[next(0, 255)];
        group.head = block_at(next(0, kParticleBlocks - 1));
        group.tail = block_at(next(0, kParticleBlocks - 1));
        group.first = next();
        group.used = next();
    }
    for (ParticleSpace& space : D_005F4558) {
        space.id = next();
        space.age = next();
        read_bytes(reinterpret_cast<uint8_t*>(space.matrix), sizeof space.matrix);
    }
    // O espaço em que se emite: 0 = o do mundo, sem matriz.
    const int32_t current = next(0, kSpaces - 1);
    D_003F7E9C = space_at(current).groups;
    D_003F7EA0 = current ? &space_at(current) : nullptr;
    for (int32_t trails = next(0, kTrails); g_ok && trails > 0; --trails) {
        g_trails.push_back(next(0, kTrails - 1));
        read_bytes(reinterpret_cast<uint8_t*>(&D_00657480[g_trails.back()]), sizeof(Trail));
    }
    g_sources.assign(next(0, 65536), Source{});
    for (Source& source : g_sources) read_bytes(source.data, sizeof source.data);
    g_users.assign(next(0, count), SourceUser{});
    for (SourceUser& user : g_users) {
        user.object = next(0, count - 1);
        user.source = next(0, static_cast<int32_t>(g_sources.size()) - 1);
        if (!g_ok) return;
        uint8_t* field = objects + user.object * size;
        std::memcpy(&user.original, field, 4);
        const uint8_t* pointer = g_sources[user.source].data;
        std::memcpy(field, &pointer, 4);
    }
}

void restore_emitter_fields(uint8_t* objects, int32_t size) {
    for (const SourceUser& user : g_users) std::memcpy(objects + user.object * size, &user.original, 4);
}

void print_particles() {
    std::printf("particulas %d %d %08x\nvista", D_003FAFA8, D_003F7EA4, crc32(D_00616C00, sizeof D_00616C00));
    for (const Vec3* side : {D_00575180, D_005751B0})
        for (int i = 0; i < 4; ++i) std::printf(" %u,%u,%u", bits(side[i].x), bits(side[i].y), bits(side[i].z));
    std::printf("\nemissores");
    for (int i = 0; i < emitter_total(); ++i) {
        std::printf(" ");
        print_with_owner(*emitter_at(i));
    }
    std::printf("\ntipos");
    for (int i = 0; i < kParticleTypes; ++i) {
        std::printf(" %d", D_00656C00[i]);
        if (D_00656C00[i] == -1) continue;
        std::printf(":");
        print_with_owner(Type{D_00656C80[i]});
    }
    std::printf("\nblocos %d", block_number(D_003FAFA4));
    for (const ParticleBlock& block : D_00616AF8) std::printf(" %d", block_number(block.next));
    std::printf("\ngrupos");
    for (int i = 0; i < kSpaces; ++i)
        for (int k = 0; k < 256; ++k) {
            const ParticleGroup& group = space_at(i).groups[k];
            if (group.head || group.tail || group.first != 1 || group.used != 0x101)
                std::printf(" %d,%d,%d,%d,%d,%d", i, k, block_number(group.head), block_number(group.tail), group.first,
                            group.used);
        }
    std::printf("\nespacos");
    for (const ParticleSpace& space : D_005F4558) std::printf(" %d,%d", space.id, space.age);
    std::printf("\nrastros");
    for (int32_t i : g_trails)
        std::printf(" %d,%d,%d,%d", D_00657480[i].id, D_00657480[i].age, D_00657480[i].head, D_00657480[i].tail);
    std::printf("\nfontes");
    for (const Source& source : g_sources) {
        std::printf(" ");
        print_bytes(source.data, sizeof source.data);
    }
    std::printf("\n");
}

}  // namespace jlh::game
