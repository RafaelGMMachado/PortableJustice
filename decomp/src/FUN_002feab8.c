#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7604, 4");
asm(".extern D_003F9CD4, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj {
    VE *vt;
    s16 ang;
    char p6[0x52];
    s8 f58;
    s8 f59;
    char p5A[0x92];
    s32 fEC;
    s32 fF0;
    s32 fF4;
    char pF8[0x168];
    s32 f260;
} Obj;

static inline s32 ne(s32 a, s32 b) { return a != b; }

typedef struct Handle { void *p; } Handle;

extern char D_003E9718[];
extern const s32 D_003E9790[];
extern char D_003E96E8[];
extern s32 D_003F7604;
extern struct { char *p; } D_003F9CD4;
extern void FUN_00184458(char *, Obj **, s32);
extern void list_free_all(Handle *);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a43f8(void *, Obj *, f32);
extern void FUN_00300fc8(Obj *);
extern f32 sqrtf(f32);

extern u32 D_003F7278;
extern s32 D_003F7EA8;
extern char D_006CCC78[];
extern char D_006CCD28[];
extern V3 D_004D5838;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00188c88(Obj *);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline V3 *vpos(Obj *o)
{
    VE *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 valtura(Obj *o)
{
    VE *e = &o->vt[7];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 vraio(Obj *o)
{
    VE *e = &o->vt[5];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_mul(V3 *r, const V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

void FUN_002feab8(Obj *self)
{
    union { V3 p; Handle h; } u;
    Obj *list[2];
    V3 d;
    V3 v, t, r, side;

    D_003F7EA8 = 0;
    if (self->fEC == -1) {
        Obj *o;
        s32 ok;

        u.h.p = 0;
        ok = 0;
        FUN_00184458(D_003E9718, list, 2);
        o = list[0];
        {
            V3 *a = vpos(o);
            V3 *b = vpos(self);

            v3_sub(&d, a, b);
        }
        if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) < 36.0f || ++self->fF4 > 120) goto yes; if (o->f58 == 3) goto no; if (o->f58 == 2) goto no; yes: ok = 1; no:;
        if (ok) {
            o->f260 = (s32)((f32)D_003E9790[D_003F7604 - 1] * 2.5f) * 60;
            o->f59 = 5;
            FUN_001a43f8(lump_get_entry(D_003E96E8, D_003F9CD4.p, 1), o, 1.0f);
            self->fEC = 60;
            self->fF0 = 0;
        }
        list_free_all(&u.h);
    } else if (self->fF0 == 0) {
        if (--self->fEC == 0)
            FUN_00300fc8(self);
    }
    {
        V3 *pr;
        s32 i, j;

        u.p = *vpos(self);
        u.p.z += valtura(self) * 0.5f;
        for (i = 0x1D; i >= 0; i--) {
            f32 speed = FUN_00188c88(self) * 10.0f + 10.0f;

            pr = &r;
            randdir(&r);
            v3_scale(pr, invsqrt(r.x * r.x + r.y * r.y + r.z * r.z));
            t = *pr;
            v3_mul(&v, &t, speed);
            v3_sub(&t, &u.p, &v);
            particle_add(D_006CCD28, &t, &v, 0.0f);
        }
    {
        f32 h = valtura(self) * 0.925f;
        f32 w = vraio(self) * 0.525f;

        u.p = *vpos(self);
        {
            f32 sn = FUN_00142d50(self->ang);
            f32 c = FUN_00142c98(self->ang);

            v3_set(&v, sn, -c, 0.0f);
        }
        side = v;
        v3_mul(&t, &side, -6.892f);
        v3_add(&u.p, &u.p, &t);
        for (j = 0xB; j >= 0; j--) {
            f32 a = FUN_00188c88(self) * h;
            f32 b = (2.0f * FUN_00188c88(self) + -1.0f) * w;

            v3_mul(&r, &v, b);
            v3_add(&t, &u.p, &r);
            t.z += a;
            particle_add(D_006CCC78, &t, &D_004D5838, 0.0f);
        }
    }
    }
    D_003F7EA8 = 1;
}
