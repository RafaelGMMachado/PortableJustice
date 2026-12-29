/* FUN_00237be8 (SpellRainingArrows): estado da mira: solta a rajada no fim da animacao ou, enquanto isso,
   move a mira pelo analogico (relativo a camera) e vira o ator para ela. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F8F34, 4");
asm(".extern D_003F8F4C, 4");

typedef struct Nome { char *s; } Nome;
typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;

typedef struct Parte { VEnt *vt; } Parte;

typedef struct Actor {
    VEnt *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 pad;                /* 0x368 */
    char p36C[0x38C];
    char action[4];         /* 0x6F8 */
} Actor;

typedef struct Power { char name[0x48]; u8 character; } Power;
typedef struct Def { char p000[0x308]; Power info; } Def;

/* bloco em 0x40: arcos/flechas desenhados na mao; o primeiro campo e o numero de pontos */
typedef struct Bloco {
    s32 n;
    char p04[8];
    f32 f0C;                /* 0x4C do objeto */
    char p10[0x128];
    void *model;            /* 0x178 */
    void *tex;              /* 0x17C */
} Bloco;

typedef union Flags {
    s32 w;
    u8 byte0;               /* os 6 bits usados */
    struct { u32 naMao : 1; u32 b1 : 1; u32 mira : 1; u32 rajada : 3; } b;
} Flags;

typedef struct Spell {      /* SpellRainingArrows */
    char p00[4];
    u32 seed;               /* 0x004 */
    s32 character;          /* 0x008 */
    Def *def;               /* 0x00C */
    Actor *o;               /* 0x010 */
    char p14[0x18];
    void *vt;               /* 0x02C */
    s32 state;              /* 0x030 */
    s32 tEnd;               /* 0x034 */
    s32 ev;                 /* 0x038 */
    Flags flags;            /* 0x03C */
    Bloco b;                /* 0x040 */
    V3 pos;                 /* 0x180: ponto mirado */
    s16 giro;               /* 0x18C */
    void *anim;             /* 0x190 */
    void *tex;              /* 0x194 */
    void *model;            /* 0x198 */
    s32 som;                /* 0x19C */
    s32 tStart;             /* 0x1A0 */
} Spell;

typedef struct Forced { s32 n; } Forced;

typedef struct Camera { f32 m[5]; } Camera;
typedef struct Pad { char p00[0x18]; f32 x, y; } Pad;

typedef V3 *(*PFPos)(void *);
typedef void (*PFYaw)(void *, s32);

extern Camera D_006BC800;
extern s32 D_003F736C;
extern Forced D_003F7F60;
extern char *D_003A9DE8[];
extern char D_003D8E40[];
extern Nome D_003F8F4C;
extern char *D_003F8F34;

extern s32 FUN_00108860(void *, void *, s32, s32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_001a36b8(s32);
extern s32 FUN_001d2628(void *);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void FUN_002384b8(Spell *);
extern void FUN_001a4038(s32);
extern Pad *player_pad_input(s32);
extern s32 lib_fixunssfsi(f32);
extern void FUN_002388e0(Spell *, BYREF(V3));
extern short FUN_00142d70(f32, f32);
extern void FUN_002388d0(Spell *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
/* o vetor entra por valor (copia em c) no C++ original */
static inline void v3_mul_copy(V3 *r, V3 *c, V3 *a, f32 k) { *c = *a; v3_mul(r, c, k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline VEnt *vent(VEnt *vt, s32 off) { return (VEnt *)((char *)vt + off); }

static inline V3 *actor_pos(Actor *o)
{
    VEnt *e = vent(o->vt, 8);
    return ((PFPos)e->f)((char *)o + e->d);
}

/* o personagem forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_character(Spell *self)
{
    s32 n = self->character;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Power *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->character, info->name, stat, table);
}

void FUN_00237be8(Spell *self)
{
    if (self->ev && !FUN_00108860(self->o->pool, self->anim, self->ev, 1)) {
        self->ev = 0;
        self->flags.w |= 5;
        self->som = FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8F4C.s, 1), self->o, 1.0f);
        FUN_001a36b8(self->som);
    }
    if (D_003F736C >= self->tEnd && FUN_001d2628(self->o->action)) {
        s32 n = (s32)power_value(&self->def->info, D_003D8E40, D_003A9DE8[(u8)get_character(self)]) - 1;

        if (n) {
            self->tEnd = D_003F736C + n * FUN_001f4ba0(self->o, D_003F8F34, D_003F8F34, 1, 0x803, &self->anim, 0.02f);
            self->ev = FUN_00108660(self->anim, 3, 4.0f / 30.0f);
        } else {
            self->tEnd = D_003F736C;
        }
        self->flags.w &= ~1;
        FUN_002384b8(self);
        FUN_001a4038(self->som);
        self->som = -1;
        self->state = 1;
    } else {
        Pad *pad = player_pad_input(self->o->pad);

        if (pad->x * pad->x + pad->y * pad->y > 0.01f) {
            V3 right;
            V3 fwd;
            V3 dir;
            V3 a;
            V3 ca;
            V3 b;
            V3 cb;

            v3_set(&right, D_006BC800.m[0], D_006BC800.m[3], 0.0f);
            v3_norm(&fwd, &right);
            v3_set(&fwd, D_006BC800.m[1], D_006BC800.m[4], 0.0f);
            v3_norm(&dir, &fwd);
            v3_mul_copy(&a, &ca, &right, pad->x);
            v3_mul_copy(&b, &cb, &fwd, pad->y);
            v3_add(&dir, &a, &b);
            v3_norm(&a, &dir);
            v3_scale(&dir, 180.0f);
            FUN_002388e0(self, BYREF_ARG(dir));
            v3_sub(&a, &self->pos, actor_pos(self->o));
            v3_norm(&ca, &a);
            {
                Actor *o = self->o;
                VEnt *e = vent(o->vt, 0x20);
                char *t = (char *)o + e->d;

                ((PFYaw)e->f)(t, FUN_00142d70(a.y, a.x));
            }
        }
        FUN_002388d0(self);
    }
}
