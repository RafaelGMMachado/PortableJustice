/* FUN_00231938 (SpellGrinders): anda na direcao do dono, devagar quando ha alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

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

extern char D_003F8970[];
extern struct { s32 n; } D_003FABF4;
extern void *handle_target(Handle *);
extern s64 actor_get_flags(void *);
extern s32 FUN_001c5118(Actor *, V3 *, s32 *);
extern s32 FUN_00186828(Actor *, V3 *, void *, s32, void *, s32);

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

s32 FUN_00231938(Self *self)
{
    V3 move, t, d;
    s32 x;
    f32 k = fmin_s(2.0f, stat(self, D_003F8970)) * 1.5f;

    d = self->dir;
    v3_mul(&t, &d, k);
    v3_mul(&move, &t, 60.0f);
    if (self->hit) {
        Handle *h = &self->target;
        f32 s = 0.1f;

        if (!(actor_get_flags(handle_target(h)) & 0x800000) && vi(handle_target(h), 0x48) == 2)
            s = 0.0f;
        v3_scale(&move, s);
    }
    if (D_003FABF4.n >= 2) {
        x = 0;
        FUN_001c5118(self->o, &move, &x);
    }
    FUN_00186828(self->o, &move, 0, 0, 0, 0);
    return 1;
}
