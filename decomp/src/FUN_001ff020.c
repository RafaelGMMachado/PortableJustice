/* FUN_001ff020: SpellFlyingStrike, move o dono pela velocidade do voo e soma a distancia andada. Devolve 1 se
   nao bateu em nada. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct FlyingStrike {
    char p0[0x10];
    void *o10;          /* 0x10 */
    char p14[0x3C - 0x14];
    V3 vel;             /* 0x3C */
    f32 f48;            /* 0x48 */
    char p4C[0x58 - 0x4C];
    f32 dist;           /* 0x58 */
    char p5C[0x7C - 0x5C];
    V3 last;            /* 0x7C */
    f32 step;           /* 0x88 */
} FlyingStrike;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline void *o_150(void *o) { VE *e = VENT(o, 0x150); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 m_68(void *o) { VE *e = VENT(o, 0x68); return ((PFF)e->f)((char *)o + e->d); }

extern s32 D_003FABF4; /* numero de jogadores (hipotese) */

extern void FUN_001c5118(void *, V3 *, s32 *);
extern s32 FUN_00186828(void *, V3 *, void *, s32, void *, s32);
extern float sqrtf(float);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

s32 FUN_001ff020(FlyingStrike *self)
{
    /* temporarios do C++: os nomes sao o deslocamento na pilha */
    V3 t00;
    V3 t10;
    V3 t20;
    s32 hit;
    f32 len;

    self->last = *o_pos(self->o10);
    v3_mul(&t00, &self->vel, self->f48);
    v3_mul(&t00, &t00, 60.0f);
    {
        f32 dt = m_68(o_150(self->o10));

        t20 = t00;
        v3_mul(&t10, &t20, dt);
    }
    if (D_003FABF4 >= 2) {
        s32 mask = 0;

        FUN_001c5118(self->o10, &t10, &mask);
    }
    hit = FUN_00186828(self->o10, &t10, 0, 0, 0, 0);
    v3_sub(&t20, o_pos(self->o10), &self->last);
    len = v3_len(&t20);
    self->step = len;
    self->dist += len;
    return (hit & 3) == 0;
}
