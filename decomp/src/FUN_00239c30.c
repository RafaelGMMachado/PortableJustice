/* FUN_00239c30 (SpellGeyser): no quadro do golpe acerta o alvo da frente e quem esta no raio, com um anel
   de 500 particulas; a cada quadro suga particulas para o dono e, no fim, solta o jato (FUN_0023a7c0). */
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

typedef struct List { Node *head; s32 pad[2]; } List;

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
typedef struct Geyser {
    SPELL_BASE;
    s32 x30;                /* 0x30 */
    s32 tEnd;               /* 0x34 */
    s32 t1;                 /* 0x38 */
    s32 t2;                 /* 0x3C */
    s32 count;              /* 0x40 */
    s32 x44;                /* 0x44 */
    void *anim;             /* 0x48 */
} Geyser;

extern Forced D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);

/* Nivel do poder: o global de teste vale so de 1 a 5. */
static inline s32 get_level(Geyser *self)
{
    s32 n = self->level;

    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

/* Valor do poder no nivel atual. */
static inline f32 stat(Geyser *self, void *tbl)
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

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

/* sorteio do proprio objeto (LCG), 0 a 1 */
static inline f32 srand01(Geyser *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

extern s32 D_003F736C;
extern s32 FUN_00108860(void *, void *, s32, s32);
extern V3 FUN_001894d0(void *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif
extern void list_free_all(void *);
extern s32 lib_fixunssfsi(f32);

static inline s32 o_yaw(Owner *o)
{
    VE *e = &o->vt[3];

    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

static inline void list_free(List *l)
{
    list_free_all(l);
}

typedef struct Name { char *s; } Name;

asm(".extern D_003F8F90, 4");
asm(".extern D_003F8F94, 4");
extern Name D_003F8F90;
extern Name D_003F8F94;
extern struct { s64 v; } D_003F7D88;
extern struct { u32 s; } D_003F7278;
extern char D_003D8E50[];
extern char D_003F89A8[];
extern char D_003F8980[];
extern char D_006C6640[];
extern char D_006C64E0[];
extern char D_006C6538[];

extern s32 FUN_00108660(void *, s32, f32);
#ifdef __mips__
extern Owner *FUN_001f4d80(Owner *, f32, f32, f32, s32, s32, s64, s32);
#else
extern Owner *FUN_001f4d80(Owner *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
extern f32 FUN_0019f790(Geyser *);
extern f32 FUN_0019f848(Geyser *);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern void FUN_001acd30(void *, void *, void *);
#ifdef __mips__
extern void FUN_00322348(V3 *, s32, f32, f32, f32, s64, List *, s32, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_0023a7c0(Geyser *);

static inline f32 srange(Geyser *self, f32 lo, f32 hi)
{
    return srand01(self) * (hi - lo) + lo;
}

static inline u32 srnd(Geyser *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return self->seed >> 16;
}

static inline f32 o_height(Owner *o)
{
    VE *e = &o->vt[7];

    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline u32 rnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * (1.0f / 65536.0f);
}

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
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

void FUN_00239c30(Geyser *self)
{
    s32 i;

    if (self->t1 && !FUN_00108860(&self->o->pool, self->anim, self->t1, 1)) {
        s64 mask;
        Owner *t;
        char *name;
        f32 dmg;
        f32 hi;

        self->t1 = FUN_00108660(self->anim, 3, 1.5666667f);
        FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8F90.s, 1), self->o, 1.0f);
        self->mode = 3;
        mask = D_003F7D88.v | (((s64)0x8000 << 22) | 0x200);
        FUN_00181bb8(&mask);
        name = self->st->name;
#ifdef __mips__
        t = FUN_001f4d80(self->o, 0.0f, 48.0f, 180.0f, 0, 1, (s64)0x8000 << 21, 0);
#else
        t = FUN_001f4d80(self->o, 0, 1, (s64)0x8000 << 21, 0, 0.0f, 48.0f, 180.0f);
#endif
        if (!t)
#ifdef __mips__
            t = FUN_001f4d80(self->o, 0.0f, 48.0f, 180.0f, 0, 1, (s64)0x8000 << 18, 0);
#else
            t = FUN_001f4d80(self->o, 0, 1, (s64)0x8000 << 18, 0, 0.0f, 48.0f, 180.0f);
#endif
        if (t) { {
            V3 p;
            void *snd;
            u32 fl;

            dmg = FUN_0019f790(self);
            fl = 0x20000001;
            hi = dmg + dmg * stat(self, D_003D8E50);
            snd = lump_get_entry(*self->o->names, D_003F8F94.s, 1);
            p = FUN_001894d0(self->o, 0);
            FUN_001a4640(snd, &p, 1.0f);
            if (srand01(self) < stat(self, D_003F89A8))
                fl = 0x20000801;
#ifdef __mips__
            FUN_00163408(t, self->o, dmg, hi, fl, 0, 0, 0, 0);
#else
            FUN_00163408(dmg, hi, t, self->o, fl, 0, 0, 0, 0);
#endif
            FUN_001acd30(t, self->o, name);
        } }
        { {
            List list;
            V3 pos;
            V3 v;
            Node *n;
            s32 yaw;

            list.head = 0;
            pos = *o_pos(self->o);
            yaw = o_yaw(self->o);
#ifdef __mips__
            FUN_00322348(&pos, yaw, stat(self, D_003F8980) * 12.0f, -1.0f, 0.0f, (s64)0x9000 << 21, &list, 0, 0, 0, 0);
#else
            FUN_00322348(&pos, stat(self, D_003F8980) * 12.0f, yaw, -1.0f, 0.0f, (s64)0x9000 << 21, &list, 0, 0, 0, 0);
#endif
            dmg = FUN_0019f848(self);
            hi = dmg + dmg * stat(self, D_003D8E50);
            for (n = list.head; n; n = n->next) {
                Owner *e = n->obj;
                u32 fl;

                if (e != t) {
                    fl = 0x8020080;
                    if (srand01(self) < stat(self, D_003F89A8))
                        fl = 0x8020880;
#ifdef __mips__
                    FUN_00163408(e, self->o, dmg, hi, fl, 0, 0, 0, 0);
#else
                    FUN_00163408(dmg, hi, e, self->o, fl, 0, 0, 0, 0);
#endif
                    FUN_001acd30(e, self->o, name);
                }
            }
            FUN_00181bd0();
            pos = *o_pos(self->o);
            pos.z += o_height(self->o) * 0.5f;
            for (i = 0; i < 500; i++) {
                u16 a = srnd(self) % 0xFFFE;

                f32 c = FUN_00142c98(a);
                f32 s = FUN_00142d50(a);

                v3_set(&v, c, s, 0.0f);
                v3_scale(&v, 60.0f);
                particle_add(D_006C6640, &pos, &v, 0.0f);
            }
            self->x30 = 1;
            list_free(&list);
        } }
    }
    if (self->t2 && !FUN_00108860(&self->o->pool, self->anim, self->t2, 1)) {
        self->t2 = 0;
        self->x44 = 1;
    }
    {
        V3 base;
        V3 p;
        V3 v;
        V3 t40;
        V3 t50;
        V3 r60;
        V3 r70;

        base = *o_pos(self->o);
        v3_set(&p, 0.0f, 0.0f, 0.0f);
        v3_set(&v, 0.0f, 0.0f, 0.0f);
        for (i = 0; i < self->count; i++) {
            f32 r;

            {
                V3 *q;

                r = srange(self, -64.0f, 64.0f);
                randdir(&r60);
                q = &r60;
                v3_scale(q, invsqrt(r60.x * r60.x + r60.y * r60.y + r60.z * r60.z));
                t50 = *q;
                v3_mul(&t40, &t50, r);
                v = t40;
                v3_sub(&t40, &base, &v);
                p = t40;
                p.z += 12.0f;
                particle_add(D_006C64E0, &p, &v, 0.0f);
            }
            {
                V3 *q;

                r = srange(self, -64.0f, 64.0f);
                randdir(&r70);
                q = &r70;
                v3_scale(q, invsqrt(r70.x * r70.x + r70.y * r70.y + r70.z * r70.z));
                t50 = *q;
                v3_mul(&t40, &t50, r);
                v = t40;
                v3_sub(&t40, &base, &v);
                p = t40;
                particle_add(D_006C6538, &p, &v, 0.0f);
            }
        }
    }
    if (self->x44)
        FUN_0023a7c0(self);
    self->count += 5;
}
