/* FUN_00229088 (SpellStep): estado 1: avanca o dono em linha reta ate o alcance ou uma parede e aplica dano em quem ficou
   no caminho; no quadro seguinte, toca a chegada e o rastro. Nomes sao hipoteses. */

#include "../include/function_names.h"
asm(".extern D_003F8D7C, 4");

asm(".extern D_003F8D80, 4");

#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Weapon {
    char p00[0xC];
    VE *vt;                 /* 0x0C */
} Weapon;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x28];
    char *name;             /* 0x02C */
    char p030[0x78];
    char pool[0x10C];       /* 0x0A8 */
    struct Node *lock;      /* 0x1B4 */
    char p1B8[0xA8];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x18];
    s32 f3F8;               /* 0x3F8 */
    char p3FC[0x330];
    Weapon *weapon[22];     /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
} Actor;

typedef struct Node {
    struct Node *next;
    s32 f4, f8;
    Actor *obj;             /* 0x0C */
} Node;

typedef struct List { Node *head; s32 pad[3]; } List;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Forced { s32 n; } Forced;

typedef struct StrRef { char *p; } StrRef;

typedef void *(*PFP)(void *);

typedef f32 (*PFF)(void *);

typedef s32 (*PFI)(void *);

typedef struct SpellStep {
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
    f32 range;              /* 0x30 */
    V3 last;                /* 0x34 */
    V3 pos;                 /* 0x40 */
    V3 start;               /* 0x4C */
    s32 state;              /* 0x58 */
    s32 end;                /* 0x5C */
} SpellStep;

typedef SpellStep Self;

typedef struct V2 { f32 x, y; } V2;

extern Forced D_003F7F60;

extern s32 D_003F736C;

extern s32 D_003A9DE8[];

extern void list_free_all(void *);

extern s64 actor_get_flags(void *);

extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);

extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, void *, f32);

extern void *lump_get_entry(char *, char *, s32);

extern s32 FUN_001a43f8(void *, void *, f32);

extern void FUN_00181bb8(s64 *);

extern void FUN_00181bd0(void);

extern f32 FUN_0019f790(Self *);

extern s32 FUN_001acb98(void *, void *);

extern void FUN_001acd30(void *, void *, void *);

extern f32 sqrtf(f32);  /* FUN_0036e610 */

extern s32 lib_fixunssfsi(f32);

extern void FUN_001346e8(void *, void *, V3 *, V3 *);

extern s32 FUN_00186828(void *, V3 *, void *, s32, void *, s32);

extern StrRef D_003F8D7C;

extern char *D_003F8D80;

extern char D_003D8E90[];

extern char D_003F89A8[];

extern char D_003F89A0[];

#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif

