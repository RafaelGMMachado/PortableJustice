/* FUN_0021ec60 (MagicFire): a cada 12 quadros, fere quem está no cubo em volta do fogo. Nomes são
 * hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE {
    s16 d;
    s16 pad;
    void *f;
} VE;

typedef struct Handle {
    void *p;
} Handle;

/* Luz pontual, registrada numa lista por FUN_00173128. */
typedef struct Light {
    void *next;         /* 0x00 */
    void *prev;         /* 0x04 */
    u8 f8;
    u8 f9;
    s16 r0, g0, b0, a0; /* 0x0A */
    s16 r1, g1, b1, a1; /* 0x12 */
    s16 pad1A;
    f32 range0, inv0;   /* 0x1C */
    f32 range1, inv1;   /* 0x24 */
    f32 f2C;
    V3 pos;             /* 0x30 */
} Light;

/* MagicFire: fogo mágico no chão. */
typedef struct Self {
    VE *vt;             /* 0x00 */
    char p4[0x54];
    V3 pos;             /* 0x58 */
    f32 radius0;        /* 0x64 */
    f32 radius;         /* 0x68 */
    f32 damage;         /* 0x6C */
    s32 total;          /* 0x70 */
    s32 tick;           /* 0x74 */
    s32 f78;            /* 0x78 */
    Light light;        /* 0x7C */
    Handle owner;       /* 0xB8 */
} Self;

extern s32 D_003F736C;
extern void FUN_00182890(V3 *, V3 *, void **, s32);
extern s64 actor_get_flags(void *);
extern void *handle_target(Handle *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern s32 effect_on_fire_add(void *, s32, void *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_fill(V3 *v, f32 k)
{
    v->z = v->y = v->x = k;
}

void magic_fire_hurt(Self *self)
{
    if (D_003F736C % 12 == 0) {
        V3 lo;
        V3 hi;
        V3 one;
        V3 ext;
        V3 one2;
        void *list[64];
        s32 i;

        v3_fill(&one, 1.0f);
        v3_scale(&hi, &one, self->radius);
        v3_sub(&lo, &self->pos, &hi);
        v3_fill(&one2, 1.0f);
        v3_scale(&ext, &one2, self->radius);
        v3_add(&hi, &self->pos, &ext);
        FUN_00182890(&lo, &hi, list, 64);
        for (i = 0; list[i]; i++) {
            if (list[i] != self && !(actor_get_flags(list[i]) & 0x200)
                && (actor_get_flags(list[i]) & ((s64)0x8000 << 21))) {
                FUN_00163408(self->damage, self->damage, list[i], handle_target(&self->owner), 0x806020, 0, 0, 0, 0);
                effect_on_fire_add(list[i], 60, handle_target(&self->owner));
            }
        }
    }
}
