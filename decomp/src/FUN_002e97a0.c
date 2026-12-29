/* Entrada de um estado de ataque: guarda o estado anterior, troca dois parametros e toca um som. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Snd Snd;
typedef struct Self {
    VEnt *vt;
    char pad4[0x490];
    s32 f494;
    s32 f498;
    s32 f49C;
    char pad4A0[0xC];
    s32 state;      /* 0x4AC */
    s32 prevState;  /* 0x4B0 */
    s32 pad4B4;
    void *sound;    /* 0x4B8 */
    s32 f4BC;
    char pad4C0[8];
    s32 f4C8;
    char pad4CC[0xC];
    s32 f4D8;
    s32 f4DC;
    s32 f4E0;
    char pad4E4[8];
    f32 f4EC;
    f32 f4F0;
} Self;

extern char D_003E84C0[];
extern char D_003E8200[];
extern char D_003E84D8[];

extern void FUN_002cae10(Self *self, char *name);
extern void FUN_002cc230(Self *self, s32 v);
extern Snd *lump_get_entry(char *a, char *b, s32 c);
extern void *FUN_001a4640(Snd *s, V3 *pos, f32 vol);
extern void FUN_001a36b8(void *h);

static inline f32 get_a(Self *o) {
    VEnt *e = &o->vt[5];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 get_b(Self *o) {
    VEnt *e = &o->vt[7];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void set_a(Self *o, f32 v) {
    VEnt *e = &o->vt[6];
    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}

static inline void set_b(Self *o, f32 v) {
    VEnt *e = &o->vt[8];
    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}

static inline V3 *get_pos(Self *o) {
    VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

void FUN_002e97a0(Self *self) {
    Snd *snd;

    self->f4BC = 0;
    self->f4D8 = 0;
    self->f4E0 = 0;
    self->f498 = 0;
    self->f494 = 1;
    self->prevState = self->state;
    self->state = 10;
    self->f4DC = 0xBF;
    self->f49C = 1;
    FUN_002cae10(self, D_003E84C0);
    self->f4EC = get_a(self);
    self->f4F0 = get_b(self);
    set_a(self, 86.0f);
    set_b(self, 1000.0f);
    self->f4C8 = 2;
    FUN_002cc230(self, 1);
    snd = lump_get_entry(D_003E8200, D_003E84D8, 1);
    {
        V3 tmp = *get_pos(self);

        FUN_001a36b8(self->sound = FUN_001a4640(snd, &tmp, 1.0f));
    }
}
