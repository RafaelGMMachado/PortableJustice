// Fronteiras da tarefa de desenho do cenário. O percurso do mapa, o corte, o pacote de cada objeto e o céu são o C
// de decomp/src; tudo abaixo só registra a chamada.
//
// Provisório:
// - enviar o pacote ao GS (FUN_0011a3e0), pedir textura (FUN_001b34b0), desenhar os modelos do céu (FUN_00180560) e
//   abrir e fechar o estado do GS do céu: é o renderizador, que o port vai ter próprio;
// - as luzes de cada objeto (FUN_001741c0 e FUN_001740c8);
// - os modelos próprios (flag 0x800) têm as fronteiras deles em models.cpp;
// - os brilhos das luzes pulsantes ficam na lista D_005EDD00: quem a desenha e esvazia é a tarefa "drawParticles"
//   (particle_draw.cpp). Sem ela, a lista enche em 256 e os seguintes são descartados, como no original.
#include "../../decomp/include/function_names.h"
#include "world.hpp"

#include <cmath>
#include <cstring>
#include <functional>
#include <string>
#include <vector>

#include "case_io.hpp"
#include "console_memory.hpp"
#include "ground.hpp"
#include "hud_draw.hpp"
#include "models.hpp"
#include "particle_draw.hpp"
#include "particles.hpp"

using namespace jlh::game;

