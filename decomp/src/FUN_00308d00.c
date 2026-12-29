/* FUN_00308d00: vira o chefe para o alvo e sorteia, por peso, um dos ataques validos pela
 * distancia, angulo e altura (nomes sao hipoteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Actor {
    VEnt *vt;                   /* 0x000 */
    char pad4[0x55];
    u8 phase;                   /* 0x059 */
    char pad5A[0x1D4 - 0x5A];
    s32 attack;                 /* 0x1D4 */
    char pad1D8[0x21C - 0x1D8];
    s32 level;                  /* 0x21C */
    char pad220[0x470 - 0x220];
    s32 target;                 /* 0x470 */
} Actor;

typedef struct Self {
    Actor *actor;               /* 0x00 */
} Self;

typedef struct Target {
    char pad0[0x784];
    s32 kind;                   /* 0x784 */
} Target;

typedef struct Attack {
    f32 min;                    /* 0x00 */
    f32 max;                    /* 0x04 */
    f32 angle;                  /* 0x08 */
    s32 weight;                 /* 0x0C */
    s32 above;                  /* 0x10 */
    s32 below;                  /* 0x14 */
    char pad18[0xAC - 0x18];
} Attack;

typedef struct Handle { Obj *obj; } __attribute__((aligned(16))) Handle;

extern Attack D_006CD040[];
extern Attack D_006CD248[];
extern Attack D_006CD450[];
extern Attack D_006CD658[];
extern Attack D_006CD860[];
extern Attack D_006CDA68;
extern Attack D_006CDB18;
extern Attack D_006CDBC8;
extern Attack D_006CDC78;
extern Attack D_006CDD28;
extern f32 D_003FBE0C;
extern f32 D_003FBE10;
extern u32 D_003F7278;

extern Obj *handle_target(void *);
extern void handle_set(Handle *, Obj *);
extern void list_free_all(Handle *);
extern s32 lib_fixunssfsi(f32);
extern void FUN_00305a18(Actor *, V3 *, s32);
extern s32 FUN_002cb710(f32);
extern s32 FUN_002ca5a0(Actor *, V3 *);
extern f32 sqrtf(f32);

static inline void *vptr(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline V3 *v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
    *out = *v;
    return v;
}

static inline s32 is_zero(const V3 *v)
{
    return v->x == 0.0f && v->y == 0.0f && v->z == 0.0f;
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline void handle_zero(Handle *h) { h->obj = 0; }

static inline s32 target_kind(Actor *a)
{
    Handle h;
    Target *t;

    handle_zero(&h);
    handle_set(&h, handle_target(&a->target));
    t = (Target *)handle_target(&h);
    list_free_all(&h);
    return t->kind;
}

static inline void v3_normalize(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void face(Self *self, V3 *dir)
{
    V3 n;

    v3_normalize(dir);
    n = *dir;
    FUN_00305a18(self->actor, dir, 0);
}

void GuardianPivotState_v3(Self *self)
{
    Handle h;
    V3 d, dir;
    s32 kind;

    handle_zero(&h);
    handle_set(&h, handle_target(&self->actor->target));
    {
        V3 *p = (V3 *)vptr(handle_target(&h), 1);

        v3_sub(&d, p, (V3 *)vptr(self->actor, 1));
    }
    dir = d;
    if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 0.0f) {
        face(self, &dir);
    }
    if (!FUN_002cb710(0.5f)) {
        list_free_all(&h);
        return;
    }
    kind = target_kind(self->actor);
    if (kind < 6) {
        if (kind >= 3) {
        list_free_all(&h);
        return;
    }
    }
    {
        {
            f32 angle = FUN_002ca5a0(self->actor, (V3 *)vptr(handle_target(&h), 1));
            f32 dist = sqrtf(d.x * d.x + d.y * d.y);
            V3 *p = (V3 *)vptr(handle_target(&h), 1);
            f32 dz = p->z - ((V3 *)vptr(self->actor, 1))->z;
            s32 lv = self->actor->level;
            Attack *list[10] = {
                &D_006CD040[lv], &D_006CD248[lv], &D_006CD450[lv], &D_006CD658[lv], &D_006CD860[lv],
                &D_006CDA68, &D_006CDBC8, &D_006CDB18, &D_006CDC78, &D_006CDD28
            };
            Attack *cand[10];
            s32 i, count = 0, total = 0;

            for (i = 0; i < lv + 8; i++) {
                Attack *a = list[i];

                if (((a->above && D_003FBE0C <= dz) || (a->below && dz < D_003FBE10))
                    && angle < a->angle && a->min <= dist && dist <= a->max) {
                    cand[count++] = a;
                    total += a->weight;
                }
            }
            if (!count) {
                list_free_all(&h);
                return;
            }
            {
                s32 r = (s32)rnd() % total;
                s32 k = 0;
                s32 acc = cand[0]->weight;
                Attack *pick;

                while (r >= acc)
                    acc += cand[++k]->weight;
                pick = cand[k];
                if (pick == &D_006CD040[lv]) {
                    self->actor->attack = 0;
                    self->actor->phase = 5;
                } else if (pick == &D_006CD248[lv]) {
                    self->actor->attack = 1;
                    self->actor->phase = 5;
                } else if (pick == &D_006CD450[lv]) {
                    self->actor->attack = 2;
                    self->actor->phase = 5;
                } else if (pick == &D_006CD658[lv]) {
                    self->actor->attack = 3;
                    self->actor->phase = 5;
                } else if (pick == &D_006CD860[lv]) {
                    self->actor->attack = 4;
                    self->actor->phase = 5;
                } else if (pick == &D_006CDA68) {
                    self->actor->phase = 2;
                } else if (pick == &D_006CDB18 || pick == &D_006CDBC8) {
                    self->actor->attack = 5;
                    self->actor->phase = 5;
                } else if (pick == &D_006CDC78) {
                    self->actor->attack = 6;
                    self->actor->phase = 5;
                } else if (pick == &D_006CDD28) {
                    self->actor->attack = 7;
                    self->actor->phase = 5;
                }
            }
        }
    }
    list_free_all(&h);
}
