// Os quatro desafios da versão de PSP. O menu do PS2 tem a página deles, e o programa não tem o comando que os começa. Aqui ele entra; e, enquanto se joga um, nada
// é gravado sozinho: iria por cima do save da história que estivesse em uso.
#include "../../decomp/include/function_names.h"
#include "../../decomp/include/common.h"
#define FUN_00335578 port_flash_command
#include "../../decomp/src/FUN_00335578.c"
#undef FUN_00335578
#define FUN_0019a118 port_save_silently
#include "../../decomp/src/FUN_0019a118.c"
#undef FUN_0019a118
#define FUN_0019ba58 port_restart_episode
#include "../../decomp/src/FUN_0019ba58.c"
#undef FUN_0019ba58

extern char D_00575A21[];  // a fase em que se está; D_00575A18 é a próxima
extern s32 D_003FABF0;     // jogadores
extern u8 D_003A5CE0[15][0x78];  // os heróis: travado, trajes, novidade, nível
extern void FUN_001acf48(void);  // destrava os que se compram
extern void FUN_001ad0d0(s32 hero, s32 level);
extern void FUN_003303e8(s32 level);

enum { kHeroes = 15, kTop = 20 };

static s32 is_challenge(const char *level) { return lib_strncmp(level, "ebonus", 6) == 0; }

// Provisório: com um save aberto, valem os heróis dele; sem nenhum, todos no último nível, com os pontos por gastar.
static void ready_heroes(void)
{
    s32 i;

    for (i = 0; i < kHeroes; i++)
        if (D_003A5CE0[i][3] > 1)
            return;
    FUN_001acf48();
    for (i = 0; i < kHeroes; i++)
        FUN_001ad0d0(i, kTop);
}

// "START_CHALLENGE,jogadores,fase": a fase é a linha dela na tabela.
void FUN_00335578(void *movie, char *command)
{
    const char *level;

    if (lib_strncmp(command, "START_CHALLENGE,", 16) != 0) {
        port_flash_command(movie, command);
        return;
    }
    D_003FABF0 = lib_atoi(command + 16) + 1;
    level = lib_strchr(command + 16, ',');
    if (!level)
        return;
    ready_heroes();
    FUN_003303e8(lib_atoi(level + 1));
}

void FUN_0019a118(void)
{
    if (!is_challenge(D_00575A21) && !is_challenge(D_00575A18))
        port_save_silently();
}

// "Restart Episode" volta ao começo do episódio, guardado em outra fase; um desafio recomeça nele mesmo.
void FUN_0019ba58(void)
{
    if (!is_challenge(D_00575A21)) {
        port_restart_episode();
        return;
    }
    FUN_00147c78(8);
    sound_clear_game();
    FUN_0019d2b0();
    lib_strcpy(D_00575A18, D_00575A21);
    D_003F75C8 = 1;
}
