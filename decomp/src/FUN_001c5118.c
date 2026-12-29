/* FUN_001c5118: limita o deslocamento do personagem pelos planos de colisao; devolve 1 quando o deslocamento
   foi projetado num plano. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 index; V3 *(*fn)(void *); } VEnt;
typedef struct { VEnt *vt; } Obj;

extern V3 D_00575180[4];
extern V3 D_005751B0[4];
extern s32 FUN_001c5090(V3 *, f32);
extern f32 FUN_00142db0(V3 *, V3 *, V3 *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

s32 FUN_001c5118(Obj *self, V3 *move, u32 *mask)
{
    V3 d;
    V3 p;
    V3 q;
    V3 t;
    s32 hit = 0;
    s32 i;

    { v3_set(&d, 0.0f, 0.0f, 0.0f); v3_scale(&p, move, 1.0f / 60.0f); *mask = 0; d = p; }
    {
        V3 *o = self->vt[1].fn((char *)self + self->vt[1].delta);
        q.x = 0.0f; q.y = 0.0f; q.z = 72.0f;
        v3_add(&p, o, &q);
    }
    if (FUN_001c5090(&p, 60.0f)) {
        for (i = 0; i < 4; i++) {
            V3 *n = &D_00575180[i];
            if (FUN_00142db0(&D_005751B0[i], n, &p) < 0.0f) {
                f32 k;
                *mask |= 1 << i;
                k = v3_dot(&d, n);
                if (k < 0.0f) {
                    if (hit) {
                        v3_scale(&d, &d, 0.0f);
                        break;
                    }
                    {
                        hit = 1;
                        v3_scale(&t, n, k);
                        v3_sub(&q, &d, &t);
                        d = q;
                    }
                }
            }
        }
        if (hit) {
            v3_scale(&q, &d, 60.0f);
            *move = q;
            return 1;
        }
    }
    return 0;
}
