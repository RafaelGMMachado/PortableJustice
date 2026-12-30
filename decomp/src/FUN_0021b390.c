/* FUN_0021b390 (SpellMindBomb): explosao: aplica o dano a todos no raio e solta particulas em cada osso deles.
 * Nomes sao hipoteses. */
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
typedef struct Node { struct Node *next; s32 f4, f8; Owner *obj; } Node;
typedef struct List { Node *head; } List;
typedef struct Sys { s32 on; s32 id; } Sys;
typedef struct SpellMindBomb {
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
    s32 len;                /* 0x30 */
    Sys sys;                /* 0x34: sistema de particulas */
    char mat[0x30];         /* 0x3C */
    s32 ev;                 /* 0x6C */
    void *anim;             /* 0x70 */
    s32 started;            /* 0x74 */
    s32 release;            /* 0x78 */
    s32 done;               /* 0x7C */
} SpellMindBomb;
typedef SpellMindBomb Self;
typedef struct CheatLevel { s32 n; } CheatLevel;

typedef struct Model { char p00[0x60]; u16 f60; } Model;
extern char D_003F8980[], D_003F89A8[], D_003D8E50[], D_006C5640[];

extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern s32 FUN_0011dd38(void *, f32, s32, Owner *, s32, s32, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_001509a0(u32, V3 *, V3 *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void list_free_all(void *);
extern s32 FUN_00180d48(void *);
#ifdef __mips__
extern void FUN_00180f88(void *, void *, V3, s32, s32, V3 *, f32 *, void *, f32);
#else
extern void FUN_00180f88(void *, void *, BYREF(V3), s32, s32, V3 *, f32 *, void *, f32);
#endif
extern s64 actor_get_flags(void *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 FUN_0019f790(Self *);
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern void FUN_001acd30(void *, void *, void *);
extern void FUN_0021b390(Self *);
#ifdef __mips__
extern void FUN_00322348(V3 *, s32, f32, f32, f32, s64, List *, s32, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif
extern s32 lib_fixunssfsi(f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((V3 * (*)(void *))e->f)((char *)o + e->d); }
static inline void *m_10(void *o) { VE *e = VENT(o, 0x10); return ((void * (*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline f32 o_tall(void *o) { VE *e = VENT(o, 0x38); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline void *p_40(void *o) { VE *e = VENT(o, 0x40); return ((void * (*)(void *))e->f)((char *)o + e->d); }
static inline void *p_58(void *o) { VE *e = VENT(o, 0x58); return ((void * (*)(void *))e->f)((char *)o + e->d); }
static inline void *o_120(void *o) { VE *e = VENT(o, 0x120); return ((void * (*)(void *))e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((void * (*)(void *))e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_addto(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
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

static inline void list_free(List *l) { list_free_all(l); }
static inline s32 is_off(Owner *o) { return (actor_get_flags(o) & ((s64)0xC000 << 20)) != 0; }

void FUN_0021b390(SpellMindBomb *self)
{
    struct { List l; s32 pad[3]; } list;
    V3 pos;
    V3 b;
    V3 c;
    V3 d;
    V3 e;
    V3 f;
    f32 y;
    Node *it;

    list.l.head = 0;
    pos = *o_pos(self->o);
#ifdef __mips__
    FUN_00322348(&pos, o_yaw(self->o), stat(self, D_003F8980) * 12.0f, -1.0f, 0.0f, (s64)0x8000 << 21, &list.l, 0, 0, 0, 0);
#else
    FUN_00322348(&pos, stat(self, D_003F8980) * 12.0f, o_yaw(self->o), -1.0f, 0.0f, (s64)0x8000 << 21, &list.l, 0, 0, 0, 0);
#endif
    if (list.l.head) {
        u32 flags = 0x8010080;

        if (frand(self) < stat(self, D_003F89A8))
            flags = 0x8010880;
        for (it = list.l.head; it; it = it->next) {
            Owner *t = it->obj;
            Model *m;
            f32 dmg;
            s32 n;
            s32 i;

            if (actor_get_flags(t) & ((s64)0xC000 << 20))
                continue;
            m = m_10(o_138(t));
            if (m && m->f60)
                FUN_0011dd38(t, 0.0f, 180, self->o, 255, 100, 120);
            n = 0;
            dmg = FUN_0019f790(self);
            FUN_00163408(dmg, dmg + stat(self, D_003D8E50) * dmg, t, self->o, flags, 0, 0, 0, 0);
            FUN_001acd30(t, self->o, self->def->name);
            if (m)
                n = FUN_00180d48(m);
            pos = *o_pos(t);
            pos.z += o_tall(t) * 0.5f;
            for (i = 0; i < n; i++) {
                void *an;
                f32 s;

                v3_set(&b, 0.0f, 0.0f, 0.0f);
                an = p_58(p_40(o_120(t)));
                c = *o_pos(t);
#ifdef __mips__
                FUN_00180f88(m, an, c, o_yaw(t), i, &b, &y, 0, 1.0f);
#else
                FUN_00180f88(m, an, BYREF_ARG(c), o_yaw(t), i, &b, &y, 0, 1.0f);
#endif
                v3_sub3(&d, &b, &pos);
                v3_norm(&c, &d);
                s = FUN_00142c98(o_yaw(t));
                v3_set(&d, s, FUN_00142d50(o_yaw(t)), 0.0f);
                f = d;
                v3_mul(&e, &f, -20.0f);
                v3_addto(&c, &e);
                particle_add(D_006C5640, &b, &c, 0.0f);
            }
            b = *o_pos(t);
            v3_set(&c, 0.0f, 0.0f, 0.0f);
            FUN_001509a0(16, &b, &c);
        }
    }
    list_free(&list.l);
    list_free(&list.l);
}
