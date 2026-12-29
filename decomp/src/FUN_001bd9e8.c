/* Devolve a vaga de um objeto na tabela de 16; se não tem, toma a usada há mais tempo. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct Obj { s32 x0; u32 slot; } Obj;   /* slot: bit 31 = marca, resto = vaga + 1 */
typedef struct E44 { s32 time; Obj *obj; u8 pad[0x3C]; } E44;

extern s32 D_003F7370;
extern E44 D_006BD310[16];

s32 FUN_001bd9e8(Obj *o)
{
    u32 n = (o->slot & 0x7FFFFFFF) - 1;

    if (n >= 16) {
        s32 best = D_003F7370;
        s32 i;

        n = 0;
        for (i = 0; i < 16; i++) {
            if (D_006BD310[i].time < best) {
                best = D_006BD310[i].time;
                n = i;
            }
        }
        if (D_006BD310[n].obj)
            D_006BD310[n].obj->slot &= 0x80000000;
        D_006BD310[n].obj = o;
        o->slot = (o->slot & 0x80000000) | (n + 1);
    }
    D_006BD310[n].time = D_003F7370;
    return n;
}
