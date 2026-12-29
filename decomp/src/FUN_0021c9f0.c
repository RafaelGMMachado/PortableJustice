/* FUN_0021c9f0 (SpellPhaseCharge): quadro da magia: esmaece o dono, vira-o para o alvo e, nos eventos da animacao,
 * segura o alvo e depois aplica o golpe e o arremessa. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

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
typedef struct Handle { void *p; } Handle;
typedef struct Trail { char p00[8]; s32 f8; s32 fC; char p10[0x24]; } Trail;
typedef struct SpellPhaseCharge {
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
    Handle target;          /* 0x30 */
    Trail trail;            /* 0x34 */
    void *anim;             /* 0x68 */
    s32 ev1;                /* 0x6C: evento do golpe */
    s32 ev2;                /* 0x70: evento do fim */
} SpellPhaseCharge;
typedef SpellPhaseCharge Self;
typedef struct CheatLevel { s32 n; } CheatLevel;

extern char D_003D8E50[], D_003F89A8[], D_003DCEA8[];

extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern s32 D_003F736C;
extern s32 FUN_00108860(void *, void *, s32, s32);
extern s32 FUN_0011dd38(void *, f32, s32, Owner *, s32, s32, s32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void *lump_get_entry(void *, char *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00189fa8(s32, f32);
extern f32 FUN_0019f790(Self *);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern void FUN_001acd30(void *, void *, void *);
extern s32 FUN_001ccca8(s32);
extern signed char player_pad_index(s32);
extern void FUN_001f61d8(void *, s32, s32);
extern s32 FUN_0021c5a0(Self *);
extern void *handle_target(Handle *);
extern s32 lib_fixunssfsi(f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((V3 * (*)(void *))e->f)((char *)o + e->d); }
static inline void *p_38(void *o) { VE *e = VENT(o, 0x38); return ((void * (*)(void *))e->f)((char *)o + e->d); }
static inline u32 col_get(void *o) { VE *e = VENT(o, 0x50); return ((u32 (*)(void *))e->f)((char *)o + e->d); }
static inline void *o_118(void *o) { VE *e = VENT(o, 0x118); return ((void * (*)(void *))e->f)((char *)o + e->d); }
static inline void *o_120(void *o) { VE *e = VENT(o, 0x120); return ((void * (*)(void *))e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((void * (*)(void *))e->f)((char *)o + e->d); }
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
static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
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

static inline void set_alpha(void *o, u32 c) { VE *e = VENT(o, 0x58); ((void (*)(void *, u32))e->f)((char *)o + e->d, c); }

void SpellPhaseCharge_v4(SpellPhaseCharge *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    V3 v;
    V3 d;
    V3 t;
    V3 w;
    Handle *h = &self->target;
    f32 k = (f32)FUN_0021c5a0(self) / 25.0f;
    u32 c;
    u32 a;

    c = col_get(o_138(self->o));
    a = (s32)(fmin_s(1.0f, k) * 255.0f);
    {
        void *q = o_138(self->o);
        u32 m;

        /* bracos iguais de proposito: sem isso o combine inverte os operandos do and (jump2 funde os dois) */
        if (a)
            m = 0xFFFFFF;
        else
            m = 0xFFFFFF;
        m &= c;
        set_alpha(q, m | (a << 24));
    }
    if (self->target.p) {
        Owner *o = self->o;
        VE *e = VENT(o, 0x180);
        char *th = (char *)o + e->d;

        v = *o_pos(handle_target(h));
        ((void (*)(void *, s32, V3 *))e->f)(th, 0, &v);
    }
    if (self->ev1 && !FUN_00108860(&self->o->pool, self->anim, self->ev1, 1)) {
        self->ev1 = 0;
        if (self->target.p) {
            FUN_0011dd38(handle_target(h), 0.0f, 180, self->o, 255, 100, 120);
            if (!(actor_get_flags(handle_target(h)) & ((s64)0x8000 << 23))) {
                void *q = p_38(o_120(handle_target(h)));
                VE *e = VENT(q, 0x30);
                char *th = (char *)q + e->d;

                ((void (*)(void *, void *, s32))e->f)(th, handle_target(h), 8);
            }
            {
                s32 pad = player_pad_index(self->o->f368);

                if (!FUN_001ccca8(self->o->f368))
                    FUN_00189fa8(pad, 0.2f);
            }
        }
        self->o->f3E4 = 1;
        self->o->f3F8 = 1;
    }
    if (!self->ev1) {
        Trail *r = &self->trail;

        if (r->fC != 255)
            FUN_001f61d8(r, r->f8 + 5, r->fC + 5);
    }
    if (self->ev2 && !FUN_00108860(&self->o->pool, self->anim, self->ev2, 1)) {
        self->ev2 = 0;
        self->o->f3E4 = 0;
        self->o->f3F8 = 0;
        if (self->target.p) {
            f32 dmg, dmg2;
            u32 flags;
            void *snd;

            if (!(actor_get_flags(handle_target(h)) & ((s64)0x8000 << 23))) {
                void *q = p_38(o_120(handle_target(h)));
                VE *e = VENT(q, 0x38);
                char *th = (char *)q + e->d;

                ((void (*)(void *, void *, s32))e->f)(th, handle_target(h), 8);
            }
            dmg = FUN_0019f790(self);
            dmg2 = dmg + dmg * stat(self, D_003D8E50);
            flags = 0x8080060;
            if (frand(self) < stat(self, D_003F89A8))
                flags = 0x8080860;
            FUN_00163408(dmg, dmg2, handle_target(h), self->o, flags, 0, 0, 0, 0);
            if (!(actor_get_flags(handle_target(h)) & ((s64)0x8000 << 23)))
                FUN_001acd30(handle_target(h), self->o, self->def->name);
            snd = lump_get_entry(self->o->names[0], D_003DCEA8, 1);
            v = *o_pos(self->o);
            FUN_001a4640(snd, &v, 1.0f);
            if (!(actor_get_flags(handle_target(h)) & 0x800000) && !(actor_get_flags(handle_target(h)) & ((s64)0x8000 << 23))) {
                V3 *p = o_pos(handle_target(h));

                v3_sub3(&t, p, o_pos(self->o));
                v3_norm(&d, &t);
                v3_mul(&v, &d, 120.0f);
                {
                    void *q = o_118(handle_target(h));
                    VE *e = VENT(q, 0x30);
                    char *th = (char *)q + e->d;
                    void *who = handle_target(h);
                    V3 *pt = &w;
                    void *r = o_118(handle_target(h));
                    VE *g = VENT(r, 0x28);

                    ((void (*)(V3 *, void *))g->f)(pt, (char *)r + g->d);
                    v3_add3(&d, &w, &v);
                    ((void (*)(void *, void *, V3 *))e->f)(th, who, &d);
                }
            }
        }
    }
    if (self->endAt <= D_003F736C)
        spell_end(self);
}
