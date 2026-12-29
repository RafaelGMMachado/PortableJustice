// A tarefa "characterSelectRunTask" (FUN_00110150) é o C de decomp/src: na primeira vez abre o filme Flash da tela de escolha
// (FUN_0032fcb8) e, em todo quadro, gira o personagem de cada jogador com o analógico direito (hipótese).
//
// Provisório:
// - o player Flash (FUN_0032f710) só registra a chamada, em misc_sync.cpp, como na pausa;
// - FUN_0032fcb8 também abre o filme do menu principal (modo 0). O texto rolante dele (FUN_001183e8) não foi portado: se alguém
//   o pedir, o programa para com um aviso;
// - criar e encerrar a tela (FUN_0010f098, FUN_00110808) e desenhar os personagens não são desta tarefa.
#include "../../decomp/include/function_names.h"
#include "character_select.hpp"

#include <cstdio>
#include <cstdlib>

#include "case_io.hpp"
#include "console_memory.hpp"
#include "globals.hpp"

extern "C" {
int32_t D_003FA934, D_003FA938;       // a tela existe; o filme dela já foi aberto
int32_t D_003F6E10;                   // o dobro de quantos personagens cada jogador mostra (hipótese)
int32_t D_003FA940[2], D_003FA94C;    // o personagem de cada jogador; de quem é a vez, com um jogador só
extern uint16_t D_004C0020[2][4];            // o giro de cada personagem
int32_t* D_003FA160;                  // o filme aberto
int32_t D_003FA19C, D_003FA1B4, D_003F7880, D_003F7C00, D_003FAB48;
void* D_003FA1D0;
extern const char D_003ED648[], D_003ED658[], D_003ED668[], D_003ED5C8[], D_003ED678[], D_003ED5D8[];
const char D_003ED678[] = "char_sel.lmp", D_003ED5D8[] = "char_sel.swb";
const char D_003ED648[] = "", D_003ED658[] = "", D_003ED668[] = "", D_003ED5C8[] = "";  // do menu principal
alignas(4) char D_004C2200[0x5C];      // o texto rolante
asm(".globl _D_004C2238\n.set _D_004C2238, _D_004C2200 + 0x38");  // ele texto rolante está escondido (hipótese)

void credits_build_lines(void*, int32_t) {
    std::fprintf(stderr, "FUN_001183e8: o texto rolante do menu principal não foi portado\n");
    std::abort();
}
}

namespace jlh::game {
namespace {
int32_t g_movie_before, g_movie_after;
int32_t address(const void* p) { return static_cast<int32_t>(reinterpret_cast<uintptr_t>(p)); }
}  // namespace

int32_t movie_number(int32_t movie) {
    const auto known = original_address(reinterpret_cast<void*>(static_cast<uintptr_t>(static_cast<uint32_t>(movie))));
    if (known) return static_cast<int32_t>(known);
    return movie && movie == address(D_003FA160) && movie != g_movie_before ? g_movie_after : movie;
}

void read_character_select() {
    for (int32_t* value : {&D_003FA934, &D_003FA938, &D_003F6E10}) *value = next();
    // Fora da tela de escolha, sobram valores antigos, que ninguém usa.
    const bool used = D_003FA934 != 0;
    for (int32_t& value : D_003FA940) value = used ? next(0, 3) : next();
    D_003FA94C = used ? next(0, 1) : next();
    for (auto& player : D_004C0020)
        for (uint16_t& value : player) value = static_cast<uint16_t>(next());
    g_movie_before = next();
    g_movie_after = next();
    D_003FA160 = reinterpret_cast<int32_t*>(static_cast<uintptr_t>(static_cast<uint32_t>(g_movie_before)));
    for (int32_t* value : {&D_003FA19C, &D_003FA1B4, &D_003F7880, &D_003F7C00, &D_003FAB48}) *value = next();
}

void print_character_select() {
    std::printf("escolha %d %d", D_003FA938, movie_number(address(D_003FA160)));
    // O filme novo começa vazio; o de antes é só um número.
    const bool opened = D_003FA160 && !original_address(D_003FA160) && address(D_003FA160) != g_movie_before;
    std::printf(" %d", opened ? *D_003FA160 : 0);
    for (const auto& player : D_004C0020)
        for (const uint16_t value : player) std::printf(" %d", value);
    std::printf(" %d %d %d %d\n", D_003FA19C, D_003FA1B4, D_003F7880, D_003F7C00);
}

int32_t run_character_select() {
    for (int32_t cases = next(0, 100000); g_ok && cases > 0; --cases) {
        read_character_select();
        D_003FABF0 = next();
        for (int8_t& pad : D_003FB1C8) pad = static_cast<int8_t>(next(0, 1));
        for (int i = 0; i < 2; ++i) reinterpret_cast<float*>(&D_005ECA50[i])[8] = next_float();
        if (g_ok) task_characterSelectRunTask();
        print_character_select();
    }
    return g_ok ? 0 : 1;
}

}  // namespace jlh::game
