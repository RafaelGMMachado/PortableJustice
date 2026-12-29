// Os caminhos dos personagens. A tarefa "pathFinding" (FUN_001960e8), os pedidos (FUN_00196028, FUN_00196070), a busca (A* na
// grade da fase) e a criação do sistema são o C de decomp/src.
//
// A tarefa "plotroute" (FUN_00117188) também está aqui: atende outra fila de pedidos (FUN_001b6ee0), que ficou sem uso. Nenhuma
// função do executável põe um pedido nela, só FUN_001bd5b8 a esvazia. Por isso a busca dela (FUN_001b6540 e os quatro filtros)
// não foi portada: se alguém a chamar, o programa para com um aviso.
//
// Nativo:
// - no console, os nós da busca ficam na memória rápida do processador, copiada para a RAM e de volta por DMA (FUN_0017d3c8 e
//   FUN_0017d318). No PC ela é um bloco comum, que ninguém mais usa: basta a contagem de quem entrou;
// - o relógio (FUN_0031c7c0), que limita quantos passos cabem no quadro, anda um tanto fixo por leitura, como no teste.
//
// Provisório: no quadro do jogo ninguém pede caminhos, porque a lógica dos personagens não foi portada; a grade e os atores do
// comando "caminhos" vêm do caso.
#include "pathfinding.hpp"

#include <xmmintrin.h>

#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <vector>

#include "case_io.hpp"
#include "globals.hpp"

extern "C" char D_006C7400[0x80];