namespace {

constexpr int kObjectSize = 0x3C;

struct Map {
    int32_t f0;
    int16_t* nodes;
    int32_t ground_box[4];  // grade de colisão: x, y, largura e altura
    int16_t** ground_cells;
    uint8_t pad1C[4];
    void* ground_pieces;
    uint8_t* objects;
    uint8_t pad28[0x14];
    int32_t mask_box[4];  // x, y, largura e altura da máscara de sombra do chão, em células de 12 unidades
    uint8_t* mask;
    uint8_t pad50[0x1C];
    void* chart;  // textura do mapa da fase
    uint8_t pad70[0x10];
    int32_t f80;
};
static_assert(offsetof(Map, nodes) == 4 && offsetof(Map, objects) == 0x24 && offsetof(Map, mask) == 0x4C);
static_assert(offsetof(Map, chart) == 0x6C && offsetof(Map, f80) == 0x80);
struct SkyEntry {
    char* name;
    int32_t data, b;
};

Map g_map;
std::vector<int16_t> g_nodes;
std::vector<uint8_t> g_map_objects;
std::vector<std::vector<uint8_t>> g_textures;
std::vector<uint8_t> g_sky;  // u16 quantidade, u16, entradas
std::vector<std::string> g_sky_names;
std::vector<Water> g_waters;
// Os descritores de água: o primeiro campo do objeto no mapa aponta para eles.
struct WaterDesc {
    int32_t object;
    uint32_t original;  // o que o campo tinha no original, para comparar os objetos
    WaterObject data;
};
std::vector<WaterDesc> g_descs;
// Os dados de cada luz pulsante: o primeiro campo do objeto no mapa aponta para eles.
struct LightDesc {
    int32_t object;
    uint32_t original;
    alignas(4) uint8_t data[0x2C];
};
std::vector<LightDesc> g_light_descs;
std::vector<Light> g_other_lights;  // luzes de outros sistemas, que dividem as listas
int32_t g_map_value;
alignas(16) uint8_t g_draw_buffer[0x100000];

uint32_t fnv(const void* data, size_t size) {
    uint32_t hash = 0x811C9DC5;
    for (size_t i = 0; i < size; ++i) hash = (hash ^ static_cast<const uint8_t*>(data)[i]) * 0x01000193;
    return hash;
}
std::string object_index(const void* object) {
    return std::to_string((static_cast<const uint8_t*>(object) - g_map_objects.data()) / kObjectSize);
}
// Uma textura pelo grupo e pela posição nele; 0 = nenhuma.
std::string texture(const void* pointer) {
    if (const uint32_t original = particle_texture(pointer)) return "h" + std::to_string(original);
    const auto* at = static_cast<const uint8_t*>(pointer);
    for (size_t group = 0; group < g_textures.size(); ++group)
        if (at >= g_textures[group].data() && at < g_textures[group].data() + g_textures[group].size())
            return std::to_string(group) + "+" + std::to_string(at - g_textures[group].data());
    const std::string image = hud_image_name(pointer);
    if (!image.empty()) return image;
    const std::string resource = resource_name(pointer);
    return resource.empty() ? "0" : resource;
}

// A superfície i, ou nulo para -1.
Water* water_at(int32_t i) { return i < 0 ? nullptr : &g_waters[i]; }

// Superfícies (grade, tempo, objeto dono, vizinhas na fila), a fila e os descritores.
void read_water_surfaces() {
    for (int32_t& value : {std::ref(D_003F8558), std::ref(D_003F855C), std::ref(D_003FB154), std::ref(D_003FB158)})
        value = next();
    D_003F8560 = next_float();
    D_003F8564 = next_float();
    D_003F8598 = native_address(static_cast<uint32_t>(next()));
    const int32_t objects = static_cast<int32_t>(g_map_objects.size()) / kObjectSize, waters = D_003F853C;
    g_waters.assign(waters, Water{});
    D_003F8544 = g_waters.data();
    for (Water& water : g_waters) {
        read_bytes(reinterpret_cast<uint8_t*>(&water.grid), sizeof water.grid);
        water.time = next();
        const int32_t owner = next(-1, objects - 1);
        Water* links[2] = {water_at(next(-1, waters - 1)), water_at(next(-1, waters - 1))};
        std::memcpy(water.pad1298, links, sizeof links);
        if (g_ok && owner >= 0) {
            water.table = reinterpret_cast<WaterTable*>(&g_map);
            water.object = reinterpret_cast<WaterObject**>(&g_map_objects[owner * kObjectSize]);
        }
    }
    D_003FB16C = water_at(next(-1, waters - 1));
    D_003FB170 = water_at(next(-1, waters - 1));
    g_descs.assign(next(0, 4096), WaterDesc{});
    for (WaterDesc& desc : g_descs) {
        desc.object = next(0, objects - 1);
        desc.data.column_neighbour = static_cast<int16_t>(next());
        desc.data.pad2 = static_cast<int16_t>(next());
        desc.data.row_neighbour = static_cast<int16_t>(next());
        desc.data.pad6 = static_cast<int16_t>(next());
        desc.data.water = water_at(next(-1, waters - 1));
        read_bytes(reinterpret_cast<uint8_t*>(desc.data.mask), sizeof desc.data.mask);
        if (!g_ok) return;
        uint8_t* field = &g_map_objects[desc.object * kObjectSize];
        std::memcpy(&desc.original, field, 4);
        const WaterObject* pointer = &desc.data;
        std::memcpy(field, &pointer, 4);
    }
}

// As luzes levam um número: as 16 vagas e, depois delas, as dos outros sistemas.
Light* light_at(int32_t number) {
    return number < kLightSlots ? &D_006BD310[number].light : &g_other_lights[number - kLightSlots];
}
int light_number(const Light* light) {
    for (int i = 0; i < kLightSlots; ++i)
        if (light == &D_006BD310[i].light) return i;
    return kLightSlots + static_cast<int>(light - g_other_lights.data());
}
constexpr int kLightLists = kLightCells * kLightCells + 1;  // a última é a das luzes fora do mapa
Light** light_list(int index) { return index < kLightLists - 1 ? &D_005760F8[0][0] + index : &D_003FADB4; }

// Textura do brilho, ruído, brilhos já na lista; dados das luzes; vagas; e as listas.
void read_lights() {
    D_003FB198 = next();
    D_003F7E94 = static_cast<uint32_t>(next(0, kSparks));
    read_bytes(reinterpret_cast<uint8_t*>(D_004D5848), sizeof D_004D5848);
    const int32_t objects = static_cast<int32_t>(g_map_objects.size()) / kObjectSize;
    g_light_descs.assign(next(0, 65536), LightDesc{});
    for (LightDesc& desc : g_light_descs) {
        desc.object = next(0, objects - 1);
        read_bytes(desc.data, sizeof desc.data);
        if (!g_ok) return;
        uint8_t* field = &g_map_objects[desc.object * kObjectSize];
        std::memcpy(&desc.original, field, 4);
        const uint8_t* pointer = desc.data;
        std::memcpy(field, &pointer, 4);
    }
    for (LightSlot& slot : D_006BD310) {
        slot.time = next();
        const int32_t owner = next(-1, objects - 1);
        read_bytes(reinterpret_cast<uint8_t*>(&slot.light) + 8, sizeof slot.light - 8);
        if (!g_ok) return;
        slot.object = owner >= 0 ? &g_map_objects[owner * kObjectSize] : nullptr;
    }
    g_other_lights.assign(next(0, 4096), Light{});
    for (Light& light : g_other_lights) read_bytes(reinterpret_cast<uint8_t*>(&light) + 8, sizeof light - 8);
    for (int32_t count = next(0, kLightLists); g_ok && count > 0; --count) {
        Light** link = light_list(next(0, kLightLists - 1));
        for (int32_t members = next(0, 4096); g_ok && members > 0; --members) {
            Light* light = light_at(next(0, kLightSlots + static_cast<int32_t>(g_other_lights.size()) - 1));
            light->previous = link;
            *link = light;
            link = &light->next;
        }
    }
    // A luz corrente.
    read_bytes(reinterpret_cast<uint8_t*>(&D_00576068), sizeof D_00576068);
    D_005760D8 = next_vec3();
    D_005760E8 = next_vec3();
    read_bytes(D_003FADB8, sizeof D_003FADB8);
    for (int32_t* value : {&D_003F7AF8, &D_003F7AFC, &D_003F7B04, &D_003F7B08, &D_003F7B0C, &D_003F7B14}) *value = next();
    D_003F7B00 = next_float();
    for (Light*& light : D_0057DF88) {
        const int32_t number = next(-1, kLightSlots + static_cast<int32_t>(g_other_lights.size()) - 1);
        light = number < 0 ? nullptr : light_at(number);
    }
}

void print_lights() {
    std::vector<Spark> sparks(D_005EDD00, D_005EDD00 + D_003F7E94);
    for (Spark& spark : sparks)
        spark.texture = static_cast<int32_t>(particle_texture(reinterpret_cast<void*>(static_cast<uintptr_t>(spark.texture))));
    std::printf("luzes %u %u", D_003F7E94, fnv(sparks.data(), sparks.size() * sizeof(Spark)));
    for (const LightSlot& slot : D_006BD310) {
        const int owner = slot.object ? static_cast<int>((static_cast<const uint8_t*>(slot.object) -
                                                          g_map_objects.data()) / kObjectSize)
                                      : -1;
        std::printf(" %d,%d,", slot.time, owner);
        const auto* bytes = reinterpret_cast<const uint8_t*>(&slot.light);
        for (size_t i = 8; i < sizeof slot.light; ++i) std::printf("%02x", bytes[i]);
    }
    std::printf("\nlistas");
    for (int i = 0; i < kLightLists; ++i) {
        Light** link = light_list(i);
        if (*link) std::printf(" %d", i);
        for (; *link; link = &(*link)->next)
            std::printf(":%d%s", light_number(*link), (*link)->previous == link ? "" : "!");
    }
    std::printf("\nluz %d %d %d %d %d %d %u ", D_003F7AF8, D_003F7AFC, D_003F7B04, D_003F7B08, D_003F7B0C, D_003F7B14,
                bits(D_003F7B00));
    for (const uint8_t byte : D_003FADB8) std::printf("%02x", byte);
    for (const Vec3& v : {D_005760D8, D_005760E8, D_00576068.view, D_00576068.half}) std::printf(" %u,%u,%u", bits(v.x), bits(v.y), bits(v.z));
    std::printf("\n");
}

int water_number(const Water* water) { return water ? static_cast<int>(water - g_waters.data()) : -1; }

}  // namespace

