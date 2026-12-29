/* FUN_002da858: onda de choque em anel a frente e ao lado do objeto; cresce 13 por
 * quadro entre os quadros 70 e 84 e acerta os herois dentro do raio (nomes sao hipoteses). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj {
    char *vt;
    s16 ang;
    char pad6[0x48A];
    s32 state;
} Obj;
typedef struct Player {
    char pad0[0x6C];
    Obj *obj;
    char pad70[0x48];
} Player;

extern char D_004D5838[];
extern char D_006CBE40[];
extern Player D_006C2D60[];
extern s32 D_003FBC44;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern u32 lib_fixunssfsi(f32);
extern void particle_add(char *, V3 *, char *, f32);
extern void FUN_002cbc88(Obj *, f32);
extern void FUN_0015ead0(s32, f32);
extern s32 FUN_002cb710(f32);
extern void FUN_00163408(f32, f32, Obj *, Obj *, s32, s32, s32, s32, s32);
extern void FUN_002da5e8(Obj *);

static inline V3 *vpos(Obj *o)
{
    VE *e = (VE *)(o->vt + 8);
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }

static inline f32 inv_sqrt(f32 x)
{
    union { f32 f; u32 u; } c;

    c.f = x;
    c.u = lib_fixunssfsi(1597358720.0f + (f32)c.u * -0.5f);
    return c.f;
}

void FUN_002da858(Obj *self)
{
    V3 origin, u, tmp, s, dir;
    V3 *pos;
    f32 r;
    s32 a;
    s32 i;
    s32 k = 0x32;
    s32 first = 0x46;

    if (self->state == k) {
        FUN_002cbc88(self, 240.0f);
    }
    if (self->state >= first) {
    if (self->state < 0x55) {
        if (self->state == first) {
            FUN_0015ead0(1, 15.0f);
        }
        r = (f32)(self->state - first) * 13.0f;
        pos = vpos(self);
        {
            f32 c = FUN_00142c98(self->ang);
            f32 sn = FUN_00142d50(self->ang);

            v3_set(&dir, c, sn, 0.0f);
        }
        v3_scale(&dir, &dir, inv_sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z));
        s = dir;
        v3_scale(&tmp, &s, 30.0f);
        v3_add(&u, pos, &tmp);
        {
            V3 side, side2, dir2;

            {
                f32 sn = FUN_00142d50(self->ang);
                f32 c = -FUN_00142c98(self->ang);

                v3_set(&dir2, sn, c, 0.0f);
            }
            v3_scale(&dir2, &dir2, inv_sqrt(dir2.x * dir2.x + dir2.y * dir2.y + dir2.z * dir2.z));
            side2 = dir2;
            v3_scale(&side, &side2, 28.0f);
            v3_set(&origin, u.x + side.x, u.y + side.y, u.z + side.z + 5.0f);
        }
        for (a = 0; a < 0xFFFE; a += 1000) {
            {
                f32 c = FUN_00142c98(a);
                f32 sn = FUN_00142d50(a);

                v3_set(&u, c, sn, 0.0f);
            }
            v3_scale(&s, &u, r);
            v3_add(&tmp, &origin, &s);
            u = tmp;
            particle_add(D_006CBE40, &u, D_004D5838, 0.0f);
        }
        if (FUN_002cb710(0.1f)) {
            for (i = 0; i < 2; i++) {
                Obj *o = D_006C2D60[i].obj;

                if (o) {
                    f32 dz, dist;
                    V3 *p;

                    v3_sub(&u, vpos(o), &origin);
                    dist = u.x * u.x + u.y * u.y;
                    p = vpos(o);
                    dz = p->z - origin.z - 10.0f;
                    if (dist <= r * r && dz <= 24.0f) {
                        FUN_00163408(600.0f, 600.0f, o, self, 0x10000000, 0, 0, 0, 0);
                    }
                }
            }
        }
    }
    }
    if (self->state >= D_003FBC44) {
        FUN_002da5e8(self);
    }
}
