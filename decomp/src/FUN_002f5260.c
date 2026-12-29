#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { char *vt; } Obj;
typedef struct T3 { s32 v[3]; } T3;
typedef struct Efeito {
    char pad0[0x58];
    s32 f58;
    char pad5C[8];
    V3 pos;                 /* 0x64 */
    char pad70[4];
    char sub[4];            /* 0x74 */
} Efeito;
typedef struct Self {
    char pad0[0x490];
    s32 cont;               /* 0x490 */
    char pad494[0x64];
    V3 p0;                  /* 0x4F8 */
    V3 p1;                  /* 0x504 */
    char pad510[0x40];
    Efeito *ef;             /* 0x550 */
} Self;
typedef struct Slot { char pad0[0x6C]; Obj *obj; char pad70[0x48]; } Slot;

extern Slot D_006C2D60[];
extern char D_006CCB18[];
extern char D_003E8D20[];
extern char D_003E8DA0[];
extern char D_003E8DB8[];

extern Obj *FUN_002ca6c8(Self *);
extern void FUN_002cc4a0(Self *);
extern void FUN_002f65c8(Self *);
extern void FUN_001a5a88(char *, char *, Self *, f32);
extern V3 FUN_00188d68(Self *);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_001a5b60(char *, Efeito *);
extern void FUN_002cae10(Self *, char *);
extern void FUN_002f5620(Self *);

static inline V3 *vpos(Obj *o)
{
    VE *e = (VE *)(o->vt + 8);
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *d, const V3 *a, const V3 *b) { v3_set(d, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_scale(V3 *d, const V3 *a, f32 k) { v3_set(d, a->x * k, a->y * k, a->z * k); }
void FUN_002f5260(Self *self)
{
    T3 t;
    T3 ta;
    union { T3 t; V3 sobe; } u;
    V3 off[3];
    V3 base, vel, pos, v, k, q;
    V3 *po;
    s32 i, j;
    s32 marca;
    s32 toque;
    Obj *o;

    o = FUN_002ca6c8(self);
    if (o != D_006C2D60[0].obj && o != D_006C2D60[1].obj) {
        FUN_002cc4a0(self);
    }
    u.t.v[0] = 0x30; u.t.v[1] = 0x42; u.t.v[2] = 0x4E;
    ta = u.t;
    t = ta;
    po = off;
    marca = 0x3C;
    v3_set(&po[0], 18.0f, 0.0f, 234.0f);
    { V3 *o1 = &off[1]; off[1].x = 0.0f; o1->y = 30.0f; o1->z = 202.0f;
    /* asm vazio, sem codigo: so da prioridade ao store de y no sched2 (li 202 depois do sw zero). */
    asm("" : "=m"(o1->y) : "m"(o1->y)); }
    asm("");
    v3_set(&off[2], 0.0f, -30.0f, 202.0f);
    asm("");
    toque = 0x5A;
    if (self->cont >= 15) {
        FUN_002f65c8(self);
    }
    for (i = 0; i < 3; i++) {
        s32 d = self->cont - t.v[i];
        V3 *pi = &po[i];
        if (d >= 0) {
            if (d == 0) {
                FUN_001a5a88(D_003E8D20, D_003E8DA0, self, 1.0f);
            }
            {
                v3_set(&u.sobe, 0.0f, 0.0f, (f32)d * 8.0f);
                v3_add(&base, pi, &u.sobe);
            }
            for (j = 9; j >= 0; j--) {
                v = FUN_00188d68(self);
                {
                    v3_set(&k, 0.0f, 0.0f, -2.0f);
                    v3_add(&pos, &v, &k);
                }
                v3_scale(&vel, &pos, 10.0f);
                {
                    q = FUN_00188d68(self);
                    v3_scale(&v, &q, 4.0f);
                }
                v3_add(&pos, &base, &v);
                particle_add(D_006CCB18, &pos, &vel, 0.0f);
            }
        }
    }
    if (self->cont == marca) {
        self->p0 = *vpos(FUN_002ca6c8(self));
        self->p1 = *vpos(FUN_002ca6c8(self));
        self->ef->f58 = 1;
        FUN_001a5b60(self->ef->sub, self->ef);
        self->ef->pos = self->p0;
    }
    if (self->cont == toque) {
        FUN_002cae10(self, D_003E8DB8);
    }
    if (self->cont >= 0x8A) {
        FUN_002f5620(self);
    }
}
