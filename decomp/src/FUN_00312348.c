#include "../include/function_names.h"
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef int s64 __attribute__((mode(DI)));
typedef unsigned int u64 __attribute__((mode(DI)));
typedef float f32;

typedef struct { f32 x, y, z; } V3;

typedef struct VE {
    s16 d;
    s16 pad;
    void (*fn)();
} VE;

typedef struct Obj {
    char *vt;
    char pad4[0x1C];
    char h20[0xC];  /* 0x20 */
    s32 time;       /* 0x2C */
    char pad30[0x28];
    s32 h58;        /* 0x58 */
    s32 h5C;        /* 0x5C */
    char pad60[0x438];
    s32 h498;       /* 0x498 */
    char pad49C[0x2E8];
    s32 tipo;       /* 0x784 */
} Obj;

typedef struct No {
    struct No *prox;
    s32 h4;
    s32 h8;
    Obj *obj;      /* 0xC */
} No;

typedef struct Self {
    s64 estado;     /* 0x0 */
    s32 h8;         /* 0x8 */
    s32 hC;
    s32 h10;        /* 0x10 */
    s32 h14;        /* 0x14 */
    char pad18[0x18];
    s32 dono;       /* 0x30 */
    s32 alvo;       /* 0x34 */
    char pad38[0x98];
    No *lista;      /* 0xD0 */
} Self;

extern Obj *handle_target(s32 *);
extern void FUN_00259790(Obj *, s32, V3 *, V3 *);
extern s32 lib_fixunssfsi(f32);
asm(".extern D_003F9DF0, 4");
asm(".extern D_003F9E04, 4");
asm(".extern D_003F9E18, 4");
extern volatile s32 D_003F9DF0;
extern f32 D_003F9E04;
extern f32 D_003F9E18;
extern s32 D_003F7368;
extern void FUN_001bc918(s32, V3 *, V3 *, f32, Obj *, Obj **, s32, s32, s32, s32, s32);
extern void FUN_00174bc8(No **, void *, Obj *);
extern void FUN_00174ae0(No *);
extern u64 actor_get_flags(Obj *);
extern s32 EffectIceCube_type(void);
extern void FUN_00311d40(Self *);
#ifdef __mips__
extern void FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif

#define VT(o, off) ((VE *)((o)->vt + (off)))

static inline void zera(V3 *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline V3 vneg(V3 *v) {
    V3 r;
    r.x = -v->x;
    r.y = -v->y;
    r.z = -v->z;
    return r;
}

static inline void vscale(V3 *v, f32 k) {
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline f32 rsqrtf_(f32 d) {
    union { f32 f; u32 u; s32 s; } c, o;
    c.f = d;
    o.s = lib_fixunssfsi((f32)c.u * -0.5f + 1.5973587e9f);
    return o.f;
}

static inline V3 normaliza(V3 *v) {
    f32 k = rsqrtf_(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= k; v->y *= k; v->z *= k;
    return *v;
}

void FUN_00312348(Self *self) {
    V3 a;
    V3 b;
    Obj *hit;
    Obj *o;
    s32 i;

    zera(&a);
    zera(&b);
    o = handle_target(&self->alvo);
    self->estado = 8;
    if (o->h58 != 0) {
        for (i = 0; i < 8; i++) {
            hit = 0;
            FUN_00259790(handle_target(&self->alvo), i, &a, &b);
            b = vneg(&b);
            normaliza(&b);
            if (self->h8 != 0) {
                D_003F9DF0 = 0x12E;
            } else {
                D_003F9DF0 = 0x258;
            }
            vscale(&b, (f32)(D_003F9DF0 - 0x5A));
            FUN_001bc918(D_003F7368, &a, &b, 1.0f, handle_target(&self->alvo), &hit, 0, 0, 0, 0, 1);
            if (hit != 0) {
                No *n = self->lista;
                s32 achou = 0;

                if (n == 0) {
                    FUN_00174bc8(&self->lista, handle_target(&self->dono)->h20, hit);
                } else {
                    do {
                        Obj *x = n->obj;

if (x == hit) { if (actor_get_flags(x) & ((u64)0x8000 << 20)) { achou = 1; if ((u32)(x->tipo - 3) >= 3) goto rem; n = n->prox; continue; } else { if (handle_target(&self->dono)->time != x->time) { achou = 1; goto segue; } if (x->h498 != 0) goto fica; } rem: FUN_00174ae0(n); achou = 0; n = 0; goto fim; fica: achou = 1; n = n->prox; continue; } segue: n = n->prox; fim: ;
                    } while (n != 0);
                }
                if (!achou) {
                    Obj *p;
                    VE *e;
                    char *th;
                    f32 f;

                    FUN_00174bc8(&self->lista, handle_target(&self->dono)->h20, hit);
                    p = ((Obj *(*)(void *))VT(hit, 0x150)->fn)((char *)hit + VT(hit, 0x150)->d);
                    e = VT(p, 0x20);
                    th = (char *)p + e->d;
                    if (((s32 (*)(void *, s32))e->fn)(th, EffectIceCube_type())) {
                        f = D_003F9E04;
                    } else {
                        f = D_003F9E18;
                    }
                    {
                        Obj *h = hit;
                        Obj *t = handle_target(&self->alvo);
#ifdef __mips__
                        FUN_00163408(h, t, f, f, 0x12000000, 0, 0, 0, 0);
#else
                        FUN_00163408(f, f, h, t, 0x12000000, 0, 0, 0, 0);
#endif
                    }
                }
            }
        }
        self->h10 = 1;
    } else if (o->h5C != 0) {
        self->h10 = 0;
        self->estado = 1;
        FUN_00311d40(self);
        o->h5C = 0;
        self->h14 = 0;
    }
}
