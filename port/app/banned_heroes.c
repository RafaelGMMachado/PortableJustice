// Os heróis que uma fase não aceita. O jogo guarda até quatro; a PSPE11, que é toda no ar, proíbe oito, e quem não voa derruba o jogo.
#define FUN_0010ed00 port_next_level
#include "../../decomp/src/FUN_0010ed00.c"
#undef FUN_0010ed00

extern const char *port_banned(const char *level, const char *banned);  // free_play.c
static int banned_heroes;  // um bit por herói

void FUN_0010ed00(s32 x, s32 y, char *name, char *goals, char *banned, char *cut)
{
    s32 i;

    port_next_level(x, y, name, goals, 0, cut);
    banned_heroes = 0;
    banned = (char *)port_banned(D_003A51E8, banned);
    while (banned && *banned) {
        for (i = 0; i < 15; i++) {
            const char *own = D_003A67E8[i];
            s32 n = 0;

            while (own[n] && own[n] == banned[n])
                n++;
            if (!own[n] && (banned[n] == ',' || !banned[n]))
                banned_heroes |= 1 << i;
        }
        while (*banned && *banned++ != ',')
            ;
    }
}

int FUN_001105c0(int hero)
{
    if (hero < 0)
        return hero == -1;  // nenhum: no jogo, o valor dos lugares vazios da lista
    return hero < 15 && banned_heroes >> hero & 1;
}
