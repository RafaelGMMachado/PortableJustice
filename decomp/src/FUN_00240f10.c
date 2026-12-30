/* FUN_00240f10 (SpellWarcry): a cada 10 quadros (ou forcado) aplica o dano do grito em quem esta no
   cone a frente do dono; por sorteio, tambem empurra o alvo. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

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

typedef struct Pose {
    s32 a;                  /* 0x00 */
    s32 b;                  /* 0x04 */
    Mat34 m;                /* 0x08 */
} Pose;

typedef struct Warcry {
    SPELL_BASE;
    Pose pose;              /* 0x30 */
    s32 state;              /* 0x68 */
    s32 tEnd;               /* 0x6C */
    s32 sound;              /* 0x70 */
    void *anim;             /* 0x74 */
    s32 frames;             /* 0x78 */
} Warcry;

extern Forced D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);

/* Nivel do poder: o global de teste vale so de 1 a 5. */
static inline s32 get_level(Warcry *self)
{
    s32 n = self->level;

    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

/* Valor do poder no nivel atual. */
static inline f32 stat(Warcry *self, void *tbl)
{
    Info *info = &self->st->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)get_level(self)]);
}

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

static inline s32 o_yaw(Owner *o)
{
    VE *e = &o->vt[3];

    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

extern s32 D_003F736C;
extern char D_003F8978[];
extern char D_003D8E90[];
extern char D_003F89A0[];

extern s32 lib_fixunssfsi(f32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322348(V3 *, s32, f32, f32, f32, s64, List *, s32, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif
extern f32 FUN_0019f790(Warcry *);
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif
extern void list_free_all(void *);

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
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

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline f32 frand(Warcry *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return (s32)(r->seed >> 16) * (1.0f / 65536.0f);
}

static inline void list_free(List *l)
{
    list_free_all(l);
}

void FUN_00240f10(Warcry *self, s32 force)
{
    List list;
    V3 pos;
    V3 t20;
    s64 mask;
    s32 step = 10;
    f32 k;
    f32 r;
    Node *n;

    if (!force && D_003F736C % step)
        return;
    k = FUN_0019f790(self) * (1.0f / 60.0f);
    r = fmin_s(240.0f, stat(self, D_003F8978) * 12.0f);
    mask = ((s64)0xB002 << 22) | 0x300;
    list.head = 0;
    FUN_00181bb8(&mask);
    pos = *o_pos(self->o);
#ifdef __mips__
    FUN_00322348(&pos, o_yaw(self->o), r, 45.0f, 0.0f, (s64)0x9000 << 21, &list, 0, 0, 0, 0);
#else
    FUN_00322348(&pos, r, o_yaw(self->o), 45.0f, 0.0f, (s64)0x9000 << 21, &list, 0, 0, 0, 0);
#endif
    FUN_00181bd0();
    for (n = list.head; n; n = n->next) {
        Owner *t = n->obj;
        u32 fl = 0x400000;
        V3 *push = 0;

        v3_set(&pos, 0.0f, 0.0f, 0.0f);
        if (frand(self) < stat(self, D_003D8E90)) {
            v3_sub(&t20, o_pos(t), o_pos(self->o));
            pos = t20;
            v3_norm(&t20, &pos);
            push = &pos;
            v3_scale(&pos, stat(self, D_003F89A0) * 100.0f);
            fl |= 0x8000000;
        }
        {
            f32 dmg = (f32)step * k;

#ifdef __mips__
            FUN_00163408(t, self->o, dmg, dmg, fl, 0, 0, 0, push);
#else
            FUN_00163408(dmg, dmg, t, self->o, fl, 0, 0, 0, push);
#endif
        }
    }
    list_free(&list);
}
