#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Slot { s16 delta; s16 index; void *fn; } Slot;

typedef struct Obj { Slot *vt; s16 h4; } Obj;

typedef struct Seed { u32 s; } Seed;
extern Seed D_003F7280;

extern s32 FUN_00180d48(void *emitter);
extern void FUN_00180f88(void *emitter, s32 a, V3 *pos, s16 h, s32 idx, V3 *out, s32 b, s32 c, f32 scale);
extern s32 FUN_00188c60(Obj *self);
extern V3 FUN_00188d68(Obj *self);
extern void *FUN_00158368(V3 *v);
extern void particle_add(void *o, V3 *a, V3 *b, f32 t);

#define VCALL(self, off, type) ((type)((Slot *)((u8 *)(self)->vt + (off)))->fn)
#define VTHIS(self, off) ((void *)((u8 *)(self) + ((Slot *)((u8 *)(self)->vt + (off)))->delta))

static inline f32 frand(void)
{
    D_003F7280.s = D_003F7280.s * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7280.s >> 16) * 0.0000152587890625f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *r, const V3 *v, f32 s) { v3_set(r, v->x * s, v->y * s, v->z * s); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline V3 *get_pos(Obj *self)
{
    return VCALL(self, 8, V3 *(*)(void *))(VTHIS(self, 8));
}

static inline void jitter(f32 *v, const f32 *q)
{
    *v += (*v - *q) * 0.2589989900588989f + (frand() - 0.5f) * 4.036971092224121f;
}

static inline void **get_h(Obj *self)
{
    return VCALL(self, 0x118, void **(*)(void *))(VTHIS(self, 0x118));
}

static inline void get_vel(V3 *out, void **h2)
{
    Slot *h2vt = (Slot *)*h2;
    ((void (*)(V3 *, void *))h2vt[5].fn)(out, (u8 *)h2 + h2vt[5].delta);
}

void FUN_0026ebf0(Obj *self)
{
    void **handle = VCALL(self, 0x138, void **(*)(void *))(VTHIS(self, 0x138));
    Slot *hvt = (Slot *)*handle;
    void *emitter = ((void *(*)(void *))hvt[2].fn)((u8 *)handle + hvt[2].delta);
    s32 n = FUN_00180d48(emitter);
    V3 a;
    V3 b;
    s32 count;
    s32 i;

    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 0.0f, 0.0f);
    if (n > 0) {
        count = n > 30 ? n : 31;
        if (count >= 48)
            count = 47;
        for (i = 0; i < count; i++) {
            V3 p = *get_pos(self);
            void **h2;
            Slot *h2vt;
            V3 vel;

            FUN_00180f88(emitter, 0, &p, self->h4, FUN_00188c60(self) % n, &a, 0, 0, 1.0f);
            jitter(&a.x, &get_pos(self)->x);
            jitter(&a.y, &get_pos(self)->y);
            { V3 tmp; V3 *t = &tmp; get_vel(t, get_h(self)); v3_scale(&vel, &tmp, 0.05f); }
            { V3 dir; V3 tmp = FUN_00188d68(self); v3_scale(&dir, &tmp, 9.0f); v3_add(&p, &vel, &dir); }
            b = p;
            particle_add(FUN_00158368(&a), &a, &b, 0.0f);
        }
    }
}
