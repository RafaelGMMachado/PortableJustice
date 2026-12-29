#include "../include/common.h"

typedef struct { f32 x, y; } V2;
typedef struct { f32 x, y, r; } Circle;
extern f32 sqrtf(f32);

/* Sobreposição de dois círculos; em out vai o deslocamento que os separa. */
s32 FUN_00144a68(Circle *a, Circle *b, V2 *out)
{
    V2 d;
    f32 r, d2;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    r = a->r + b->r;
    d2 = d.x * d.x + d.y * d.y;
    if (r * r <= d2 + 0.001f)
        return 0;
    if (out) {
        V2 t;
        if (d2 > 0.00001f) {
            f32 len = sqrtf(d2);
            f32 k = (a->r + b->r - len) / len;
            t.x = d.x * k;
            t.y = d.y * k;
        } else {
            t.x = r;
            t.y = 0.0f;
        }
        *out = t;
    }
    return 1;
}