extern "C" {

void FUN_001b34b0(void* wanted, int32_t id) { g_log += " textura" + texture(wanted) + ":" + std::to_string(id); }
void light_packet_ambient(void*, int32_t value) { g_log += " ambiente" + std::to_string(value); }
int32_t light_packet_nearest(void*, void* object) {
    g_log += " luzes" + object_index(object);
    return std::stoi(object_index(object)) & 1;  // os dois ramos do pacote, igual no teste
}
int32_t dma_list_add(uint8_t* start, int32_t mode, void* used, int32_t, int32_t) {
    const size_t size = reinterpret_cast<uint8_t*>(D_003FAA68) - start;
    // O pacote da água leva o endereço da lista de DMA da superfície: vai como o número dela.
    std::vector<uint8_t> packet(start, start + size);
    // O pacote do mapa da fase não tem nenhum destes ponteiros, e as células dele podem repetir um por acaso.
    const bool chart = used && used == g_map.chart;
    for (size_t at = 0; !chart && at + 4 <= size; at += 4) {
        uint32_t value;
        std::memcpy(&value, &packet[at], 4);
        if (value == static_cast<uint32_t>(reinterpret_cast<uintptr_t>(D_006B78F0))) {  // o estado comum dos sprites
            value = 0x006B78F0;
            std::memcpy(&packet[at], &value, 4);
        }
        for (size_t i = 0; i < g_waters.size(); ++i)
            if (value == static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&g_waters[i]) + 0x40)) {
                value = 0xA9000000u + static_cast<uint32_t>(i);
                std::memcpy(&packet[at], &value, 4);
            }
    }
    if (!chart) number_pose_buffers(packet);
    if (particle_texture(used)) original_particle_addresses(packet);  // só os das partículas, o do chão e os do mapa têm tags para fora
    g_log += " gs" + std::to_string(mode) + "," + texture(used) + "," + std::to_string(size) + "," +
             std::to_string(fnv(packet.data(), size));
    return 0;
}
// Desenha um modelo: posição, matriz, pose (a animação em andamento, que muda durante o quadro) e cor.
void gs_send_registers(void* model, void* material, int32_t passes, const Vec3& offset, const float* matrix, void* blend, int32_t layer, int32_t,
                  int32_t) {
    g_log += " ceu" + std::to_string(console_value(model)) + "," +
             std::to_string(console_value(material)) + "," + std::to_string(passes) + "," + std::to_string(console_value(blend)) + "," + std::to_string(layer) + "," +
             std::to_string(bits(offset.x)) + "," + std::to_string(bits(offset.y)) + "," + std::to_string(bits(offset.z)) + "," + std::to_string(fnv(D_003FADB8, sizeof D_003FADB8)) + "," +
             std::to_string(fnv(matrix, 12 * sizeof(float)));
}
void FUN_0017ea10() { g_log += " ceu-abre"; }
void FUN_0017ea50() { g_log += " ceu-fecha"; }

