/* FUN_00205cf8 (BatSwarm): algum morcego do enxame está encostado no alvo (raio do alvo, no mínimo 60)? Nomes são
 * hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Bat {
    V3 pos;                 /* 0x00 */
    char pC[0x14];
    s32 state;              /* 0x20 */
    s32 time;               /* 0x24 */
} Bat;

/* enxame criado pela magia SpellBatSwarm */
typedef struct BatSwarm {
    char p0[0x120];
    Handle target;          /* 0x120 */
    Bat *bat[51];           /* 0x124 */
    s32 n;                  /* 0x1F0 */
} BatSwarm;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 o_rad(void *o) { VE *e = VENT(o, 0x28); return ((PFF)e->f)((char *)o + e->d); }
static inline f32 o_tall(void *o) { VE *e = VENT(o, 0x38); return ((PFF)e->f)((char *)o + e->d); }

extern void *handle_target(Handle *);
extern f32 sqrtf(f32);

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

static inline f32 v3_dist(V3 *a, V3 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

s32 FUN_00205cf8(BatSwarm *self)
{
    Handle *h = &self->target;

    if (self->target.p) {
        V3 v;
        s32 i = 0;

        v = *o_pos(handle_target(h));
        v.z += o_tall(handle_target(h)) * 0.5f;
        for (; i < self->n; i++) {
            f32 d = v3_dist(&self->bat[i]->pos, &v);

            f32 r = 60.0f;

            r = fmax_s(r, o_rad(handle_target(h)));
            if (d < r)
                return 1;
        }
    }
    return 0;
}