#ifdef __mips__
extern void FUN_00322348(f32, f32, V3 *, s32, s64, List *, f32, s32, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif

extern char D_003DDE30[];

extern char D_006C6068[];

extern s32 D_003FABF4;

extern f32 FUN_00142c98(s32);

extern f32 FUN_00142d50(s32);

extern void FUN_00182890(V3 *, V3 *, Actor **, s32);

extern s32 lib_strcasecmp(char *, char *);

extern void FUN_001c5118(Actor *, V3 *, s32 *);

extern s32 FUN_00185af8(Actor *, Actor *, V2 *);

extern s32 FUN_001856a0(Actor *, Actor *, V2 *);

extern void FUN_001252a0(void *, void *, void *, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* chamadas virtuais do ator */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }

static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

/* raiz inversa aproximada pelos bits do float */
static inline f32 rsqrt(f32 x)
{
    union { f32 f; u32 u; s32 i; } a;

    a.f = x;
    a.i = lib_fixunssfsi((f32)a.u * -0.5f + 1.5973587e9f);
    return a.f;
}

static inline void v3_norm(V3 *v) { v3_scale(v, rsqrt(v3_dot(v, v))); }

/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

/* Valor do poder no nivel atual. */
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

static inline void list_free(List *l) { list_free_all(l); }

void FUN_00229088(Self *self)
{
    V3 dir;
    List list;
    V3 lo;
    V3 hi;
    V3 start;
    Actor *near[32];
    V3 v;
    union { V3 v; V2 push; } e;
    V3 f;
    V3 g;
    V3 h;
    s64 mask;
    s32 cnt;
    s32 wall;

    if (self->end <= 0) {
        Actor *door = 0;
        Actor **p;
        Node *n;
        f32 d;
        f32 len;

        v3_set(&dir, FUN_00142c98(o_yaw(self->o)), FUN_00142d50(o_yaw(self->o)), 0.0f);
        mask = (s64)0x8002 << 22;
        list.head = 0;
        FUN_00181bb8(&mask);
        lo = *o_pos(self->o);
#ifdef __mips__
        FUN_00322348(self->range, -1.0f, &lo, o_yaw(self->o), (s64)0x8000 << 21, &list, o_rad(self->o) * 2.75f, 0, 0, 1, 0);
#else
        FUN_00322348(&lo, self->range, o_yaw(self->o), -1.0f, o_rad(self->o) * 2.75f, (s64)0x8000 << 21, &list, 0, 0, 1, 0);
#endif
        FUN_00181bd0();
        n = list.head;
        {
            V3 *q = o_pos(self->o);

            v3_set(&hi, 500.0f, 500.0f, 500.0f);
            v3_sub(&lo, q, &hi);
        }
        {
            V3 *q = o_pos(self->o);

            v3_set(&start, 500.0f, 500.0f, 500.0f);
            v3_add(&hi, q, &start);
        }
        FUN_00182890(&lo, &hi, near, 32);
        FUN_00181bd0();
        for (p = near; *p; p++) {
            Actor *t = *p;

            if ((actor_get_flags(t) & ((s64)0x8000 << 26)) && !lib_strcasecmp(D_003DDE30, t->name)) {
                door = t;
                break;
            }
        }
        self->o->f3F8 = 1;
        start = *o_pos(self->o);
        wall = 0;
        for (d = 0.0f; d < self->range; d += o_rad(self->o)) {
            f32 fps = 60.0f;
            s32 r;
            f32 rad = o_rad(self->o);

            f = dir;
            v3_mul(&e.v, &f, rad);
            v3_mul(&v, &e.v, fps);
            if (D_003FABF4 >= 2) {
                cnt = 0;
                FUN_001c5118(self->o, &v, &cnt);
            }
            {
                Actor *o = self->o;

                r = FUN_00186828(o, &v, o, 0, &wall, 0);
            }
            if (door) {
                e.push.x = 0.0f;
                e.push.y = 0.0f;
                if (actor_get_flags(door) & 0x2000) {
                    if (FUN_00185af8(self->o, door, &e.push)) {
                        {
                            Actor *o = self->o;

                            v3_set(&g, e.push.x, e.push.y, 0.0f);
                            v3_scale(&g, fps);
                            FUN_00186828(o, &g, 0, 0, 0, 0);
                        }
                        break;
                    }
                } else if (FUN_001856a0(self->o, door, &e.push)) {
                    {
                        Actor *o = self->o;

                        v3_set(&g, e.push.x, e.push.y, 0.0f);
                        v3_scale(&g, fps);
                        FUN_00186828(o, &g, 0, 0, 0, 0);
                    }
                    break;
                }
            }
            if (r & 3)
                break;
        }
        v3_sub(&v, o_pos(self->o), &start);
        len = sqrtf(v.x * v.x + v.y * v.y);
        for (; n; n = n->next) {
            Actor *t = n->obj;

            if (t && (actor_get_flags(t) & ((s64)0x8000 << 21))) {
                {
                    V3 *q = o_pos(t);

                    v3_set(&e.v, q->x - start.x, q->y - start.y, 0.0f);
                }
                if (v3_dot(&e.v, &dir) < len) {
                    s32 fl;

                    f = e.v;
                    v3_norm(&f);
                    h = f;
                    fl = 1;
                    if (rndf(self) < stat(self, D_003F89A8))
                        fl = 0x801;
                    if (rndf(self) < stat(self, D_003D8E90)) {
                        fl |= 0x10000000;
                        v3_scale(&f, stat(self, D_003F89A0) * 100.0f);
                    } else {
                        v3_zero(&h);
                        f = h;
                    }
                    if (FUN_001acb98(self->o, self->def->name))
                        fl |= 0x100;
                    {
                        Actor *o = self->o;
                        f32 a = FUN_0019f790(self);

#ifdef __mips__
                        FUN_00163408(t, o, a, FUN_0019f790(self), fl, 0, 0, 0, &f);
#else
                        FUN_00163408(a, FUN_0019f790(self), t, o, fl, 0, 0, 0, &f);
#endif
                    }
                    FUN_001acd30(t, self->o, self->def->name);
                    FUN_001252a0(self->o, t, 0, 0);
                }
            }
        }
        FUN_001a43f8(lump_get_entry(self->o->names[0], D_003F8D80, 1), self->o, 1.0f);
        self->end++;
        list_free(&list);
    } else {
        s32 k;

        self->o->f3F8 = 0;
        k = FUN_001f4ba0(self->o, D_003F8D7C.p, D_003F8D7C.p, 1, 0x802, 0, 0.05f);
        self->end = D_003F736C + k;
        FUN_001346e8(D_006C6068, self->o, &self->start, &self->pos);
        self->state = 2;
    }
}
