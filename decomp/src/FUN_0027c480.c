#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Member {
    s32 pad0[4];
    VEntry *vt;
} Member;

typedef struct Obj {
    void *vt;
    char pad0[0x58 - 4];
    Member *m;
} Obj;

typedef void (*DtorFn)(void *, s32);

extern char D_003BE6A8[];
void list_free_all(void *a0);
void FUN_0017b3b0(void *a0);
void GameObject_destroy(void *a0, s32 a1);
void StandardExternalForce_destroy(void *a0, s32 a1);
void StandardModel_destroy(void *a0, s32 a1);
void StandardEffects_destroy(void *a0, s32 a1);

void ActorProjectile_destroy(Obj *self, s32 flags) {
    Member *m;

    self->vt = D_003BE6A8;
    m = self->m;
    if (m != 0)
        ((DtorFn)m->vt[1].f)((char *)m + m->vt[1].d, 3);
    StandardEffects_destroy((char *)self + 0xA8, 2);
    StandardModel_destroy((char *)self + 0x78, 2);
    StandardExternalForce_destroy((char *)self + 0x60, 2);
    list_free_all((char *)self + 0x5C);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
