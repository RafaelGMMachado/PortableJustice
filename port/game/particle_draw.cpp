// O desenho das partículas: a tarefa "drawParticles" (FUN_0018a9f8) e tudo o que ela chama são o C de decomp/src, que
// monta os mesmos pacotes do original: rastros, brilhos, partículas (as do mundo e as dos objetos), linhas e distorções.
//
// Provisório:
// - enviar o pacote ao GS (FUN_0011a3e0, em world.cpp), e com ele os programas da VU1, é do renderizador;
// - as texturas, a tabela de deslocamentos (FUN_0018aa18), os raios e as linhas vêm do caso: quem os cria não foi portado;
// - o pacote "vu.lmp" vem do caso, e não do disco.
#include "particle_draw.hpp"

#include <cstdio>
#include <cstring>
#include <deque>

#include "case_io.hpp"
#include "globals.hpp"

namespace jlh::game {
namespace {

struct Texture {
    int16_t width, height;
    uint32_t original;
};
std::deque<Texture> g_textures;

struct LumpEntry {
    const char* name;
    void* data;
    int32_t size;
};
struct Lump {
    uint16_t count, pad;
    LumpEntry entries[4];
};
Lump g_engine, g_vu;
// Os programas da VU1, em ordem alfabética: o do chão, o do mapa e o dos rastros.
struct Program {
    std::vector<uint64_t> data;
    uint32_t original;
} g_programs[3];

Texture* texture_from(uint32_t original) {
    if (!original) return nullptr;
    for (Texture& texture : g_textures)
        if (texture.original == original) return &texture;
    g_ok = false;
    return nullptr;
}
Texture* next_texture() { return texture_from(static_cast<uint32_t>(next())); }
int32_t as_field(const void* pointer) { return static_cast<int32_t>(reinterpret_cast<uintptr_t>(pointer)); }

CachedTexture* const kCaches[] = {&D_005EDC60, &D_005EDC70, &D_005EDC80};

uint32_t fnv(const void* data, size_t size, uint32_t hash = 0x811C9DC5) {
    for (size_t i = 0; i < size; ++i) hash = (hash ^ static_cast<const uint8_t*>(data)[i]) * 0x01000193;
    return hash;
}

}  // namespace

void read_particle_draw() {
    D_003FAA6C = next();
    g_textures.assign(next(0, 1000), Texture{});
    for (Texture& texture : g_textures) {
        texture.original = static_cast<uint32_t>(next());
        texture.width = static_cast<int16_t>(next());
        texture.height = static_cast<int16_t>(next());
    }
    D_003F7B20 = next();
    for (CachedTexture* cache : kCaches) {
        cache->stamp = next();
        cache->texture = next_texture();
    }
    // O pacote das texturas só é procurado quando a guardada venceu.
    g_engine.count = static_cast<uint16_t>(next(0, 4));
    char* const names[4] = {D_003D1F50, D_003CBC38, D_003D1F40, D_003D1F60};  // em ordem alfabética, como a busca exige
    for (int i = 0; g_ok && i < g_engine.count; ++i) g_engine.entries[i] = {names[i], next_texture(), 0};
    if (g_engine.count) {
        int32_t lump = 0;
        while (lump < D_003F7B28 && std::strcmp(D_005ADA50[lump].name, D_003D1F30) != 0) ++lump;
        if (lump >= kLumps) {
            g_ok = false;
            return;
        }
        std::strcpy(D_005ADA50[lump].name, D_003D1F30);
        D_005ADA50[lump].content = &g_engine;
        D_005ADA50[lump].flags = 0;
        if (lump == D_003F7B28) ++D_003F7B28;
    }
    g_vu.count = 3;
    char* const programs[3] = {D_003CBBE8, D_003D0800, D_003D1F20};
    for (int i = 0; i < 3; ++i) {
        g_programs[i].original = static_cast<uint32_t>(next());
        const int32_t size = next(0, 0x4000);
        g_programs[i].data.assign((size + 7) / 8 + 1, 0);
        g_vu.entries[i] = {programs[i], g_programs[i].data.data(), size};
    }
    // Os brilhos: o da fase e os que já estão na lista.
    D_003FB198 = as_field(next_texture());
    for (uint32_t i = 0; g_ok && i < D_003F7E94; ++i) {
        read_bytes(reinterpret_cast<uint8_t*>(&D_005EDD00[i]), sizeof(Spark));
        D_005EDD00[i].texture = as_field(texture_from(static_cast<uint32_t>(D_005EDD00[i].texture)));
    }
    D_003FAFAC = next(0, kLines);
    read_bytes(reinterpret_cast<uint8_t*>(D_005EFD00), D_003FAFAC * sizeof(ParticleLine));
    read_bytes(reinterpret_cast<uint8_t*>(D_006168F8), sizeof D_006168F8);
    D_003FAFB0 = next();
    for (int32_t bolts = next(0, kBolts); g_ok && bolts > 0; --bolts) {
        Bolt& bolt = D_006048D8[next(0, kBolts - 1)];
        read_bytes(reinterpret_cast<uint8_t*>(&bolt), sizeof bolt);
        for (Trail*& trail : bolt.trails) {
            const int32_t number = next(-1, kTrails - 1);
            trail = number < 0 ? nullptr : &D_00657480[number];
        }
    }
}

void print_particle_draw() {
    std::printf("efeitos %d %u %d %u", D_003F7B20, D_003FAFAC, D_003FAFB0, fnv(D_005EFD00, D_003FAFAC * sizeof(ParticleLine)));
    for (const CachedTexture* cache : kCaches) std::printf(" %d,%u", cache->stamp, particle_texture(cache->texture));
    uint32_t hash = 0x811C9DC5;
    for (const Trail& trail : D_00657480) hash = fnv(&trail, sizeof trail, hash);
    std::printf(" %u", hash);
    for (Bolt bolt : D_006048D8) {
        for (Trail*& trail : bolt.trails) {
            const int32_t number = trail ? static_cast<int32_t>(trail - D_00657480) : -1;
            std::memcpy(static_cast<void*>(&trail), &number, 4);
        }
        std::printf(" %u", fnv(&bolt, sizeof bolt));
    }
    std::printf("\n");
}

uint32_t particle_texture(const void* pointer) {
    for (const Texture& texture : g_textures)
        if (&texture == pointer) return texture.original;
    return 0;
}

void* particle_texture_from(uint32_t original) { return texture_from(original); }

void* particle_lump(const char* name) { return std::strcmp(name, D_003F7EB0) ? nullptr : &g_vu; }

void original_particle_addresses(std::vector<uint8_t>& packet) {
    struct Range {
        const void* start;
        size_t size;
        uint32_t original;
    };
    const Range ranges[] = {{D_00656C80, sizeof D_00656C80, 0x00656C80},
                            {D_00616C00, sizeof D_00616C00, 0x00616C00},
                            {D_00657480, sizeof D_00657480, 0x00657480},
                            {D_00561A50, sizeof D_00561A50, 0x00561A50},
                            {g_programs[0].data.data(), g_programs[0].data.size() * 8, g_programs[0].original},
                            {g_programs[1].data.data(), g_programs[1].data.size() * 8, g_programs[1].original},
                            {g_programs[2].data.data(), g_programs[2].data.size() * 8, g_programs[2].original}};
    for (size_t at = 0; at + 16 <= packet.size(); at += 16) {
        uint32_t tag[2];
        std::memcpy(tag, &packet[at], sizeof tag);
        const uint32_t kind = tag[0] >> 28 & 7;
        if (kind == 1) at += (tag[0] & 0xFFFF) * 16;  // os dados vêm em seguida
        else if (kind != 3) break;                    // só o 3 aponta para fora
        else
            for (const Range& range : ranges) {
                const uint32_t start = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(range.start));
                if (tag[1] - start >= range.size) continue;
                tag[1] = range.original + (tag[1] - start);
                std::memcpy(&packet[at], tag, sizeof tag);
                break;
            }
    }
}

}  // namespace jlh::game
