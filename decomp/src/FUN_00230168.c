/* FUN_00230168 (SpellGrinders): construtor. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8E48, 4");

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

extern VE D_003BAC10[];
extern char D_003DE628[], D_003DE638[], D_003DE648[], D_003DE660[];
extern char *D_003F8E48;
extern struct { s32 t; } D_003F736C;
extern void Spell_construct(Self *, s32, Actor *, Def *, s32);
extern void *lib_memset(void *, s32, s32);
extern void handle_set(Handle *, void *);
#ifdef __mips__
extern void *LightEffect_construct(void *, V3 *, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, f32, f32, f32);
#else
extern void *LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
#endif
extern void *lump_get_entry(void *, char *, s32);
extern void debug_print(s32, char *, s32);
#ifdef __mips__
extern s32 FUN_00106a88(void *, void *, f32, s32);
#else
extern s32 FUN_00106a88(f32, void *, void *, s32);
#endif
extern void FUN_00231818(Self *);
extern s64 actor_get_flags(Actor *);
extern void FUN_00188fd0(Actor *, s64);
extern s32 FUN_001a43f8(void *, Actor *, f32);
extern void FUN_00173278(Emit *);

static inline void h_init(Handle *h) { h->p = 0; handle_set(h, 0); }

Self *SpellGrinders_construct(Self *self, s16 ang, s32 a2, s32 lvl, Actor *o, Def *def)
{
    V3 pa, pb;
    void *a;

    Spell_construct(self, lvl, o, def, 1);
    self->vt = D_003BAC10;
    v3_set(&self->dir, 0.0f, 0.0f, 0.0f);
    self->fxA = 0;
    self->fxB = 0;
    self->fxC = 0;
    self->model = 0;
    self->tex = 0;
    lib_memset(self->mtx, 0, 0x30);
    self->tStart = self->t0 + 5;
    self->snd = -1;
    v3_set(&self->tipA, 0.0f, 0.0f, 0.0f);
    v3_set(&self->tipB, 0.0f, 0.0f, 0.0f);
    h_init(&self->target);
    pa = *o_pos(o);
#ifdef __mips__
    LightEffect_construct(&self->lightA, &pa, 0.0f, 255.0f, 0.0f, 255.0f, 0.0f, 255.0f, 0.0f, 255.0f, 0, 0,
                 100.0f, 100.0f, 1.0f, 10000.0f);
#else
    LightEffect_construct(&self->lightA, &pa, 0, 0, 0.0f, 255.0f, 0.0f, 255.0f, 0.0f, 255.0f, 0.0f, 255.0f, 100.0f, 100.0f, 1.0f, 10000.0f);
#endif
    pb = *o_pos(o);
#ifdef __mips__
    LightEffect_construct(&self->lightB, &pb, 0.0f, 255.0f, 0.0f, 255.0f, 0.0f, 255.0f, 0.0f, 255.0f, 0, 0,
                 100.0f, 100.0f, 1.0f, 10000.0f);
#else
    LightEffect_construct(&self->lightB, &pb, 0, 0, 0.0f, 255.0f, 0.0f, 255.0f, 0.0f, 255.0f, 0.0f, 255.0f, 100.0f, 100.0f, 1.0f, 10000.0f);
#endif
    self->f40 = ang;
    self->f42 = ang;
    self->first = 1;
    self->f18 = 7;
    self->len = 300;
    self->fxA = 0;
    self->fxB = 0;
    self->hit = 0;
    self->oldHit = 0;
    self->t1 = D_003F736C.t + 300;
    self->model = lump_get_entry(*self->o->names, D_003DE628, 1);
    self->tex = lump_get_entry(*self->o->names, D_003DE638, 1);
    a = lump_get_entry(*self->o->names, D_003DE648, 1);
    if (a) {
        debug_print(0x40, D_003DE660, D_003F736C.t);
#ifdef __mips__
        FUN_00106a88(self->o->pool, a, 0.3f, 0x803);
#else
        FUN_00106a88(0.3f, self->o->pool, a, 0x803);
#endif
    }
    FUN_00231818(self);
    {
        Actor *w = self->o;

        FUN_00188fd0(w, actor_get_flags(w) | 0x20000000);
    }
    FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8E48, 1), self->o, 1.0f);
    self->count = 0;
    FUN_00173278(&self->lightA.e);
    FUN_00173278(&self->lightB.e);
    return self;
}
