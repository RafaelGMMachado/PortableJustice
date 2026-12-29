#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *, void *); } VEnt;
typedef struct Obj {
    VEnt *vt;
    char pad4[0x48C];
    s32 f490;
    char pad494[0x58];
    s32 f4EC;
    char pad4F0[0x30];
    s32 f520;
} Obj;
void FUN_002dd378(Obj *self);

void FUN_002dd318(Obj *self) {
    VEnt *e = &self->vt[2];
    s32 lim;

    e->fn((char *)self + e->delta, &self->f520);
    lim = 720;
    if (self->f4EC != 0) lim = 60;
    if (self->f490 >= lim) FUN_002dd378(self);
}
