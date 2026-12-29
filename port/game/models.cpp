// Objetos do cenário com modelo próprio (flag 0x800). Achar o modelo, o material e a animação nos pacotes carregados,
// dividir as 64 animações, escolher as luzes e montar o pacote é o C de decomp/src.
//
// A fronteira é FUN_00176ec0, que lê do disco um pacote (.lmp) que ainda não está na memória: a procura nos que estão
// (FUN_00176f38 e FUN_00175c30) é do jogo.
//
// Provisório:
// - carregar o pacote: aqui ele vem do caso e não entra na tabela dos carregados;
// - tocar os sons da animação (FUN_001a3750).
#include "../../decomp/include/function_names.h"
#include "models.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <memory>

#include "case_io.hpp"
#include "particle_draw.hpp"
#include "pose.hpp"

namespace jlh::game {
namespace {

// Um recurso: o nome, que só os pacotes de um arquivo só usam, e os dados.
struct Resource {
    char name[0x100];
    alignas(8) uint8_t data[0x700];
};
struct AnimationEvent {
    float seconds;
    int16_t event;
    uint8_t fired, pad;
};
// Uma animação: as chaves compactadas, o repouso e o pai de cada osso, até quatro eventos e, por tempo, os sons.
struct Animation {
    int32_t bones, frames;
    void *stream, *base, *parents;
    AnimationEvent events[4];
    void *sounds, *keys;
    uint8_t pad3C[0x14];
};
static_assert(offsetof(Animation, sounds) == 0x34 && sizeof(Animation) == 0x50);
static_assert(offsetof(Resource, data) == 0x100);
struct Lump {
    char name[17];
    int32_t flags;
    void* content;
};
struct Table {  // o que FUN_00175c30 percorre
    uint16_t count, pad;
    struct {
        const char* name;
        void* data;
        int32_t f8;
    } entries[1];
};
struct ModelDef {
    char name[0x50], model[0x50];
    void *mesh, *material, *animation;
    int32_t flags;
};
static_assert(sizeof(ModelDef) == 0xB0);
struct User {
    int32_t object, def;
    uint32_t original;
};

std::vector<Resource> g_resources;
std::vector<std::vector<uint8_t>> g_tables;
std::vector<std::unique_ptr<std::string>> g_names;
std::vector<Lump> g_disk;
std::vector<ModelDef> g_defs;
std::vector<User> g_users;
std::vector<int32_t> g_animated;  // os recursos que são animações
AnimationPool g_elsewhere;  // o dono dos buffers que são de outros sistemas
std::vector<PoseBuffer> g_buffers;
std::vector<uint8_t> g_mask;

void* resource_at(int32_t number) { return number < 0 ? nullptr : g_resources[number].data; }
int resource_number(const void* pointer) {
    if (g_resources.empty() || !pointer) return -1;
    const auto at = reinterpret_cast<uintptr_t>(pointer), first = reinterpret_cast<uintptr_t>(g_resources.data());
    return at >= first && at < first + g_resources.size() * sizeof(Resource)
               ? static_cast<int>((at - first) / sizeof(Resource))
               : -1;
}
int32_t next_resource() { return next(-1, static_cast<int32_t>(g_resources.size()) - 1); }
std::string next_name() {
    static char text[256];
    if (!g_ok || std::scanf("%255s", text) != 1) g_ok = false;
    return g_ok ? text : "";
}

// Os buffers de pose levam um número: os da fila de reuso, o temporário e o vazio.
PoseBuffer* buffer_at(int32_t number) {
    const auto queued = static_cast<int32_t>(g_buffers.size());
    return number < 0 ? nullptr : number < queued ? &g_buffers[number] : number == queued ? &D_004BF300 : &D_004BECC0;
}
int buffer_number(const PoseBuffer* buffer) {
    const auto queued = static_cast<int32_t>(g_buffers.size());
    for (int i = 0; i < queued + 2; ++i)
        if (buffer == buffer_at(i)) return i;
    return -1;
}
AnimationPool* pool_at(int32_t number) { return number < 0 ? nullptr : &D_006BF160[number]; }
int pool_number(const void* pool) {  // -2: de outro sistema
    if (!pool) return -1;
    return pool >= D_006BF160 && pool < D_006BF160 + kAnimationPools ? static_cast<int>(static_cast<const AnimationPool*>(pool) - D_006BF160) : -2;
}

Lump read_lump() {
    Lump lump{};
    std::strncpy(lump.name, next_name().c_str(), 16);
    lump.flags = next(0, 1);
    if (lump.flags & 1) {  // um arquivo só: o nome e, 0x100 bytes depois, os dados
        const int32_t number = next(0, static_cast<int32_t>(g_resources.size()) - 1);
        lump.content = g_ok ? &g_resources[number] : nullptr;
        return lump;
    }
    const int32_t count = next(0, 4096);
    g_tables.emplace_back(sizeof(Table) + sizeof(Table::entries[0]) * count);
    auto* table = reinterpret_cast<Table*>(g_tables.back().data());
    table->count = static_cast<uint16_t>(count);
    for (int32_t i = 0; g_ok && i < count; ++i) {
        g_names.push_back(std::make_unique<std::string>(next_name()));
        table->entries[i] = {g_names.back()->c_str(), resource_at(next_resource()), 0};
    }
    lump.content = table;
    return lump;
}

void print_bytes(const void* data, size_t size) {
    for (size_t i = 0; i < size; ++i) std::printf("%02x", static_cast<const uint8_t*>(data)[i]);
}

}  // namespace

void read_models(uint8_t* objects, int32_t count, int32_t size) {
    // Máscara de sombra do chão do mapa (FUN_001bd1c0).
    const int32_t box[4] = {next(), next(), next(), next()};
    g_mask.assign(next(0, 1 << 24), 0);
    read_bytes(g_mask.data(), g_mask.size());
    set_map_mask(box, g_mask.empty() ? nullptr : g_mask.data());

    g_resources.assign(next(0, 4096), Resource{});
    for (Resource& resource : g_resources) {
        std::strncpy(resource.name, next_name().c_str(), sizeof resource.name - 1);
        read_bytes(resource.data, sizeof resource.data);
    }
    // Nas animações, tudo fica nos próprios dados: no caso, os ponteiros são posições neles.
    g_animated.assign(next(0, static_cast<int32_t>(g_resources.size())), 0);
    for (int32_t& number : g_animated) {
        number = next(0, static_cast<int32_t>(g_resources.size()) - 1);
        if (!g_ok) return;
        uint8_t* data = g_resources[number].data;
        auto* animation = reinterpret_cast<Animation*>(data);
        for (void** field : {&animation->sounds, &animation->keys, &animation->stream, &animation->base, &animation->parents}) {
            const auto offset = reinterpret_cast<uintptr_t>(*field);
            *field = offset ? data + offset : nullptr;
        }
    }
    read_bytes(&D_004BF920[0][0], sizeof D_004BF920);
    read_bytes(reinterpret_cast<uint8_t*>(D_006978A0), sizeof D_006978A0);
    read_bytes(reinterpret_cast<uint8_t*>(D_00697908), sizeof D_00697908);
    read_bytes(reinterpret_cast<uint8_t*>(D_004BFB78), sizeof D_004BFB78);
    D_003F7B28 = next(0, kLumps);
    for (int32_t i = 0; g_ok && i < D_003F7B28; ++i) {
        const Lump lump = read_lump();
        std::memcpy(D_005ADA50[i].name, lump.name, sizeof D_005ADA50[i].name);
        D_005ADA50[i].content = lump.content;
        D_005ADA50[i].flags = lump.flags;
    }
    for (int32_t disk = next(0, 4096); g_ok && disk > 0; --disk) g_disk.push_back(read_lump());

    g_defs.assign(next(0, 65536), ModelDef{});
    for (ModelDef& def : g_defs) {
        read_bytes(reinterpret_cast<uint8_t*>(def.name), sizeof def.name + sizeof def.model);
        for (void** field : {&def.mesh, &def.material, &def.animation}) *field = resource_at(next_resource());
        def.flags = next();
    }

    g_buffers.assign(next(0, 4096), PoseBuffer{});
    for (int32_t i = 0; g_ok && i < static_cast<int32_t>(g_buffers.size()) + 2; ++i) {
        PoseBuffer& buffer = *buffer_at(i);
        buffer.count = static_cast<int16_t>(next());
        buffer.stamp = next();
        const int32_t owner = next(-2, kAnimationPools - 1);  // -2: de outro sistema
        buffer.owner = owner == -2 ? &g_elsewhere : pool_at(owner);
        read_bytes(buffer.pad0, 8);
        read_bytes(buffer.padA, sizeof buffer.padA);
    }
    for (size_t i = 0; i < g_buffers.size(); ++i) {  // na ordem da fila: do mais antigo ao mais novo
        g_buffers[i].previous = i ? &g_buffers[i - 1] : nullptr;
        g_buffers[i].next = i + 1 < g_buffers.size() ? &g_buffers[i + 1] : nullptr;
    }
    D_003FA910 = g_buffers.empty() ? nullptr : &g_buffers.front();
    D_003FA90C = g_buffers.empty() ? nullptr : &g_buffers.back();

    for (AnimationPool& pool : D_006BF160) {
        read_bytes(reinterpret_cast<uint8_t*>(&pool), sizeof pool);
        pool.pose = buffer_at(next(-1, static_cast<int32_t>(g_buffers.size()) + 1));
        pool.slot.animation = resource_at(next_resource());
        pool.slot.keys = nullptr;
    }
    read_pose_states([](int32_t number) { return number < kAnimationPools ? &D_006BF160[number].slot : nullptr; },
                     [](int32_t number) -> const uint8_t* {
                         if (number >= static_cast<int32_t>(g_resources.size())) return g_ok = false, nullptr;
                         return static_cast<const uint8_t*>(reinterpret_cast<const Animation*>(g_resources[number].data)->stream);
                     });
    g_users.assign(next(0, count), User{});
    for (User& user : g_users) {
        user.object = next(0, count - 1);
        user.def = next(0, static_cast<int32_t>(g_defs.size()) - 1);
        const AnimationPool* pool = pool_at(next(-1, kAnimationPools - 1));
        if (!g_ok) return;
        uint8_t* field = objects + user.object * size;
        std::memcpy(&user.original, field, 4);
        const ModelDef* def = &g_defs[user.def];
        std::memcpy(field, &def, 4);
        std::memcpy(field + 4, &pool, 4);
    }
}

static_assert(sizeof(Resource) == kResourceSize);
void* resource_data(int32_t number) {
    if (number < 0 || number >= static_cast<int32_t>(g_resources.size())) g_ok = false;
    return g_ok ? &g_resources[number] : nullptr;
}
PoseBuffer* pose_buffer(int32_t number) {
    if (number < 0 || number >= static_cast<int32_t>(g_buffers.size()) + 2) g_ok = false;
    return g_ok ? buffer_at(number) : nullptr;
}

void restore_model_fields(uint8_t* objects, int32_t size) {
    for (const User& user : g_users) {
        uint8_t* field = objects + user.object * size;
        const void* pool;
        std::memcpy(&pool, field + 4, 4);
        const int32_t number = pool_number(pool);
        std::memcpy(field, &user.original, 4);
        std::memcpy(field + 4, &number, 4);
    }
}

void print_models() {
    std::printf("modelos");
    for (const ModelDef& def : g_defs)
        std::printf(" %d,%d,%d,%d", resource_number(def.mesh), resource_number(def.material),
                    resource_number(def.animation), def.flags);
    std::printf("\nsons ");
    print_bytes(D_004BF920, sizeof D_004BF920);
    for (const int32_t number : g_animated) {
        std::printf(" ");
        for (const AnimationEvent& event : reinterpret_cast<const Animation*>(g_resources[number].data)->events)
            std::printf("%d", event.fired);
    }
    std::printf("\nanimacoes");
    for (AnimationPool pool : D_006BF160) {
        std::printf(" %d,%d,%d,", buffer_number(pool.pose), resource_number(pool.slot.animation), pool.slot.keys ? 1 : 0);
        pool.pose = nullptr;
        pool.slot.animation = pool.slot.keys = nullptr;
        print_bytes(&pool, sizeof pool);
    }
    std::printf("\n");
    print_pose_states([](const AnimationSlot* slot) {
        return std::max(-1, pool_number(reinterpret_cast<const uint8_t*>(slot) - offsetof(AnimationPool, slot)));
    });
    const auto print_buffer = [](const PoseBuffer* at) {
        const int owner = pool_number(at->owner);
        std::printf(" %d,%d,%d,%d,%u", buffer_number(at), at->stamp, owner, at->count,
                    pose_hash(at, offsetof(PoseBuffer, owner)));
    };
    std::printf("poses %d", buffer_number(D_003FA90C));
    print_buffer(&D_004BF300);
    const PoseBuffer* previous = nullptr;
    for (const PoseBuffer* at = D_003FA910; at; previous = at, at = at->next) {
        print_buffer(at);
        if (at->previous != previous) std::printf("!");
    }
    std::printf("\n");
}

void number_pose_buffers(std::vector<uint8_t>& packet) {
    const auto first = reinterpret_cast<uintptr_t>(g_buffers.data());
    for (size_t at = 0; at + 4 <= packet.size(); at += 4) {
        uint32_t value;
        std::memcpy(&value, &packet[at], 4);
        int number = -1;
        if (value - first < g_buffers.size() * sizeof(PoseBuffer)) {
            if ((value - first) % sizeof(PoseBuffer) == 0) number = static_cast<int>((value - first) / sizeof(PoseBuffer));
        } else if (value == reinterpret_cast<uintptr_t>(&D_004BF300) || value == reinterpret_cast<uintptr_t>(&D_004BECC0)) {
            number = buffer_number(reinterpret_cast<const PoseBuffer*>(static_cast<uintptr_t>(value)));
        }
        if (number < 0) continue;
        value = 0xA8000000u + static_cast<uint32_t>(number);
        std::memcpy(&packet[at], &value, 4);
    }
}

std::string resource_name(const void* pointer) {
    const int number = resource_number(pointer);
    return number < 0 ? "" : "r" + std::to_string(number);
}

}  // namespace jlh::game

using namespace jlh::game;

extern "C" {

// Lê um pacote do disco. O original grava 0 pelo ponteiro nulo quando ele não existe; aqui só devolve nulo.
void* lump_get(const char* name) {
    g_log += std::string(" pacote:") + name;
    for (const Lump& lump : g_disk)
        if (!std::strcmp(lump.name, name)) return lump.content;
    return particle_lump(name);
}

// Toca um som: volume, nota e atraso.
void sound_play(void* sound, const Vec3* at, float volume, float pitch, float delay) {
    g_log += " som" + std::to_string(reinterpret_cast<uintptr_t>(sound));
    for (const float value : {at->x, at->y, at->z, volume, pitch, delay}) g_log += "," + std::to_string(bits(value));
}
// Conversão da libgcc. O maior float é o que o EE deixa quando uma conta estoura ou divide por zero; lá os bits dele são os de um
// NaN, e é assim que a biblioteca o trata.
double lib_fptodp(float value) { return __builtin_fabsf(value) >= __FLT_MAX__ ? __builtin_nan("") : value; }

// strchr
char* lib_strchr(const char* text, int letter) { return const_cast<char*>(std::strchr(text, letter)); }
}