namespace jlh::game {
namespace {

struct Node;
struct Pool {
    void *chunks, *free;
    int32_t count, size, align, limit, chunk_count, used, peak;
    char name[0x20];
    const VtableEntry* vtable;
    int32_t saved, block, bytes, users;
};
static_assert(offsetof(Pool, vtable) == 0x44 && offsetof(Pool, users) == 0x54);
struct Node {
    int32_t total, cost, left;
    int16_t x, y;
    int32_t cell, count;
    Node *parent, *next, *neighbours[8];
};
static_assert(sizeof(Node) == 0x40);
struct Search {
    int32_t start[2], goal[2], from, to, f18;
    int16_t limit;
    uint8_t mode, f1f;
    int32_t blocked;
    Node *open, *closed;
    void* list;
    Node* best;
    void* stack;
};
static_assert(sizeof(Search) == 0x38);
struct Slot {
    uint8_t playing, pad[3];
    ActorLink* target;
    Search* search;
    int32_t fC, count, first, last;
    float points[16][3];
};
static_assert(sizeof(Slot) == 0xDC);
struct Request {
    ActorLink* target;
    float point[3];
    ActorLink* other;
    uint16_t mask;
    uint8_t flag, kind;
};
struct Queue {
    Request entries[10];
    int32_t head, tail, count;
};
struct Manager {
    Slot* slots;
    Queue* queue;
    int32_t count, next;
};

struct Grid {
    uint8_t pad0[0x28];
    int32_t x, y, width, height;
    uint32_t* cells;
};
static_assert(offsetof(Grid, cells) == 0x38);
Grid g_grid;
std::vector<uint32_t> g_cells;  // com uma folga antes e depois: marcar uma célula vizinha pode sair da grade

// O personagem falso: posição, ângulo, raio e tamanho, e quem recebe o caminho pronto. O console soma a cada `this` o
// deslocamento da tabela de métodos; aqui, cada um tem o seu.
struct Actor {
    const VtableEntry* vtable;
    uint8_t pad4[0x14];
    float size[2];
    ActorLink* links;  // quem aponta para ele
    uint8_t pad24[0x2C];
    uint64_t flags;
    float position[3], radius;
    int32_t angle, owner;
};
static_assert(offsetof(Actor, size) == 0x18 && offsetof(Actor, links) == 0x20 && offsetof(Actor, flags) == 0x50);
std::vector<Actor> g_actors;
constexpr int delta(int method) { return 8 * method; }

int actor_number(const void* actor) {
    return actor == D_006C7400 ? -1 : static_cast<int>(static_cast<const Actor*>(actor) - g_actors.data());
}
Actor* shifted(void* self, int method) { return reinterpret_cast<Actor*>(static_cast<char*>(self) - delta(method)); }
float* actor_position(void* self) { return shifted(self, 1)->position; }
int32_t actor_angle(void* self) { return shifted(self, 3)->angle; }
float actor_radius(void* self) { return shifted(self, 5)->radius; }
int32_t actor_owner(void* self) { return shifted(self, 19)->owner; }
void* actor_body(void* self) { return shifted(self, 36); }
void* actor_legs(void* self) { return shifted(self, 12); }
void actor_walk(void* self, const float (*points)[3], int32_t count) {
    g_log += " anda" + std::to_string(actor_number(shifted(self, 6))) + (points ? ":" : "/") + std::to_string(count);
    for (int32_t i = 0; points && i < count; ++i)
        for (int k = 0; k < 3; ++k) g_log += "," + std::to_string(bits(points[i][k]));
}
struct Methods {
    VtableEntry table[37] = {};
    Methods() {
        table[1] = {delta(1), 0, reinterpret_cast<void*>(actor_position)};
        table[3] = {delta(3), 0, reinterpret_cast<void*>(actor_angle)};
        table[5] = {delta(5), 0, reinterpret_cast<void*>(actor_radius)};
        table[6] = {delta(6), 0, reinterpret_cast<void*>(actor_walk)};
        table[12] = {delta(12), 0, reinterpret_cast<void*>(actor_legs)};
        table[19] = {delta(19), 0, reinterpret_cast<void*>(actor_owner)};
        table[36] = {delta(36), 0, reinterpret_cast<void*>(actor_body)};
    }
} const g_methods;

struct Link {
    Link *next, **previous, *other;
    void* object;
};
Link g_links[300];
uint32_t g_clock, g_tick;

uint32_t crc32(const void* data, size_t size) {
    static const auto table = [] {
        std::vector<uint32_t> values(256);
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t v = i;
            for (int k = 0; k < 8; ++k) v = v & 1 ? 0xEDB88320 ^ v >> 1 : v >> 1;
            values[i] = v;
        }
        return values;
    }();
    uint32_t crc = ~0u;
    for (size_t i = 0; i < size; ++i) crc = table[(crc ^ static_cast<const uint8_t*>(data)[i]) & 0xFF] ^ crc >> 8;
    return ~crc;
}
int target_number(const ActorLink* link) {
    if (!link) return -1;
    const auto* actor = static_cast<const Actor*>(reinterpret_cast<const Link*>(link)->object);
    return actor ? static_cast<int>(actor - g_actors.data()) : -2;
}

}  // namespace
}  // namespace jlh::game

using namespace jlh::game;

