/* FUN_00315a78: marca dois pontos, abre um anel de particulas em volta deles e atinge os herois
 * que o anel alcanca (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Self {
    VEnt *vt;                   /* 0x000 */
    char pad4[0x4B4 - 4];
    s32 next;                   /* 0x4B4 */
    s32 step;                   /* 0x4B8 */
} Self;

struct Tab {
    char pad0[0x6C];
    void *obj;                  /* 0x6C */
    char pad70[0x48];
};

extern struct Tab D_006C2D60[];
extern V3 D_004D5838;
extern V3 D_006CE040;
extern V3 D_006CE050;
extern char D_006CE530[];
extern char D_006CE588[];
extern f32 D_003F9E44;          /* raio atual */
extern f32 D_003F9E48;          /* raio maximo */
extern f32 D_003F9E4C;          /* passo do raio */
extern s32 D_003FBEB8;
extern s32 D_003FBEBC;
extern s32 D_003FBEC0[2];

asm(".extern D_003F9E44, 4");
asm(".extern D_003F9E48, 4");
asm(".extern D_003F9E4C, 4");
asm(".extern D_003FBEB8, 4");
asm(".extern D_003FBEBC, 4");
asm(".extern D_003FBEC0, 8");

extern f32 sqrtf(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern short FUN_00142d70(f32, f32);
extern void FUN_00259670(Self *, s32, V3 *);
extern void FUN_0015ead0(s32, f32);
extern void particle_add(void *, V3 *, V3 *, f32);
extern f32 FUN_00188c88(Self *);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_00313a08(Self *);
extern s32 FUN_002cb4b0(Self *);
extern void FUN_002caaf0(Self *, s32);

static inline void *vptr(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }
static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { r->x = a->x + b->x; r->y = a->y + b->y; r->z = a->z + b->z; }

static inline f32 dist2d(const V3 *a, const V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;

    return sqrtf(dx * dx + dy * dy);
}

void FUN_00315a78(Self *self)
{
    if (!D_003FBEB8) {
        v3_zero(&D_006CE040);
        D_003FBEB8 = 1;
    }
    if (!D_003FBEBC) {
        v3_zero(&D_006CE050);
        D_003FBEBC = 1;
    }
    if (self->step == 60) {
        f32 y = -((V3 *)vptr(self, 1))->y;
        V3 *p = (V3 *)vptr(self, 1);
        s32 ang = FUN_00142d70(y, -p->x);
        VEnt *e = &self->vt[4];

        ((void (*)(void *, s32))e->fn)((char *)self + e->delta, ang);
        FUN_00259670(self, 0, &D_006CE040);
        FUN_00259670(self, 1, &D_006CE050);
        D_003F9E48 = 290.0f;
        D_003F9E4C = 8.5f;
        D_003F9E44 = 0.0f;
        D_003FBEC0[1] = 0;
        D_003FBEC0[0] = 0;
        FUN_0015ead0(0, 8.0f);
    }
    if (self->step >= 60) {
        if (D_003F9E44 < D_003F9E48) {
            V3 dir, a, b, ofs;
            f32 z;
            s32 ang, i, j;

            D_003F9E44 += D_003F9E4C;
            for (ang = 0; ang < 0xFFFE; ang += 1000) {
                v3_set(&dir, FUN_00142c98(ang), FUN_00142d50(ang), 0.0f);
z = dir.z;
                v3_mul(&ofs, &dir, D_003F9E44); v3_add(&a, &D_006CE040, &ofs); v3_mul(&ofs, &dir, D_003F9E44); v3_add(&b, &D_006CE050, &ofs);
                if (dist2d(&a, &D_004D5838) <= 175.0f) {
                    particle_add(D_006CE530, &a, &D_004D5838, z);
                    for (j = 9; j >= 0; j--) {
                        a.z += FUN_00188c88(self) * 24.0f;
                        particle_add(D_006CE588, &a, &D_004D5838, 0.0f);
                    }
                }
                if (dist2d(&b, &D_004D5838) <= 175.0f) {
                    particle_add(D_006CE530, &b, &D_004D5838, 0.0f);
                    for (j = 9; j >= 0; j--) {
                        b.z += FUN_00188c88(self) * 24.0f;
                        particle_add(D_006CE588, &b, &D_004D5838, 0.0f);
                    }
                }
            }
            for (i = 0; i < 2; i++) {
                f32 d0 = dist2d(&D_006CE040, (V3 *)vptr(D_006C2D60[i].obj, 1));
                f32 d1 = dist2d(&D_006CE050, (V3 *)vptr(D_006C2D60[i].obj, 1));
                f32 z0 = ((V3 *)vptr(D_006C2D60[i].obj, 1))->z - D_006CE040.z - 10.0f;
                f32 z1 = ((V3 *)vptr(D_006C2D60[i].obj, 1))->z - D_006CE040.z - 10.0f;

                if ((d0 <= D_003F9E44 || d1 <= D_003F9E44) && !D_003FBEC0[i]
                    && (z0 <= 24.0f || z1 <= 24.0f)) {
                    FUN_00163408(75.0f, 75.0f, D_006C2D60[i].obj, self, 0x10000000, 0, 0, 0, 0);
                    D_003FBEC0[i] = 1;
                }
            }
        } else {
            D_003F9E44 = 0.0f;
            self->next = -1;
            FUN_00313a08(self);
        }
        if (FUN_002cb4b0(self))
            FUN_002caaf0(self, -1);
    }
}
