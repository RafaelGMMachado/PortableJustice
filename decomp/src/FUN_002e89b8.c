#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F9B9C, 4");
asm(".extern D_003FBCB0, 8");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj {
    char *vt;
    s16 ang;
    char pad6[0x48E];
    s32 f494;
    char pad498[0x24];
    s32 state;
    char pad4C0[0x24];
    s32 f4E4;
} Obj;
typedef struct Player {
    char pad0[0x6C];
    Obj *obj;
    char pad70[0x48];
} Player;

extern char D_004D5838[];
extern char D_006CC610[];
extern Player D_006C2D60[];
extern struct { f32 r; } D_003F9B9C;
extern s32 D_003FBCB0[2];
extern s32 D_003FBCB4;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern u32 lib_fixunssfsi(f32);
extern f32 lib_sqrtf(f32);
extern void particle_add(char *, V3 *, char *, f32);
extern void FUN_002cbc88(Obj *, f32);
extern void FUN_0015ead0(s32, f32);
extern void FUN_00163408(f32, f32, Obj *, Obj *, s32, s32, s32, s32, s32);
extern s32 FUN_002cb490(Obj *);
extern void FUN_002e77e0(Obj *);

static inline V3 *vpos(Obj *o)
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

static inline f32 fsqrt(f32 x)
{
    f32 r;

#ifdef __mips__
    __asm__ volatile("sqrt.s %0,%1" : "=f"(r) : "f"(x));
    if (r != r) {
        r = lib_sqrtf(x);
    }
#else
    r = lib_sqrtf(x);
#endif
    return r;
}

/* Onda de choque: anel de particulas que cresce; acerta os herois dentro do raio (nomes sao hipoteses). */
void FUN_002e89b8(Obj *self)
{
    V3 origin, u, tmp, dir, s;
    V3 *pos;
    s32 a;
    s32 i;

    if (self->state == 1) {
        D_003FBCB4 = 0;
        D_003FBCB0[0] = 0;
        D_003F9B9C.r = 0.0f;
    }
    if (self->state == 0x14) {
        FUN_002cbc88(self, 260.0f);
    }
    if (self->state == 0x28) {
        FUN_0015ead0(1, 15.0f);
    }
    if (self->state >= 0x28 && D_003F9B9C.r < 250.0f) {
        D_003F9B9C.r += 10.5f;
        pos = vpos(self);
        {
            f32 c = FUN_00142c98(self->ang);
            f32 sn = FUN_00142d50(self->ang);

            v3_set(&dir, c, sn, 0.0f);
        }
        v3_scale(&dir, &dir, inv_sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z));
        tmp = dir;
        v3_scale(&u, &tmp, 36.0f);
        v3_set(&origin, pos->x + u.x, pos->y + u.y, pos->z + u.z + 10.0f);
        for (a = 0; a < 0xFFFE; a += 1000) {
            {
                f32 c = FUN_00142c98(a);
                f32 sn = FUN_00142d50(a);

                v3_set(&u, c, sn, 0.0f);
            }
            v3_scale(&s, &u, D_003F9B9C.r);
            v3_add(&tmp, &origin, &s);
            u = tmp;
            particle_add(D_006CC610, &u, D_004D5838, 0.0f);
        }
        for (i = 0; i < 2; i++) {
            f32 dx, dy, dz, dist;
            V3 *p;

            p = vpos(D_006C2D60[i].obj);
            dx = origin.x - p->x;
            dy = origin.y - p->y;
            dist = fsqrt(dx * dx + dy * dy);
            p = vpos(D_006C2D60[i].obj);
            dz = p->z - origin.z - 10.0f;
            if (dist <= D_003F9B9C.r) {
                if (D_003FBCB0[i] == 0 && dz <= 24.0f) {
                    FUN_00163408(200.0f, 200.0f, D_006C2D60[i].obj, self, 0x10000000, 0, 0, 0, 0);
                    D_003FBCB0[i] = 1;
                }
            }
        }
    } else if (D_003F9B9C.r >= 250.0f && FUN_002cb490(self)) {
        FUN_002e77e0(self);
        self->f4E4 = 0;
        self->f494 = 0;
    }
}
