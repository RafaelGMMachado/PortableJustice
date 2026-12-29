// A tarefa "flashPlayerRun" (FUN_0032fb58), um quadro: lê as teclas, entrega a do quadro aos filmes abertos, avança cada um no
// ritmo dele e, quando um script pede para sair, fecha a tela e começa a próxima (jogo, escolha de personagem, menu). Tudo isso é o
// C de decomp/src; aqui ficam as globais e os textos que só ela usa.
//
// Provisório:
// - a tarefa do menu principal (FUN_0014fa38) entra e sai da lista, mas não foi portada: se rodar, o programa para com um aviso;
// - o vídeo (FUN_0031c540 a FUN_0031c658), o memory card e a segunda tela têm as fronteiras de flash_settings.cpp,
//   flash_commands.cpp e misc_sync.cpp.
#include "flash_run.hpp"

#include <cstdio>
#include <cstdlib>

#include "case_io.hpp"
#include "character_select.hpp"
#include "console_memory.hpp"
#include "globals.hpp"
#include "misc_sync.hpp"

namespace {
// O que um botão responde a uma tecla (FUN_00326948); as ações ficam no último campo.
struct alignas(8) Answer {
    uint8_t rest[0x2C];
    void* actions;
};
static_assert(sizeof(Answer) == 0x30);
}  // namespace

extern "C" {
int32_t D_003FAB5C, D_003FAB38, D_003FAB34;  // espera do menu principal; vídeo de abertura; jogo salvo recém-carregado (hipóteses)
int32_t D_003F6ED4;
int64_t D_003FBFF8;                    // a tecla deste quadro
int32_t D_003FBFC0;                    // a resposta já foi criada
extern int32_t D_003FBF54;             // a hora em que o relógio partiu (pathfinding.cpp)
Answer D_006D1878;
uint8_t D_003FA1F0[2];                 // quanto da sequência secreta cada controle já fez
int32_t D_003FA100, D_003FA104;        // o select do primeiro e do segundo jogador está apertado
alignas(8) char D_00572870[0x10];      // o vídeo do menu principal
extern uint32_t D_003FA170;
extern int32_t D_003FA934, D_003FA938, D_003FA19C, D_003F7880;
extern int32_t* D_003FA160;
extern volatile int32_t D_003F72E0;

#define TEXT(name, text) extern const char name[]; alignas(8) const char name[] = text;
TEXT(D_003F7440, "attract") TEXT(D_003F7448, "e1l1a\0\0") TEXT(D_003F6E38, "e1l1a\0\0") TEXT(D_003ED528, "main_menu") TEXT(D_003FA1F8, "cutex1b")
TEXT(D_003ED688, "") TEXT(D_003ED8C8, "") TEXT(D_003ED8D8, "") TEXT(D_003ED8B8, "") TEXT(D_003C9B60, "")  // mensagens de depuração
#undef TEXT

void FUN_0014fa38() {
    std::fprintf(stderr, "a tarefa do menu principal (FUN_0014fa38) não foi portada\n");
    std::abort();
}
}

namespace jlh::game {

#define GLOBAL(name) add_console_global(0x##name, &D_##name, sizeof D_##name);
void add_run_globals() {
    GLOBAL(003FAB5C) GLOBAL(003FAB38) GLOBAL(003FAB34) GLOBAL(003F6ED4) GLOBAL(003FBFF8) GLOBAL(003FBFC0) GLOBAL(006D1878) GLOBAL(003FA1F0)
    GLOBAL(003FA100) GLOBAL(003FA104) GLOBAL(00572870) GLOBAL(003FA170) GLOBAL(003FA934) GLOBAL(003FA938) GLOBAL(003FA19C) GLOBAL(003F7880)
    GLOBAL(003FA160) GLOBAL(003FA164) GLOBAL(003FA158) GLOBAL(003FA1AC) GLOBAL(003F78BF) GLOBAL(003F7D90) GLOBAL(003F8534) GLOBAL(003F7870)
    GLOBAL(003F6E08) GLOBAL(003F8054) GLOBAL(003F7E90) GLOBAL(003FAC48)
    add_console_global(0x003F72E0, const_cast<int32_t*>(&D_003F72E0), 4);
    add_console_region(0x0014FA38, reinterpret_cast<void*>(FUN_0014fa38), 1);
    add_console_region(0x00110150, reinterpret_cast<void*>(FUN_00110150), 1);
}
#undef GLOBAL

namespace {
struct Block {
    void* data;
    size_t size;
};
#define BLOCK(name) {&name, sizeof name}
// Na ordem de OWN, em tests/port_flash_run.py.
const Block g_blocks[] = {BLOCK(D_003FAB5C), BLOCK(D_003FAB38), BLOCK(D_003FAB34), BLOCK(D_003F6ED4), BLOCK(D_003FBFF8), BLOCK(D_003FBFC0),
                          BLOCK(D_006D1878), BLOCK(D_003FA1F0), BLOCK(D_003FA100), BLOCK(D_003FA104), BLOCK(D_00572870), BLOCK(D_003FBF54)};
#undef BLOCK
}  // namespace

void read_flash_run() {
    for (const Block& block : g_blocks) read_bytes(static_cast<uint8_t*>(block.data), block.size);
    to_native(&D_006D1878.actions);
}

void print_flash_run() {
    Answer answer = D_006D1878;
    to_original(&answer.actions);
    std::printf("corrida");
    for (const Block& block : g_blocks) {
        const auto* bytes = static_cast<const uint8_t*>(block.data == &D_006D1878 ? &answer : block.data);
        std::printf(" ");
        for (size_t i = 0; i < block.size; ++i) std::printf("%02x", bytes[i]);
    }
    std::printf("\n");
}

}  // namespace jlh::game
