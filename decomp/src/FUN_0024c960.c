/* FUN_0024c960: SpellFlyingStrike, fim da subida: solta o voo (FUN_0024c4b8) e toca a animacao de voo no dono;
   se o recurso nao existe, so avisa. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Owner {
    char p0[0xA8];
    char pool[4];       /* 0x0A8 */
    char pAC[0x260 - 0xAC];
    char **names;       /* 0x260 */
} Owner;

typedef struct FlyingStrike {
    char p0[0x30];
    Owner *o;           /* 0x30 */
} FlyingStrike;

extern s32 D_003F736C;
extern char D_003E0FA8[], D_003E0B68[], D_003E0BA0[];

extern void FUN_0024c4b8(FlyingStrike *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void debug_print(s32, char *, ...);

void FUN_0024c960(FlyingStrike *self)
{
    char *name;
    void *res;

    FUN_0024c4b8(self, 1);
    name = D_003E0FA8;
    res = lump_get_entry(self->o->names[0], name, 1);
    if (res) {
        debug_print(0x40, D_003E0B68, D_003F736C);
        FUN_00106a88(0.1f, self->o->pool, res, 0x803);
    } else {
        debug_print(0x800, D_003E0BA0, name);
    }
}
