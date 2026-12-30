/* FUN_002ecee8: ataque de area (hipotese: chefe): para cada um dos dois
 * jogadores ao alcance, dispara uma salva e solta destrocos em volta. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 delta;
    s16 pad;
    void *fn;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Player {
    char p0[0x6C];
    Obj *obj;            /* 0x6C */
    char p70[0x48];
} Player;

typedef struct Self {
    char p0[0x48C];
    s32 state;           /* 0x48C */
    char p490[8];
    f32 x;               /* 0x498 */
    f32 y;               /* 0x49C */
    char p4a0[0xC4];
    s32 t;               /* 0x564 */
} Self;

typedef struct Debris {
    char p0[0x134];
    s32 flags;           /* 0x134 */
    char p138[0x4C];
    s32 once;            /* 0x184 */
} Debris;

extern struct { u32 seed; } D_003F7278;
extern Player D_006C2D60[];
extern f32 D_006BC8F8[];
extern char D_003E87C0[];
extern char D_003E8910[];
extern char D_003E8920[];

extern f32 sqrtf(f32);
extern f32 FUN_002ca018(Self *, s32);
extern u32 actor_get_flags(Obj *);
extern s32 FUN_00188c60(Self *);
extern s32 lib_fixunssfsi(f32);
extern void FUN_00126068(Self *, s32, V3 *, s32, f32);
extern void *FUN_0017b380(s32);
extern Debris *PhProp_construct_0029e230(void *, V3 *, f32, char *, char *, char *, TargetMask, s32, s32);
extern void FUN_0029d0b8(Debris *, s32);
extern void FUN_0029d108(Debris *, s32);

static inline V3 *vpos(Obj *o)
{
    VEnt *e = &o->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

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

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline s32 slot_id(Self *self, s32 group, s32 per)
{
    s32 r = FUN_00188c60(self) % 6;

    s32 base = group * per + 60;

    return base + r;
}

void FUN_002ecee8(Self *self)
{
    V3 q;
    V3 w;
    V3 n;
    s32 i;

    if (self->state == 10 || self->state == 11)
        return;
    self->t++;
    for (i = 0; i < 2; i++) {
        f32 range = FUN_002ca018(self, i);
        V3 *p = vpos(D_006C2D60[i].obj);
        f32 dx = p->x - self->x;
        f32 dy = p->y - self->y;
        f32 dist = sqrtf(dx * dx + dy * dy);
        f32 min = 360.0f;

        if (self->state == 9)
            min = 240.0f;
        if (dist < 480.0f && min < range && !(actor_get_flags(D_006C2D60[i].obj) & 0x800000)) {
            s32 wait = 60;

            if (self->t > wait) {
                s32 count = (FUN_00188c60(self) & 3) + 2;
                s32 k;
                s32 j;

                for (k = 0; k < count; k++) {
                    s32 id = slot_id(self, k, 21);
                    V3 *pos = vpos(D_006C2D60[i].obj);
                    V3 t;
                    V3 *d = &t;

                    randdir(&t);
                    { f32 s = invsqrt(t.x * t.x + t.y * t.y + t.z * t.z); v3_scale(d, s); }
                    n = *d;
                    v3_mul(&w, &n, 60.0f);
                    v3_add(&q, pos, &w);
                    FUN_00126068(self, id, &q, 0, 10.0f);
                }
                {
                    s32 base = 60;  /* o resto usa o literal; a soma, a variavel */

                    self->t = -(FUN_00188c60(self) % 60 + base);
                }
                j = 0;
                {
                    s32 total = count * 3;

                    for (; j < total; j++) {
                    V3 *pos = vpos(D_006C2D60[i].obj);
                    V3 t;
                    V3 *d = &t;

                    randdir(&t);
                    { f32 s = invsqrt(t.x * t.x + t.y * t.y + t.z * t.z); v3_scale(d, s); }
                    n = *d;
                    v3_mul(&w, &n, 36.0f);
                    v3_set(&q, pos->x + w.x, pos->y + w.y, D_006BC8F8[0] + (f32)j * 2.0f * 12.0f);
                    {
                        Debris *o = PhProp_construct_0029e230(FUN_0017b380(0x248), &q, 1.0f, D_003E87C0, D_003E8910, D_003E8920, 1, 0x8102, 0);

                        FUN_0029d0b8(o, 0);
                        FUN_0029d108(o, 60);
                        o->once = 1;
                        o->flags |= 0x400;
                    }
                }
                }
            }
        }
    }
}
