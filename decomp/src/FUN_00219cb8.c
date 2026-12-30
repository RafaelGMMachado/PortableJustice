/* FUN_00219cb8 (SpellThrowTiara): quadro da magia; na hora marcada cria a tiara e a lanca na direcao do alvo.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8C28, 4");
asm(".extern D_003FB3A8, 4");
asm(".extern D_003FB3AC, 4");
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Mat33 { V3 x, y, z; } Mat33;
typedef struct Part { V3 pos; V3 vel; } Part;
/* corda (curva de particulas) */
typedef struct Rope {
    s32 n;                  /* 0x00 */
    char p04[4];
    f32 len;                /* 0x08 */
    char p0C[8];
    struct Part *parts;     /* 0x14 */
    V3 end;                 /* 0x18 */
    char p24[0x38];
    f32 tail;               /* 0x5C */
    char p60[0x20];
} Rope;
typedef struct Ref { char p00[0xC]; struct Actor *obj; } Ref;
typedef struct Handle { Ref *p; } Handle;
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x10C];       /* 0x0A8 */
    Ref *lock;              /* 0x1B4 */
    char p1B8[0xA8];
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC0];
    struct Rope *f4A0;      /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
    char p4D8[0x220];
    char f6F8[4];           /* 0x6F8 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct SpellThrowTiara {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0xC];
    s32 endAt;              /* 0x20 */
    char p24[8];
    VE *vt;                 /* 0x2C */
    s32 throwAt;            /* 0x30 */
    s32 done;               /* 0x34 */
    Handle target;          /* 0x38 */
} SpellThrowTiara;
typedef SpellThrowTiara Self;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern s32 lib_fixunssfsi(f32);
extern f32 sqrtf(f32); /* FUN_0036e610 */
extern CheatLevel D_003F7F60;
extern char D_003F8978[];
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern void *FUN_0017b380(s32);
extern void handle_set(Handle *, Actor *);
extern Actor *handle_target(Handle *);
#ifdef __mips__
extern void FUN_0017e2c0(void *, V3, s32, void *, s32, V3 *, V3 *, f32);
#else
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
#endif
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_00142f98(Mat33 *, s32);
extern void FUN_001424a8(V3 *, Mat33 *, V3 *);
#ifdef __mips__
extern Actor *FUN_001f4d80(Actor *, f32, f32, f32, s32, s32, s64, s32);
#else
extern Actor *FUN_001f4d80(Actor *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern f32 FUN_0019f790(Self *);
extern void debug_print(s32, char *, ...);
extern s32 FUN_00167d10(void);
extern s32 FUN_001f48d8(void);
extern void TiaraProjectile_construct(void *, V3 *, V3 *, s32, s32, Actor *, Handle *, f32);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s32, s32);
extern void *lib_memset(void *, s32, u32);
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline V3 *o_pos(Actor *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline void *m_10(Actor *o) { VE *e = VENT(o, 0x10); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(Actor *o) { VE *e = VENT(o, 0x18); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_138(Actor *o) { VE *e = VENT(o, 0x138); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
/* metodo 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_addto(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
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
static inline s32 h_ok(Handle *h) { s32 r = 0; if (h->p && h->p->obj) r = 1; return r; }
static inline s32 h_empty(Handle *h) { s32 r = 0; if (!h->p || !h->p->obj) r = 1; return r; }
static inline s32 irand(Self *s)
{
    s->seed = s->seed * 0x19660D + 0x3C6EF35F;
    return s->seed >> 16;
}
static inline f32 frand(Self *s) { return irand(s) * (1.0f / 65536.0f); }
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}
/* cone por endereco: o 70.0 fica num registrador, como no original */
static inline Actor *pick(Actor *o, f32 r, f32 cone, s64 mask)
{
    f32 *p = &cone;

#ifdef __mips__
    return FUN_001f4d80(o, 6.0f, r, *p, 0, 0, mask, 0);
#else
    return FUN_001f4d80(o, 0, 0, mask, 0, 6.0f, r, *p);
#endif
}
static inline Actor *aim(Self *self, s64 mask)
{
    Actor *o = self->o;

    return pick(o, stat(self, D_003F8978) * 12.0f, 70.0f, mask);
}

extern s32 D_003F736C;
extern s32 D_003FB3A8, D_003FB3AC;
extern V3 D_006C5518, D_006C5528;
extern s32 D_003FAC0C;
extern char *D_003F8C28;
extern char D_003DCA60[], D_003DCA90[], D_003D8E40[], D_003D8E50[];

static inline s16 deg(f32 d) { return (s16)(s32)(d * 182.04445f); }
static inline void mat_clear(Mat33 *m) { lib_memset(m, 0, sizeof(Mat33)); }

#ifdef __mips__
void SpellThrowTiara_v4(Self *self, V3 at)
#else
void SpellThrowTiara_v4(Self *self, BYREF_PARAM(V3, at))
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, at)
#endif
    V3 hand;
    V3 dir;
    V3 side;
    Mat33 m;
    V3 tmp;
    Handle *h;
    s32 i;

    if (self->endAt == D_003F736C) {
        spell_end(self);
        return;
    }
    if (self->done)
        return;
    v3_set(&hand, 0.0f, 0.0f, 0.0f);
    {
        void *k = m_10(o_138(self->o));

        dir = *o_pos(self->o);
#ifdef __mips__
        FUN_0017e2c0(k, dir, o_yaw(self->o), self->o->pool, FUN_00167d10() != 11, &hand, 0, 1.0f);
#else
        FUN_0017e2c0(k, BYREF_ARG(dir), o_yaw(self->o), self->o->pool, FUN_00167d10() != 11, &hand, 0, 1.0f);
#endif
    }
    if (h_empty(&self->target) && self->throwAt >= D_003F736C) {
        Actor *t;

        if ((t = aim(self, (s64)0x8000 << 21))
            || (t = aim(self, (s64)0x8000 << 18)))
            handle_set(&self->target, t);
    }
    if (!D_003FB3A8) {
        D_006C5518.x = 0.0f;
        D_006C5518.y = 0.0f;
        D_006C5518.z = 0.0f;
        D_003FB3A8 = 1;
    }
    if (!D_003FB3AC) {
        D_006C5528.x = 0.0f;
        D_006C5528.y = 0.0f;
        D_006C5528.z = 0.0f;
        D_003FB3AC = 1;
    }
    if (D_003F736C == self->throwAt) {
        f32 f;

        v3_set(&dir, 0.0f, 0.0f, 0.0f);
        f = frand(self) * 0.5f + 0.5f;
        h = &self->target;
        {
            Actor *k = o_138(self->o);
            VE *e = VENT(k, 0x48);
            char *t = (char *)k + e->d;

            ((void (*)(void *, s32))e->f)(t, FUN_00167d10() != 11 ? 1 : 2);
        }
        if (h_ok(&self->target)) {
            V3 *p = o_pos(handle_target(h));

            v3_sub3(&side, p, o_pos(self->o));
            dir = side;
            f = sqrtf(v3_dot(&dir, &dir)) / 600.0f;
            if (f > 1.0f)
                f = 1.0f;
            debug_print(0x40, D_003DCA60, D_003F736C);
        } else {
            dir.x = FUN_00142c98(o_yaw(self->o));
            dir.y = FUN_00142d50(o_yaw(self->o));
            dir.z = 0.0f;
            debug_print(0x40, D_003DCA90, D_003F736C);
        }
        v3_set(&side, 0.0f, 0.0f, 0.0f);
        mat_clear(&m);
        FUN_00142f98(&m, (s16)(-2 - deg(f * 30.0f)));
        D_006C5518 = dir;
        v3_norm(&tmp, &D_006C5518);
        FUN_001424a8(&side, &m, &dir);
        D_006C5528 = side;
        v3_norm(&tmp, &D_006C5528);
        dir = side;
        v3_norm(&tmp, &dir);
        {
            void *mem = FUN_0017b380(0xD8);
            s32 n = (s32)stat(self, D_003D8E40);
            f32 dmg = FUN_0019f790(self);

            TiaraProjectile_construct(mem, &hand, &dir, 0, n, self->o, h, dmg + frand(self) * stat(self, D_003D8E50));
        }
        FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8C28, 1), self->o, 1.0f);
    }
    if (D_003F736C >= self->throwAt && FUN_001f48d8()) {
        dir = *o_pos(self->o);
        dir.z += 12.0f;
        for (i = 0; i < 20; i++) {
            face_sprite_add(&dir, -10.0f, 4000.0f, 255, 0, 255, 255, D_003FAC0C, 0, 0);
            v3_mul(&side, &D_006C5518, 12.0f);
            v3_addto(&dir, &side);
        }
        dir = *o_pos(self->o);
        dir.z += 12.0f;
        for (i = 0; i < 20; i++) {
            face_sprite_add(&dir, -10.0f, 4000.0f, 0, 255, 0, 255, D_003FAC0C, 0, 0);
            v3_mul(&side, &D_006C5528, 12.0f);
            v3_addto(&dir, &side);
        }
    }
}
