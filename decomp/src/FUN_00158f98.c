/* FUN_00158f98 (GlowingShaft): desenha o facho três vezes, girando em velocidades diferentes. Nomes são
 * hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Entrada de vtable do g++ 2.95. */
typedef struct VE {
    s16 d;
    s16 pad;
    void *f;
} VE;

/* GlowingShaft: facho de luz que gira. */
typedef struct Self {
    VE *vt;             /* 0x00 */
    char p4[0xC];
    u8 f10;             /* 0x10 */
    char p11[0x47];
    s32 left;           /* 0x58: quadros que faltam */
    s32 total;          /* 0x5C */
    s16 r, g, b, a;     /* 0x60 */
    void *model;        /* 0x68 */
    void *tex;          /* 0x6C */
} Self;

typedef struct C4 { s16 r, g, b, a; } C4;
typedef struct Mat34 { f32 m[12]; } Mat34;

extern s32 D_003F736C;
extern s8 D_003F7D24;
extern void *lib_memset(void *, s32, s32);
extern void FUN_001726d8(C4 *);
extern void FUN_00172898(void);
extern void FUN_0017e9c8(s32);
extern void FUN_0017ea10(void);
extern void FUN_0017ea20(void);
extern void FUN_0017ea50(void);
extern void FUN_00143508(Mat34 *, V3 *);
extern void FUN_00141bf0(Mat34 *, s32, s16);
extern void FUN_00142388(Mat34 *, f32, f32, f32);
extern void gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, s32, s32, s32);

static inline V3 *get_pos(Self *o)
{
    VE *e = &o->vt[1];
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void m34_zero(Mat34 *m)
{
    lib_memset(m, 0, sizeof(*m));
}

static inline s32 *imax(s32 *a, s32 *b)
{
    return *a < *b ? b : a;
}

void GlowingShaft_v24(Self *self)
{
    C4 c;
    Mat34 m;
    V3 s;
    V3 p;
    V3 t;
    s32 alpha;
    s32 fade;
    f32 k;
    f32 zero;
    s8 old;

    m34_zero(&m);
    k = 1.0f;
    if (self->total - 30 < self->left) {
        k = ((f32)self->total - (f32)self->left) / 30.0f;
        c.r = self->r * k;
        c.g = self->g * k;
        c.b = self->b * k;
    } else if (self->left < 30) {
        k = self->left / 30.0f;
        c.r = self->r * k;
        c.g = self->g * k;
        c.b = self->b * k;
    } else {
        c.r = self->r;
        c.g = self->g;
        c.b = self->b;
    }
    c.a = 0;
    FUN_001726d8(&c);
    zero = 0.0f;
    v3_set(&s, 1.1370001f, 1.083f, -(k + zero + 2.965f));
    {
        V3 *q = get_pos(self);

        v3_set(&t, zero, zero, s.z + 371.638f);
        v3_add(&p, q, &t);
    }
    alpha = (s8)(self->a / 255.0f * 127.0f);
    if (self->left < 20) {
        fade = (s32)((1.0f - self->left / 20.0f) * 127.0f);
        alpha = *imax(&alpha, &fade);
    }
    FUN_0017e9c8(0x7A);
    FUN_0017ea10();
    FUN_0017ea20();
    old = D_003F7D24;
    D_003F7D24 = 1;
    FUN_00143508(&m, &p);
    FUN_00141bf0(&m, 2, D_003F736C * 128);
    FUN_00142388(&m, s.x, s.y, s.z);
    t = *get_pos(self);
    gs_send_registers(self->model, self->tex, 3, BYREF_ARG(t), &m, 0, -1, 0, 0);
    FUN_00143508(&m, &p);
    FUN_00141bf0(&m, 2, -D_003F736C * 145);
    FUN_00142388(&m, s.x + 0.2f, s.y + 0.2f, s.z + 0.2f);
    t = *get_pos(self);
    gs_send_registers(self->model, self->tex, 3, BYREF_ARG(t), &m, 0, -1, 0, 0);
    FUN_00143508(&m, &p);
    FUN_00141bf0(&m, 2, D_003F736C * 630 / 4);
    FUN_00142388(&m, s.x + 0.4f, s.y + 0.4f, s.z + 0.4f);
    t = *get_pos(self);
    gs_send_registers(self->model, self->tex, 3, BYREF_ARG(t), &m, 0, -1, 0, 0);
    D_003F7D24 = old;
    FUN_0017ea50();
    FUN_00172898();
}
