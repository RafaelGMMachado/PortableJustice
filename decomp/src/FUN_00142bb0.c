#include "../include/common.h"

typedef struct Quat {
    f32 x, y, z, w;
} Quat;

extern f32 sqrtf(f32);

/* Hypothesis: normalizes a 4-component vector (quaternion) in place. */
void FUN_00142bb0(Quat *q)
{
    f32 inv = 1.0f / sqrtf(q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z);
    q->w = q->w * inv;
    q->x = q->x * inv;
    q->y = q->y * inv;
    q->z = q->z * inv;
}
