/* FUN_002092b0 (SpellFlashBang): quadro da magia: solta o som, marca o arremesso, explode 6 quadros depois e, no fim da
 * animação, espalha 100 partículas em meia esfera e se destrói. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F8B50, 4");
asm(".extern D_003F8B54, 4");
#include "../include/common.h"
#include "../include/ee_abi.h"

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

typedef struct SpellFlashBang {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    f32 f14;
    s32 state;              /* 0x18 */
    char p1C[0x10];
    char *vt;               /* 0x2C */
    void *model;            /* 0x30: granada */
    void *anim;             /* 0x34 */
    s32 ev38;               /* 0x38: evento do arremesso */
    s32 ev3C;               /* 0x3C: evento do som */
    s32 t0;                 /* 0x40: quadro do arremesso */
} SpellFlashBang;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

extern char *D_003F8B50, *D_003F8B54;
extern struct { s32 t; } D_003F736C;
extern char D_003DBC18[];
extern char D_006C5048[], D_006C5150[], D_006C51A8[], D_006C5200[];

extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_00108860(Pool *, void *, s32, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern V3 FUN_00209958(SpellFlashBang *);
extern void FUN_002096a0(SpellFlashBang *);
extern void floor_sprite_add_rotated(BYREF(V3), s16, s32, s32, s32, f32);
extern void FUN_00155c80(BYREF(V3), f32, char *, char *, char *, s32);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline u32 irand(SpellFlashBang *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(SpellFlashBang *r) { return (s32)irand(r) * (1.0f / 65536.0f); }

/* Ponto sorteado dentro da esfera de raio 1. */
static inline void sphere(V3 *out, V3 *v, SpellFlashBang *r)
{
    v3_set(v, 0.0f, 0.0f, 0.0f);
    do {
        v->x = 2.0f * frand(r) - 1.0f;
        v->y = 2.0f * frand(r) - 1.0f;
        v->z = 2.0f * frand(r) - 1.0f;
    } while (1.0f < v->x * v->x + v->y * v->y + v->z * v->z);
    *out = *v;
}

void SpellFlashBang_v4(SpellFlashBang *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    V3 p;
    V3 dir;
    V3 v;
    V3 w;
    V3 d1;
    V3 d2;
    s32 i;

    lump_get_entry(self->o->names[0], self->o->f3DC ? D_003F8B54 : D_003F8B50, 1);
    if (self->ev3C && !FUN_00108860(&self->o->pool, self->anim, self->ev3C, 1)) {
        void *snd = lump_get_entry(self->o->names[0], D_003DBC18, 1);

        p = *o_pos(self->o);
        FUN_001a4640(snd, &p, 1.0f);
        self->ev3C = 0;
    }
    if (self->ev38 && !FUN_00108860(&self->o->pool, self->anim, self->ev38, 1)) {
        self->ev38 = 0;
        self->t0 = D_003F736C.t;
    }
    if (self->ev38 == 0) {
        if (D_003F736C.t == self->t0 + 6) {
            p = FUN_00209958(self);
            FUN_002096a0(self);
            floor_sprite_add_rotated(BYREF_ARG(p), irand(self), 0, 0, 0, 48.0f);
            FUN_00155c80(BYREF_ARG(p), 5.0f, D_006C5150, D_006C51A8, D_006C5200, 0);
        }
        if (self->o->pool.s[self->o->pool.n - 1].anim != self->anim) {
            p = FUN_00209958(self);
            for (i = 99; i >= 0; i--) {
                sphere(&dir, &v, self);
                dir.z = dir.z < 0.0f ? 0.01f : dir.z;
                d1 = dir;
                v3_mul(&w, &d1, 40.1f);
                v3_add3(&v, &p, &w);
                d2 = dir;
                v3_mul(&w, &d2, 6.0f);
                particle_add(D_006C5048, &v, &w, 0.0f);
            }
            {
                VE *e = (VE *)(self->vt + 0x10);

                ((void (*)(void *))e->f)((char *)self + e->d);
            }
        }
    }
}
