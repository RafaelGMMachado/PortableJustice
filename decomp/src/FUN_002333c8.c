/* FUN_002333c8 (SpellPlasmaBolt): enquanto prepara, escolhe o alvo; no evento da animacao lanca o projetil da mao do dono
   e, enquanto dura a fumaca, solta 40 particulas por quadro. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8E60, 4");

#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* componente do personagem com a vtable em +0x30 */
typedef struct Comp { char p00[0x30]; VE *vt; } Comp;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[6];           /* 0x0A8 */
    u16 fAE;                /* 0x0AE */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x450];
    Comp *f830;             /* 0x830 */
} Actor;

typedef struct Node { struct Node *next; s32 f4, f8; Actor *obj; } Node;

typedef struct Handle { Node *p; } Handle;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct S32Ref { s32 v; } S32Ref;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFV)(void *);
typedef void (*PFVF)(void *, f32);

typedef struct SpellPlasmaBolt {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 f1C;                /* 0x1C */
    s32 f20;                /* 0x20 */
    char p24[8];
    VE *vt;                 /* 0x2C */
    V3 color;               /* 0x30 */
    s32 f3C;                /* 0x3C */
    u32 glow;               /* 0x40 */
    Handle target;          /* 0x44 */
    s32 f48;                /* 0x48 */
    f32 range;              /* 0x4C */
    void *anim;             /* 0x50 */
    s32 aim;                /* 0x54: eventos da animacao */
    s32 fire;               /* 0x58 */
    s32 smoke;              /* 0x5C */
} SpellPlasmaBolt;

typedef SpellPlasmaBolt Self;

typedef struct Params { f32 speed; f32 f4; f32 damage; f32 fC; } Params;

typedef struct Weapon {
    s32 f00;
    Params *params;         /* 0x04 */
    s32 flags;              /* 0x08 */
    f32 fC;                 /* 0x0C */
    VE *vt;                 /* 0x10 */
    s32 level;              /* 0x14 */
} Weapon;

typedef struct Shot {
    VE *vt;                 /* 0x00 */
    char p04[0x54];
    Weapon *weapon;         /* 0x58 */
    char p5C[0x64];
    s64 flags;              /* 0xC0 */
} Shot;

extern char *D_003F8E60;
extern char D_003DE810[];
extern char D_003DE848[];
extern char D_003F89A8[];
extern char D_006C6430[];
extern char D_006C6488[];
#ifdef __mips__
extern Actor *FUN_001f4d80(Actor *, f32, f32, f32, s32, s32, s64, s32);
#else
extern Actor *FUN_001f4d80(Actor *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
extern void *FUN_00294700(void);
extern Shot *FUN_00294ec8(void *, Actor *, V3 *, V3 *, s32, char *);
extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, V3 *, f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern void *lib_dynamic_cast(void *, void *, s32, void *, void *, void *);
extern void PlasmaBoltEffect_type(void);
extern void ProjectileEffect_type(void);

extern S32Ref D_003F7F60;
extern S32Ref D_003F736C;
extern s32 D_003A9DE8[];
extern f32 FUN_0019f790(Self *);
extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);
extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern void debug_print(s32, char *, ...);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }

static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

/* raiz inversa aproximada pelos bits do float */
static inline f32 rsqrt(f32 x)
{
    union { f32 f; u32 u; s32 i; } a;

    a.f = x;
    a.i = lib_fixunssfsi((f32)a.u * -0.5f + 1.5973587e9f);
    return a.f;
}

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }

static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }

static inline f32 o_tall(void *o) { VE *e = VENT(o, 0x38); return ((PFF)e->f)((char *)o + e->d); }

static inline void *o_10(void *o) { VE *e = VENT(o, 0x10); return ((PFP)e->f)((char *)o + e->d); }

static inline void *o_118(void *o) { VE *e = VENT(o, 0x118); return ((PFP)e->f)((char *)o + e->d); }

static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }

/* encerra a magia */
static inline void end(Self *self) { VE *e = &self->vt[2]; ((PFV)e->f)((char *)self + e->d); }

/* nivel da magia: o global de teste vale so de 1 a 5 */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.v >= 1 && D_003F7F60.v <= 5)
        return D_003F7F60.v;
    return l;
}

