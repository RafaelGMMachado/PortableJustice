/* FUN_00249758 (SpellBCFlyingCharge): a cada 10 quadros, aplica o dano em quem estiver perto das duas maos.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC0];
    s32 f4A0;               /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct SpellBCFlyingCharge {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C */
    s32 t1;                 /* 0x20 */
    char p24[8];
    void *vt;               /* 0x2C */
    s32 first;              /* 0x30 */
    V3 dir;                 /* 0x34 */
    s16 f40;                /* 0x40 */
    s16 f42;                /* 0x42 */
    s32 sysA;               /* 0x44 */
    s32 sysB;               /* 0x48 */
    V3 handA;               /* 0x4C */
    V3 handB;               /* 0x58 */
    s32 tStart;             /* 0x64 */
    s32 snd;                /* 0x68 */
} SpellBCFlyingCharge;

#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline V3 *o_pos(Actor *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(Actor *o) { VE *e = VENT(o, 0x18); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_rad(Actor *o) { VE *e = VENT(o, 0x28); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_138(Actor *o) { VE *e = VENT(o, 0x138); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
static inline void *m_10(Actor *o) { VE *e = VENT(o, 0x10); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

typedef struct CheatLevel { s32 n; } CheatLevel;

extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);

/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(SpellBCFlyingCharge *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

static inline f32 stat(SpellBCFlyingCharge *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);

/* Posicao de um osso do dono (macro: como inline, os enderecos da pilha sao refeitos a cada chamada). */
#define bone(self, id, out, t)                                                                   \
    {                                                                                            \
        void *m = m_10(o_138((self)->o));                                                        \
                                                                                                 \
        *(t) = *o_pos((self)->o);                                                                \
        FUN_0017e2c0(m, BYREF_ARG(*(t)), o_yaw((self)->o), (self)->o->pool, id, out, 0, 1.0f);              \
    }

typedef struct Node { struct Node *next, *prev; char p8[4]; Actor *obj; } Node;
typedef struct List { Node *head; s32 pad[3]; } List;

extern s32 D_003F736C;
extern char D_003F89A8[];

#ifdef __mips__
extern void FUN_00322348(V3, f32, s32, f32, s64, List *, s32, f32, s32, s32, s32);
#else
extern void FUN_00322348(BYREF(V3), f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif
extern s64 actor_get_flags(void *);
extern f32 FUN_00249f08(SpellBCFlyingCharge *, s32);
extern s32 FUN_00187f28(Actor *, Actor *);
extern f32 FUN_0019f790(SpellBCFlyingCharge *);
extern s32 FUN_001acb98(Actor *, char *);
extern void FUN_001acd30(Actor *, Actor *, char *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001ad6f8(V3 *, s32, s32, s32, s32, u32, f32);
#ifdef __mips__
extern void FUN_00247618(f32, V3, V3);
#else
extern void FUN_00247618(f32, BYREF(V3), BYREF(V3));
#endif
extern signed char player_pad_index(s32);
extern s32 FUN_001ccca8(s32);
extern void FUN_00189fa8(s32, f32);
extern void list_free_all(List *);

static inline void set_rad(Actor *o, f32 r) { VE *e = VENT(o, 0x30); ((void (*)(void *, f32))e->f)((char *)o + e->d, r); }
static inline s32 o_58(Actor *o) { VE *e = VENT(o, 0x58); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_68(Actor *o) { VE *e = VENT(o, 0x68); return ((s32 (*)(void *))e->f)((char *)o + e->d); }

static inline s32 irand(SpellBCFlyingCharge *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(SpellBCFlyingCharge *r) { return irand(r) * (1.0f / 65536.0f); }

void FUN_00249758(SpellBCFlyingCharge *self)
{
    List list;
    V3 a;
    V3 b;
    V3 t;
    V3 mid;
    V3 p;
    V3 diff;
    V3 hitPos;
    V3 dir;
    Node *it;
    s32 n;

    if (D_003F736C % 10 != 0)
        return;
    list.head = 0;
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 0.0f, 0.0f);
    bone(self, 3, &a, &t);
    bone(self, 2, &b, &t);
    n = level(self) - 1;
#ifdef __mips__
    FUN_00322348(a, 36.0f, 0, -1.0f, (s64)0x9000 << 21, &list, 0, 0.0f, 0, 0, 0);
#else
    FUN_00322348(BYREF_ARG(a), 36.0f, 0, -1.0f, 0.0f, (s64)0x9000 << 21, &list, 0, 0, 0, 0);
#endif
#ifdef __mips__
    FUN_00322348(b, 36.0f, 0, -1.0f, (s64)0x9000 << 21, &list, 0, 0.0f, 0, 0, 0);
#else
    FUN_00322348(BYREF_ARG(b), 36.0f, 0, -1.0f, 0.0f, (s64)0x9000 << 21, &list, 0, 0, 0, 0);
#endif
    for (it = list.head; it; it = it->next) {
        Actor *o = it->obj;
        f32 rad;
        V3 *mp;

        if (actor_get_flags(o) & 0x100000)
            continue;
        rad = o_rad(self->o);
        t = *o_pos(self->o);
        {
            Actor *w = self->o;
            VE *e = VENT(w, 0x10);
            char *th = (char *)w + e->d;

            v3_sub3(&diff, &a, &b);
            v3_mul(&p, &diff, 0.5f);
            v3_add3(&mid, &b, &p);
            mp = &mid;
            ((void (*)(void *, V3 *))e->f)(th, mp);
        }
        {
            Actor *w = self->o;
            VE *e = VENT(w, 0x30);
            char *th = (char *)w + e->d;

            ((void (*)(void *, f32))e->f)(th, FUN_00249f08(self, n));
        }
        if (FUN_00187f28(self->o, o)) {
            f32 dmg = FUN_0019f790(self) / 60.0f * 10.0f;
            u32 flags = 0x8000401;
            s32 i;

            if (FUN_001acb98(self->o, self->def->name))
                flags = 0x8000501;
            FUN_001acd30(o, self->o, self->def->name);
            if (frand(self) < stat(self, D_003F89A8))
                flags |= 0x800;
            FUN_00163408(dmg, dmg, o, self->o, flags, 0, 0, 0, 0);
            v3_set(&mid, 0.0f, 0.0f, 0.0f);
            v3_set(&p, 0.0f, 0.0f, 0.0f);
            p.x = FUN_00142c98(o_yaw(self->o));
            p.y = FUN_00142d50(o_yaw(self->o));
            p.z = 0.0f;
            mid.x = o_pos(self->o)->x + p.x * 40.0f;
            mid.y = o_pos(self->o)->y + p.y * 40.0f;
            mid.z = o_pos(self->o)->z + 50.0f;
            FUN_001ad6f8(mp, 1, 0, o_58(o), o_68(o), 0, 5.0f);
            hitPos = *o_pos(o);
            dir = self->dir;
#ifdef __mips__
            FUN_00247618(1.0f, hitPos, dir);
#else
            FUN_00247618(1.0f, BYREF_ARG(hitPos), BYREF_ARG(dir));
#endif
            i = player_pad_index(self->o->f368);
            if (!FUN_001ccca8(self->o->f368))
                FUN_00189fa8(i, 0.1f);
        }
        {
            Actor *w = self->o;

            ((void (*)(void *, V3 *))w->vt[2].f)((char *)w + w->vt[2].d, &t);
        }
        set_rad(self->o, rad);
    }
    list_free_all(&list);
    list_free_all(&list);
}
