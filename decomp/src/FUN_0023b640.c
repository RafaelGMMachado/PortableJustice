/* FUN_0023b640 (SpellSwordOfAtlantis): quadro do golpe: a cada dois quadros testa a lâmina contra quem está por perto e
   aplica o dano; em todos, solta gotas entre a posição anterior e a atual da lâmina. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;
typedef struct Ray { V2 p; V2 d; } Ray;
typedef struct Circle { V2 c; f32 r; } Circle;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor { VE *vt; } Actor;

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

/* SpellSwordOfAtlantis (nome do RTTI) */
typedef struct Sword {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 end;                /* 0x34 */
    s32 ev;                 /* 0x38 */
    s32 blink;              /* 0x3C */
    V3 a;                   /* 0x40: base da lâmina no quadro anterior */
    V3 b;                   /* 0x4C: base -> ponta */
    void *anim;             /* 0x58 */
} Sword;

typedef struct Forced { s32 n; } Forced;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);

extern s32 D_003F736C;
extern struct { u32 seed; } D_003F7278;
extern struct { s64 v; } D_003F7D88;
extern Forced D_003F7F60;
extern char *D_003A9DE8[];
extern char D_003D8E50[], D_003F89A8[];
extern char D_006C66F0[], D_006C6698[];

extern void FUN_001894d0(V3 *, Actor *, s32);
extern void FUN_00181bb8(s64 *);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern void FUN_00322348(f32, f32, V3 *, s32, s64, List *, f32, s32, s32, s32, s32);
#else
extern void FUN_00322348(V3 *, f32, s32, f32, f32, TargetMask, List *, s32, s32, s32, s32);
#endif
extern void list_free_all(void *);
extern f32 FUN_0019f790(Sword *);
extern f32 FUN_001ac028(s32, s32, Info *, char *, char *);
extern s32 FUN_00145630(Ray *, Circle *, f32 *);
extern s32 FUN_001acb98(void *, void *);
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif
extern void FUN_001acd30(void *, void *, void *);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* chamadas virtuais do ator */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }

static inline void v2_set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
static inline void ray_init(Ray *r, V2 *p, V2 *d) { r->p = *p; r->d = *d; }
static inline void circle_init(Circle *c, V2 *p, f32 r) { c->c = *p; c->r = r; }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_neg(V3 *r, V3 *a) { v3_set(r, -a->x, -a->y, -a->z); }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
/* produto com o vetor passado por valor: c é a cópia */
static inline void v3_mulc(V3 *r, V3 *c, V3 *a, f32 s) { *c = *a; v3_mul(r, c, s); }

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrt(f32 x)
{
    union { f32 f; u32 u; s32 i; } a;

    a.f = x;
    a.i = lib_fixunssfsi((f32)a.u * -0.5f + 1.5973587e9f);
    return a.f;
}

/* o nível forçado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(Sword *self)
{
    s32 n = self->level;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

/* valor do poder no nível atual */
static inline f32 stat(Sword *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)get_level(self)]);
}

/* sorteio do próprio objeto (LCG), 0 a 1 */
static inline u32 rnd(Sword *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return self->seed >> 16;
}
static inline f32 rndf(Sword *self) { return (f32)(s32)rnd(self) * 0.0000152587890625f; }

/* sorteio global */
static inline u32 grnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}
static inline f32 grnd1(void) { return (f32)(s32)grnd() * 0.0000152587890625f * 2.0f - 1.0f; }

static inline void rand_dir(V3 *out, V3 *r)
{
    V3 *v = r;

    r->x = grnd1();
    r->y = grnd1();
    r->z = grnd1();
    v3_scale(v, rsqrt(r->x * r->x + r->y * r->y + r->z * r->z));
    *out = *v;
}

static inline s32 resto(s32 a, s32 b) { return a % b; }
static inline void list_free(List *l) { list_free_all(l); }

