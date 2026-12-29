// O controle do personagem, separado do dos menus: o mesmo formato e a mesma conta do jogo, com outro mapa de teclas.
// tools/game_image/build.py (HERO) diz quais arquivos do jogo leem este: os do herói, dos poderes, da câmera e do mapa.
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <cstdint>
#include <cstring>

#include "window.hpp"

namespace {

struct GamePad {
    int32_t first[3], held, pressed, repeat, rest[8];
};
static_assert(sizeof(GamePad) == 0x38);
struct Before { int32_t buttons, count; };
Before g_before[2];

template <class T> T& at(uint32_t address) { return *reinterpret_cast<T*>(address); }

}  // namespace

extern "C" {

GamePad port_hero_pads[2];

void port_read_pads();
void port_clear_pads();
void players_refresh_lists();
void pad_input_update(GamePad* pad, const uint8_t* read, Before* before);
char player_pad_index(int32_t player);

// No lugar de FUN_00189e88. Com um jogador só (D_003FABF0) quem joga na segunda porta é o jogo, mesmo que haja um controle nela: o companheiro
// escreve os comandos dele no controle de sempre, e guarda o endereço ao nascer.
GamePad* port_hero_port(int32_t port) {
    return !port || at<int32_t>(0x003FABF0) == 2 ? &port_hero_pads[port] : &at<GamePad[2]>(0x005ECA50)[port];
}
GamePad* port_hero_pad(int32_t player) { return port_hero_port(player_pad_index(player)); }  // no lugar de FUN_001cce80

void port_after_step() {
    for (GamePad& pad : port_hero_pads) pad.pressed = pad.repeat = 0;
    players_refresh_lists();
}

void FUN_0018a0a8() {
    port_clear_pads();
    for (GamePad& pad : port_hero_pads) pad.held = pad.pressed = pad.repeat = 0;
}

void port_keep_hero_pads(bool back) {
    static int32_t kept[2][2];
    for (int i = 0; i < 2; ++i) {
        GamePad& pad = port_hero_pads[i];
        if (back) pad.pressed = kept[i][0], pad.repeat = kept[i][1];
        else kept[i][0] = pad.pressed, kept[i][1] = pad.repeat;
    }
}

void pad_read_all() {
    int32_t& ignoreStart = at<int32_t>(0x003F7E0C);  // leituras em que START não vale; cada uma desconta
    const int32_t left = ignoreStart;
    static const bool started = (std::memcpy(g_before, &at<Before[2]>(0x005ECAC0), sizeof g_before), true);  // de um savestate
    (void)started;
    port_read_pads();
    const int32_t after = ignoreStart;
    for (int32_t i = 0; i < 2; ++i) {
        GamePad& pad = port_hero_pads[i];
        const GamePad& menu = at<GamePad[2]>(0x005ECA50)[i];
        pad = menu;
        uint8_t read[8] = {0, 0, 0x7F, 0x7F, 0x7F, 0x7F};
        jlh::app::readGamePad(at<int8_t[2]>(0x003FAF90)[i], true, read);
        ignoreStart = std::max(left - i, 0);
        pad_input_update(&pad, read, &g_before[i]);
        if (at<int8_t>(0x003F7D52)) pad = menu;  // o jogo repete uma gravação
    }
    ignoreStart = after;
}

}
