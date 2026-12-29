/* Volume esquerdo/direito de um som 3D: atenuacao pela distancia e pan pelo eixo direito do ouvinte. */
typedef float f32;

typedef struct {
    f32 x, y, z;
} V3;

extern V3 D_006BC8F0;
extern f32 D_006BC800[];
f32 sqrtf(f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 v3_dot(V3 *a, V3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void FUN_001a3d50(V3 *pos, f32 *left, f32 *right, f32 minDist, f32 maxDist)
{
    V3 p = *pos;
    V3 dir;
    V3 side;
    V3 tmp;
    f32 len, vol, pan;

    v3_set(&dir, 0.0f, 0.0f, 0.0f);
    v3_set(&side, 0.0f, 0.0f, 0.0f);
    v3_sub(&tmp, &p, &D_006BC8F0);
    dir = tmp;
    len = sqrtf(v3_dot(&dir, &dir));
    if (len > 360.0f) {
        vol = 1.0f - (len - minDist) * (1.0f / (maxDist - minDist));
        if (vol < 0.0f) vol = 0.0f;
    } else {
        vol = 1.0f;
    }
    v3_set(&side, D_006BC800[0], D_006BC800[3], D_006BC800[6]);
    pan = v3_dot(&dir, &side) * (1.0f / maxDist);
    if (pan < -1.0f) pan = -1.0f;
    if (pan > 1.0f) pan = 1.0f;
    *left = vol * (1.0f - pan);
    *right = vol * (pan + 1.0f);
}
