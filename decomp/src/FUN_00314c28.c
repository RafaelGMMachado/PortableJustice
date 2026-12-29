#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Self {
    char *vt;
    s16 ang;
} Self;

extern char D_004D5838[];
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern u32 lib_fixunssfsi(f32);          /* float -> u32 */
extern f32 FUN_00188c88(Self *);
extern void particle_add(char *, V3 *, char *, f32);

static inline V3 *vpos(Self *o)
{
    VE *e = (VE *)(o->vt + 8);
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_scale(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }

static inline f32 inv_sqrt(f32 x)
{
    union { f32 f; u32 u; } c;

    c.f = x;
    c.u = lib_fixunssfsi(1597358720.0f + (f32)c.u * -0.5f);
    return c.f;
}

/* Jato em leque: particulas num circulo de raio crescente a frente do dono (nomes sao hipoteses). */
void FUN_00314c28(Self *self, char *fx, f32 *radius, char *fx2, s32 tall,
                  f32 limit, f32 step, f32 height)
{
    V3 origin, u, tmp, dir, s;
    V3 *pos;
    s32 a;

    if (*radius <= limit) {
        *radius += step;
        pos = vpos(self);
        {
            f32 c = FUN_00142c98(self->ang);
            f32 sn = FUN_00142d50(self->ang);

            v3_set(&dir, c, sn, 0.0f);
        }
        v3_scale(&dir, &dir, inv_sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z));
        tmp = dir;
        v3_scale(&u, &tmp, 70.0f);
        v3_set(&origin, pos->x + u.x, pos->y + u.y, pos->z + u.z + 10.0f);
        for (a = 0; a < 0xFFFE; a += 1000) {
            {
                f32 c = FUN_00142c98(a);
                f32 sn = FUN_00142d50(a);

                v3_set(&u, c, sn, 0.0f);
            }
            v3_scale(&s, &u, *radius);
            v3_add(&tmp, &origin, &s);
            u = tmp;
            particle_add(fx, &u, D_004D5838, 0.0f);
            if (tall) {
                s32 n;

                for (n = 0; n < 10; n++) {
                    V3 *p;

                    tmp = u;
                    p = &tmp;
                    tmp.z += FUN_00188c88(self) * height;
                    particle_add(fx2, p, D_004D5838, 0.0f);
                }
            }
        }
    }
}
