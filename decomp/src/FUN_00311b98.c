/* boss::Doomsday: mostra as 12 partes, solta os dois alvos e toca os sons. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;

typedef struct Arm {
    char pad0[0x60];
    s32 f60;
    s32 f64;
    s32 f68;
} Arm;

typedef struct Boss {
    char pad0[0x60];
    Handle arm;      /* 0x60 */
    char pad64[0xB8 - 0x64];
    s32 fB8;
    s32 fBC;
} Boss;

typedef struct Self {
    s64 state;       /* 0x00 */
    s32 f8;
    s32 padC;
    s32 f10;
    s32 f14;
    char pad18[8];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    char pad30[4];
    Handle boss;     /* 0x34 */
    char pad38[0x14];
    void *part[12];  /* 0x4C */
    Handle c;        /* 0x7C */
    Handle a;        /* 0x80 */
    Handle b;        /* 0x84 */
    char pad88[0x54];
    s32 sound;       /* 0xDC */
    void *loop;      /* 0xE0 */
} Self;

extern void *handle_target(Handle *);
extern void FUN_003116d0(Self *, s32, s32);

static inline void set_anim(Obj *o, s32 v)
{
    VEnt *e = &o->vt[34];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, v);
}

asm(".extern D_003F9E08, 4");
asm(".extern D_003F9E0C, 4");
asm(".extern D_003F9E14, 4");
extern struct { s32 v; } D_003F9E08;
extern s32 D_003F9E0C;
extern s32 D_003F9E14;
extern char D_003EB200[];
extern char D_003EB3C8[];
extern V3 D_004D5838;

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void FUN_001a36b8(s32);

static inline void **at(void **t, s32 i)
{
    return &t[i];
}

void FUN_00311b98(Self *self)
{
    s32 i;

    self->f8 = 1;
    for (i = 0; i < 12; i++) {
        void **p = at(self->part, i);

        FUN_00188fd0(*p, actor_get_flags(*p) & ~0x200);
    }
    set_anim(handle_target(&self->b), 0);
    set_anim(handle_target(&self->a), 0);
    self->f20 = 900;
    D_003F9E08.v = 3600;
    if (self->f14 != 0) {
        if (self->f2C == D_003F9E14) {
            FUN_003116d0(self, 7, 0);
            self->f2C = 0;
            D_003F9E14 = 3;
        }
        self->f2C++;
    }
    if (self->f24 == D_003F9E0C) {
        FUN_003116d0(self, 5, 0);
        self->f24 = 0;
        D_003F9E0C = 3;
    }
    self->f24++;
    FUN_001a4640(lump_get_entry(D_003EB200, D_003EB3C8, 1), &D_004D5838, 1.0f);
    if (self->sound == -1) {
        self->sound = FUN_001a4640(self->loop, &D_004D5838, 1.0f);
        FUN_001a36b8(self->sound);
    }
}
