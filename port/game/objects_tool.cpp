// objects_tool: exercita as tarefas de objetos do jogo fora do jogo.
//   objects_tool selftest     ordem de atualização, remoção no meio da lista, corte pela câmera e ordem de desenho
//   objects_tool run < caso   quadros de "gameSetObjectVis", "runObjects" e "drawObjects" com objetos falsos
//   objects_tool sort < caso  a ordenação da libc do console
// O formato dos casos está em tests/test_port_objects.py. O código das tarefas vem de decomp/src.
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "cxx_runtime.hpp"
#include "ee_float.hpp"
#include "libc.hpp"

namespace {

constexpr int kGrid = 120, kPads = 4, kPlayers = 4;

struct Vec3 {
    float x, y, z;
};
struct Plane {
    float x, y, z, w;
};

struct Object;

// Nó de uma lista de objetos. `previous` aponta para o ponteiro que leva ao nó (a cabeça da lista ou outro nó).
struct Node {
    Node* next;
    Node** previous;
    Node* sub;
    Object* object;
};

// O que as tarefas leem de um objeto do jogo; o resto é do objeto falso.
struct Object {
    const VtableEntry* vtable;
    uint8_t pad4[0xC];
    uint8_t radius, height;
    uint8_t pad12[0x1A];
    int32_t name;
    uint8_t pad30[0x20];
    uint64_t flags;
    const VtableEntry* model_vtable;  // o modelo falso começa aqui
    uint32_t key, colour;
    Vec3 position;
    int32_t target;  // ao ser atualizado, tira este objeto das listas; 0 = nenhum
    std::vector<Node*> nodes;
};
static_assert(offsetof(Object, radius) == 0x10 && offsetof(Object, name) == 0x2C && offsetof(Object, flags) == 0x50);

struct Player {
    uint8_t pad0[0xC];
    float health;
    uint8_t pad10[0x5C];
    Object* actor;
    int32_t busy;
    uint8_t pad74[0x44];
};
static_assert(sizeof(Player) == 0xB8 && offsetof(Player, actor) == 0x6C);

struct Rumble {
    int32_t x0, active;
    uint8_t pad8[0x24];
    int32_t frames;
    float strength, step;
};
static_assert(sizeof(Rumble) == 0x38);

struct Shake {
    int32_t camera;
    float seconds, base, delta, strength;
    int32_t frame, attack_end, peak_end;
};

struct Camera {
    uint8_t pad0[0x34];
    int32_t mode;
};

struct DrawEntry {
    uint32_t key;
    Object* object;
    int8_t layer;
};
struct LateEntry {
    Object* object;
    int32_t layer;
};

struct FreeHooks {
    void *a, *b;
    void (*release)(void*);
};

}  // namespace

extern "C" {
// Código de decomp/src.
void FUN_00160310();   // gameSetObjectVis
void FUN_00183a58();   // runObjects
void func_001831D8();  // drawObjects

// Globais do jogo que o subsistema usa.
int32_t D_003F736C;   // contador de quadros
int32_t D_003F7C90;   // blocos usados do heap geral
int32_t D_003F7D9C;   // blocos livres, medidos a cada 64 quadros
int8_t D_003F7D52;    // hipótese: cena controlada pelo jogo
uint64_t D_003F7D88;  // objetos com uma destas flags ficam fora das listas
int32_t D_003F786C;   // jogo pausado
int32_t D_003F6ECC, D_003F798C;  // outras duas formas de pausa
Vec3 D_006BC900;      // ponto de referência das distâncias
float D_006BC8F8[2];  // altura do centro do volume de desenho
int8_t D_003F7D90;    // desenho de objetos ligado
int8_t D_003F7D24;    // camada do objeto que está sendo desenhado
uint8_t D_003F7D91;   // resultado do modo de câmera
int32_t D_003F7318;   // capacidade do buffer de desenho
char *D_003FAA64, *D_003FAA68;  // começo e posição atual do buffer de desenho
int32_t D_003F7370;
Camera* D_003FABF8;
int32_t D_003F85F8;   // quantidade de jogadores
Player D_006C2D60[kPlayers];
int8_t D_003FAF64;    // quantidade de posições em D_005CE810
Vec3 D_005CE810[kPlayers];
Node* D_003FAF40;               // atualizados em todo quadro
Node* D_005CE840[15];           // um grupo por quadro
Node* D_005CE880[60];
Node* D_003FAF50;               // a destruir
Node* D_003FAF58;               // desenhados sempre, por último
Node* D_005CE970[kGrid][kGrid];  // por célula do mapa
Node* D_005DCA70[kGrid][kGrid];  // por célula, os que podem ser descartados
Plane D_006BEF60[6], D_006BF008[6];  // volume de desenho e volume sem recorte
int8_t D_006C1DC8[6][3], D_006C1DE0[6][3];  // canto mais distante em cada plano
uint8_t D_003FAF70;        // fila de desenho: quantidade, ordem e itens
uint8_t D_005EAD70[256];
DrawEntry D_005EAE70[256];
int32_t D_003F7DA0;        // desenhados depois da fila (transparentes)
LateEntry D_005EAB70[64];
Shake* D_003F7EE0;         // tremor de câmera em andamento
float D_003FAC08;
int32_t D_003FABF4;        // jogadores com controle
int32_t D_003FABE8[2];
int8_t D_003FB1C8[kPads];  // controle de cada jogador
int32_t D_003F7DF8;        // vibração ligada
Rumble D_005ECA50[kPads];
FreeHooks* D_003FAEEC;     // free externo: aqui, só registra a chamada
int32_t D_003F7CB0;
uint8_t D_005CE3C0[0x48], D_005CE6D8[0x48];  // heaps, sem uso com o free externo

// Mensagens de depuração (descartadas) e rótulo do heap.
extern const char D_003D1C28[] = "", D_003D1BB8[] = "", D_003D1560[] = "", D_003F7CA8[] = "", D_003F7CA0[] = "";
}

