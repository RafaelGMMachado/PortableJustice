/* FUN_0019e858: nota que a IA da para usar um poder agora (soma pesos da tabela do heroi conforme inimigos perto,
   distancia, vida, alvo e energia). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 index; void *(*fn)(void *); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { s32 a; s32 b; } __attribute__((aligned(16))) Str;
typedef union { Str s; V3 v; } Tmp;     /* o original usa o mesmo espaco da pilha para os dois */
typedef struct Actor {
    VEnt *vt;
    char pad4[0x28];
    char *name;             /* 0x2C */
    char pad30[0x338];
    s32 hero;               /* 0x368 */
} Actor;
typedef struct { char pad0[0x48]; u8 kind; } Info;
typedef struct {
    char pad0[0x300];
    s32 id;                 /* 0x300 */
    s32 owner;
    Info info;              /* 0x308 */
    char pad[0x364 - 0x308 - sizeof(Info)];
    s32 ranged;             /* 0x364 */
    s32 pad368[2];
    s32 special;            /* 0x370 */
    s32 pad374;
    VEnt *vt;               /* 0x378 */
} Skill;
typedef struct {
    char pad0[0x38];
    f32 dist;               /* 0x38 */
    char pad3C[8];
    f32 life;               /* 0x44 */
    f32 allyLife;           /* 0x48 */
    s32 pad4C;
    s32 count;              /* 0x50 */
    Obj *list[20];          /* 0x54 */
    Actor *cover;           /* 0xA4 */
    s32 crowded;            /* 0xA8 */
    Actor *ally;            /* 0xAC */
    Actor *mark;            /* 0xB0 */
    Actor *actor;           /* 0xB4 */
} Ctx;
typedef struct {
    f32 base;               /* 0x00 */
    f32 pad4;
    f32 mode1, mode0, mode2;    /* 0x08 */
    f32 few, fewW;          /* 0x14 */
    f32 many, manyW;        /* 0x1C */
    f32 crowdW;             /* 0x24 */
    f32 eachW;              /* 0x28 */
    f32 coverW;             /* 0x2C */
    f32 near, nearW;        /* 0x30 */
    f32 flyW;               /* 0x38 */
    f32 lifeW;              /* 0x3C */
    f32 allyLifeW;          /* 0x40 */
    f32 allyLowW;           /* 0x44 */
    f32 allyW;              /* 0x48 */
    f32 recentW;            /* 0x4C */
    f32 weakW;              /* 0x50 */
    f32 immuneW;            /* 0x54 */
    f32 healthyW;           /* 0x58 */
    f32 markW;              /* 0x5C */
    f32 specialW;           /* 0x60 */
    f32 tiredW;             /* 0x64 */
} Weights;
typedef struct { s32 id; s32 used; Weights w; } Entry;   /* 0x70 */
typedef struct { s32 rank; s32 f4; } Rank;
typedef struct { char pad0[0x44]; f32 energy; f32 max; char pad4C[0x44]; Rank ranks[5]; } Team;

/* asm vazio: nao gera codigo, so faz o cc1 reler a memoria (o original rele hero e D_003F7F60 dentro do laco; a
   forma real do C++ e desconhecida) */
#ifdef __mips__
#define RELER(x) __asm__("" : "=m"(x))
#else
#define RELER(x) ((void)0)
#endif

typedef s32 (*Has2)(void *, Str *, Str *);
typedef s32 (*Has3)(void *, Str *, Str *, Str *);
typedef f32 (*FltFn)(void *);

extern s32 D_003F736C, D_003F7F60;
extern Obj *D_003F7540;
extern Entry D_006EAC00[][6];
extern Team D_006C2D60[];
extern s32 D_003A9DE8[];
extern char D_003F8978[], D_003D2F30[];
asm(".extern D_003F7F58, 1");
extern char D_003F7F58[1];

extern s32 FUN_001cd4d0(s32);
extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern void gads_manager_create(void);
extern void string_key_make(Str *, const char *);
extern s32 EffectStunned_type(void);
extern s32 actor_get_flags(Actor *);

static inline void *vc(void *o, s32 n) { VEnt *e = &((Obj *)o)->vt[n]; return e->fn((char *)o + e->delta); }
static inline f32 vcf(void *o, s32 n) { VEnt *e = &((Obj *)o)->vt[n]; return ((FltFn)e->fn)((char *)o + e->delta); }
static inline s32 vci(void *o, s32 n) { VEnt *e = &((Obj *)o)->vt[n]; return ((s32 (*)(void *))e->fn)((char *)o + e->delta); }
static inline V3 *where(void *o) { return (V3 *)vc(o, 1); }
static inline Actor *target(Skill *s, Actor *a) { VEnt *e = &s->vt[7]; return ((Actor *(*)(void *, Actor *))e->fn)((char *)s + e->delta, a); }
static inline s32 ready(Skill *s, Actor *a) { VEnt *e = &s->vt[9]; return ((s32 (*)(void *, Actor *))e->fn)((char *)s + e->delta, a); }
static inline f32 cost(Skill *s, s32 l, s32 h) { VEnt *e = &s->vt[4]; return ((f32 (*)(void *, s32, s32))e->fn)((char *)s + e->delta, l, h); }
static inline void set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline f32 near2(V3 *d, V3 *a, V3 *b)
{
    set(d, a->x - b->x, a->y - b->y, a->z - b->z);
    return d->x * d->x + d->y * d->y + d->z * d->z;
}
static inline Team *team(s32 i) { return D_006C2D60 + i; }
static inline f32 energy(s32 i) { Team *t = team(i); return t->energy; }
static inline s32 ok(s32 v) { return (u32)(v - 1) < 5; }
static inline s32 lt(f32 a, f32 b) { return a < b; }
static inline const s32 *min(const s32 *a, const s32 *b) { return *b < *a ? b : a; }
static inline Obj *datamgr(void)
{
    if (D_003F7540 == 0) gads_manager_create();
    return D_003F7540;
}
static inline s32 weak(Str *a, Str *b, Str *c, const char *name)
{
    Obj *o = datamgr();
    VEnt *e = &o->vt[11];
    char *p = (char *)o + e->delta;
    string_key_make(a, D_003D2F30);
    string_key_make(b, name);
    string_key_make(c, D_003F7F58);
    return ((Has3)e->fn)(p, a, b, c);
}

