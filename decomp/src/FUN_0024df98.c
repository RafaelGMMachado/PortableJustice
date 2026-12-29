/* FUN_0024df98: SpellFlyingStrike, comeca a parada: toca a animacao de pouso no dono e marca o fim para 30
   quadros depois; se o recurso nao existe, so avisa. */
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
    char p34[0x54 - 0x34];
    s32 t54;            /* 0x54 */
    char p58[0x78 - 0x58];
    f32 f78;            /* 0x78 */
} FlyingStrike;

typedef struct Counter { s32 n; } Counter;

extern Counter D_003F736C;
extern char D_003E0FC0[], D_003E0B08[], D_003E0D90[];

extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern f64 lib_fptodp(f32); /* float -> double (biblioteca) */
extern void debug_print(s32, char *, ...);

void FUN_0024df98(FlyingStrike *self)
{
    char *name = D_003E0FC0;
    void *res = lump_get_entry(self->o->names[0], name, 1);

    if (!res) {
        debug_print(0x800, D_003E0B08, name);
        return;
    }
    FUN_00106a88(0.1f, self->o->pool, res, 0x806);
    self->t54 = D_003F736C.n + 30;
    debug_print(0x40, D_003E0D90, D_003F736C.n, self->t54, self->t54 - D_003F736C.n, lib_fptodp(self->f78));
}