namespace {

std::vector<Object> g_objects;
std::string g_events;
int32_t g_draw_cost;  // quanto cada desenho ocupa do buffer

int id(const Object* object) { return object ? static_cast<int>(object - g_objects.data()) + 1 : 0; }

void event(char kind, const Object* object) {
    g_events += ' ';
    g_events += kind + std::to_string(id(object));
}

void unlink(Object& object) {
    for (Node* node : object.nodes) {
        if (node->previous) *node->previous = node->next;
        if (node->next) node->next->previous = node->previous;
        node->next = nullptr;
        node->previous = nullptr;
    }
}

Vec3* object_position(Object* object) { return &object->position; }
void object_destroy(Object* object, int32_t) {
    event('x', object);
    unlink(*object);
}
void object_update(Object* object) {
    event('u', object);
    if (object->target) unlink(g_objects[object->target - 1]);
}
void object_draw(Object* object) {
    event('d', object);
    g_events += ':' + std::to_string(D_003F7D24);
    D_003FAA68 += 8 * g_draw_cost;
}
void* object_model(Object* object) { return &object->model_vtable; }
Object* from_model(void* model) {
    return reinterpret_cast<Object*>(static_cast<uint8_t*>(model) - offsetof(Object, model_vtable));
}
uint32_t model_key(void* model) { return from_model(model)->key; }
uint32_t model_colour(void* model) { return from_model(model)->colour; }

struct Vtables {
    VtableEntry object[40] = {}, model[11] = {};
    Vtables() {
        object[1].function = reinterpret_cast<void*>(object_position);
        object[21].function = reinterpret_cast<void*>(object_destroy);
        object[23].function = reinterpret_cast<void*>(object_update);
        object[24].function = reinterpret_cast<void*>(object_draw);
        object[39].function = reinterpret_cast<void*>(object_model);
        model[2].function = reinterpret_cast<void*>(model_key);
        model[10].function = reinterpret_cast<void*>(model_colour);
    }
} const g_vtables;

FreeHooks g_hooks = {nullptr, nullptr, [](void*) { g_events += " free"; }};
Camera g_camera;
Shake g_shake;

// As listas de um caso, pelo número usado nele.
struct ListTable {
    Node** heads;
    int count;
} const kLists[] = {{&D_003FAF40, 1}, {D_005CE840, 15}, {D_005CE880, 60}, {&D_005CE970[0][0], kGrid * kGrid},
                    {&D_005DCA70[0][0], kGrid * kGrid}, {&D_003FAF50, 1}, {&D_003FAF58, 1}};

void start_objects(size_t count) {
    g_objects.assign(count, Object{});
    for (Object& object : g_objects) {
        object.vtable = g_vtables.object;
        object.model_vtable = g_vtables.model;
    }
    D_003FABF8 = &g_camera;
    D_003FAEEC = &g_hooks;
}

void append(Node** head, Object& object) {  // no fim da lista
    while (*head) head = &(*head)->next;
    Node* node = new Node{nullptr, head, nullptr, &object};
    *head = node;
    object.nodes.push_back(node);
}

bool g_ok = true;  // falso se o caso acabou antes da hora ou tem valor inválido

int32_t next() {
    long long value = 0;
    if (g_ok && std::scanf("%lld", &value) != 1) g_ok = false;
    return static_cast<int32_t>(value);
}
int32_t next(int32_t low, int32_t high) {
    const int32_t value = next();
    if (value < low || value > high) g_ok = false;
    return g_ok ? value : low;
}
float next_float() {
    const int32_t bits = next();
    return __builtin_bit_cast(float, bits);
}
Vec3 next_vec3() {
    Vec3 v;
    v.x = next_float();
    v.y = next_float();
    v.z = next_float();
    return v;
}
uint64_t next_wide() {
    const auto low = static_cast<uint32_t>(next());
    return static_cast<uint64_t>(static_cast<uint32_t>(next())) << 32 | low;
}
uint32_t bits(float value) { return __builtin_bit_cast(uint32_t, value); }

void read_volume(Plane* planes, int8_t (*corners)[3]) {
    for (int i = 0; i < 6; ++i) {
        planes[i].x = next_float();
        planes[i].y = next_float();
        planes[i].z = next_float();
        planes[i].w = next_float();
    }
    for (int i = 0; i < 18; ++i) corners[i / 3][i % 3] = static_cast<int8_t>(next(0, 1));
}

int read_case() {  // devolve a quantidade de quadros
    D_003F736C = next();
    D_003F7D9C = next();
    D_003F7C90 = next();
    D_003F7D52 = static_cast<int8_t>(next());
    D_003F7D88 = next_wide();
    D_003F786C = next();
    D_003F6ECC = next();
    D_003F798C = next();
    D_006BC900 = next_vec3();
    D_006BC8F8[0] = next_float();
    D_003F7D90 = static_cast<int8_t>(next());
    D_003F7318 = next();
    D_003FAA68 = D_003FAA64 + 8 * next();
    g_draw_cost = next();
    const int32_t mode = next();
    read_volume(D_006BEF60, D_006C1DC8);
    read_volume(D_006BF008, D_006C1DE0);
    const int32_t objects = next(0, 20000);
    start_objects(objects);
    g_camera.mode = mode;
    for (Object& object : g_objects) {
        object.position = next_vec3();
        object.flags = next_wide();
        object.radius = static_cast<uint8_t>(next());
        object.height = static_cast<uint8_t>(next());
        object.key = static_cast<uint32_t>(next());
        object.colour = static_cast<uint32_t>(next());
        object.target = next(0, objects);
    }
    for (int32_t lists = next(); g_ok && lists > 0; --lists) {
        const ListTable& table = kLists[next(0, 6)];
        Node** head = table.heads + next(0, table.count - 1);
        for (int32_t count = next(); g_ok && count > 0; --count) {
            const int32_t object = next(1, objects);
            if (g_ok) append(head, g_objects[object - 1]);
        }
    }
    D_003F85F8 = next(0, kPlayers);
    for (int i = 0; i < D_003F85F8; ++i) {
        const int32_t actor = next(0, objects);
        D_006C2D60[i].actor = actor ? &g_objects[actor - 1] : nullptr;
        D_006C2D60[i].health = next_float();
        D_006C2D60[i].busy = next();
    }
    D_003FABF4 = next(0, 2);
    for (int32_t& player : D_003FABE8) player = next(0, kPlayers - 1);
    for (int8_t& pad : D_003FB1C8) pad = static_cast<int8_t>(next(0, kPads - 1));
    D_003F7DF8 = next();
    for (Rumble& rumble : D_005ECA50) {
        rumble.active = next();
        rumble.frames = next();
        rumble.strength = next_float();
        rumble.step = next_float();
    }
    D_003FAC08 = next_float();
    if (next()) {
        D_003F7EE0 = &g_shake;
        g_shake.camera = next();
        g_shake.seconds = next_float();
        g_shake.base = next_float();
        g_shake.delta = next_float();
        g_shake.strength = next_float();
        g_shake.frame = next();
        g_shake.attack_end = next();
        g_shake.peak_end = next();
    }
    return next(0, 100000);
}

void frame() {
    g_events.clear();
    FUN_00160310();
    g_events += " |";
    FUN_00183a58();
    g_events += " |";
    func_001831D8();
    ++D_003F736C;
}

void print_state() {
    std::printf("eventos%s\n", g_events.c_str());
    std::printf("estado %d %d %d %d %d", D_003F7D91, D_003FAF64, D_003F7D9C, D_003F7D24, D_003F7DA0);
    for (int i = 0; i < D_003FAF64; ++i)
        std::printf(" %u,%u,%u", bits(D_005CE810[i].x), bits(D_005CE810[i].y), bits(D_005CE810[i].z));
    std::printf("\nfila");
    for (int i = 0; i < D_003FAF70; ++i) {
        const DrawEntry& entry = D_005EAE70[i];
        std::printf(" %d:%u,%d,%d", D_005EAD70[i], entry.key, id(entry.object), entry.layer);
    }
    std::printf("\ntremor %u", bits(D_003FAC08));
    if (D_003F7EE0)
        std::printf(" %u,%u,%d", bits(D_003F7EE0->delta), bits(D_003F7EE0->strength), D_003F7EE0->frame);
    for (const Rumble& rumble : D_005ECA50)
        std::printf(" %d,%u,%u", rumble.frames, bits(rumble.strength), bits(rumble.step));
    std::printf("\n");
}

void print_lists() {
    for (int table = 0; table < 7; ++table)
        for (int i = 0; i < kLists[table].count; ++i) {
            Node** link = &kLists[table].heads[i];
            if (!*link) continue;
            std::printf("lista %d,%d", table, i);
            for (; *link; link = &(*link)->next)
                std::printf(" %d%s", id((*link)->object), (*link)->previous == link ? "" : "!");
            std::printf("\n");
        }
}

int run() {
    const int frames = read_case();
    if (!g_ok) {
        std::fprintf(stderr, "caso inválido\n");
        return 1;
    }
    for (int i = 0; i < frames; ++i) {
        frame();
        print_state();
    }
    print_lists();
    return 0;
}

std::vector<uint32_t> g_keys;

int sort() {  // ordena índices de um byte pela chave, como a fila de desenho
    g_keys.resize(next(0, 256));
    std::vector<uint8_t> order;
    for (uint32_t& key : g_keys) {
        key = static_cast<uint32_t>(next());
        order.push_back(static_cast<uint8_t>(order.size()));
    }
    if (!g_ok) return 1;
    FUN_00377160(order.data(), static_cast<uint32_t>(order.size()), 1, [](const void* a, const void* b) {
        const uint32_t x = g_keys[*static_cast<const uint8_t*>(a)], y = g_keys[*static_cast<const uint8_t*>(b)];
        return x < y ? -1 : x > y;
    });
    for (uint8_t i : order) std::printf("%d ", i);
    std::printf("\n");
    return 0;
}

int g_failures = 0;

void check(bool ok, const char* name) {
    std::printf("%s %s\n", ok ? "ok" : "FALHOU", name);
    if (!ok) ++g_failures;
}

int selftest() {
    start_objects(6);
    auto object = [](int number) -> Object& { return g_objects[number - 1]; };
    D_003F7318 = 100000;
    D_003F7D9C = 1000;
    D_003F7D88 = 0x100;
    D_003F736C = 1;
    for (int i = 1; i <= 4; ++i) append(&D_003FAF40, object(i));
    append(&D_005CE840[1], object(5));
    append(&D_005CE880[2], object(6));
    object(2).flags = 0x100;
    object(3).target = 4;
    frame();
    check(g_events == " | u1 u3 u5 |", "atualiza na ordem; pula a flag excluída e quem saiu da lista no meio do laço");
    frame();
    check(g_events == " | u1 u3 u6 |", "os grupos de 15 e de 60 quadros se revezam");
    D_003F786C = 1;
    frame();
    check(g_events == " | |", "jogo pausado: ninguém é atualizado");
    append(&D_003FAF50, object(1));
    frame();
    check(g_events == " | x1 |" && !D_003FAF50 && D_003FAF40->object == &object(2), "a lista de destruição é esvaziada");

    // Planos que aceitam x até 1000; os outros cinco aceitam tudo.
    for (Plane* planes : {D_006BEF60, D_006BF008})
        for (int i = 0; i < 6; ++i) planes[i] = i ? Plane{0, 0, 0, 1} : Plane{-1, 0, 0, 1000};
    D_003F7D90 = 1;
    auto place = [&](int number, float x, uint32_t key, uint32_t colour) {
        object(number).position = {x, 0, 0};
        object(number).radius = 10;
        object(number).key = key;
        object(number).colour = colour;
        append(&D_005CE970[60][(static_cast<int>(x) + 15360) / 256], object(number));
    };
    place(3, 100, 30, 0);
    place(4, 200, 10, 0x80000000);
    place(5, 995, 20, 0);
    place(6, 5000, 5, 0);
    append(&D_003FAF58, object(1));
    frame();
    check(g_events == " | | d5:1 d3:0 d4:0 d1:1", "corta, ordena pela chave, deixa transparentes e fixos para o fim");
    D_003F7318 = 2999;
    frame();
    check(g_events == " | |", "sem espaço no buffer, nada é desenhado");
    std::printf("%s\n", g_failures ? "resultado: FALHA" : "resultado: ok");
    return g_failures ? 1 : 0;
}

}  // namespace

int main(int argc, char** argv) {
    use_ee_float_rounding();
    const std::string command = argc >= 2 ? argv[1] : "";
    if (command == "selftest") return selftest();
    if (command == "run") return run();
    if (command == "sort") return sort();
    std::fprintf(stderr, "uso: objects_tool selftest | run < caso | sort < caso\n");
    return 2;
}
