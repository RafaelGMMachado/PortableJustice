/* FUN_00319dd0: desenha o objeto com os vertices copiados para o scratchpad e devolve o
 * buffer no fim. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void (*f)(void *);
} VEnt;

typedef struct Block { f32 m[12]; } Block;

typedef struct Self {
    char pad0[0x300];
    Block cur;      /* 0x300 */
    Block prev;     /* 0x330 */
    char pad360[0x3C];
    void *verts;    /* 0x39C */
    char pad3A0[8];
    s32 w, h;       /* 0x3A8 */
    char pad3B0[0x1C];
    s32 dirty;      /* 0x3CC */
    VEnt *vt;       /* 0x3D0 */
} Self;

#define SCRATCHPAD ((void *)(__PTRDIFF_TYPE__)0x70000000)

extern void *lib_memcpy(void *dst, void *src, s32 n);
extern void FUN_0031a200(void);
extern void FlushCache(s32);
extern void FUN_00319fe8(Self *, f32, f32, f32);
extern void FUN_0031a2a0(Self *);
extern void FUN_0031a6b8(Self *);
extern void FUN_0031b3f0(Self *);
extern void FUN_001131c8(Self *, s32, f32);
extern void FUN_0031b750(Self *);
extern void FUN_0031b980(Self *, void *);
extern void FUN_0031a268(void);

static inline void vcall(Self *o, s32 n) {
    o->vt[n].f((u8 *)o + o->vt[n].d);
}

void Cloth_PS2_v4(Self *self, void *list, f32 x, f32 y, f32 z) {
    void *saved = self->verts;
    s32 size = self->w * self->h * 0x30;
    f32 rate;

    self->verts = SCRATCHPAD;
    lib_memcpy(SCRATCHPAD, saved, size);
    FUN_0031a200();
    FlushCache(0);
    if (self->dirty != 0) {
        self->prev = self->cur;
        self->dirty = 0;
    }
    FUN_00319fe8(self, x, y, z);
    rate = 0.25f;
    vcall(self, 3);
    FUN_0031a2a0(self);
    vcall(self, 3);
    FUN_0031a6b8(self);
    vcall(self, 3);
    FUN_0031a2a0(self);
    vcall(self, 3);
    FUN_0031a6b8(self);
    FUN_0031b3f0(self);
    vcall(self, 3);
    FUN_001131c8(self, 1, rate);
    FUN_001131c8(self, 2, rate);
    FUN_0031b750(self);
    if (list != 0) {
        FUN_0031b980(self, list);
    }
    vcall(self, 1);
    lib_memcpy(saved, self->verts, size);
    self->verts = saved;
    FUN_0031a268();
}