/* As vagas da pilha têm o deslocamento no nome: os temporários do C++ se revezam nelas. */
void FUN_0023b640(Sword *self)
{
    V3 base;
    V3 dir;
    union { V3 v; List l; } u20;
    union { V3 v; V2 p; Circle c; } u30;
    union { V3 v; Ray r; } u40;
    union { V3 v; V2 p; } u50;
    V3 v60;
    V3 v70;
    V3 v80;
    V3 v90;
    V3 vA0;
    V3 vB0;
    V3 vC0;
    V3 vD0;
    V3 vE0;
    V3 vF0;
    V3 v100;
    V3 v110;
    V3 v120;
    V3 v130;
    V3 v140;
    V3 v150;
    s64 mask;
    f32 hit;
    s32 step;
    s32 i;

    if (D_003F736C > self->end - 12)
        self->state = 2;
    step = 2;
    FUN_001894d0(&base, self->o, 0);
    FUN_001894d0(&u20.v, self->o, 18);
    v3_sub(&dir, &u20.v, &base);
    if (resto(D_003F736C, step) == 0) {
        Node *n;
        f32 dmg;
        f32 dmg2;
        s32 crit;

        mask = D_003F7D88.v | ((((s64)0x8002 << 20) | 0x8080) << 2);
        u20.l.head = 0;
        FUN_00181bb8(&mask);
        u30.v = *o_pos(self->o);
#ifdef __mips__
        FUN_00322348(80.0f, -1.0f, &u30.v, o_yaw(self->o), (s64)0x9000 << 21, &u20.l, 0.0f, 0, 0, 0, 0);
#else
        FUN_00322348(&u30.v, 80.0f, o_yaw(self->o), -1.0f, 0.0f, (s64)0x9000 << 21, &u20.l, 0, 0, 0, 0);
#endif
        FUN_00181bd0();
        n = u20.l.head;
        v2_set(&u50.p, 0.0f, 0.0f);
        v2_set(&u30.p, 0.0f, 0.0f);
        ray_init(&u40.r, &u30.p, &u50.p);
        u40.r.d.x = dir.x;
        u40.r.d.y = dir.y;
        u40.r.p.x = base.x;
        u40.r.p.y = base.y;
        v2_set(&u50.p, 0.0f, 0.0f);
        circle_init(&u30.c, &u50.p, 0.0f);
        dmg = FUN_0019f790(self) / 60.0f;
        dmg2 = dmg + dmg * stat(self, D_003D8E50);
        crit = resto(D_003F736C, 60) == 0;
        for (; n; n = n->next) {
            Actor *t = n->obj;

            u30.c.c.x = o_pos(t)->x;
            u30.c.c.y = o_pos(t)->y;
            u30.c.r = o_rad(t);
            if (FUN_00145630(&u40.r, &u30.c, &hit)) {
                s32 flags = 0x8000001;

                if (FUN_001acb98(self->o, self->def->name))
                    flags = 0x8000101;
                if (crit && rndf(self) < stat(self, D_003F89A8))
                    flags |= 0x800;
#ifdef __mips__
                FUN_00163408(t, self->o, dmg * (f32)step, dmg2 * (f32)step, flags, 0, 0, 0, 0);
#else
                FUN_00163408(dmg * (f32)step, dmg2 * (f32)step, t, self->o, flags, 0, 0, 0, 0);
#endif
                FUN_001acd30(t, self->o, self->def->name);
            }
        }
        list_free(&u20.l);
    }
    v3_sub(&u20.v, &self->a, &base);
    v3_add(&u40.v, &self->a, &self->b);
    v3_add(&v60, &base, &dir);
    v3_sub(&u30.v, &u40.v, &v60);
    for (i = 0; i < 15; i++) {
        f32 k = rndf(self);

        v3_mulc(&v80, &v90, &u30.v, 1.0f - k);
        v3_mulc(&vA0, &vB0, &u20.v, k);
        v3_add(&v70, &v80, &vA0);
        v3_neg(&u40.v, &v70);
        v3_mulc(&vC0, &vD0, &dir, k);
        v3_add(&v90, &base, &vC0);
        v3_mulc(&vE0, &vF0, &u40.v, rndf(self));
        v3_add(&v80, &v90, &vE0);
        rand_dir(&v110, &v120);
        v3_mul(&v100, &v110, 5.0f);
        v3_add(&v70, &v80, &v100);
        v3_mulc(&v80, &v90, &u40.v, rndf(self));
        particle_add(D_006C66F0, &v70, &v80, 0.0f);
        v3_mulc(&vC0, &vD0, &dir, k);
        v3_add(&vB0, &base, &vC0);
        v3_mulc(&vE0, &vF0, &u40.v, rndf(self));
        v3_add(&vA0, &vB0, &vE0);
        rand_dir(&v140, &v150);
        v3_mul(&v130, &v140, 5.0f);
        v3_add(&v90, &vA0, &v130);
        v70 = v90;
        v3_mulc(&v90, &vA0, &u40.v, rndf(self));
        v80 = v90;
        particle_add(D_006C6698, &v70, &v80, 0.0f);
    }
    self->a = base;
    self->b = dir;
}