extern "C" {
int32_t FUN_00196028(Actor* actor, float* point, int32_t mask, int32_t flag);
int32_t FUN_00196070(Actor* actor, Actor* target, int32_t mask, int32_t flag);
void FUN_00174b78(ActorLink** link);
void FUN_001960b8();
void FUN_00196580();
void FUN_00193cc0();
void* FUN_0017d480(Pool* pool, int32_t size);
void FUN_0017d4e0(Pool* pool);
void* func_0017CB50(Pool* pool, int32_t size);
void FUN_0017cb78(Pool* pool, void* block);

// "plotroute"
struct RouteRequest {
    void* grid;
    float from[3], to[3], radius;
    int32_t* out;
    int32_t limit;
    ActorLink* owner;  // nulo = cancelado
    int32_t kind;
};
static_assert(sizeof(RouteRequest) == 0x30);
RouteRequest D_006BD750[128];
int8_t D_003F857C;                       // ligado
int32_t D_003F8580, D_003F8584;          // passos da busca, célula inicial da anterior
int32_t D_003F8588, D_003F858C;          // fim e começo da fila
int32_t D_003F8590, D_003FB17C;          // busca em andamento, frente de onda atual
void* D_003FB140;                        // filtro
float D_003FB160, D_003FB164, D_003FB180, D_003FB188, D_003FB190;
void *D_003FB184, *D_003FB18C;
float D_006BEF50[3];
int32_t D_006BFDB8[4][512], D_006C1DB8[4];
uint32_t g_frame_timer;                  // o contador 0 do console, que mede o quadro
uint32_t frame_timer() { return g_frame_timer; }
void unused_route(const char* name) {
    std::fprintf(stderr, "%s: a busca de plotroute não foi portada, porque o jogo nunca a pede\n", name);
    std::abort();
}
#define UNUSED_ROUTE(name) \
    int32_t name() {       \
        unused_route(#name); \
        return 0;          \
    }
UNUSED_ROUTE(FUN_001b6540)
UNUSED_ROUTE(func_001B6B90)
UNUSED_ROUTE(FUN_001b6be0)
UNUSED_ROUTE(FUN_001b6cc8)
UNUSED_ROUTE(FUN_001b6dc8)
#undef UNUSED_ROUTE

alignas(16) uint8_t g_fast_memory[0x4000];
void* D_003F7CD8 = g_fast_memory;
Manager* D_003F7EB8;
int32_t D_003F7EBC, D_003F7EC0, D_003F7EC4;
int32_t D_003FBF54;  // o relógio na partida
int8_t D_003F8451;   // alguma coisa que adia os passos da busca (hipótese)
extern const char D_003D1F80[], D_003D1FD8[], D_003D1FF0[], D_003D2028[], D_003D2040[];
const char D_003D1F80[] = "", D_003D1FD8[] = "", D_003D1FF0[] = "";  // nomes dos blocos de memória
const char D_003D2028[] = "*** QUEUE IS FULL ***\n", D_003D2040[] = "*** TRYING TO DEQUEUE AN EMPTY QUEUE ***\n";
extern const int32_t D_003D1F98[8], D_003D1FB8[8], D_003D2110[24], D_003D2170[24];
extern const float D_003D20B0[12], D_003D20E0[12];
const int32_t D_003D1F98[8] = {-1, 0, 1, 1, 1, 0, -1, -1}, D_003D1FB8[8] = {-1, -1, -1, 0, 1, 1, 1, 0};
const int32_t D_003D2110[24] = {-24, 0, 24, 24, 24, 0, -24, -24, -48, -24, 0, 24, 48, 48, 48, 48, 48, 24, 0, -24, -48, -48, -48, -48};
const int32_t D_003D2170[24] = {-24, -24, -24, 0, 24, 24, 24, 0, -48, -48, -48, -48, -48, -24, 0, 24, 48, 48, 48, 48, 48, 24, 0, -24};
const float D_003D20B0[12] = {1.0f, 0.866025388f, 0.5f, 0.0f, -0.5f, -0.866025388f, -1.0f, -0.866025388f, -0.5f, 0.0f, 0.5f, 0.866025388f};
const float D_003D20E0[12] = {0.0f, 0.5f, 0.866025388f, 1.0f, 0.866025388f, 0.5f, 0.0f, -0.5f, -0.866025388f, -1.0f, -0.866025388f, -0.5f};

const VtableEntry g_node_pool[4] = {{}, {}, {0, 0, reinterpret_cast<void*>(FUN_0017d480)}, {0, 0, reinterpret_cast<void*>(FUN_0017d4e0)}};
const VtableEntry g_stack_pool[4] = {{}, {}, {0, 0, reinterpret_cast<void*>(func_0017CB50)}, {0, 0, reinterpret_cast<void*>(FUN_0017cb78)}};
Pool D_00667880 = {nullptr, nullptr, 0xF1, 0x40, 1, -1, 0, 0, 0, "", g_node_pool, 0, 0, 0, 0};
Pool D_006678D8 = {nullptr, nullptr, 0x1E0, 8, 1, -1, 0, 0, 0, "", g_stack_pool, 0, 0, 0, 0};

void FUN_0017d3c8(Pool* pool) { ++pool->users; }
void FUN_0017d318(Pool* pool) { --pool->users; }
void FlushCache(int32_t) {}
void FUN_0017b458(void* block) { std::free(block); }
int32_t FUN_0031c7c0() { return static_cast<int32_t>(g_clock += g_tick); }

// As contas em double do console são por software e arredondam para o mais próximo.
double FUN_0036dc90(double value) {
    const unsigned mode = _MM_GET_ROUNDING_MODE();
    _MM_SET_ROUNDING_MODE(_MM_ROUND_NEAREST);
    volatile double in = value, out = std::sqrt(in);
    _MM_SET_ROUNDING_MODE(mode);
    return out;
}
double FUN_00344f40(double a, double b) {
    const unsigned mode = _MM_GET_ROUNDING_MODE();
    _MM_SET_ROUNDING_MODE(_MM_ROUND_NEAREST);
    volatile double x = a, y = b, sum = x + y;
    _MM_SET_ROUNDING_MODE(mode);
    return sum;
}
int32_t FUN_00345630(double value) { return static_cast<int32_t>(value); }
}

namespace jlh::game {
namespace {

void print_nodes(const Node* node) {
    std::vector<int32_t> data;
    for (; node; node = node->next)
        for (const int32_t value : {node->total, node->cost, node->left, int32_t{node->x}, int32_t{node->y}, node->cell, node->count,
                                    node->parent ? node->parent->cell : -1})
            data.push_back(value);
    std::printf(" %zu:%08x", data.size() / 8, crc32(data.data(), data.size() * 4));
}

void print_all() {
    std::printf("eventos%s\n", g_log.c_str());
    const Manager& manager = *D_003F7EB8;
    const Queue& queue = *manager.queue;
    std::printf("gerente %d %d %d %d %d", manager.count, manager.next, queue.head, queue.tail, queue.count);
    for (const Request& r : queue.entries)
        std::printf(" %d,%u,%u,%u,%d,%d,%d,%d", target_number(r.target), bits(r.point[0]), bits(r.point[1]), bits(r.point[2]),
                    target_number(r.other), r.mask, r.flag, r.kind);
    std::printf("\nvagas");
    for (int i = 0; i < 15; ++i) {
        const Slot& slot = manager.slots[i];
        const Search& s = *slot.search;
        std::printf(" %d,%d,%d,%d,%d,%08x", slot.playing, target_number(slot.target), slot.count, slot.first, slot.last,
                    crc32(slot.points, sizeof slot.points));
        std::printf(" %d,%d,%d,%d,%d,%d,%d,%d,%d,%d", s.start[0], s.start[1], s.goal[0], s.goal[1], s.from, s.to, s.limit, s.mode,
                    s.blocked, s.open || s.closed ? s.best->cell : -1);
        print_nodes(s.open);
        print_nodes(s.closed);
    }
    std::printf("\nnos");
    for (const Pool& pool : {D_00667880, D_006678D8})
        std::printf(" %d,%d,%d,%d,%d", pool.chunk_count, pool.used, pool.peak, pool.bytes, pool.users);
    std::printf(" %d,%d,%d %u\n", D_003F7EBC, D_003F7EC0, D_003F7EC4, g_clock);
    std::printf("grade %08x\n", crc32(g_cells.data(), g_cells.size() * 4));
}

}  // namespace

void read_paths_state() {
    D_003F857C = static_cast<int8_t>(next());
    D_003F8588 = next(0, 127);
    D_003F858C = next(0, 127);
    g_frame_timer = static_cast<uint32_t>(next());
    const int32_t slot = next(-1, 14);  // a próxima vaga a atender; -1 = o sistema não existe
    if (slot < 0) return;
    FUN_001960b8();
    D_003F7EB8->next = slot;
}
void print_paths_state() {
    std::printf("rotas %d %d %d\n", D_003F8588, D_003F858C, D_003F8590);
    if (D_003F7EB8)
        std::printf("caminhos %d %d %d\n", D_003F7EB8->count, D_003F7EB8->next, D_003F7EB8->queue->count);
    else
        std::printf("caminhos\n");
}

int32_t run_doubles() {
    for (int32_t count = next(0, 100000); g_ok && count > 0; --count) {
        const auto a = __builtin_bit_cast(double, next_wide()), b = __builtin_bit_cast(double, next_wide());
        const auto root = __builtin_bit_cast(uint64_t, FUN_0036dc90(a)), sum = __builtin_bit_cast(uint64_t, FUN_00344f40(a, b));
        std::printf("%016llx %016llx %d\n", static_cast<unsigned long long>(root), static_cast<unsigned long long>(sum), FUN_00345630(b));
    }
    return g_ok ? 0 : 1;
}

int32_t run_paths() {
    Camera camera{};
    D_003FABF8 = &camera;
    D_003FAC4C = D_003FAC48 = D_003FAB24 = D_003F6E08 = 0;
    for (int i = 0; i + 1 < 300; ++i) g_links[i].next = &g_links[i + 1];
    D_003FADE4 = reinterpret_cast<ActorLink*>(&g_links[0]);
    g_grid.x = next();
    g_grid.y = next();
    g_grid.width = next(1, 4096);
    g_grid.height = next(1, 4096);
    const int32_t margin = 6 * g_grid.width;
    g_cells.resize(static_cast<size_t>(g_grid.width) * g_grid.height + 2 * margin);
    read_bytes(reinterpret_cast<uint8_t*>(g_cells.data()), g_cells.size() * 4);
    g_grid.cells = g_cells.data() + margin;
    D_003F7368 = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&g_grid));
    D_003FAA60 = next();
    D_003FBF54 = next();
    g_clock = static_cast<uint32_t>(next());
    g_actors.resize(next(1, 100));
    for (Actor& actor : g_actors) {
        actor.vtable = g_methods.table;
        for (float& v : actor.position) v = next_float();
        actor.radius = next_float();
        actor.angle = next();
        actor.flags = next_wide();
        for (float& v : actor.size) v = next_float();
        actor.owner = next();
    }
    // Uma referência vazia dá o ator nenhum: no jogo, raio 24, dono 1 e o resto zero.
    static_assert(sizeof(Actor) <= sizeof D_006C7400);
    auto& nobody = *new (D_006C7400) Actor{};
    nobody.vtable = g_methods.table;
    nobody.radius = 24.0f;
    nobody.owner = 1;
    float nowhere[3] = {};
    const int32_t alone = FUN_00196028(&g_actors[0], nowhere, 0, 0);  // sem o sistema, os pedidos dizem que deu certo
    std::printf("antes %d %d\n", alone, FUN_00196070(&g_actors[0], &g_actors[0], 0, 0));
    FUN_001960b8();
    const auto actor = [] { return &g_actors[next(0, static_cast<int32_t>(g_actors.size()) - 1)]; };
    for (int32_t steps = next(0, 10000); g_ok && steps > 0; --steps) {
        g_log.clear();
        g_tick = static_cast<uint32_t>(next());
        for (int32_t count = next(0, 1000); g_ok && count > 0; --count) {
            const int32_t kind = next(1, 9);
            if (kind == 1) {
                Actor* who = actor();
                float point[3];
                for (float& v : point) v = next_float();
                const int32_t mask = next(), flag = next();
                g_log += " pede" + std::to_string(FUN_00196028(who, point, mask, flag));
            } else if (kind == 2) {
                Actor *who = actor(), *target = actor();
                const int32_t mask = next(), flag = next();
                g_log += " segue" + std::to_string(FUN_00196070(who, target, mask, flag));
            } else if (kind == 3) {
                FUN_00174b78(&actor()->links);
            } else if (kind == 4) {
                Actor* who = actor();
                for (float& v : who->position) v = next_float();
            } else if (kind == 5) {
                FUN_00196580();
            } else if (kind == 6) {
                D_003F8451 = static_cast<int8_t>(next());
            } else if (kind == 7) {
                FUN_00193cc0();
            } else if (kind == 8) {
                const int32_t cell = next(0, g_grid.width * g_grid.height - 1);
                g_grid.cells[cell] = static_cast<uint32_t>(next());
            } else {
                camera.mode = next();
            }
        }
        if (!g_ok) break;
        FUN_001960e8();
        print_all();
    }
    return g_ok ? 0 : 1;
}

}  // namespace jlh::game
