#include "../include/common.h"

typedef struct { f32 x, y; } V2;
typedef struct { f32 x, y, z; } V3;
typedef struct { V2 c; V2 h; V2 ax; V2 ay; f32 z; } Box;
struct VE { s16 d; s16 i; void *f; };
typedef struct Obj {
    char *vt;
    s16 ang;     /* 4 */
    s16 pad6;
    s32 pad8;
    f32 r;       /* 0xC */
    s32 pad10[2];
    V2 hs;       /* 0x18 */
} Obj;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 FUN_00144680(V3 *, Box *, void *);

static inline V3 *pos(Obj *o) {
    struct VE *e = (struct VE *)(o->vt + 8);
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v2set(V2 *v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

static inline void v3set(V3 *v, V2 *xy, f32 z) {
    *(V2 *)v = *xy;
    v->z = z;
}

static inline void box_init(Box *bx, V2 *c, V2 *h, f32 z) {
    bx->c = *c;
    bx->h = *h;
    bx->z = z;
}

static inline void box_axes(Box *bx, V2 *ax, V2 *ay) {
    bx->ax = *ax;
    bx->ay = *ay;
}

static inline f32 height(Obj *o) {
    struct VE *e = (struct VE *)(o->vt + 0x28);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

s32 FUN_00185af8(Obj *a, Obj *b, void *c) {
    V3 *pa;
    V3 *pb;
    V3 *pc;
    V3 *pd;
    V3 *pe;
    V3 *pf;
    f32 top;
    V3 p;
    V2 ta;
    Box box;
    V2 tb;
    V2 tc;
    s32 ang;
    f32 cs;
    f32 sn;

    pa = pos(a);
    if (pos(b)->z + b->r + 6.0f < pa->z || (top = pos(a)->z + a->r) < pos(b)->z - 6.0f) return 0;

    pc = pos(a);
    pd = pos(a);
    v2set(&ta, pc->x, pd->y);
    v3set(&p, &ta, height(a));

    pe = pos(b);
    pf = pos(b);
    v2set(&tb, pe->x, pf->y);
    box_init(&box, &tb, &b->hs, height(b));
    ang = b->ang;
    cs = FUN_00142c98(ang);
    sn = FUN_00142d50(ang);
    v2set(&tc, -sn, cs);
    box.ax = tc;
    v2set(&tc, cs, sn);
    box.ay = tc;
    return FUN_00144680(&p, &box, c);
}
