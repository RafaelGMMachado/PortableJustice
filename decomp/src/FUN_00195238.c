/* FUN_00195238: marca (ou desmarca) no mapa de celulas os bits de um dono ao longo dos quatro lados
 * de um retangulo girado. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;

typedef struct Rect {
    V2 pos;         /* 0x00 */
    f32 w, h;       /* 0x08 */
    V2 side;        /* 0x10 */
    V2 dir;         /* 0x18 */
} Rect;

typedef struct Map {
    char p0[0x38];
    u32 *cell;      /* 0x38 */
} Map;

extern Map *D_003F7368;

extern f32 sqrtf(f32);
extern s32 FUN_001924c8(V2 *, s32 *, s32 *);
extern s32 lib_fixunssfsi(f32);

static inline void v2set(V2 *v, f32 x, f32 y)
{
    v->x = x;
    v->y = y;
}
static inline void v2add(V2 *r, V2 *a, V2 *b) { v2set(r, a->x + b->x, a->y + b->y); }
static inline void v2sub(V2 *r, V2 *a, V2 *b) { v2set(r, a->x - b->x, a->y - b->y); }
static inline void v2scale(V2 *r, V2 *a, f32 k) { v2set(r, a->x * k, a->y * k); }
static inline f32 v2len(V2 *v) { return sqrtf(v->x * v->x + v->y * v->y); }

/* 1/sqrt(x) aproximado, pelos bits do float */
static inline void v2norm(V2 *r, V2 *v)
{
    f32 sum = v->x * v->x + v->y * v->y;
    u32 bits = *(u32 *)&sum;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);
    f32 s = *(f32 *)&k;

    v->x *= s;
    v->y *= s;
    *r = *v;
}

static inline void mark(s32 i, u16 bits, s32 on)
{
    if (on)
        D_003F7368->cell[i] |= bits << 16;
    else
        D_003F7368->cell[i] &= ~(bits << 16);
}

#define ADD(a, b) { v2add(&t, &(a), &(b)); (a) = t; }
#define SUB(a, b) { v2sub(&t, &(a), &(b)); (a) = t; }

void FUN_00195238(Rect *o, u16 bits, s32 on)
{
    V2 p;
    V2 step;
    V2 u;
    V2 v;
    V2 c[4];
    V2 d;
    V2 t;
    V2 e;
    V2 f;
    s32 ox;
    s32 oy;
    s32 i;
    s32 k;

    ox = 0;
    oy = 0;
    v2set(&p, 0.0f, 0.0f);
    v2set(&step, 0.0f, 0.0f);
    v2scale(&u, &o->side, o->w);
    v2scale(&v, &o->dir, o->h);
    k = FUN_001924c8(&o->pos, &ox, &oy);
    mark(k, bits, on);
    {
    V2 *q0 = &c[0], *q1 = &c[1], *q2 = &c[2], *q3 = &c[3];

    v2sub(&d, &o->pos, &u);
    v2add(q0, &d, &v);
    v2add(&t, &o->pos, &u);
    v2add(q1, &t, &v);
    v2add(&e, &o->pos, &u);
    v2sub(q2, &e, &v);
    v2sub(&f, &o->pos, &u);
    v2sub(q3, &f, &v);
    }
    if (bits == 4) {
        s32 l0, l1;

        v2sub(&d, &c[1], &c[0]);
        p = d;
        l0 = (s32)v2len(&p);
        v2sub(&d, &c[2], &c[1]);
        p = d;
        l1 = (s32)v2len(&p);
        if (l0 >= 0x48) {
            v2sub(&d, &c[1], &c[0]);
            v2norm(&t, &d);
            v2scale(&t, &d, 12.0f);
            d = t;
            ADD(c[0], d);
            SUB(c[1], d);
            SUB(c[2], d);
            ADD(c[3], d);
        }
        if (l1 >= 0x48) {
            v2sub(&d, &c[2], &c[1]);
            v2norm(&t, &d);
            v2scale(&t, &d, 12.0f);
            d = t;
            ADD(c[0], d);
            ADD(c[1], d);
            SUB(c[2], d);
            SUB(c[3], d);
        }
    }
    for (i = 0; i < 4; i++) {
        f32 len, at;

        p = *(c + i);
        if (i == 3)
            v2sub(&d, &c[0], &c[3]);
        else
            v2sub(&d, &c[i + 1], &c[i]);
        len = v2len(&d);
        v2norm(&t, &d);
        v2scale(&t, &d, 12.0f);
        step = t;
        for (at = 0.0f; at < len; at += 12.0f) {
            k = FUN_001924c8(&p, &ox, &oy);
            mark(k, bits, on);
            ADD(p, step);
        }
    }
}
