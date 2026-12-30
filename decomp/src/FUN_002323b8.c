/* FUN_002323b8 (SpellGrinders): procura um alvo na frente dos discos e aplica o dano. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
typedef struct Mat33 { f32 m[9]; } Mat33;
typedef struct Mat34 { V3 x, y, z, p; } Mat34;
/* componente do personagem com a vtable em +0x30 */
typedef struct Comp { char p00[0x30]; VE *vt; } Comp;
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x38C];
    char f6F8[0x138];       /* 0x6F8 */
    Comp *f830;             /* 0x830 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct Model { char p00[0x4A]; s8 f4A; } Model;
typedef struct Handle { void *p; } Handle;
/* luz com emissor preso */
typedef struct Emit { s32 f0; s32 on; char p08[0x28]; V3 pos; char p3C[0x34]; } Emit;
typedef struct Light { char p00[0x58]; Emit e; } Light;
typedef struct SpellGrinders {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C */
    s32 t1;                 /* 0x20 */
    char p24[4];
    s32 f28;                /* 0x28 */
    VE *vt;                 /* 0x2C */
    s32 first;              /* 0x30 */
    V3 dir;                 /* 0x34 */
    s16 f40;                /* 0x40 */
    s16 f42;                /* 0x42 */
    s32 fxA;                /* 0x44 */
    s32 fxB;                /* 0x48 */
    s32 fxC;                /* 0x4C */
    Model *model;           /* 0x50 */
    void *tex;              /* 0x54 */
    char p58[4];
    char mtx[0x30];         /* 0x5C */
    f32 size;               /* 0x8C */
    s32 tStart;             /* 0x90 */
    s32 len;                /* 0x94 */
    s32 snd;                /* 0x98 */
    V3 tipA;                /* 0x9C */
    V3 tipB;                /* 0xA8 */
    Handle target;          /* 0xB4 */
    s32 hit;                /* 0xB8 */
    s32 oldHit;             /* 0xBC */
    Light lightA;           /* 0x0C0 */
    Light lightB;           /* 0x188 */
    s32 count;              /* 0x250 */
} SpellGrinders;
typedef SpellGrinders Self;
static inline void *vp(Actor *o, s32 off) { VE *e = VENT(o, off); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 vi(Actor *o, s32 off) { VE *e = VENT(o, off); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 vf(Actor *o, s32 off) { VE *e = VENT(o, off); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline V3 *o_pos(Actor *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline void set_pos(Actor *o, V3 *p) { VE *e = VENT(o, 0x10); ((void (*)(void *, V3 *))e->f)((char *)o + e->d, p); }
static inline void set_rad(Actor *o, f32 r) { VE *e = VENT(o, 0x30); ((void (*)(void *, f32))e->f)((char *)o + e->d, r); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_inc(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }
extern s32 lib_fixunssfsi(f32);
/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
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

typedef struct Node { struct Node *next, *prev; s32 f8; Actor *obj; } Node;
typedef struct List { Node *head; s32 pad[3]; } List;
extern char D_003F89A8[];
extern s32 D_003F736C;
extern f32 sqrtf(f32);
extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);
extern void list_free_all(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern short FUN_00142d70(f32 y, f32 x);
extern void FUN_00322300(V3 *, s32, TargetMask, List *, s32, s32, f32, f32, f32);
extern s64 actor_get_flags(void *);
extern s32 FUN_00187f28(Actor *, Actor *);
extern void FUN_00231e30(f32, V3 *, V3 *);
extern f32 FUN_0019f790(Self *);
extern s32 FUN_001acb98(Actor *, char *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_001ade60(V3 *, Actor *, Actor *, s32, f32);
extern signed char player_pad_index(s32);
extern s32 FUN_001ccca8(s32);
extern void FUN_00189fa8(s32, f32);

static inline Actor *h_get(Handle *h) { return handle_target(h); }
static inline void h_ctor(Handle *h, void *p) { h->p = 0; handle_set(h, p); }
static inline void h_dtor(Handle *h) { list_free_all(h); }
static inline s32 irand(Self *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}
static inline f32 frand(Self *r) { return irand(r) * (1.0f / 65536.0f); }
/* ponto medio: b + (a - b) / 2 */
static inline V3 *v3_add_r(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); return r; }
static inline V3 *v3_mid2(V3 *r, V3 *a, V3 *b, V3 *d, V3 *h)
{
    v3_sub(d, a, b);
    v3_mul(h, d, 0.5f);
    v3_add(r, b, h);
    return r;
}
static inline void v3_mid(V3 *r, V3 *a, V3 *b, V3 *d, V3 *h)
{
    v3_sub(d, a, b);
    v3_mul(h, d, 0.5f);
    v3_add(r, b, h);
}

s32 spell_grinders_hit(Self *self)
{
    List hits;
    V3 d, pos, mid;
    union { V3 v; Handle h; s32 pad[4]; } s4;
    V3 s5, s6, s7, s8, s9;
    s32 found = 0;
    Handle *target = &self->target;
    f32 rad;
    Node *it;

    hits.head = 0;
    handle_set(target, 0);
    {
        f32 x = FUN_00142c98(vi(self->o, 0x18));

        v3_set(&d, x, FUN_00142d50(vi(self->o, 0x18)), 0.0f);
    }
    v3_scale(&d, invsqrt(d.x * d.x + d.y * d.y + d.z));
    pos = d;
    rad = vf(self->o, 0x28);
    pos = *o_pos(self->o);
    v3_mid(&mid, &self->tipB, &self->tipA, &s5, &s4.v);
    mid.z = o_pos(self->o)->z + vf(self->o, 0x38) * 0.5f;
    {
        V3 *q = v3_mid2(&s4.v, o_pos(self->o), &mid, &s7, &s6);
        s32 yaw = vi(self->o, 0x18);

        v3_sub(&s7, &self->tipB, &mid);
        FUN_00322300(q, yaw, 0, &hits, 0, 0, 80.0f, -1.0f, sqrtf(s7.x * s7.x + s7.y * s7.y));
    }
    {
        Actor *o = self->o;
        VE *e = VENT(o, 0x10);
        char *t = (char *)o + e->d;

        v3_mid(&s4.v, o_pos(o), &mid, &s6, &s5);
        ((void (*)(void *, V3 *))e->f)(t, &s4.v);
    }
    set_rad(self->o, 80.0f);
    for (it = hits.head; it; it = it->next) {
        f32 z0, z1, y0, y1;
        s32 touch;
        s32 ang;
        s32 deg;
        f32 sixty;
        Actor *me;
        V3 *hp;

        if (!it->obj)
            continue;
        if (actor_get_flags(it->obj) & ((s64)0xC000 << 20))
            continue;
        h_ctor(&s4.h, it->obj);
        z0 = o_pos(h_get(&s4.h))->z;
        z1 = o_pos(h_get(&s4.h))->z + vf(h_get(&s4.h), 0x38);
        y0 = o_pos(self->o)->z;
        y1 = o_pos(self->o)->z + vf(self->o, 0x38) + 24.0f;
        if (y1 < z0 || z1 < y0) {
            h_dtor(&s4.h);
            continue;
        }
        {
            Actor *w;

            me = self->o;
            w = h_get(&s4.h);
            sixty = 60.0f;
            touch = FUN_00187f28(me, w);
        }
        {
            Actor *o = self->o;
            VE *e = VENT(o, 0x10);
            char *t = (char *)o + e->d;

            s8 = self->dir;
            v3_mul(&s6, &s8, -18.0f);
            hp = v3_add_r(&s5, &pos, &s6);
            ((void (*)(void *, V3 *))e->f)(t, hp);
        }
        set_rad(self->o, sixty);
        {
            f32 dy = o_pos(h_get(&s4.h))->y - o_pos(self->o)->y;
            s32 a = FUN_00142d70(dy, o_pos(h_get(&s4.h))->x - o_pos(self->o)->x);

            ang = (s16)(a - vi(self->o, 0x18));
        }
        ang = ang < 0 ? -ang : ang;
        deg = (s32)((f32)ang * (360.0f / 65535.0f));
        if (touch && deg <= 100) {
            Handle *h = &s4.h;

            handle_set(target, h_get(h));
            v3_mid(&s5, &self->tipB, &self->tipA, &s9, &s6);
            if (!(actor_get_flags(h_get(h)) & 0x1000)) {
                v3_set(&s6, 0.0f, 0.0f, 0.0f);
                v3_sub(&s7, &s5, o_pos(h_get(target)));
                s6 = s7;
                {
                    Actor *w = vp(h_get(h), 0x118);
                    VE *e = VENT(w, 0x30);
                    char *t = (char *)w + e->d;

                    ((void (*)(void *, Actor *, V3 *))e->f)(t, h_get(h), &s6);
                }
            }
            if (D_003F736C % 10 == 0) {
                s32 flags = 0x4000001;
                f32 dmg;
                s32 pad;

                s5.z += 15.0f;
                s6 = self->dir;
                FUN_00231e30(1.0f, hp, &s6);
                dmg = FUN_0019f790(self) * 10.0f / sixty;
                if (FUN_001acb98(self->o, self->def->name))
                    flags = 0x4000101;
                if (D_003F736C % 60 == 0 && frand(self) < stat(self, D_003F89A8))
                    flags |= 0x800;
                FUN_00163408(dmg, dmg, h_get(h), self->o, flags, 0, 0, 0, 0);
                {
                    V3 *at = o_pos(h_get(h));

                    Actor *who = self->o;

                    FUN_001ade60(at, who, h_get(h), 0, 10.0f);
                }
                pad = player_pad_index(self->o->f368);
                if (!FUN_001ccca8(self->o->f368))
                    FUN_00189fa8(pad, 0.05f);
            }
            found = 1;
            h_dtor(&s4.h);
            break;
        }
        h_dtor(&s4.h);
    }
    set_pos(self->o, &pos);
    set_rad(self->o, rad);
    list_free_all(&hits);
    list_free_all(&hits);
    return found;
}
