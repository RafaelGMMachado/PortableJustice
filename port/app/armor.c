// A armadura da Mulher-Maravilha. O jogo só a veste no episódio 11, à força; com a história terminada (free_play.c), ela é também o quarto traje da
// personagem, que a tela de escolha já sabe mostrar: o retrato está nela, e os trajes 1 e 2 são a toga e o preto. O save guarda o traje em uso, como os outros.
#include "../../decomp/include/function_names.h"
#define FUN_001c0338 port_has_costume
#include "../../decomp/src/FUN_001c0338.c"
#undef FUN_001c0338

extern s32 port_free_play(void);
extern s32 FUN_00176b68(const char *lump);  // este pacote está na memória?
extern s32 FUN_001105a0(void);              // o episódio para o qual se escolhe a equipe
extern s32 FUN_001c0210(s32 hero);          // o traje em uso

enum { WONDER_WOMAN = 3, ARMOR = 3 };

s32 FUN_001c0338(s32 hero, u8 costume)
{
    if (hero == WONDER_WOMAN && costume == ARMOR)
        return port_free_play();
    return port_has_costume(hero, costume);
}

// O original também a veste sempre que ela está na memória, para a tela de escolha antes do episódio 11. Nas outras, ela pode estar lá só porque foi
// experimentada (select_costume.c).
s32 port_wears_armor(const char *lump)
{
    return FUN_001c0210(WONDER_WOMAN) == ARMOR || (FUN_00176b68(lump) && FUN_001105a0() == 11);
}
