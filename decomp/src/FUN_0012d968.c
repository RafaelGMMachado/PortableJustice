#include "../include/common.h"

/* Construtor derivado de FUN_0011b358 com handle do alvo em +0x18 (hipotese). */
struct Obj__FUN_0012d968 {
    s32 f0;
    s32 f4;
    char *vt;
    s32 fC;
    s32 f10;
    s32 *f14;
    void *handle;
};
extern char D_003B4180[];
extern s32 D_004D5100[];
extern s32 D_004D5158[];
extern void FUN_0011b358(struct Obj__FUN_0012d968 *self, void *target);
extern void FUN_0025a200(void **handle, void *target);

struct Obj__FUN_0012d968 *FUN_0012d968(struct Obj__FUN_0012d968 *self, void *target, s32 a, s32 alt)
{
    FUN_0011b358(self, target);
    self->vt = D_003B4180;
    self->fC = 0;
    self->f10 = a;
    self->f14 = D_004D5100;
    self->handle = 0;
    FUN_0025a200(&self->handle, target);
    if (alt != 0)
        self->f14 = D_004D5158;
    return self;
}
