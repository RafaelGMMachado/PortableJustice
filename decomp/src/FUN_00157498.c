/* FUN_00157498: solta particulas ao longo de um objeto (por segmento, quantidade pela potencia acumulada),
 * com posicao e velocidade sorteadas. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern char D_003F7470[], D_003CBF58[];
extern char D_00573748[], D_005736F0[];

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern s32 FUN_00180d48(void *);
extern void FUN_00180f88(void *, void *, V3 *, s32, s32, V3 *, f32 *, void *, f32);
extern f32 FUN_00142c98(s16);
extern f32 FUN_00142d50(s32);
extern void particle_add(void *, V3 *, BYREF(V3), f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 rndf(void)
{
    return (f32) (s32) rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

void FUN_00157498(void *self, void *o, void *path, BYREF_PARAM(V3, pos), s16 ang, s32 alt, f32 len, f32 off)
{ BYREF_LOCAL(V3, pos)
    V3 base;
    V3 p;
    V3 vel;
    V3 d;
    f32 t;
    f32 acc;
    f32 s;
    s32 i;
    s32 n;

    if (o == 0)
        return;
    acc = 0.0f;
    FUN_00188fd0(self, actor_get_flags(self) | 0x200000);
    FUN_001a4640(lump_get_entry(D_003F7470, D_003CBF58, 1), &pos, 1.0f);
    n = FUN_00180d48(o);
    for (i = 0; i < n; i++) {
        base.x = 0.0f;
        base.y = 0.0f;
        base.z = 0.0f;
        FUN_00180f88(o, path, &pos, ang, i, &base, &t, 0, len);
        acc += t * t * t;
        while (acc > 0.0f) {
            s = t * 1e-05f * 35.35f;
            p.x = (rndf() - 0.5f) * s + base.x;
            p.y = (rndf() - 0.5f) * s + base.y;
            p.z = (rndf() - 0.5f) * s + base.z;
            acc -= 8.09e10f;
            vel.x = (rndf() - 0.5f) * 3.14f;
            vel.y = (rndf() - 0.5f) * 3.14f;
            vel.z = (rndf() - 0.5f) * 3.14f;
            if (off != 0.0f) {
                v3_set(&d, FUN_00142c98(ang) * off, FUN_00142d50(ang) * off, 0.0f);
                v3_add(&p, &p, &d);
            }
            if (alt)
                particle_add(D_00573748, &p, BYREF_ARG(vel), rndf() * 0.4f);
            else
                particle_add(D_005736F0, &p, BYREF_ARG(vel), rndf() * 0.4f);
        }
    }
}