float lib_floorf(float value) { return std::floor(value); }  // floorf

// strcmp e strrchr
// Um comando de filme sem argumento compara um texto nulo, e no console o endereço 0 é legível e não tem nenhum dos nomes.
int lib_strcmp(const char* a, const char* b) { return std::strcmp(a ? a : "", b ? b : ""); }
char* lib_strrchr(char* text, int letter) { return std::strrchr(text, letter); }

}

namespace jlh::game {

void set_map_mask(const int32_t (&box)[4], uint8_t* bits) {
    std::memcpy(g_map.mask_box, box, sizeof box);
    g_map.mask = bits;
}

void* set_map_ground(const int32_t (&box)[4], int16_t** cells, void* items) {
    std::memcpy(g_map.ground_box, box, sizeof box);
    g_map.ground_cells = cells;
    g_map.ground_pieces = items;
    return &g_map;
}

void set_map_chart(void* texture, int32_t field) {
    g_map.chart = texture;
    g_map.f80 = field;
}

void start_draw_buffer() { D_003FAA64 = D_003FAA68 = reinterpret_cast<char*>(g_draw_buffer); }

// pausa e opções; árvore; objetos; pools; grupos de texturas; céu.
void read_world() {
    D_003F6F38 = static_cast<char>(next());
    D_003F8534 = static_cast<int8_t>(next());
    D_003F8535 = static_cast<int8_t>(next());
    D_003F845C = static_cast<int8_t>(next());
    g_nodes.assign(next(0, 1 << 20), 0);
    for (int16_t& word : g_nodes) word = static_cast<int16_t>(next());
    g_map_objects.assign(static_cast<size_t>(next(0, 65536)) * kObjectSize, 0);
    read_bytes(g_map_objects.data(), g_map_objects.size());
    for (int32_t count = next(0, 0x9C40); g_ok && count > 0; --count) {
        const int32_t id = next(0, 0x9C40 - 1);
        const int32_t group = next(-1, 63);
        if (g_ok) D_006A6800[id] = static_cast<int8_t>(group);
    }
    g_textures.assign(next(0, 64), {});
    for (size_t group = 0; g_ok && group < g_textures.size(); ++group) {
        g_textures[group].assign(next(0, 1 << 25), 0);
        for (int32_t count = next(0, 1 << 20); g_ok && count > 0; --count) {
            const int32_t at = next(0, static_cast<int32_t>(g_textures[group].size()) - 0x18);
            if (g_ok) read_bytes(g_textures[group].data() + at, 0x18);
        }
        D_006B0440[group] = reinterpret_cast<char*>(g_textures[group].data());
    }
    D_003FAC64 = next();
    D_003FAC74 = nullptr;
    const int32_t sky = next(-1, 4096);
    if (sky >= 0) {
        g_sky.assign(4 + sizeof(SkyEntry) * sky, 0);
        const auto count = static_cast<uint16_t>(sky);
        std::memcpy(g_sky.data(), &count, 2);
        g_sky_names.assign(sky, {});
        for (int i = 0; g_ok && i < sky; ++i) {
            static char name[256];
            if (std::scanf("%255s", name) != 1) g_ok = false;
            g_sky_names[i] = name;
            SkyEntry entry{g_sky_names[i].data(), next(), 0};
            entry.b = next();
            std::memcpy(g_sky.data() + 4 + sizeof entry * i, &entry, sizeof entry);
        }
        D_003FAC74 = g_sky.data();
    }
    g_map = Map{};
    g_map.nodes = g_nodes.data();
    g_map.objects = g_map_objects.data();
    read_water_surfaces();
    read_lights();
    read_particles(g_map_objects.data(), static_cast<int32_t>(g_map_objects.size()) / kObjectSize, kObjectSize);
    read_models(g_map_objects.data(), static_cast<int32_t>(g_map_objects.size()) / kObjectSize, kObjectSize);
    read_ground();
    g_map_value = D_003F7368;
    if (g_map_value) D_003F7368 = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&g_map));
}

