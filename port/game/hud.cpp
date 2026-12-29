// As janelas da HUD. Percorrer a lista, dar o foco, fechar e numerar as que dividem o mesmo nome é o C de decomp/src.
// Provisório: a lista e as janelas vêm do caso, e os métodos delas são falsos (cada um registra a chamada), porque as
// classes das janelas ainda não foram portadas.
#include "hud.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <string>
#include <vector>

#include "case_io.hpp"
#include "cxx_runtime.hpp"

namespace jlh::game {

struct Window {
    uint8_t pad0[0x518];
    float opacity;   // hipótese: 0 = escondida
    int32_t shown;   // aparecendo ou visível
    uint8_t pad520[4];
    float time;      // 0 = fechar
    uint8_t pad528[8];
    int32_t place;   // posição entre as que têm o mesmo nome
    uint8_t pad534[0x118];
    const VtableEntry* vtable;
};
static_assert(sizeof(Window) == 0x650 && offsetof(Window, opacity) == 0x518 && offsetof(Window, time) == 0x524 &&
              offsetof(Window, place) == 0x530 && offsetof(Window, vtable) == 0x64C);

namespace {

// O que a janela falsa faz: em que atualização some e fecha, e entre quais delas quer o foco.
struct Plan {
    int32_t name, kind, hides, closes, focus_from, focus_to, updates;
};

char g_names[][12] = {"BriefMsg", "bRIEFmSG", "Objective", "OBJECTIVE", "Objectives", ""};
std::vector<Window> g_windows;
std::vector<Plan> g_plans;
std::vector<WindowNode> g_window_nodes;
WindowList g_window_list;
alignas(4) uint8_t g_notice[0x7C];
std::vector<ActorLink> g_links;
ActorLink* g_actor_uses[2];  // a lista de referências de dois dos inimigos

// Cada método tem o seu deslocamento de `this`, como numa classe com mais de uma base.
Plan& called(int method, void* self) {
    const auto at = static_cast<uint8_t*>(self) - reinterpret_cast<uint8_t*>(g_windows.data());
    const auto number = static_cast<size_t>(at) / sizeof(Window);
    g_log += " janela" + std::to_string(method) + ":" + std::to_string(number + 1) + "+" +
             std::to_string(static_cast<size_t>(at) % sizeof(Window));
    if (number < g_plans.size()) return g_plans[number];
    static Plan none;
    return none;
}
int window_number(const Window* window) { return window ? static_cast<int>(window - g_windows.data()) + 1 : 0; }

void* window_delete(void* self, int32_t how) {
    called(1, self);
    g_log += "," + std::to_string(how);
    return nullptr;
}
char* window_name(void* self) { return g_names[called(2, self).name]; }
int32_t window_kind(void* self) { return called(6, self).kind; }
void window_update(void* self) {
    Plan& plan = called(10, self);
    Window& window = g_windows[&plan - g_plans.data()];
    ++plan.updates;
    if (plan.updates == plan.hides) window.opacity = 0, window.shown = 0;
    if (plan.updates == plan.closes) window.time = 0;
}
void window_draw(void* self) { called(11, self); }
int32_t window_wants_focus(void* self) {
    const Plan& plan = called(16, self);
    return plan.updates >= plan.focus_from && plan.updates < plan.focus_to;
}
void window_lost_focus(void* self, Window* to) {
    called(17, self);
    g_log += "," + std::to_string(window_number(to));
}
void window_free_focus(void* self) { called(18, self); }

template <typename Function>
VtableEntry method(int16_t delta, Function* function) {
    return {delta, 0, reinterpret_cast<void*>(function)};
}
const VtableEntry kWindowVtables[2][19] = {
    {{}, method(0, window_delete), method(0, window_name), {}, {}, {}, method(0, window_kind), {}, {}, {},
     method(0, window_update), method(0, window_draw), {}, {}, {}, {}, method(0, window_wants_focus), method(0, window_lost_focus),
     method(0, window_free_focus)},
    {{}, method(4, window_delete), method(8, window_name), {}, {}, {}, method(12, window_kind), {}, {}, {},
     method(16, window_update), method(32, window_draw), {}, {}, {}, {}, method(20, window_wants_focus), method(24, window_lost_focus),
     method(28, window_free_focus)}};

// Inimigos: a HUD lê o nome, as flags e, de um objeto dentro deles, a vida e o máximo dela.
struct Enemy {
    const VtableEntry* vtable;
    uint8_t pad4[0x28];
    const char* key;
    uint8_t pad30[0x20];
    uint64_t flags;
    const VtableEntry* health_vtable;
    float life, most, loss;  // `loss`: quanto perde por quadro
    char name[32];
};
static_assert(offsetof(Enemy, key) == 0x2C && offsetof(Enemy, flags) == 0x50);
std::vector<Enemy> g_enemies;
BossLink g_boss;
constexpr int kHealthDelta = 4;  // o ajuste do `this` nos métodos da vida

void* enemy_health(void* self) { return static_cast<uint8_t*>(self) + offsetof(Enemy, health_vtable); }
const Enemy& from_health(void* self) {
    return *reinterpret_cast<const Enemy*>(static_cast<uint8_t*>(self) - kHealthDelta - offsetof(Enemy, health_vtable));
}
float enemy_life(void* self) { return from_health(self).life; }
float enemy_most(void* self) { return from_health(self).most; }
const auto kEnemyVtable = [] {
    std::array<VtableEntry, 42> table{};
    table[41].function = reinterpret_cast<void*>(enemy_health);
    return table;
}();
const auto kHealthVtable = [] {
    std::array<VtableEntry, 12> table{};
    table[9] = {kHealthDelta, 0, reinterpret_cast<void*>(enemy_most)};
    table[11] = {kHealthDelta, 0, reinterpret_cast<void*>(enemy_life)};
    return table;
}();
void* enemy_at(int32_t number) { return number > 0 ? &g_enemies[number - 1] : nullptr; }
int enemy_number(const void* enemy) {
    return enemy ? static_cast<int>(static_cast<const Enemy*>(enemy) - g_enemies.data()) + 1 : 0;
}

// Nos casos, um ponteiro das referências vai como número: 0 = nulo, os nós a partir de 1 e, depois deles, as
// cabeças das listas (as dos dois jogadores e as dos dois inimigos).
ActorLink** const kHeads[] = {&D_003FAD40, &D_003FAD48, &g_actor_uses[0], &g_actor_uses[1]};

void* link_pointer(int32_t number) {
    const auto nodes = static_cast<int32_t>(g_links.size());
    if (number <= 0) return nullptr;
    if (number <= nodes) return &g_links[number - 1];
    return kHeads[number - nodes - 1];
}
int link_number(const void* pointer) {
    if (!pointer) return 0;
    for (size_t i = 0; i < g_links.size(); ++i)
        if (pointer == &g_links[i]) return static_cast<int>(i) + 1;
    for (size_t i = 0; i < std::size(kHeads); ++i)
        if (pointer == kHeads[i]) return static_cast<int>(g_links.size() + i) + 1;
    return -1;
}

}  // namespace

void read_hud() {
    D_003F7980 = static_cast<char>(next());
    D_003F7982 = static_cast<int16_t>(next());
    D_003FAFE4 = next();
    D_003F79B0 = nullptr;
    if (next(0, 1)) {
        read_bytes(g_notice, sizeof g_notice);
        D_003F79B0 = g_notice;
    }
    g_windows.assign(next(0, 1000), Window{});
    g_plans.assign(g_windows.size(), Plan{});
    g_window_nodes.assign(g_windows.size(), WindowNode{});
    for (size_t i = 0; g_ok && i < g_windows.size(); ++i) {
        Window& window = g_windows[i];
        g_window_nodes[i] = {next(), &window, next()};
        window.vtable = kWindowVtables[next(0, 1)];
        window.opacity = next_float();
        window.shown = next();
        window.time = next_float();
        window.place = next();
        Plan& plan = g_plans[i];
        plan.name = next(0, static_cast<int32_t>(std::size(g_names)) - 1);
        plan.kind = next(0, 6);
        for (int32_t* value : {&plan.hides, &plan.closes, &plan.focus_from, &plan.focus_to}) *value = next();
    }
    g_window_list = {g_window_nodes.data(), static_cast<uint32_t>(g_windows.size()), {}, nullptr};
    if (const int32_t current = next(0, static_cast<int32_t>(g_windows.size()))) g_window_list.current = &g_windows[current - 1];
    D_003F7AE0 = &g_window_list;

    g_enemies.assign(next(0, 1000), Enemy{});
    for (Enemy& enemy : g_enemies) {
        if (std::scanf("%31s", enemy.name) != 1) g_ok = false;
        enemy.key = enemy.name;
        enemy.flags = next_wide();
        enemy.life = next_float();
        enemy.most = next_float();
        enemy.loss = next_float();
        enemy.vtable = kEnemyVtable.data();
        enemy.health_vtable = kHealthVtable.data();
    }
    g_links.assign(next(0, 1000), ActorLink{});
    const auto last = static_cast<int32_t>(g_links.size() + std::size(kHeads));
    for (ActorLink& node : g_links) {
        node.next = static_cast<ActorLink*>(link_pointer(next(0, last)));
        node.previous = static_cast<ActorLink**>(link_pointer(next(0, last)));
        node.other = static_cast<ActorLink*>(link_pointer(next(0, last)));
        node.actor = enemy_at(next(0, static_cast<int32_t>(g_enemies.size())));
    }
    for (ActorLink** head : kHeads) *head = static_cast<ActorLink*>(link_pointer(next(0, last)));
    if (const int32_t boss = next(0, static_cast<int32_t>(g_enemies.size()))) {
        g_boss.actor = enemy_at(boss);
        D_003FBB98 = &g_boss;
    }
    D_003FADE4 = static_cast<ActorLink*>(link_pointer(next(0, last)));
}

void end_hud_frame() {
    for (Enemy& enemy : g_enemies)
        if (enemy.loss != 0.0f) enemy.life = std::max(enemy.life - enemy.loss, 0.0f);  // num savestate, pode já ser negativa
}

void print_hud() {
    std::printf("hud %d %d ", static_cast<uint8_t>(D_003F7980), D_003F7982);
    if (!D_003F79B0) std::printf("-");
    for (size_t i = 0; D_003F79B0 && i < sizeof g_notice; ++i) std::printf("%02x", static_cast<const uint8_t*>(D_003F79B0)[i]);
    std::printf(" foco %d", window_number(g_window_list.current));
    for (uint32_t i = 0; i < g_window_list.count; ++i)
        std::printf(" %d,%d,%d", g_window_nodes[i].key, window_number(g_window_nodes[i].window), g_window_nodes[i].dirty);
    std::printf(" janelas");
    for (const Window& window : g_windows)
        std::printf(" %u,%d,%u,%d", bits(window.opacity), window.shown, bits(window.time), window.place);
    std::printf("\nreferencias %d", link_number(D_003FADE4));
    for (ActorLink** head : kHeads) std::printf(" %d", link_number(*head));
    for (const ActorLink& node : g_links)
        std::printf(" %d,%d,%d,%d", link_number(node.next), link_number(node.previous), link_number(node.other),
                    enemy_number(node.actor));
    std::printf("\n");
}

}  // namespace jlh::game