/* valor do poder no nivel atual */
static inline f32 stat(Self *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

/* sorteio do proprio objeto (LCG), 0 a 65535 */
static inline u32 rnd(Self *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return self->seed >> 16;
}

static inline f32 rndf(Self *self) { return (f32)(s32)rnd(self) * 0.0000152587890625f; }

static inline f32 rnd1(Self *self) { return rndf(self) * 2.0f - 1.0f; }

static inline void sound(Self *self, char *name)
{
    FUN_001a43f8(lump_get_entry(self->o->names[0], name, 1), self->o, 1.0f);
}

static inline void v3_inc(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }

static inline void o_68(void *o, u32 v) { VE *e = VENT(o, 0x68); ((void (*)(void *, u32))e->f)((char *)o + e->d, v); }
static inline void o_30(void *o, Shot *s, V3 *v)
{
    VE *e = VENT(o, 0x30);

    ((void (*)(void *, Shot *, V3 *))e->f)((char *)o + e->d, s, v);
}

/* normaliza e devolve uma copia */
static inline void v3_unit(V3 *out, V3 *v)
{
    v3_scale(v, rsqrt(v3_dot(v, v)));
    *out = *v;
}

static inline void rnd_ball(Self *self, V3 *r)
{
    v3_zero(r);
    do {
        r->x = rnd1(self);
        r->y = rnd1(self);
        r->z = rnd1(self);
    } while (v3_dot(r, r) > 1.0f);
}

static inline void h_set(Handle *h, void *o)
{
    if (o != handle_target(h))
        handle_set(h, o);
}

/* dynamic_cast do g++ 2.95 */
static inline Weapon *dcast(Weapon *w)
{
    VE *vt;

    if (!w)
        return 0;
    vt = w->vt;
    return lib_dynamic_cast(vt->f, (void *)PlasmaBoltEffect_type, 1, (char *)w + vt->d, (void *)ProjectileEffect_type, w);
}

#ifdef __mips__
void SpellPlasmaBolt_v4(Self *self, V3 at, s16 yaw)
#else
void SpellPlasmaBolt_v4(Self *self, BYREF_PARAM(V3, at), s16 yaw)
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, at)
#endif
    V3 hand;
    V3 dir;
    V3 v;
    V3 p;
    V3 r;
    V3 s;

    Actor *o;

    o_68(o_138(self->o), self->glow);
    o = self->o;
    if (o->fAE & 0x80) {
        debug_print(0x40, D_003DE810, D_003F736C.v);
        end(self);
        return;
    }
    if (self->aim) {
#ifdef __mips__
        Actor *t = FUN_001f4d80(o, o_rad(o), 450.0f, 60.0f, 0, 1, (s64)0x8000 << 21, 0);
#else
        Actor *t = FUN_001f4d80(o, 0, 1, (s64)0x8000 << 21, 0, o_rad(o), 450.0f, 60.0f);
#endif

        if (!t) {
            Actor *q = self->o;

#ifdef __mips__
            t = FUN_001f4d80(q, o_rad(q), 450.0f, 60.0f, 0, 1, (s64)0x8000 << 18, 0);
#else
            t = FUN_001f4d80(q, 0, 1, (s64)0x8000 << 18, 0, o_rad(q), 450.0f, 60.0f);
#endif
        }
        h_set(&self->target, t);
    }
    if (self->fire) {
        if (!FUN_00108860(self->o->pool, self->anim, self->fire, 1))
            self->fire = 0;
        if (self->fire)
            return;
    }
    v3_zero(&hand);
    {
        void *m = o_10(o_138(self->o));

        dir = *o_pos(self->o);
        FUN_0017e2c0(m, &dir, o_yaw(self->o), self->o->pool, 1, &hand, 0, 1.0f);
    }
    v3_zero(&dir);
    dir.x = FUN_00142c98(yaw);
    dir.y = FUN_00142d50(yaw);
    v3_unit(&v, &dir);
    at = hand;
    if (self->aim && !FUN_00108860(self->o->pool, self->anim, self->aim, 1)) {
        f32 speed;
        Shot *shot;
        Weapon *w;
        Params *k;
        Handle *h;

        self->aim = 0;
        h = &self->target;
        sound(self, D_003F8E60);
        v3_zero(&v);
        if (self->target.p) {
            p = *o_pos(handle_target(h));
            p.z += o_tall(handle_target(h)) * 0.5f;
            v3_sub(&s, &p, &hand);
            v3_unit(&r, &s);
            v = r;
        } else {
            Actor *o = self->o;

            v3_set(&p, FUN_00142c98(o->yaw), FUN_00142d50(o->yaw), 0.0f);
            v = p;
        }
        shot = FUN_00294ec8(FUN_00294700(), self->o, &hand, &v, 0x36, D_003DE848);
        speed = (f32)level(self) * 80.0f * 0.75f + 500.0f;
        v3_scale(&v, speed);
        o_30(o_118(shot), shot, &v);
        w = dcast(shot->weapon);
        k = w->params;
        k->damage = FUN_0019f790(self);
        w->params->speed = speed;
        shot->flags |= (s64)0x8000 << 20;
        if (rndf(self) < stat(self, D_003F89A8))
            w->flags |= 0x100;
        if (level(self) >= 4) {
            w->flags |= 4;
            w->params->fC = 50.0f;
            w->fC = 0.25f;
        }
        w->level = level(self);
    }
    if (self->smoke) {
        if (!FUN_00108860(self->o->pool, self->anim, self->smoke, 1))
            self->smoke = 0;
        if (self->smoke) {
            s32 i;

            for (i = 0; i < 40; i++) {
                V3 *q;

                rnd_ball(self, &v);
                v3_unit(&p, &v);
                v3_scale(&v, rndf(self) * 25.0f);
                if (v3_dot(&v, &dir) > 0.0f)
                    v3_neg(&v, &v);
                rnd_ball(self, &r);
                p = r;
                v3_unit(&r, &p);
                q = &p;
                v3_scale(&p, rndf(self) * 9.0f);

                v3_inc(&p, &at);
                if (rnd(self) % 3) {
                    v3_scale(&v, 0.2f);
                    particle_add(D_006C6430, q, &v, 0.0f);
                } else {
                    particle_add(D_006C6488, q, &v, 0.0f);
                }
            }
        }
    }
}
