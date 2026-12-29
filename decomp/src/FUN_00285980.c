#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

extern char D_006C8970[];
extern char D_006C89C8[];

extern s32 lib_fixunssfsi(f32 v); /* float para inteiro sem sinal (libgcc) */
extern f32 FUN_00142c98(s32 angle); /* seno */
extern f32 FUN_00142d50(s32 angle); /* cosseno */
extern s16 FUN_00142d70(f32 x, f32 y);
extern void particle_add(char *who, V3 *pos, V3 *vel, f32 age);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, const V3 *a, f32 k)
{
    r->x = a->x * k;
    r->y = a->y * k;
    r->z = a->z * k;
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

/* Inversa da raiz quadrada aproximada (constante mágica), sem iteração de Newton. */
static inline f32 rsqrt_approx(f32 v)
{
    union {
        f32 f;
        u32 i;
    } u;

    s32 k;

    u.f = v;
    k = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    u.i = k;
    return u.f;
}

/* Leque de partículas em volta da direção dada. Nomes são hipóteses. */
void SonicAttackEffect_v3(void *self, V3 *pos, V3 *dir)
{
    V3 n = *dir;
    V3 off;
    V3 p;
    V3 vel;
    V3 half;
    V3 *pn;
    s32 angle;
    s32 a;
    s32 i;
    f32 cs;
    f32 sn;
    f32 age;

    pn = &n;
    v3_scale(pn, pn, rsqrt_approx(n.x * n.x + n.y * n.y + n.z * n.z));
    off = *pn;
    angle = FUN_00142d70(dir->x, dir->y);
    for (a = angle - 0x1FFF, i = 0; a < angle + 0x1FFF; a += 0x1F4) {
        i++;
        cs = FUN_00142d50(a);
        sn = FUN_00142c98(a);
        v3_set(&off, cs, sn, 0.0f);
        v3_add(&p, pos, &off);
        age = off.z;
        v3_set(&vel, cs * 40.0f, sn * 40.0f, age);
        particle_add(D_006C8970, &p, &vel, age);
        if (i & 1) {
            v3_scale(&half, &vel, 0.5f);
            v3_sub(&p, &p, &half);
            particle_add(D_006C89C8, &p, &vel, age);
        }
    }
}
