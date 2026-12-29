typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct Vec3__FUN_00142db0 { f32 x, y, z; };
typedef struct Vec3__FUN_00142db0 V3;
f32 FUN_00142db0(V3 *a0, V3 *a1, V3 *a2);

static inline void v3_clear(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

f32 FUN_00142e28(V3 *point, V3 *normal, V3 *origin, V3 *dir) {
    V3 v;
    V3 t;
    f32 d;
    f32 dist;
    f32 k;

    v3_clear(&v);
    d = v3_dot(normal, dir);
    dist = FUN_00142db0(origin, dir, point);
    if (d >= 0.0f || dist < 0.0f) {
        return -1.0f;
    }
    v3_scale(&t, dir, dist);
    v = t;
    k = -v3_dot(&v, normal);
    return (__builtin_fabsf(k) > 0.001f) ? dist * (dist / k) : dist * (dist / 0.001f);
}
