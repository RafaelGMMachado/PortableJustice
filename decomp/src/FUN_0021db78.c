/* FUN_0021db78 (SpellPsychicPulse): quadro da magia: junta particulas na mao e, no evento da animacao, dispara o pulso
 * no alvo a frente. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Pool {
    char p00[6];
    u16 flags;              /* 0x06 */
} Pool;
typedef struct Owner {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    Pool pool;              /* 0x0A8 */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    s32 f3E0;               /* 0x3E0 */
    s32 f3E4;               /* 0x3E4 */
    char p3E8[0x10];
    s32 f3F8;               /* 0x3F8 */
} Owner;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct SpellPsychicPulse {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C: quadro inicial */
    s32 endAt;              /* 0x20: quadro final */
    char p24[8];
    VE *vt;                 /* 0x2C */
    void *anim;             /* 0x30 */
    s32 ev;                 /* 0x34: evento do disparo */
    s32 fired;              /* 0x38 */
} SpellPsychicPulse;
typedef SpellPsychicPulse Self;
typedef struct CheatLevel { s32 n; } CheatLevel;

typedef struct Weapon { s32 f0; void *params; s32 flags; } Weapon;
typedef struct Shot {
    VE *vt;                 /* 0x00 */
    char p04[0x54];
    Weapon *weapon;         /* 0x58 */
    char p5C[0x64];
    s64 fC0;                /* 0xC0 */
} Shot;
extern char D_003F8970[], D_003F89A8[], D_003DD088[];
extern Shot *ActorProjectile_construct_0027bd50(void *, Owner *, V3 *, V3 *, s32, char *);

extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern s32 D_003F736C;
extern s32 D_003FAC0C;
extern s32 FUN_00108860(void *, void *, s32, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *FUN_0017b380(s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern V3 FUN_001894d0(void *, s32);
#ifdef __mips__
extern void face_sprite_add(V3, f32, f32, s32, s32, s32, s32, s32, s32, s32);
#else
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s32, s32);
#endif
extern f32 FUN_0019f790(Self *);
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
#ifdef __mips__
extern Owner *FUN_001f4d80(Owner *, f32, f32, f32, s32, s32, s64, s32);
#else
extern Owner *FUN_001f4d80(Owner *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
extern void FUN_0027d468(Shot *, f32);
extern s32 lib_fixunssfsi(f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((V3 * (*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_tall(void *o) { VE *e = VENT(o, 0x38); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline void *o_118(void *o) { VE *e = VENT(o, 0x118); return ((void * (*)(void *))e->f)((char *)o + e->d); }
/* metodo virtual 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}
static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}
/* sorteio com a semente da propria magia */
static inline s32 irand(Self *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}
static inline f32 frand(Self *r) { return irand(r) * (1.0f / 65536.0f); }
/* Ponto sorteado dentro da esfera de raio 1. */
static inline void sphere(V3 *out, V3 *v, Self *r)
{
    v3_set(v, 0.0f, 0.0f, 0.0f);
    do {
        v->x = 2.0f * frand(r) - 1.0f;
        v->y = 2.0f * frand(r) - 1.0f;
        v->z = 2.0f * frand(r) - 1.0f;
    } while (1.0f < v->x * v->x + v->y * v->y + v->z * v->z);
    *out = *v;
}
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
/* Valor da magia no nivel atual. */
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

static inline void s_30(void *o, f32 v) { VE *e = VENT(o, 0x30); ((void (*)(void *, f32))e->f)((char *)o + e->d, v); }
/* direcao para onde o dono olha */
static inline void ahead(V3 *r, V3 *t, Owner *o)
{
    f32 s = FUN_00142c98(o->yaw);

    v3_set(t, s, FUN_00142d50(o->yaw), 0.0f);
    *r = *t;
}

#ifdef __mips__
void SpellPsychicPulse_v4(SpellPsychicPulse *self, V3 pos)
#else
void SpellPsychicPulse_v4(SpellPsychicPulse *self, BYREF_PARAM(V3, pos))
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, pos)
#endif
    V3 hand;
    V3 p;
    V3 t30;
    V3 t40;
    V3 t50;
    V3 t60;
    V3 t70;

    if (!self->fired) {
        s32 t0 = self->t0;
        f32 k = (f32)(D_003F736C - t0) / 28.5f;
        s32 i;

        if (k > 1.0f)
            k = 2.0f - k;
        hand = FUN_001894d0(self->o, 9);
        for (i = 0; i < 10; i++) {
            sphere(&t30, &t40, self);
            v3_add3(&p, &hand, &t30);
#ifdef __mips__
            face_sprite_add(p, 0.0f, k * 7000.0f, 0x85, 0x38, 0x9C, 0x3C, D_003FAC0C, 0, 2);
#else
            face_sprite_add(BYREF_ARG(p), 0.0f, k * 7000.0f, 0x85, 0x38, 0x9C, 0x3C, D_003FAC0C, 0, 2);
#endif
        }
    }
    if (self->ev && !FUN_00108860(&self->o->pool, self->anim, self->ev, 1)) {
        Owner *t;
        Shot *shot;
        f32 speed;

        self->ev = 0;
        self->fired = 1;
        {
            Owner *o = self->o;

#ifdef __mips__
            t = FUN_001f4d80(o, o_rad(o), 720.0f, 60.0f, 0, 1, (s64)0x8000 << 21, 0);
#else
            t = FUN_001f4d80(o, 0, 1, (s64)0x8000 << 21, 0, o_rad(o), 720.0f, 60.0f);
#endif
        }
        speed = fmax_s(5.0f, stat(self, D_003F8970));
        hand = FUN_001894d0(self->o, 9);
        v3_set(&p, 0.0f, 0.0f, 0.0f);
        if (t) {
            V3 *a = o_pos(t);

            if (__builtin_fabsf(a->z - o_pos(self->o)->z) > 240.0f) {
                ahead(&p, &t30, self->o);
            } else {
                a = o_pos(t);
                v3_set(&t70, 0.0f, 0.0f, o_tall(t) * 0.5f);
                v3_add3(&t60, a, &t70);
                v3_sub3(&t50, &t60, &hand);
                v3_norm(&t30, &t50);
                p = t30;
            }
        } else {
            ahead(&p, &t30, self->o);
        }
        shot = ActorProjectile_construct_0027bd50(FUN_0017b380(0xD0), self->o, &hand, &p, 0x2B, D_003DD088);
        {
            void *q = o_118(shot);
            V3 *pt = &t50;
            VE *e = VENT(q, 0x30);
            char *th = (char *)q + e->d;
            void *r = o_118(shot);
            VE *g = VENT(r, 0x28);

            ((void (*)(V3 *, void *))g->f)(pt, (char *)r + g->d);
            v3_mul(&t40, &t50, speed);
            v3_mul(&t30, &t40, 60.0f);
            ((void (*)(void *, void *, V3 *))e->f)(th, shot, &t30);
        }
        FUN_0027d468(shot, FUN_0019f790(self));
        FUN_00188fd0(shot, actor_get_flags(shot) | (actor_get_flags(self->o) & ((s64)0xF000 << 21)));
        shot->fC0 |= (s64)0xA000 << 20;
        s_30(shot, 6.0f);
        if (frand(self) < stat(self, D_003F89A8))
            shot->weapon->flags |= 0x100;
    }
    if (self->endAt <= D_003F736C)
        spell_end(self);
}
