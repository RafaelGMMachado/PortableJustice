/* SpellPinball: joga o dono numa direcao horizontal sorteada (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Pinball {
    char pad0[0x10];
    void *owner;            /* 0x10 */
    char pad14[0x94 - 0x14];
    void *sound;            /* 0x94 */
} Pinball;

extern u32 D_003F7278;
extern s32 D_003FABF4;
extern void FUN_001c5118(void *, V3 *, s32 *);
extern void FUN_00186828(void *, V3 *, void *, s32, s32, s32);
extern s32 FUN_001a43f8(void *, void *, f32);

static inline void vset(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void vmul(V3 *r, V3 *a, f32 k) { vset(r, a->x * k, a->y * k, a->z * k); }
static inline void vadd(V3 *r, V3 *a, V3 *b) { vset(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void vsub(V3 *r, V3 *a, V3 *b) { vset(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void vscale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void vinc(V3 *v, V3 *b) { v->x += b->x; v->y += b->y; v->z += b->z; }
static inline void vdec(V3 *v, V3 *b) { v->x -= b->x; v->y -= b->y; v->z -= b->z; }
static inline f32 vdot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

extern s32 lib_fixunssfsi(f32);
/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 rsqrtf(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline u32 irand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline f32 frand(void) { return (f32)(s32)irand() * 0.000015258789f; }
static inline void vrand(V3 *v)
{
    v->x = 2.0f * frand() - 1.0f;
    v->y = 2.0f * frand() - 1.0f;
    v->z = 2.0f * frand() - 1.0f;
}

void FUN_002282e8(Pinball *self)
{
    V3 dir;
    V3 tmp;
    V3 vel;
    V3 *p = &tmp;
    V3 *q;

    vrand(&tmp);
    vscale(p, rsqrtf(vdot(&tmp, &tmp)));
    dir = *p;
    dir.z = 0.0f;
    q = &dir;
    vscale(q, rsqrtf(vdot(&dir, &dir)));
    tmp = *q;
    vmul(&vel, &dir, 96.0f);
    vmul(&tmp, &vel, 60.0f);
    dir = tmp;
    if (D_003FABF4 >= 2) {
        s32 hit[1];

        hit[0] = 0;
        FUN_001c5118(self->owner, &dir, hit);
    }
    FUN_00186828(self->owner, &dir, 0, 1, 0, 0);
    FUN_001a43f8(self->sound, self->owner, 1.0f);
}
