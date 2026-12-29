/* FUN_00185870: testa se as alturas de dois objetos se cruzam e, se sim, a colisão 2D entre as caixas orientadas
 * dos dois. Nomes são hipóteses. */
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
extern s32 FUN_00144b98(Box *, Box *, void *);

static inline V3 *pos(Obj *o) {
    struct VE *e = (struct VE *)(o->vt + 8);
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v2set(V2 *v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

static inline void box_init(Box *bx, V2 *c, V2 *h, f32 z) {
    bx->c = *c;
    bx->h = *h;
    bx->z = z;
}

static inline f32 height(Obj *o) {
    struct VE *e = (struct VE *)(o->vt + 0x28);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline void box_turn(Box *bx, V2 *t, s32 ang) {
    f32 cs = FUN_00142c98(ang);
    f32 sn = FUN_00142d50(ang);

    v2set(t, -sn, cs);
    bx->ax = *t;
    v2set(t, cs, sn);
    bx->ay = *t;
}

s32 FUN_00185870(Obj *a, Obj *b, void *out) {
    V3 *pa;
    V3 *px;
    V3 *py;
    f32 top;
    Box ba;
    V2 ta;
    V2 t;
    Box bb;
    V2 tb;

    pa = pos(a);
    if (pos(b)->z + b->r + 6.0f < pa->z || (top = pos(a)->z + a->r) < pos(b)->z - 6.0f) return 0;

    px = pos(a);
    py = pos(a);
    v2set(&ta, px->x, py->y);
    box_init(&ba, &ta, &a->hs, height(a));
    box_turn(&ba, &t, a->ang);

    px = pos(b);
    py = pos(b);
    v2set(&t, px->x, py->y);
    box_init(&bb, &t, &b->hs, height(b));
    box_turn(&bb, &tb, b->ang);
    return FUN_00144b98(&ba, &bb, out);
}