s32 Skill_v6(Skill *self, Ctx *ctx)
{
    Tmp k0;
    Str k1, k2, k3, k4, k5, k6, k7;
    s32 near, five;
    Entry *ent;
    s32 level;
    Info *info;
    Weights *w;
    f32 total, r;
    s32 i, n, low, mode;
    f32 d;
    Actor *t;

    {
        Actor *a = ctx->actor;
        s32 i;
        level = 0;
        for (i = 0, ent = D_006EAC00[a->hero]; i < 5; i++, ent++) {
            s32 id = self->id;

            RELER(D_003F7F60);
            if (ent->id == id) {
                s32 r, v;
                r = D_006C2D60[a->hero].ranks[i].rank;
                v = D_003F7F60;
                if ((u32)(v - 1) < 5) level = v;
                else { RELER(D_003F7F60); level = r; }
                break;
            }
        }
    }
    w = &ent->w;
    total = w->base;
    mode = FUN_001cd4d0(ctx->actor->hero);
    if (mode == 0) total += w->mode0;
    else if (mode == 1) total += w->mode1;
    else total += w->mode2;
    info = &self->info;
    d = FUN_001ac028(0, info->kind, info, D_003F8978, *(D_003A9DE8 + (level & 0xFF))) * 12.0f;
    r = d * d;
    near = 0;
    for (i = 0; i < ctx->count; i++) {
        Obj *o = ctx->list[i];
        if (o) {
            V3 *a = where(o);
            if (lt(near2(&k0.v, a, where(ctx->actor)), r)) near++;
        }
    }
    if (near < w->few) total += w->fewW;
    if (near > w->many) total += w->manyW;
    if (ctx->count >= 4) total += w->crowdW;
    five = 5;
    n = *min(&near, &five);
    {
        s32 j;
        for (j = 0; j < n; j++) total += w->eachW;
    }
    if (ctx->crowded) total += w->coverW;
    if (ctx->dist < w->near * 12.0f) total += w->nearW;
    if (ctx->life < 0.25f) total += w->lifeW;
    low = ctx->allyLife < 0.25f;
    if (low) total += w->allyLifeW;
    t = target(self, ctx->actor);
    if (t) {
        s32 ok;
        if (t == ctx->ally) {
            if (low) total += w->allyLowW;
            total += w->allyW;
        }
        if (vci(vc(vc(t, 36), 7), 8) & 2) total += w->flyW;
        {
            Obj *o = datamgr();
            VEnt *e = &o->vt[18];
            char *p = (char *)o + e->delta;
            string_key_make(&k0.s, D_003D2F30);
            string_key_make(&k1, t->name);
            ok = ((Has2)e->fn)(p, &k0.s, &k1);
        }
        if (ok) {
            Obj *o = datamgr();
            VEnt *e = &o->vt[15];
            char *p = (char *)o + e->delta;
            string_key_make(&k2, D_003D2F30);
            string_key_make(&k3, t->name);
            string_key_make(&k4, D_003F7F58);
            if (((Has3)e->fn)(p, &k2, &k3, &k4) && weak(&k5, &k6, &k7, t->name)) total += w->weakW;
        }
        {
            Obj *o = (Obj *)vc(t, 42);
            VEnt *e = &o->vt[4];
            char *p = (char *)o + e->delta;
            if (((s32 (*)(void *, s32))e->fn)(p, EffectStunned_type())) total += w->immuneW;
        }
        if (vcf(vc(t, 41), 11) / vcf(vc(t, 41), 9) > 0.8f) total += w->healthyW;
        if (self->ranged && ctx->mark && ctx->cover && ctx->mark != ctx->cover) {
            total += w->markW;
            if (actor_get_flags(ctx->mark) & 0x100000) total += w->markW;
        }
    }
    if (D_003F736C - ent->used < 180.0f) total += w->recentW;
    if (self->special && ready(self, ctx->actor)) total += w->specialW;
    {
        f32 c = cost(self, level, ctx->actor->hero);
        s32 h = ctx->actor->hero;
        if ((D_006C2D60[h].energy - c) / D_006C2D60[h].max < 0.1f) total += w->tiredW;
    }
    return total >= 0.0f ? (s32)(total + 0.5f) : (s32)(total - 0.5f);
}
