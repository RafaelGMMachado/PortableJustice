/* Hipotese: procura na lista de alvos o primeiro que o golpe `index` de `self` alcanca. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y; } V2;
typedef struct { f32 x, y, z; } V3;
typedef struct { V2 c; f32 r; } Circle;
typedef struct { V2 c; V2 h; V2 ax; V2 ay; f32 z; } Box;
struct VE { s16 d; s16 i; void *f; };

typedef struct Hit { s32 id; s32 pad; } Hit;
struct Node;

typedef struct Obj {
    char *vt;
    s16 ang;              /* 0x004 */
    s16 pad6;
    s32 pad8[4];
    V2 hs;                /* 0x018 */
    char pad20[0x194];
    struct Node *targets; /* 0x1B4 */
    char pad1B8[0xA8];
    Hit *hits;            /* 0x260 */
} Obj;

typedef struct Node {
    struct Node *next;
    s32 pad4[2];
    Obj *obj;             /* 0x0C */
} Node;

extern V3 FUN_00124568(Obj *, Obj *, s32);
extern s64 actor_get_flags(Obj *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 FUN_00144548(Circle *, Box *, f32);

static inline V3 *pos(Obj *o) {
    struct VE *e = (struct VE *)(o->vt + 8);
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline f32 bottom(Obj *o) {
    struct VE *e = (struct VE *)(o->vt + 0x28);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline f32 top(Obj *o) {
    struct VE *e = (struct VE *)(o->vt + 0x38);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline void v2set(V2 *v, f32 x, f32 y) {
    v->x = x;
    v->y = y;
}

static inline void circle_init(Circle *ci, V2 *c, f32 r) {
    ci->c = *c;
    ci->r = r;
}

static inline void box_init(Box *bx, V2 *c, V2 *h, f32 z) {
    bx->c = *c;
    bx->h = *h;
    bx->z = z;
}

static inline void box_turn(Box *bx, V2 *t, s32 ang) {
    f32 cs = FUN_00142c98(ang);
    f32 sn = FUN_00142d50(ang);

    v2set(t, -sn, cs);
    bx->ax = *t;
    v2set(t, cs, sn);
    bx->ay = *t;
}

Obj *FUN_001c9c40(Obj *self, s32 index)
{
    Node *n;
    Obj *o;
    f32 range = 12.0f;

    n = self->targets;
    while (n) {
        V3 v;
        Circle ci;
        V2 t;
        Box bx;
        V2 t2;
        V3 *px;
        V3 *py;

        o = n->obj;
        if (!o)
            goto next;
        v = FUN_00124568(self, o, self->hits[index].id);
        if (pos(o)->z - bottom(o) > pos(self)->z + top(self) + range) { n = n->next; continue; }
        if (pos(o)->z + top(o) < pos(self)->z) {
        next:
            n = n->next;
            continue;
        }
        v2set(&t, v.x, v.y);
        circle_init(&ci, &t, range);
        if (actor_get_flags(o) & 0x2000) {
            px = pos(o);
            py = pos(o);
            v2set(&t, px->x, py->y);
            { s32 a; f32 h = bottom(o); a = o->ang; box_init(&bx, &t, &o->hs, h); box_turn(&bx, &t2, a); }
            if (!FUN_00144548(&ci, &bx, 12.0f))
                o = 0;
        }
        return o;
    }
    return 0;
}
