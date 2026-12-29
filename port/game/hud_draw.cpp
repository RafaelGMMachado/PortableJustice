// O desenho da HUD. Texto, molduras, barras, painéis dos jogadores e a ordem de tudo são o C de decomp/src, que monta
// os mesmos pacotes do GS do original; tudo abaixo entrega os dados e faz as fronteiras.
//
// Provisório:
// - enviar o pacote ao GS (FUN_0011a3e0, em world.cpp), que é do renderizador;
// - fontes, imagens, tabela de textos (FUN_001aa2a0) e poderes vêm do caso: a carga deles não foi portada;
// - o memory card (FUN_0031c4c0) só responde se está gravando;
// - a janela "controle desligado" (FUN_0016d020) é falsa: a classe dela não foi portada, e ela não entra na lista.
#include "hud_draw.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <vector>

#include "case_io.hpp"
#include "console_memory.hpp"
#include "fake_objects.hpp"
#include "flash_draw.hpp"
#include "flash_commands.hpp"
#include "flash_frame.hpp"
#include "hud.hpp"
#include "models.hpp"
#include "pose.hpp"

namespace jlh::game {
namespace {

enum Kind { kData, kPointers, kPowerIcons };
struct Global {
    const char* name;
    void* address;
    size_t size;
    Kind kind;
};
#define DATA(name) {#name, &name, sizeof name, kData}
#define POINTERS(name) {#name, &name, sizeof name, kPointers}
const Global kGlobals[] = {
    DATA(D_003F7884), DATA(D_003FAD60), DATA(D_003F7930), DATA(D_003F7938), DATA(D_003FACB8), DATA(D_003F7968),
    DATA(D_003F7970), DATA(D_003F7978), DATA(D_003F7984), DATA(D_003F7988), DATA(D_003F7960), DATA(D_003F7964),
    DATA(D_003F7928), DATA(D_003FAD4C), DATA(D_003FAD52), DATA(D_003FAD58), DATA(D_00575C08), DATA(D_00575CD0),
    DATA(D_00575D50), DATA(D_003F7380), DATA(D_003F7374), DATA(D_003F7334), DATA(D_003F72BC), DATA(D_003F72C0),
    DATA(D_004D5B78), DATA(D_003FAAF8), DATA(D_003FAB08), DATA(D_003FAB0C), DATA(D_003FAB10), DATA(D_003FAB14),
    DATA(D_003FAB18), DATA(D_003FAB1C), DATA(D_003F73F8), DATA(D_003F73FC), DATA(D_006CB7D0), DATA(D_003A5CE0),
    DATA(D_004C0120), DATA(D_003F6E40), DATA(D_003F7EC8), DATA(D_003FAC53), DATA(D_003FA174), DATA(D_003FA230),
    DATA(D_003F75B8), DATA(D_003F7990), DATA(D_003F7890), DATA(D_003FAB40), DATA(D_003F6E08), DATA(D_003FB010),
    DATA(D_003A6608),
    POINTERS(D_003F7378), POINTERS(D_003F7580), POINTERS(D_003F7584), POINTERS(D_003F7588), POINTERS(D_003FAAFC), POINTERS(D_003F7900),
    POINTERS(D_003F7904), POINTERS(D_003F7908), POINTERS(D_003F790C), POINTERS(D_003F7910), POINTERS(D_003F7914),
    POINTERS(D_003F7918), POINTERS(D_003F7920), POINTERS(D_003F78EC), POINTERS(D_003F78D8), POINTERS(D_003F78DC),
    POINTERS(D_003F78E0), POINTERS(D_003F78E4), POINTERS(D_003F78E8), POINTERS(D_003F78F0), POINTERS(D_003F78F8),
    POINTERS(D_003F78FC), POINTERS(D_003F7958), POINTERS(D_003F793C), POINTERS(D_003F7940), POINTERS(D_003A5598),
    POINTERS(D_003D51A8),
    {"D_00575AD8", D_00575AD8, sizeof D_00575AD8, kPowerIcons},
};
#undef DATA
#undef POINTERS

// Os ponteiros de uma global, um por um.
void each_pointer(const Global& global, uint8_t* bytes, void (*convert)(void*)) {
    if (global.kind == kPointers)
        for (size_t at = 0; at < global.size; at += 4) convert(bytes + at);
    if (global.kind == kPowerIcons)
        for (size_t at = 0; at < global.size; at += sizeof(PowerIcon)) convert(bytes + at), convert(bytes + at + 4);
}

// Poderes: o nome e o preço por nível, que é um método virtual.
struct Power {
    uint8_t pad0[0x100];
    char name[0x20];
    uint8_t pad120[0x258];
    const VtableEntry* vtable;
    float base;
};
static_assert(offsetof(Power, name) == 0x100 && offsetof(Power, vtable) == 0x378);
std::vector<Power> g_powers;
constexpr int kPowerDelta = 8;

float power_cost(void* self, int32_t level, int32_t player) {
    const auto* power = reinterpret_cast<const Power*>(static_cast<uint8_t*>(self) - kPowerDelta);
    g_log += " poder" + std::to_string(power - g_powers.data()) + ":" + std::to_string(level) + "," + std::to_string(player);
    return power->base * static_cast<float>(level);
}
const VtableEntry kPowerVtable[5] = {{}, {}, {}, {}, {kPowerDelta, 0, reinterpret_cast<void*>(power_cost)}};

// Textos do jogo, por nome.
struct Text {
    std::string key;
    void* text;
};
std::vector<Text> g_texts;
void* find_text(void*, const char* key, const char* table) {
    if (table) return movie_sentence(key, table);  // só os filmes dizem de qual tabela
    g_log += " texto:" + std::string(key);
    for (const Text& text : g_texts)
        if (text.key == key) return text.text;
    return nullptr;
}
const VtableEntry kTextVtable[4] = {{}, {0, 0, reinterpret_cast<void*>(movie_name)}, {}, {0, 0, reinterpret_cast<void*>(find_text)}};
const VtableEntry* g_text_table = kTextVtable;

// Quem joga sem controle: o ícone do modo dele e o método que o destrói, quando um jogador entra no lugar.
struct Partner {
    const VtableEntry* vtable;
    int32_t original, icon;
};
Partner g_partners[kPlayers];
int32_t partner_icon(void* self) { return static_cast<const Partner*>(self)->icon; }
void partner_destroy(void* self) { g_log += " sai" + std::to_string(static_cast<const Partner*>(self)->original); }
const VtableEntry kPartnerVtable[7] = {{}, {}, {}, {0, 0, reinterpret_cast<void*>(partner_destroy)}, {}, {}, {0, 0, reinterpret_cast<void*>(partner_icon)}};

int32_t g_saving;  // quantas vezes o memory card ainda responde que está gravando

// A janela "controle desligado" falsa. O C preenche os campos dela depois de criada.
struct NoticeWindow {
    uint8_t pad0[0x64C];
    const VtableEntry* vtable;
    uint8_t pad650[0x5B4];
    void* action;  // o que o botão faz
    uint8_t padC08[0x1E4];
};
static_assert(sizeof(NoticeWindow) == 0xDEC && offsetof(NoticeWindow, action) == 0xC04);
NoticeWindow g_notice_window;
bool g_can_create;

void window_show(void*, int32_t a, int32_t b) { g_log += " mostra" + std::to_string(a) + "," + std::to_string(b); }
void window_ready(void*, int32_t a) { g_log += " pronta" + std::to_string(a); }
const auto kNoticeVtable = [] {
    std::array<VtableEntry, 20> table{};
    table[15].function = reinterpret_cast<void*>(window_ready);
    table[19].function = reinterpret_cast<void*>(window_show);
    return table;
}();

std::string next_word() {
    static char text[256];
    if (!g_ok || std::scanf("%255s", text) != 1) g_ok = false;
    return g_ok ? text : "";
}

}  // namespace

void* game_texts() { return &g_text_table; }

std::string hud_image_name(const void* pointer) {
    const uint32_t original = pointer ? original_address(pointer) : 0;
    return original ? "h" + std::to_string(original) : "";
}

void print_hud_draw_globals() {
    for (const Global& global : kGlobals) std::printf("%s %u %d\n", global.name, static_cast<unsigned>(global.size), global.kind);
}

void read_hud_draw() {
    // As poses que os blocos apontam: endereço, tipo (0 = buffer, 1 = estado das chaves, 2 = recurso) e número.
    for (int32_t count = next(0, 8192); g_ok && count > 0; --count) {
        const auto original = static_cast<uint32_t>(next());
        const int32_t kind = next(0, 2), number = next();
        if (kind == 0) add_console_region(original, pose_buffer(number), sizeof(PoseBuffer));
        if (kind == 1) add_console_region(original, pose_state(number), sizeof(PoseState));
        if (kind == 2) add_console_region(original, resource_data(number), kResourceSize);
    }
    add_flash_regions();
    add_command_globals();
    read_console_blocks();
    for (const Global& global : kGlobals) {
        auto* bytes = static_cast<uint8_t*>(global.address);
        read_bytes(bytes, global.size);
        if (g_ok) each_pointer(global, bytes, to_native);
    }
    // O pacote das molduras, na tabela dos carregados.
    void* frames = native_address(static_cast<uint32_t>(next()));
    int32_t lump = 0;
    while (lump < D_003F7B28 && std::strcmp(D_005ADA50[lump].name, D_003D5668) != 0) ++lump;
    if (lump < kLumps) {
        std::strcpy(D_005ADA50[lump].name, D_003D5668);
        D_005ADA50[lump].content = frames;
        D_005ADA50[lump].flags = 0;
        D_003F7B28 = std::max(D_003F7B28, lump + 1);
    }
    g_powers.assign(next(0, kPowers), Power{});
    for (size_t i = 0; g_ok && i < g_powers.size(); ++i) {
        Power& power = g_powers[i];
        read_bytes(reinterpret_cast<uint8_t*>(power.name), sizeof power.name);
        power.base = next_float();
        power.vtable = kPowerVtable;
        D_003A5B20[i] = i ? &power : nullptr;  // o 0 não existe
    }
    g_texts.assign(next(0, 4096), Text{});
    for (Text& text : g_texts) {
        text.key = next_word();
        text.text = native_address(static_cast<uint32_t>(next()));
    }
    D_003F81D0 = next(0, 1) ? &g_text_table : nullptr;
    g_saving = next();
    std::memset(static_cast<void*>(&g_notice_window), 0, sizeof g_notice_window);
    g_can_create = next(0, 1) != 0;
    const int32_t key = next(), buttons = next();
    std::memcpy(g_notice_window.pad0 + 0x52C, &key, 4);
    std::memcpy(reinterpret_cast<uint8_t*>(&g_notice_window) + 0xDE4, &buttons, 4);
    g_notice_window.vtable = kNoticeVtable.data();
    // O que o painel lê dos heróis.
    for (int32_t count = next(0, 1000); g_ok && count > 0; --count) {
        const int32_t number = next(1, static_cast<int32_t>(g_objects.size()));
        if (!g_ok) return;
        Object& object = g_objects[number - 1];
        object.boost = next();
        object.extra_life = static_cast<int16_t>(next());
    }
    for (int i = 0; i < kPlayers; ++i) g_partners[i] = {kPartnerVtable, D_006C2D60[i].busy, next()};
    partners_to_native();
}

void partners_to_original() {
    for (int i = 0; i < kPlayers; ++i)
        if (D_006C2D60[i].busy) D_006C2D60[i].busy = g_partners[i].original;
}
void partners_to_native() {
    for (int i = 0; i < kPlayers; ++i)
        if (D_006C2D60[i].busy) D_006C2D60[i].busy = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&g_partners[i]));
}

