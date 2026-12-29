/* boss::Doomsday: esconde as 12 partes, para os dois alvos e troca o som. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Self {
    char pad0[8];
    s32 f8;
    char padC[0x14];
    s32 f20;
    char pad24[0x28];
    void *part[12];  /* 0x4C */
    char pad7C[4];
    Handle a;        /* 0x80 */
    Handle b;        /* 0x84 */
    char pad88[0x54];
    s32 sound;       /* 0xDC */
} Self;

extern char D_003EB200[];
extern char D_003EB3E0[];
extern V3 D_004D5838;

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void *handle_target(Handle *);
extern void FUN_001a4038(s32);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);

static inline void set_anim(Obj *o, s32 v)
{
    VEnt *e = &o->vt[34];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, v);
}

static inline void **at(void **t, s32 i)
{
    return &t[i];
}

void FUN_00311d40(Self *self)
{
    s32 i;

    self->f8 = 0;
    for (i = 0; i < 12; i++) {
        void **p = at(self->part, i);

        FUN_00188fd0(*p, actor_get_flags(*p) | 0x200);
    }
    set_anim(handle_target(&self->b), -1);
    set_anim(handle_target(&self->a), -1);
    FUN_001a4038(self->sound);
    self->sound = -1;
    FUN_001a4640(lump_get_entry(D_003EB200, D_003EB3E0, 1), &D_004D5838, 1.0f);
    self->f20 = -1;
}
