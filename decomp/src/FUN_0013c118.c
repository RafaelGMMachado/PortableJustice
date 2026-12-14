#include "../include/common.h"

/* Construtor: sorteia 25 indices entre os itens de uma lista do ator (hipotese). */
struct VEnt__FUN_0013c118 {
    s16 d;
    s16 idx;
    void *(*fn)(void *self);
};
struct Vt__FUN_0013c118 {
    struct VEnt__FUN_0013c118 *vt;
};
struct Obj__FUN_0013c118 {
    s32 f0;
    void *handle;
    char *vt;
    s32 fC;
    s32 f10;
    s32 f14[25];
    s32 f78;
};
extern char D_003B21B0[];
extern u32 D_003F7278;
extern void FUN_0011b358(struct Obj__FUN_0013c118 *self);
extern struct Vt__FUN_0013c118 *FUN_0025a298(void **handle);
extern s32 FUN_00180d48(void *list);

static inline void *vcall__FUN_0013c118(struct Vt__FUN_0013c118 *o, s32 off)
{
    struct VEnt__FUN_0013c118 *e = (struct VEnt__FUN_0013c118 *)((char *)o->vt + off);
    return e->fn((char *)o + e->d);
}

struct Obj__FUN_0013c118 *FUN_0013c118(struct Obj__FUN_0013c118 *self, s32 unused, s32 a, s32 b, s32 c)
{
    s32 n;
    s32 i;

    FUN_0011b358(self);
    self->fC = a;
    self->f10 = b;
    self->f78 = c;
    self->vt = D_003B21B0;
    n = FUN_00180d48(vcall__FUN_0013c118(vcall__FUN_0013c118(FUN_0025a298(&self->handle), 0x138), 0x10));
    for (i = 0; i < 25; i++) {
        if (n > 0) {
            D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
            self->f14[i] = (s32)(D_003F7278 >> 16) % n;
        }
    }
    return self;
}
