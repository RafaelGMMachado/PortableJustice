/* FUN_0020cfa8 (SpellLeapingFuryKick): quadro da magia: procura o alvo à frente, vira o dono para ele e, em cada evento
 * da animação, aplica o golpe (o último empurra o alvo). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Slot { void *anim; char p4[0x1C]; } Slot;

typedef struct Pool {
    char p0[4];
    s8 n;                   /* 0x04 */
    char p5;
    u16 flags;              /* 0x06 */
    Slot s[1];              /* 0x08 */
} Pool;

typedef struct Owner {
    char *vt;               /* 0x000 */
    char p4[0xA4];
    Pool pool;              /* 0x0A8 */
    char pD0[0x190];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
} Owner;

typedef struct Info {
    char p0[0x48];
    u8 kind;                /* 0x48 */
} Info;

typedef struct Def {
    char p0[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Hit { f32 time; u16 bone : 5; u16 b : 5; u16 c : 1; u16 pad; } Hit;

typedef struct SpellLeapingFuryKick {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[0x18];
    char *vt;               /* 0x2C */
    s32 end;                /* 0x30 */
    s32 ev;                 /* 0x34 */
    void *anim;             /* 0x38 */
    Hit hit[6];             /* 0x3C */
    s32 count;              /* 0x6C */
    s32 cur;                /* 0x70 */
    void *x74;              /* 0x74 */
    void *x78;              /* 0x78 */
} SpellLeapingFuryKick;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);

/* Nível da magia: o global de teste vale só de 1 a 5. */
static inline s32 level(SpellLeapingFuryKick *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

static inline f32 stat(SpellLeapingFuryKick *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

typedef struct Node { struct Node *next, *prev; char p8[4]; Owner *obj; } Node;
typedef struct List { Node *head; s32 pad[3]; } List;

extern s64 D_003F7D88;
extern char D_003D8E50[], D_003F89A8[];

extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322300(V3, f32, s16, f32, f32, s64, List *, s32, s32);
#else
extern void FUN_00322300(BYREF(V3), s16, TargetMask, List *, s32, s32, f32, f32, f32);
#endif
extern s64 actor_get_flags(void *);
extern s32 FUN_00108860(Pool *, void *, s32, s32);
extern s32 FUN_00108660(void *, s32, f32);
extern f32 FUN_0019f790(SpellLeapingFuryKick *);
extern void FUN_001acd30(void *, void *, void *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern s32 lib_fixunssfsi(f32);
extern V3 FUN_001894d0(void *, u32);
extern void FUN_001ade60(V3 *, Owner *, Owner *, s32, f32);
extern void FUN_00125130(Owner *, s32, s32, Owner *);
extern void list_free_all(List *);

static inline void l_free(List *l) { list_free_all(l); }

static inline s32 irand(SpellLeapingFuryKick *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(SpellLeapingFuryKick *r) { return irand(r) * (1.0f / 65536.0f); }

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

#ifdef __mips__
void SpellLeapingFuryKick_v4(SpellLeapingFuryKick *self, V3 pos, s16 ang)
#else
void SpellLeapingFuryKick_v4(SpellLeapingFuryKick *self, BYREF_PARAM(V3, pos), s16 ang)
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, pos)
#endif
    List list;
    V3 v;
    V3 up;
    V3 n;
    V3 d;
    s64 mask;
    Node *it;
    Owner *t;
    f32 dmg, dmg2;

    if ((self->o->pool.flags & 0x80) && self->o->pool.s[self->o->pool.n - 1].anim == self->anim) {
        VE *e = (VE *)(self->vt + 0x10);

        ((void (*)(void *))e->f)((char *)self + e->d);
        return;
    }
    list.head = 0;
    t = 0;
    mask = D_003F7D88 | (((((s64)0x8002 << 20) | 0x8080)) << 2);
    FUN_00181bb8(&mask);
#ifdef __mips__
    FUN_00322300(pos, 48.0f, ang, 120.0f, 0.0f, (s64)0x9000 << 21, &list, 0, 1);
#else
    FUN_00322300(BYREF_ARG(pos), ang, (s64)0x9000 << 21, &list, 0, 1, 48.0f, 120.0f, 0.0f);
#endif
    FUN_00181bd0();
    for (it = list.head; it; it = it->next) {
        Owner *o = it->obj;

        if (actor_get_flags(o) & ((s64)0x8000 << 21)) {
            t = o;
            break;
        }
    }
    if (!t && list.head)
        t = list.head->obj;
    if (t) {
        Owner *o = self->o;
        VE *e = VENT(o, 0x180);
        char *th = (char *)o + e->d;

        v = *o_pos(t);
        ((void (*)(void *, s32, V3 *))e->f)(th, 0, &v);
    }
    if (self->ev && !FUN_00108860(&self->o->pool, self->anim, self->ev, 1)) {
        self->cur++;
        if (self->cur < self->count)
            self->ev = FUN_00108660(self->anim, 3, self->hit[self->cur].time);
        else
            self->ev = 0;
        dmg = FUN_0019f790(self);
        dmg2 = dmg + dmg * stat(self, D_003D8E50);
        if (t) {
            FUN_001acd30(t, self->o, self->def->name);
            if (self->ev) {
                u32 flags = 0x4000001;

                if (frand(self) < stat(self, D_003F89A8))
                    flags = 0x4000801;
                FUN_00163408(dmg, dmg2, t, self->o, flags, 0, 0, 0, 0);
            } else {
                u32 flags;
                V3 *a;

                v3_set(&up, 0.0f, 0.0f, 1.0f);
                a = o_pos(t);
                v3_sub3(&d, a, o_pos(self->o));
                v3_norm(&n, &d);
                flags = 0x20000001;
                v3_set(&v, (up.x + n.x) * 200.0f, (up.y + n.y) * 200.0f, (up.z + n.z) * 200.0f);
                if (frand(self) < stat(self, D_003F89A8))
                    flags = 0x20000801;
                FUN_00163408(dmg, dmg2, t, self->o, flags, 0, 0, 0, &v);
            }
            v = FUN_001894d0(self->o, self->hit[self->cur - 1].bone);
            FUN_001ade60(&v, self->o, t, 1, o_rad(t));
            FUN_00125130(self->o, self->hit[self->cur - 1].bone, self->ev ? 0 : 2, t);
        }
    }
    l_free(&list);
}
