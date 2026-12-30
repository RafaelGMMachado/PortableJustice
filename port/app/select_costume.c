// O traje na tela de escolha. No jogo, o quadrado passa ao próximo traje liberado, mas só o retrato muda: o personagem sobre o pedestal continua com o
// antigo. Aqui ele troca de roupa na hora.
#include "../../decomp/include/function_names.h"
#include "../../decomp/include/common.h"
#define FUN_0010f230 port_show_hero
#include "../../decomp/src/FUN_0010f230.c"
#undef FUN_0010f230

typedef struct { u8 locked, costumes, picked, rest[0x75]; } SavedHero;  // costumes: o traje em uso nos quatro bits de baixo
extern SavedHero D_003A5CE0[];
extern s32 D_003F6E10;  // quantos personagens a tela pede
extern s32 FUN_001c0338(s32 hero, u8 costume);  // o traje está liberado?
extern void FUN_001c0380(s32 hero);  // veste o traje confirmado
extern void *lump_get(const char *name);

enum { WITH_COSTUMES = 7 };
static s32 asked_hero = -1, asked_costume;

// O menu pergunta por um traje depois do outro, até um que esteja liberado, e mostra o retrato desse; ver select_costume_menu.c.
s32 port_ask_costume(s32 hero, u8 costume)
{
    const s32 owned = FUN_001c0338(hero, costume);

    if (owned && hero >= 0 && hero < WITH_COSTUMES)
        asked_hero = hero, asked_costume = costume;
    return owned;
}

// Mostra um personagem com o traje em uso. O pacote do pedestal pode ser o de um traje só experimentado.
void FUN_0010f230(s32 side, s32 hero)
{
    if (hero >= 0 && hero < WITH_COSTUMES && !FUN_001105c0(hero) && D_004C0000[side][D_003FA940[side]] != hero)
        D_004BFF80[hero] = lump_get(FUN_001bf978(0, hero, 0, 0));
    port_show_hero(side, hero);
}

// A cada quadro com a tela aberta.
void port_change_costumes(void)
{
    const s32 hero = asked_hero;
    s32 side, i;

    for (i = 0; i < WITH_COSTUMES; i++)  // o original só faz isto ao fechar a tela; assim, quem volta uma escolha vê o que confirmou
        FUN_001c0380(i);
    asked_hero = -1;
    if (hero < 0)
        return;
    for (side = 0; side < 2; side++) {
        const s32 n = D_003FA940[side];

        if (n >= 0 && n < D_003F6E10 >> 1 && D_004C0000[side][n] == hero) {
            const u8 now = D_003A5CE0[hero].costumes;

            D_003A5CE0[hero].costumes = (now & 0xF0) | asked_costume;
            D_004C0000[side][n] = -1;
            FUN_0010f230(side, hero);
            D_003A5CE0[hero].costumes = now;  // só experimentou
            FUN_001bf978(0, hero, 0, 0);      // guarda o nome do modelo em uso
        }
    }
}
