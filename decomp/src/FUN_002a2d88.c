#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Msg {
    void *self;
    f32 k;
    V3 v;
    s16 s;
    s32 n;
} Msg;

typedef struct VEnt { s16 delta; s16 pad; void *fn; } VEnt;

typedef struct Obj {
    char pad0[0x3DC];
    s32 f3DC;
    char pad1[0x3F0 - 0x3E0];
    s32 f3F0;
} Obj;

typedef struct Hero {
    char pad0[0x6C];
    Obj *obj;
    char pad1[0xB8 - 0x6C - sizeof(void *)];
} Hero;

typedef struct Self {
    VEnt *vt;
    char pad0[0x118 - sizeof(void *)];
    s32 f118;
    s32 f11C;
    s32 f120;
} Self;

extern Hero D_006C2D60[];

extern s32 FUN_00181f50(void *, s32);
extern void FUN_00258758(void *, Msg *);
extern f32 FUN_002ca018(void *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_002a3070(void *, s32);

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

void SatteliteDish_v23(Self *self)
{
    Msg msg;
    V3 *mv;
    VEnt *e;
    void *o;
    VEnt *e2;
    f32 a;
    f32 b;

    if (FUN_00181f50(self, 600) == 0) {
        return;
    }
    msg.self = self;
    msg.k = 1.0f;
    mv = &msg.v;
    msg.v.x = 0.0f;
    mv->y = 0.0f;
    mv->z = 0.0f;
    msg.s = 0;
    msg.n = 0;
    FUN_00258758(self, &msg);
    e = &self->vt[38];
    o = ((void *(*)(void *))e->fn)((char *)self + e->delta);
    e2 = &(*(VEnt **)o)[10];
    if (((s32 (*)(void *))e2->fn)((char *)o + e2->delta) != 0 && self->f11C == 0) {
        FUN_002a3070(self, 1);
        return;
    }
    if (self->f118 != 0) {
        a = FUN_002ca018(self, 0);
        b = FUN_002ca018(self, 1);
        if (a < 95.0f && !(actor_get_flags(D_006C2D60[0].obj) & 0x800000) && D_006C2D60[0].obj->f3DC == 0) {
            D_006C2D60[0].obj->f3F0 = 1;
        } else if (a > 95.0f && a < 150.0f) {
            D_006C2D60[0].obj->f3F0 = 0;
        }
        if (b < 95.0f && !(actor_get_flags(D_006C2D60[1].obj) & 0x800000) && D_006C2D60[1].obj->f3DC == 0) {
            D_006C2D60[1].obj->f3F0 = 1;
        } else if (b > 95.0f && b < 150.0f) {
            D_006C2D60[1].obj->f3F0 = 0;
        }
    } else if (self->f120 != 0) {
        self->f120 = 0;
        D_006C2D60[0].obj->f3F0 = 0;
        D_006C2D60[1].obj->f3F0 = 0;
    }
}
