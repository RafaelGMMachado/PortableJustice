/* FUN_0023a7c0 (SpellGeyser): solta 100 jatos de particulas em volta do dono: uma para cima, uma para
   baixo e, a cada duas voltas, uma saindo da mao dele. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95: { delta, indice, funcao }. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Owner {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 0x006];
    s32 pool;               /* 0x0A8 */
    s8 slot;                /* 0x0AC */
    char p0AD[0x260 - 0x0AD];
    char **names;           /* 0x260 */
    char p264[0x3DC - 0x264];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x6F8 - 0x3E0];
    char action[4];         /* 0x6F8 */
} Owner;

typedef struct Node {
    struct Node *next;      /* 0x00 */
    s32 f4, f8;
    Owner *obj;             /* 0x0C */
} Node;

typedef struct List { Node *head; s32 pad[3]; } List;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Forced { s32 n; } Forced;

/* Parte comum das magias (construtor FUN_0019f2c8). */
#define SPELL_BASE \
    s32 x00; \
    u32 seed;               /* 0x04 */ \
    s32 level;              /* 0x08 */ \
    Def *st;                /* 0x0C */ \
    Owner *o;               /* 0x10 */ \
    f32 x14;                /* 0x14 */ \
    s32 mode;               /* 0x18 */ \
    s32 x1C;                /* 0x1C */ \
    s32 x20;                /* 0x20 */ \
    s32 x24;                /* 0x24 */ \
    s32 end;                /* 0x28 */ \
    void *vt                /* 0x2C */

typedef struct Geyser {
    SPELL_BASE;
    s32 x30;                /* 0x30 */
    s32 tEnd;               /* 0x34 */
    s32 t1;                 /* 0x38 */
    s32 t2;                 /* 0x3C */
    s32 count;              /* 0x40 */
    s32 x44;                /* 0x44 */
    void *anim;             /* 0x48 */
} Geyser;

static inline V3 *o_pos(Owner *o)
{
    VE *e = &o->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

/* sorteio do proprio objeto (LCG), 0 a 1 */
static inline f32 srand01(Geyser *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

extern u32 D_003F7278;
extern char D_006C6590[];
extern char D_006C6538[];
extern char D_006C65E8[];

extern V3 FUN_001894d0(void *, s32);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline f32 srange(Geyser *self, f32 lo, f32 hi)
{
    return srand01(self) * (hi - lo) + lo;
}

static inline Owner *o_anim(Owner *o)
{
    VE *e = &o->vt[39];

    return ((Owner *(*)(void *))e->f)((char *)o + e->d);
}

static inline f32 anim_z(Owner *o)
{
    VE *e = &o->vt[16];

    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * (1.0f / 65536.0f);
}

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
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

void FUN_0023a7c0(Geyser *self)
{
    V3 hand;
    V3 pos;
    V3 p;
    V3 v;
    V3 t40;
    V3 t50;
    V3 r60;
    V3 t70;
    V3 r80;
    f32 z;
    s32 i;

    hand = FUN_001894d0(self->o, 0);
    pos = *o_pos(self->o);
    z = anim_z(o_anim(self->o));
    v3_set(&p, 0.0f, 0.0f, 0.0f);
    v3_set(&v, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 100; i++) {
        V3 *q;

        randdir(&r60);
        q = &r60;
        v3_scale(q, invsqrt(r60.x * r60.x + r60.y * r60.y + r60.z * r60.z));
        t50 = *q;
        v3_mul(&t40, &t50, 24.0f);
        v = t40;
        v.z = 0.0f;
        v3_add(&t40, &pos, &v);
        p = t40;
        p.z = z + srand01(self) * (hand.z - z);
        v.x = v.y = 0.0f; v.z = srand01(self) * 50.0f;
        particle_add(D_006C6590, &p, &v, 0.0f);
        v3_set(&t40, -v.x, -v.y, -v.z);
        v = t40;
        particle_add(D_006C6538, &p, &v, 0.0f);
        if (i & 1) {
            V3 *h = &hand;
            V3 *q;

            randdir(&r80);
            q = &r80;
            v3_scale(q, invsqrt(r80.x * r80.x + r80.y * r80.y + r80.z * r80.z));
            t70 = *q;
            v3_mul(&t50, &t70, srange(self, -3.0f, 3.0f));
            v3_add(&t40, h, &t50);
            p = t40;
            v3_sub(&t40, &p, &hand);
            v = t40;
            particle_add(D_006C65E8, &p, &v, 0.0f);
        }
    }
}
