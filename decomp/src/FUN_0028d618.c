/* Construtor derivado de FUN_0027e0d8: efeito com som no ator; marca o ator convertido
 * por dynamic_cast (hipotese). */
asm(".extern D_003F9810, 4");
#include "../include/common.h"

typedef struct VT0__FUN_0028d618 {
    s16 off;
    s16 pad;
    void *ti;
} VT0__FUN_0028d618;

typedef struct Target__FUN_0028d618 {
    char pad0[0xC8];
    s32 fC8;
} Target__FUN_0028d618;

typedef struct Obj__FUN_0028d618 {
    s32 f0;
    s32 f4;
    u32 flags;
    s32 fC;
    const void *vt;
    s32 f14;
    s32 sound;
} Obj__FUN_0028d618;

extern char D_003BF0E8[];
extern char D_003E4608[];
extern char *D_003F9810;
extern void FUN_0027e0d8(Obj__FUN_0028d618 *self, char *actor, s32 extra);
extern s32 FUN_001367a0(char *actor, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g, s32 h, f32 x, f32 y, f32 z);
extern s64 FUN_00188fc8(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern void *FUN_00176f38(char *, char *, s32);
extern s32 FUN_001a43f8(void *, char *, f32);
extern Target__FUN_0028d618 *FUN_00346850(void *, void *, s32, void *, void *, void *);
extern void FUN_00395ac0(void);
extern void FUN_003887f0(void);

static inline Target__FUN_0028d618 *dcast(char *p)
{
    VT0__FUN_0028d618 *vt;

    if (p) {
        vt = *(VT0__FUN_0028d618 **)p;
        return FUN_00346850(vt->ti, (void *)FUN_00395ac0, 1, p + vt->off, (void *)FUN_003887f0, p);
    }
    return 0;
}

Obj__FUN_0028d618 *FUN_0028d618(Obj__FUN_0028d618 *self, char *actor, s32 extra)
{
    FUN_0027e0d8(self, actor, extra);
    self->vt = D_003BF0E8;
    self->sound = -1;
    FUN_001367a0(actor, -1, 3, 0x1F4, 0x46, 0xFF, 0x28, 0x3C, 0.15f, 2.0f, 0.1f);
    self->flags |= 0x10;
    FUN_00188fd0(actor, FUN_00188fc8(actor) | ((s64)0x8000 << 20));
    self->sound = FUN_001a43f8(FUN_00176f38(D_003E4608, D_003F9810, 1), actor, 1.0f);
    dcast(actor)->fC8 = 1;
    return self;
}
