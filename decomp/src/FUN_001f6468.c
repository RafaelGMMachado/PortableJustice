/* Construtor derivado: base FUN_001f5fc0 e um membro em +0x40 (emissor com dois vetores). */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    f32 x, y, z;
} __attribute__((aligned(16))) Vec1F6468;

typedef struct {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 id;
    /* 0x08 */ u8 data[0x30];
} Member1F6468;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ void *vtbl;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ Member1F6468 m;
} Obj1F6468;

void Power_GlowOscillator_construct(Obj1F6468 *self, void *arg1, u32 color, s32 a3, s32 a4, s32 a5, s32 a6, f32 f);  /* extern */
void *lib_memset(void *dst, s32 value, s32 size);                                            /* extern */
void FUN_00383760(Member1F6468 *m, const Vec1F6468 *pos, const Vec1F6468 *dir);                /* extern */
s32 FUN_0018ac88(void);                                                                        /* extern */
extern s32 D_003B8EA8[];

static inline void vec_set(Vec1F6468 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void member_ctor(Member1F6468 *m) {
    m->active = 0;
    m->id = 0;
    lib_memset(m->data, 0, sizeof(m->data));
}

static inline void member_start(Member1F6468 *m, const Vec1F6468 *pos, const Vec1F6468 *dir) {
    FUN_00383760(m, pos, dir);
    m->id = FUN_0018ac88();
    m->active = 1;
}

Obj1F6468 *Power_GLGlowOscillator_construct(Obj1F6468 *self, void *arg1) {
    Vec1F6468 pos;
    Vec1F6468 dir;

    Power_GlowOscillator_construct(self, arg1, 0x0832FA32, 8, 0x20, 1, 1, 0.3f);
    self->unk34 = 1;
    self->unk38 = 1;
    self->unk3C = 1;
    self->vtbl = D_003B8EA8;
    member_ctor(&self->m);
    vec_set(&pos, 0.0f, 0.0f, 0.0f);
    vec_set(&dir, 0.0f, 1.0f, 0.0f);
    member_start(&self->m, &pos, &dir);
    return self;
}
