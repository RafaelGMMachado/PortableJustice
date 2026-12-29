/* FUN_002ade80: construtor de um projetil derivado de FUN_00188550, com os modelos carregados por nome (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    f32 t0;
    f32 t1;
    u8 a;
    u8 b;
} Timer;

typedef struct {
    void *vtbl;              /* 0x00 */
    char pad04[0x58 - 0x04];
    V3 vel;                  /* 0x58 */
    Timer tm;                /* 0x64 */
    char pad70[0x94 - 0x70];
    V3 f94;                  /* 0x94 */
    s32 fA0;                 /* 0xA0 */
    u8 fA4;
    u8 fA5;
    u8 fA6;
    u8 fA7;
    u8 fA8;                  /* 0xA8 */
    char padA9[3];
    s32 fAC;
    f32 fB0;
    s16 fB4;
    s16 fB6;
    s32 fB8;
    s64 fC0;                 /* 0xC0 */
    s32 fC8;
    void *fCC;
    s32 fD0;
    void *res[8];            /* 0xD4 */
} Obj;

extern char D_003E5918[];
extern char D_003C1328[];
extern char D_003A9F00[];
extern char D_003A9F10[];
extern char D_003A9F20[];
extern char D_003E5928[];
extern char D_003E5940[];
extern char D_003E5958[];
extern char D_003E5970[];
extern char D_003E5988[];
extern char D_003E59A0[];

extern void GameObject_construct_00188550(Obj *self, void *name, V3 *pos, s32 a3);
extern s64 actor_get_flags(Obj *self);
extern void FUN_00188fd0(Obj *self, s64 flags);
extern void GameObject_v6(Obj *self, f32 v);
extern void GameObject_v4(Obj *self, s16 ang);
extern void FUN_00181ce8(Obj *self);
extern void *lump_get_entry(void *pack, void *name, s32 n);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void timer_init(Timer *t) {
    t->t0 = 0.0f;
    t->t1 = 0.0f;
    t->b = 0;
    t->a = 0;
}

Obj *Meteor_construct(Obj *self, BYREF_PARAM(V3, dest), s16 ang, s32 a3, BYREF_PARAM(V3, pos), V3 *vel, s32 t2, s32 t3, void *owner)
{ BYREF_LOCAL(V3, dest) BYREF_LOCAL(V3, pos)
    GameObject_construct_00188550(self, D_003E5918, &pos, 0);
    self->vtbl = D_003C1328;
    v3_set(&self->vel, 0.0f, 0.0f, 0.0f);
    {
        Timer *t = &self->tm;
        t->t0 = 0.0f;
        t->t1 = 0.0f;
        v3_set(&self->f94, 0.0f, 0.0f, 0.0f);
        t->a = 0;
        t->b = 0;
    }
    self->fA8 = t2;
    self->fB8 = a3;
    self->fC8 = t3;
    self->fA4 = 0;
    self->fA5 = 0;
    self->fA6 = 0;
    self->fAC = 0;
    self->fB4 = 0;
    self->fD0 = 0;
    self->fCC = owner;
    self->fA0 = -1;
    self->fB6 = 1000;
    self->fC0 = -1;
    GameObject_v6(self, 12.0f);
    FUN_00188fd0(self, actor_get_flags(self) | 0x04000200);
    if (vel == 0) {
        self->fA7 = 0;
        self->vel.x = (dest.x - pos.x) * 0.5f / 60.0f;
        self->vel.y = (dest.y - pos.y) * 0.5f / 60.0f;
        self->vel.z = 13.333333f;
        self->fB0 = pos.z;
    } else {
        self->fA7 = 1;
        self->vel = *vel;
        self->fB0 = dest.z - (pos.z - dest.z) * 3.0f;
    }
    GameObject_v4(self, ang - 0x4000);
    FUN_00181ce8(self);
    self->res[0] = lump_get_entry(D_003A9F00, D_003A9F10, 1);
    self->res[1] = lump_get_entry(D_003A9F00, D_003A9F20, 1);
    self->res[2] = lump_get_entry(D_003A9F00, D_003E5928, 1);
    self->res[3] = lump_get_entry(D_003A9F00, D_003E5940, 1);
    self->res[4] = lump_get_entry(D_003A9F00, D_003E5958, 1);
    self->res[5] = lump_get_entry(D_003A9F00, D_003E5970, 1);
    self->res[6] = lump_get_entry(D_003A9F00, D_003E5988, 1);
    self->res[7] = lump_get_entry(D_003A9F00, D_003E59A0, 1);
    return self;
}
