// O estado da tarefa "gameMiscSync" (FUN_0015ec98), e a leitura e a escrita dele nos casos de teste.
#include "../../decomp/include/function_names.h"
#pragma once
#include <cstdint>

struct CardEntry {
    uint8_t pad0[0x14];
    int8_t open;  // hipótese: diferente de zero mostra a tela de depuração na pausa
    uint8_t pad15[0x1F];
};
static_assert(sizeof(CardEntry) == 0x34);
struct SoundBlock {
    int32_t pad0[3], size, pad10;
};
constexpr int kSoundBlocks = 512;

extern "C" {
extern int8_t D_003FAC6A, D_003FAC6B;  // contagem até salvar o ponto de controle
extern int8_t D_003FA1A0, D_003FA818, D_003F8054, D_003F8055, D_003A63E8[0x18];
extern int32_t D_003F85F4, D_003FA198, D_003FA20C, D_003FA224, D_003FA210, D_003FA158, D_003FA1AC, D_003FA164, D_003FA1A8;
extern int32_t D_003FA1B0, D_003FA1A4, D_003FA1B8, D_003FA0FC, D_003FA1BC, D_003FA1C0, D_003F8050, D_003FB000, D_003F7FA4;
extern int32_t D_003F7178, D_003F717C, D_003F7180, D_003F7184, D_003F7188, D_003FA9AC;
extern float D_003FA9B0;
extern char D_00575258[0x10], D_00575268[0x10];  // vídeo pedido e a legenda dele (hipótese)
extern char D_003FA9B8[8], D_003A5460[0x10], D_003A5470[0x10];
extern uint8_t D_003A5450[0x10];  // vídeos já vistos, um bit cada
extern CardEntry D_006D05A0[6];
extern SoundBlock D_00697D38[kSoundBlocks];
extern const void* D_003F6EFC;  // pacote do menu
extern const char *D_003FA1D4, *D_003FA1D8;  // sons de abrir e de fechar a pausa
void task_gameMiscSync();
}

namespace jlh::game {

void read_misc_sync();  // depois do mapa da fase, que lê os sons dos efeitos
void print_misc_sync();

}  // namespace jlh::game
