/* FUN_00108e08: impulso de colisao num corpo rigido, no ponto dado. Nomes sao hipoteses. */
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Body {
    f32 invMass;        /* 0x00 */
    V3 invInertia;      /* 0x04 */
    V3 pos;             /* 0x10 */
    char p1C[0x10];     /* 0x1C */
    V3 lin;             /* 0x2C */
    V3 ang;             /* 0x38 */
    char m44[0x24];     /* 0x44 */
    char inv[0x24];     /* 0x68 */
    V3 omega;           /* 0x8C */
} Body;

extern void FUN_00108cd8(Body *, V3 *, V3 *);
extern void FUN_001423f8(V3 *, char *, V3 *);
extern void FUN_00108bc0(Body *, V3 *);

static inline void v3_clear(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) {
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}
static inline void v3_addto(V3 *a, V3 *b) { a->x += b->x; a->y += b->y; a->z += b->z; }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline void v3_cross(V3 *o, V3 *a, V3 *b) {
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

void FUN_00108e08(Body *self, BYREF_PARAM(V3, point), BYREF_PARAM(V3, normal), f32 e) { BYREF_LOCAL(V3, point) BYREF_LOCAL(V3, normal)
    V3 r;
    V3 t;
    V3 a;
    V3 b;
    V3 c;
    f32 vn;
    f32 k;
    f32 d;

    v3_clear(&r);
    v3_clear(&t);
    FUN_00108cd8(self, &point, &t);
    vn = v3_dot(&t, &normal);
    k = vn * e;
    e = k;
    d = e - vn;
    if (!(d <= 0.0f)) {
        v3_sub(&r, &point, &self->pos);
        k = self->invMass;
        v3_clear(&c);
        v3_clear(&t);
        v3_clear(&a);
        v3_clear(&b);
        v3_cross(&c, &r, &normal);
        t = c;
        FUN_001423f8(&a, self->inv, &t);
        v3_cross(&c, &a, &r);
        b = c;
        k += v3_dot(&b, &normal);
        k = d / k;
        v3_mul(&t, &normal, k);
        v3_addto(&self->lin, &t);
        v3_clear(&a);
        v3_cross(&b, &r, &t);
        a = b;
        v3_addto(&self->ang, &a);
        FUN_00108bc0(self, &self->omega);
    }
}
