/* Efeito na posição do objeto i e marca de uso dele (nomes são hipóteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;

asm(".extern D_003F9940, 1");
extern s8 D_003F9940;
extern s8 D_003F9941;
extern char D_003E5750[];
extern char D_003E5778[];
extern Handle D_003FBB40[2];

extern void *lump_get_entry(char *, char *, s32);
extern void *handle_target(Handle *);
extern void FUN_001a4640(void *, V3 *, f32);

void FUN_002a6ac0(u32 i)
{
    V3 v;
    void *fx;
    Obj *o;
    VEnt *e;

    fx = lump_get_entry(D_003E5750, D_003E5778, 1);
    o = handle_target(&D_003FBB40[i]);
    e = &o->vt[1];
    v = *((V3 *(*)(void *))e->fn)((char *)o + e->delta);
    FUN_001a4640(fx, &v, 1.0f);
    if (i < 2) {
        s8 *used = &D_003F9940 + i;

        if (*used == 1) {
            *(volatile s8 *)&D_003F9940 = 1;
            *(volatile s8 *)&D_003F9941 = 1;
        } else {
            *used = 1;
        }
    }
}
