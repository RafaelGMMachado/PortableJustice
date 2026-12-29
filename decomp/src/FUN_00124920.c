/* FUN_00124920: explosao em anel achatado (150 particulas em dois emissores), com variantes
 * para os tipos 1 e 3. Irma de FUN_00124be0. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

extern struct { u32 seed; } D_003F7278;
extern char D_004D47B8[];
extern char D_004D4810[];
extern char D_004D4868[];
extern char D_004D48C0[];

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern s32 FUN_00296300(void);
extern void *FUN_0017b380(s32);
extern void dirty_ParticleEffect_construct(void *, V3 *, s32);

static inline s32 irand(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

void FUN_00124920(V3 *pos, s32 type)
{
    V3 p;
    V3 vel;
    V3 d;
    char *first;
    char *second;
    f32 size = 13.0f;
    f32 sx = -1.0f;
    f32 sy;
    f32 sz;
    s32 i;

    if (irand() & 1)
        sx = 1.0f;
    sy = -1.0f;
    if (irand() & 1)
        sy = 1.0f;
    sz = -1.0f;
    if (irand() & 1)
        sz = 1.0f;

    if (type == 1) {
        char *t = D_004D48C0;

        first = D_004D4868;
        second = t;
        FUN_00296300();
        dirty_ParticleEffect_construct(FUN_0017b380(0x68), pos, 3);
    } else if (type == 3) {
        char *t = D_004D4810;
        char *u = D_004D47B8;

        first = u;
        second = t;
        FUN_00296300();
        dirty_ParticleEffect_construct(FUN_0017b380(0x68), pos, 2);
    } else {
        return;
    }

    for (i = 0; i < 150; i++) {
        s32 ang = irand() % 131068 - 65534;
        f32 sn = FUN_00142c98(ang) * size;
        f32 cs = FUN_00142d50(ang) * size;

        p = *pos;
        p.x += sn * sx;
        p.y += cs * sy;
        p.z += cs * sz * 0.5f;
        v3_sub(&d, &p, pos);
        v3_mul(&vel, &d, 3.0f);
        particle_add(first, &p, &vel, 0.0f);
        particle_add(second, &p, &vel, 0.0f);
    }
}
