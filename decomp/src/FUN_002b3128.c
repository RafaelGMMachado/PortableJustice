/* FUN_002b3128: ataque em linha do objeto: avisa o alvo atual, toca o efeito e empurra os
 * jogadores dentro da faixa (nomes sao hipoteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj Obj;

typedef struct VE {
    s16 delta;
    s16 index;
    void *fn;
} VE;

struct Obj {
    VE *vtable;                 /* 0x00 */
    s16 heading;                /* 0x04 */
    u16 flags;                  /* 0x06 */
    char p8[0x254 - 8];
    s32 active;                 /* 0x254 */
    s32 effect;                 /* 0x258 */
    void *model;                /* 0x25C */
};

typedef struct Msg {
    Obj *owner;                 /* 0x00 */
    f32 power;                  /* 0x04 */
    V3 dir;                     /* 0x08 */
    s16 kind;                   /* 0x14 */
    s32 extra;                  /* 0x18 */
} Msg;

typedef struct Player {
    char p0[0x6C];
    Obj *entity;                /* 0x6C */
    Obj *body;                  /* 0x70 */
    char p74[0xB8 - 0x74];
} Player;

extern Player D_006C2D60[2];
extern char D_003E5AC0[];
extern char D_003E5AE0[];

extern void FUN_00181f50(Obj *self, s32 v);
extern void *lump_get_entry(const char *dir, const char *name, s32 flag);
extern s32 FUN_001a4640(void *model, V3 *pos, f32 scale);
extern void FUN_001a36b8(s32 effect);
extern f32 FUN_00142c98(s16 angle);
extern f32 FUN_00142d50(s16 angle);
extern s64 actor_get_flags(Obj *obj);
extern void FUN_00188fd0(Obj *obj, s64 flags);
extern void FUN_00186828(Obj *obj, V3 *push, s32 a, s32 b, s32 c, s32 d);

#define VCALL(o, n, type) ((type)(o)->vtable[n].fn)
#define VSELF(o, n) ((Obj *)((char *)(o) + (o)->vtable[n].delta))

static inline V3 *get_pos(Obj *o)
{
    return VCALL(o, 1, V3 *(*)(Obj *))(VSELF(o, 1));
}

static inline Obj *get_owner(Obj *o)
{
    return VCALL(o, 36, Obj *(*)(Obj *))(VSELF(o, 36));
}

static inline Obj *get_target(Obj *o)
{
    return VCALL(o, 8, Obj *(*)(Obj *))(VSELF(o, 8));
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

static inline void v3_scale(V3 *r, V3 *v, f32 s)
{
    v3_set(r, v->x * s, v->y * s, v->z * s);
}

static inline f32 dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void send_msg(Obj *self, Msg *m)
{
    Obj *t;

    m->owner = self;
    m->power = 1.0f;
    v3_set(&m->dir, 0.0f, 0.0f, 0.0f);
    m->kind = 0;
    m->extra = 0;
    t = get_target(get_owner(self));
    VCALL(t, 2, void (*)(Obj *, Msg *, f32))(VSELF(t, 2), m, 1.0f);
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
    {
        V3 *a = get_pos(D_006C2D60[i].entity);
        V3 *b = get_pos(self);

        v3_sub(&d, a, b);
    }
    v3_mul(&half, *dir, len * 0.5f);
    v3_set(&rel, d.x + half.x, d.y + half.y, 0.0f);
    t = dot(&rel, dir);
    if (-len <= t && t <= len) {
        half = *dir;
        v3_set(&d, half.x * t, half.y * t, half.z * t);
        v3_sub(&half, &rel, &d);
        {
            f32 dist = half.x * half.x + half.y * half.y;

            if (dist < 14400.0f) {
                V3 n;
                V3 push;
                V3 vel;
                f32 side;
                Obj *body;

                v3_set(&n, FUN_00142c98(self->heading), FUN_00142d50(self->heading), 0.0f);
                side = dot(&n, &rel);
                if (self->active != 0 && 0.0f < side) {
                    v3_scale(&vel, &n, 60.0f);
                    v3_scale(&push, &vel, 1.5f);
                    FUN_00186828(D_006C2D60[i].entity, &push, 0, 0, 0, 0);
                }
                if (side < 0.0f)
                    v3_set(&n, -n.x, -n.y, -n.z);
                body = D_006C2D60[i].body;
                if (body != 0 && dist < 5184.0f) {
                    VCALL(body, 13, void (*)(Obj *, V3 *, f32))(VSELF(body, 13), &n, 0.4f);
                }
            }
        }
    }
}

void BigFan_v23(Obj *self)
{
    Msg m;

    FUN_00181f50(self, 600);
    send_msg(self, &m);
    if (self->active != 0 && self->model == 0) {
        self->model = lump_get_entry(D_003E5AC0, D_003E5AE0, 1);
        if (self->model != 0) {
            start_effect(self);
            FUN_001a36b8(self->effect);
        }
    }
    {
        Obj *t = get_target(get_owner(self));

        if ((VCALL(t, 11, Obj *(*)(Obj *))(VSELF(t, 11))->flags & 0x80)
            && !(actor_get_flags(self) & 0x200)) {
            FUN_00188fd0(self, actor_get_flags(self) | 0x200);
        }
    }
    if (!(actor_get_flags(self) & 0x200)) {
        V3 dir;
        f32 len = 286.0f;
        s32 i;

        v3_set(&dir, FUN_00142d50(self->heading), -FUN_00142c98(self->heading), 0.0f);
        for (i = 0; i < 2; i++)
            sweep(self, &dir, len, i);
    }
}
