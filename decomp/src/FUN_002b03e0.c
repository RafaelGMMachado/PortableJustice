/* FUN_002b03e0: rastro a frente do objeto; empurra para o lado os jogadores dentro dele (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj Obj;

typedef struct VtPos {
    s16 delta;
    s16 index;
    V3 *(*fn)(void *self);
} VtPos;

typedef struct VtPush {
    s16 delta;
    s16 index;
    void (*fn)(void *self, V3 *dir, f32 force);
} VtPush;

struct Obj {
    void *vtable;               /* 0x00 */
    s16 heading;                /* 0x04 */
    char p6[0x98 - 6];
    s32 active;                 /* 0x98 */
    s32 effect;                 /* 0x9C */
    void *model;                /* 0xA0 */
};

typedef struct Player {
    char p0[0x6C];
    Obj *entity;                /* 0x6C */
    Obj *body;                  /* 0x70 */
    char p74[0xB8 - 0x74];
} Player;

extern Player D_006C2D60[2];
extern char D_003E59C8[];
extern char D_003E59D8[];

extern void FUN_00181f50(Obj *self, s32 v);
extern void *lump_get_entry(const char *dir, const char *name, s32 flag);
extern s32 FUN_001a4640(void *model, V3 *pos, f32 scale);
extern void FUN_001a36b8(s32 effect);
extern f32 FUN_00142c98(s16 angle);
extern f32 FUN_00142d50(s16 angle);
extern s64 actor_get_flags(Obj *obj);

static inline V3 *get_pos(Obj *o)
{
    VtPos *vt = (VtPos *)o->vtable;

    return vt[1].fn((char *)o + vt[1].delta);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_mul(V3 *r, V3 v, f32 s)
{
    v3_set(r, v.x * s, v.y * s, v.z * s);
}

static inline f32 dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void start_effect(Obj *self)
{
    V3 p = *get_pos(self);

    self->effect = FUN_001a4640(self->model, &p, 1.0f);
}

static inline void sweep(Obj *self, V3 *dir, f32 len, s32 i)
{
    V3 rel;
    V3 d;
    V3 half;
    f32 t;

    if (actor_get_flags(D_006C2D60[i].entity) & 0x800000)
        return;
    if (D_006C2D60[i].body == 0)
        return;
    {
        V3 *a = get_pos(D_006C2D60[i].entity);
        V3 *b = get_pos(self);

        v3_sub(&d, a, b);
    }
    v3_mul(&half, *dir, len * 0.5f);
    v3_set(&rel, d.x + half.x, d.y + half.y, 0.0f);
    t = dot(&rel, dir);
    if (0.0f <= t && t <= len) {
        half = *dir;
        v3_set(&d, half.x * t, half.y * t, half.z * t);
        v3_sub(&half, &rel, &d);
        if (half.x * half.x + half.y * half.y < 2304.0f) {
            V3 n;
            VtPush *vt;
            Obj *body;

            v3_set(&n, FUN_00142d50(self->heading), -FUN_00142c98(self->heading), 0.0f);
            if (dot(&n, &rel) < 0.0f)
                v3_set(&n, -n.x, -n.y, -n.z);
            body = D_006C2D60[i].body;
            vt = (VtPush *)body->vtable;
            vt[13].fn((char *)body + vt[13].delta, &n, 0.4f);
        }
    }
}

void LaserTrap_v23(Obj *self)
{
    FUN_00181f50(self, 600);
    if (self->active == 0)
        return;
    if (self->model == 0) {
        self->model = lump_get_entry(D_003E59C8, D_003E59D8, 1);
        if (self->model != 0) {
            start_effect(self);
            FUN_001a36b8(self->effect);
        }
    }
    {
        V3 dir;
        f32 len = 132.0f;
        s32 i;

        v3_set(&dir, FUN_00142c98(self->heading), FUN_00142d50(self->heading), 0.0f);
        for (i = 0; i < 2; i++)
            sweep(self, &dir, len, i);
    }
}
