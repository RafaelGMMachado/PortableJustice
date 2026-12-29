#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 index; void *(*fn)(void *); } VPtr;
typedef struct { s16 delta; s16 index; V3 *(*fn)(void *); } VPos;
typedef struct { s16 delta; s16 index; f32 (*fn)(void *); } VFloat;
typedef struct { s16 delta; s16 index; u8 (*fn)(void *); } VByte;

typedef struct Ctl {
    char pad0[8];
    s32 flags;          /* 0x08 */
    s32 state;          /* 0x0C */
} Ctl;

typedef struct Node {
    Obj *obj;           /* 0x00 */
    s32 pad4;
    V3 pos;             /* 0x08 */
} Node;

extern s32 D_003FAA60;
extern s32 D_003F7368;
asm(".extern D_003FAC58, 4");
extern f32 D_003FAC58;
extern f32 D_00575160[];

extern f32 FUN_001b5610(s32, V3 *, f32);

static inline void *vptr(Obj *o, s32 off) {
    VPtr *e = (VPtr *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline V3 *vpos(Obj *o, s32 off) {
    VPos *e = (VPos *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline f32 vfloat(Obj *o, s32 off) {
    VFloat *e = (VFloat *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline u8 vbyte(Obj *o, s32 off) {
    VByte *e = (VByte *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline f32 fmax2(f32 a, f32 b) {
    f32 r;

#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_addeq(V3 *r, const V3 *a)
{
    r->x += a->x;
    r->y += a->y;
    r->z += a->z;
}

static inline s32 isnot(Ctl *c, s32 s) {
    return c->state != s;
}

static inline Obj *part(Obj *o) {
    return vptr((Obj *)vptr((Obj *)vptr(o, 0x120), 0x48), 0x30);
}

static inline void move(Node *n, V3 *d, f32 z)
{
    v3_set(d, 0.0f, 0.0f, z);
    v3_addeq(&n->pos, d);
}

/* Mantém o nó à altura do chão sob o objeto. Nomes são hipóteses. */
void NoScriptAction_v2(Ctl *self, Node *node)
{
    Obj *obj = node->obj;

    if ((D_003FAA60 & 0x400) && !(self->flags & 2))
        self->flags = 2;
    if ((self->flags & 2) && !(D_003FAA60 & 0x400)) {
        f32 h = vpos(obj, 8)->z;
        V3 v = *vpos(obj, 8);
        f32 ground = FUN_001b5610(D_003F7368, &v, vfloat(obj, 0x28));
        u8 kind = vbyte(part(obj), 0x68);

        if ((u8)(kind - 0x40) < 2)
            ground = vpos(part(obj), 0x40)->z;
        if (isnot(self, 8)) {
            ground += D_003FAC58;
            if (D_003FAA60 & 0x400)
                ground = fmax2(ground, D_00575160[0]);
        }
        if (ground + 0.1f < h)
            move(node, &v, -90.0f);
        else if (h < ground - 0.1f)
            move(node, &v, 90.0f);
    }
}
