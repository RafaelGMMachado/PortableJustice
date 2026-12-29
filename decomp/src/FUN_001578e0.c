/* FUN_001578e0: rajada de particulas saindo de vertices sorteados de um modelo (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

extern u32 D_003F7278;
extern s32 D_003F736C;
extern char D_005737F8[];
extern char D_005738A8[];
extern V3 D_004D5838;

extern s32 FUN_00162bf8(V3 *);
extern s32 FUN_00180d48(void *);
#ifdef __mips__
extern void FUN_00180e30(void *, s32);
#else
extern void FUN_00180e30(void *, long long);
#endif
extern s32 FUN_00180e10(void *, s32);
extern void FUN_00180f88(void *, void *, V3 *, s32, s32, V3 *, f32 *, s32, f32);
extern void FUN_00142640(V3 *, f32 *, V3 *);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.0000152587890625f;
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void randdir(V3 *out)
{
    do {
        out->x = 2.0f * frand() - 1.0f;
        out->y = 2.0f * frand() - 1.0f;
        out->z = 2.0f * frand() - 1.0f;
    } while (out->x * out->x + out->y * out->y + out->z * out->z > 1.0f);
}

static inline void randvec(V3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    randdir(out);
}

static inline void v3dec(V3 *r, V3 *a) { r->x -= a->x; r->y -= a->y; r->z -= a->z; }
static inline void v3scale(V3 *out, V3 *a, f32 k) { v3set(out, a->x * k, a->y * k, a->z * k); }
static inline void v3acc(V3 *r, V3 *a)
{
    r->x += a->x;
    r->y += a->y;
    r->z += a->z;
}

#ifdef __mips__
void FUN_001578e0(void *obj, void *ctx, V3 pos, s16 kind, f32 *mat, s32 mask, f32 size)
#else
void FUN_001578e0(void *obj, void *ctx, BYREF_PARAM(V3, pos), s16 kind, f32 *mat, s32 mask, f32 size)
#endif
#ifdef __mips__
{
#else
{ BYREF_LOCAL(V3, pos)
#endif
    V3 p;
    V3 vel;
    V3 dir;
    V3 a;
    V3 b;
    f32 extra;
    s32 n;
    s32 k;
    s32 idx;
    s32 t;
    s32 found;
    s32 i;

    if (!FUN_00162bf8(&pos) || !obj)
        return;
    n = FUN_00180d48(obj);
    if (!n)
        return;
    FUN_00180e30(obj, mask);
    for (k = 9; k >= 0; k--) {
        t = 0;
        found = 0;
        idx = (s32)rnd() % n;
        while (t < 5) {
            if (FUN_00180e10(obj, idx)) {
                found = 1;
                break;
            }
            idx = (s32)rnd() % n;
            t++;
        }
        if (found) {
            v3set(&p, 0.0f, 0.0f, 0.0f);
            FUN_00180f88(obj, ctx, &pos, kind, idx, &p, &extra, 0, size);
            if (mat) {
                v3dec(&p, &pos);
                FUN_00142640(&p, mat, &p);
            }
            for (i = 1; i >= 0; i--) {
                randvec(&a);
                dir = a;
                v3scale(&vel, &dir, 3.0f);
                v3acc(&p, &vel);
                particle_add(D_005737F8, &p, &D_004D5838, 0.0f);
                if (!(D_003F736C & 3)) {
                    randvec(&b);
                    dir = b;
                    v3scale(&vel, &dir, -3.0f);
                    particle_add(D_005738A8, &p, &vel, 0.0f);
                }
            }
        }
    }
}