void print_hud_draw() {
    std::printf("desenho");
    for (const Global& global : kGlobals) {
        std::vector<uint8_t> bytes(global.size);
        std::memcpy(bytes.data(), global.address, global.size);
        each_pointer(global, bytes.data(), to_original);
        std::printf(" ");
        for (const uint8_t byte : bytes) std::printf("%02x", byte);
    }
    NoticeWindow window = g_notice_window;
    const bool action = window.action == reinterpret_cast<void*>(FUN_00169160);
    window.vtable = nullptr;
    window.action = nullptr;
    uint32_t hash = 0x811C9DC5;
    for (size_t i = 0; i < sizeof window; ++i) hash = (hash ^ reinterpret_cast<const uint8_t*>(&window)[i]) * 0x01000193;
    std::printf(" %d %u\n", action, hash);
}

}  // namespace jlh::game

using namespace jlh::game;

extern "C" {

void FUN_001aa2a0() {
    g_log += " textos";
    D_003F81D0 = &g_text_table;
}
int32_t FUN_0031c4c0(int32_t command, int32_t* result, int32_t) {
    g_log += " cartao" + std::to_string(command);
    int32_t answer;
    if (invented_card(command, result, &answer)) return answer;
    return g_saving > 0 ? g_saving-- : 0;
}
void* FUN_0016d020(const char* title, const char* text, int32_t style) {
    g_log += " janela-nova:" + std::string(title) + "," + text + "," + std::to_string(style);
    return g_can_create ? &g_notice_window : nullptr;
}
uint32_t FUN_003751d8(const char* text) { return std::strlen(text); }  // strlen

}
