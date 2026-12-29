#include "../include/common.h"

typedef struct Quat {
    f32 x, y, z, w;
} Quat;

extern f32 sqrtf(f32);

/* No EE, dividir por zero dá o maior float; no PC, infinito. */
#ifdef __mips__
#define INVERSE(x) (1.0f / (x))
#else
static inline f32 INVERSE(f32 x) { return x != 0.0f ? 1.0f / x : 3.4028235e38f; }
#endif

/* Hypothesis: normalizes a 4-component vector (quaternion) in place. */
void FUN_00142bb0(Quat *q)
{
    f32 inv = INVERSE(sqrtf(q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z));
    q->w = q->w * inv;
    q->x = q->x * inv;
    q->y = q->y * inv;
    q->z = q->z * inv;
}