void with_original_map(void (*print)()) {
    const int32_t map = D_003F7368;
    D_003F7368 = g_map_value;
    print();
    D_003F7368 = map;
}

void print_world() {
    // Os objetos com o campo do descritor como no original.
    std::vector<uint8_t> objects = g_map_objects;
    for (const WaterDesc& desc : g_descs) std::memcpy(&objects[desc.object * kObjectSize], &desc.original, 4);
    for (const LightDesc& desc : g_light_descs) std::memcpy(&objects[desc.object * kObjectSize], &desc.original, 4);
    restore_emitter_fields(objects.data(), kObjectSize);
    restore_model_fields(objects.data(), kObjectSize);
    std::printf("mundo %u %u %u %d %d %d %u", bits(D_006BC900.x), bits(D_006BC900.y), bits(D_006BC900.z),
                D_003F8535, D_003F7D24, static_cast<int>(D_003FAA68 - D_003FAA64), fnv(objects.data(), objects.size()));
    // A fila de reuso, os donos e a superfície de cada descritor.
    std::printf(" fila %d %d", water_number(D_003FB16C), water_number(D_003FB170));
    for (const Water& water : g_waters) {
        const Water* links[2];
        std::memcpy(links, water.pad1298, sizeof links);
        const int owner = water.object ? static_cast<int>((reinterpret_cast<const uint8_t*>(water.object) -
                                                           g_map_objects.data()) / kObjectSize)
                                       : -1;
        std::printf(" %d,%d,%d,%d", owner, water.time, water_number(links[0]), water_number(links[1]));
    }
    for (const WaterDesc& desc : g_descs) std::printf(" %d", water_number(desc.data.water));
    std::printf("\n");
    print_lights();
    print_particles();
    print_models();
    print_ground();
}

}  // namespace jlh::game
