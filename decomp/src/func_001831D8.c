#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 lo, hi; } Range;
typedef struct { Range x, y, z; } Box;
typedef struct Obj Obj;

typedef struct { s16 delta, index; V3 *(*fn)(void *); } VPos;
typedef struct { s16 delta, index; void (*fn)(void *); } VDraw;

typedef struct {
    char p0[8];
    VPos pos;       /* +0x08 */
    char p1[0xB0];
    VDraw draw;     /* +0xC0 */
} Vt;

struct Obj { Vt *vt; char p[0xC]; u8 radius; u8 height; };

typedef struct Node { struct Node *next; struct Node *prev; s32 x8; Obj *obj; } Node;
typedef struct { Node *head; Node *cur; s32 x8; s32 xC; u64 mask; } Iter;
typedef struct { s32 mask; s16 x0, y0, x1, y1; } Cell;

extern s8 D_003F7D90;
extern s8 D_003F7D24;
extern u64 D_003F7D88;
extern const f32 D_006BC8F8[];
extern char *D_003FAA64;
extern char *D_003FAA68;
extern s32 D_003F7318;
extern Node *D_003FAF58;
extern Node *D_005CE970[120][120];
extern Node *D_005DCA70[120][120];

asm(".extern D_003F7D90, 1");
asm(".extern D_003F7D88, 8");

void FUN_001819c8(void);
void *lib_memset(void *, s32, u32);
s32 FUN_001b84e8(Box *, s32);
s32 FUN_001b8628(Box *, s32);
void FUN_001819d0(Obj *, s32);
void FUN_00181b10(void);
void FUN_00181778(void);
s64 actor_get_flags(Obj *);
void FUN_00174ce0(Iter *, Node **, u64);
void FUN_00174dc8(Iter *);
void FUN_00174d78(Iter *, s32);

static inline V3 *obj_pos(Obj *o)
{
    return o->vt->pos.fn((char *)o + o->vt->pos.delta);
}

/* `t` is the temporary box: the caller owns it to reproduce the stack layout. */
static inline void obj_box(Box *out, Box *t, Obj *o)
{
    t->x.lo = obj_pos(o)->x - o->radius;
    t->x.hi = obj_pos(o)->x + o->radius;
    t->y.lo = obj_pos(o)->y - o->radius;
    t->y.hi = obj_pos(o)->y + o->radius;
    t->z.lo = obj_pos(o)->z;
    t->z.hi = obj_pos(o)->z + o->height;
    *out = *t;
}

/* `mask` is stored last on purpose: it changes the store order chosen by the scheduler. */
static inline void push(Cell *c, s32 mask, s32 x0, s32 y0, s32 x1, s32 y1)
{
    c->x0 = x0;
    c->y0 = y0;
    c->x1 = x1;
    c->y1 = y1;
    c->mask = mask;
}

static inline s32 buffer_full(void)
{
    return D_003F7318 - ((D_003FAA68 - D_003FAA64) >> 3) < 3000;
}

static inline void iter_end(Iter *it)
{
    FUN_00174d78(it, 2);
}

/*
 * Hypothesis: "drawObjects" task. Splits the 120x120 grid with an explicit stack of cells, culls each cell
 * against the view (mask 0x803F = fully inside) and draws the objects of the leaf cells while the draw
 * buffer still has room.
 */
void task_drawObjects(void)
{
    Cell stack[32];
    Box area;
    union { Box t; Iter it; } u;
    union { Box b; Iter it; } v;
    Box tA;
    Box bB;
    Box tB;
    s32 n;
    Node *node;

    if (!D_003F7D90)
        return;
    push(&stack[0], 0x8000, 0, 0, 119, 119);
    n = 1;
    FUN_001819c8();
    {
        lib_memset(&u.t.x, 0, sizeof(Range));
        lib_memset(&u.t.y, 0, sizeof(Range));
        {
            f32 k = 840.0f, h = D_006BC8F8[0];

            asm("" : "=f"(h) : "0"(h)); /* register allocation only */
            u.t.z.lo = h - k;
            u.t.z.hi = h + k;
        }
        area = u.t;
    }
    do {
        Cell *c = &stack[--n];
        s32 mask = c->mask;
        s32 x0 = c->x0;
        s32 y0 = c->y0;
        s32 x1 = c->x1;
        s32 y1 = c->y1;

        if (mask != 0x803F) {
            area.x.lo = (f32)(x0 << 8) - 15360.0f - 156.0f;
            area.x.hi = (f32)((x1 + 1) << 8) - 15360.0f + 156.0f;
            area.y.lo = (f32)(y0 << 8) - 15360.0f - 156.0f;
            area.y.hi = (f32)((y1 + 1) << 8) - 15360.0f + 156.0f;
            mask = FUN_001b84e8(&area, mask);
            asm("" :: "r"(y0)); /* register allocation only */
            if (!mask)
                continue;
        }
        if (x0 < x1 || y0 < y1) {
            if (x1 - x0 > y1 - y0) {
                s32 mid = (x1 + x0) >> 1;
                c->x1 = mid;
                n++;
                c->y1 = y1;
                c->mask = mask;
                c = &stack[n++];
                push(c, mask, mid + 1, y0, x1, y1);
            } else {
                s32 mid = (y1 + y0) >> 1;
                c->y1 = mid;
                n++;
                c->mask = mask;
                c = &stack[n++];
                push(c, mask, x0, mid + 1, x1, y1);
            }
        } else if (mask != 0x803F) {
            {
                Iter *p = &u.it;

                FUN_00174ce0(p, &D_005CE970[y0][x0], D_003F7D88);
                for (node = u.it.cur; node; node = u.it.cur) {
                    Obj *o = node->obj;
                    if (!(actor_get_flags(o) & 0x200000)) {
                        s32 m;

                        obj_box(&v.b, &tA, o);
                        m = FUN_001b84e8(&v.b, mask);
                        if (m) {
                            s32 clip;

                            if (buffer_full()) {
                                iter_end(&u.it);
                                return;
                            }
                            clip = FUN_001b8628(&v.b, m) != 0x803F;
                            D_003F7D24 = clip;
                            FUN_001819d0(node->obj, clip);
                        }
                    }
                    FUN_00174dc8(p);
                }
                iter_end(&u.it);
            }
            {
                Iter *p = &v.it;

                FUN_00174ce0(p, &D_005DCA70[y0][x0], D_003F7D88);
                for (node = v.it.cur; node; node = v.it.cur) {
                    Obj *o = node->obj;
                    if (!(actor_get_flags(o) & 0x200000)) {
                        obj_box(&bB, &tB, o);
                        if (FUN_001b84e8(&bB, mask)) {
                            if (buffer_full()) {
                                iter_end(&v.it);
                                return;
                            }
                            FUN_001819d0(node->obj, 0);
                        }
                    }
                    FUN_00174dc8(p);
                }
                iter_end(&v.it);
            }
        } else {
            D_003F7D24 = 0;
            {
                Iter *p = &u.it;

                FUN_00174ce0(p, &D_005CE970[y0][x0], D_003F7D88);
                for (node = u.it.cur; node; node = u.it.cur) {
                    if (!(actor_get_flags(node->obj) & 0x200000)) {
                        if (buffer_full()) {
                            iter_end(&u.it);
                            return;
                        }
                        FUN_001819d0(node->obj, 0);
                    }
                    FUN_00174dc8(p);
                }
                iter_end(&u.it);
            }
            {
                Iter *p = &v.it;

                FUN_00174ce0(p, &D_005DCA70[y0][x0], D_003F7D88);
                for (node = v.it.cur; node; node = v.it.cur) {
                    if (!(actor_get_flags(node->obj) & 0x200000)) {
                        if (buffer_full()) {
                            iter_end(&v.it);
                            return;
                        }
                        FUN_001819d0(node->obj, 0);
                    }
                    FUN_00174dc8(p);
                }
                iter_end(&v.it);
            }
        }
    } while (n > 0);
    FUN_00181b10();
    FUN_00181778();
    {
        Iter *p = &u.it;
        Node *node;

        D_003F7D24 = 1;
        FUN_00174ce0(p, &D_003FAF58, D_003F7D88);
        for (node = u.it.cur; node; node = u.it.cur) {
            Obj *o;

            if (buffer_full()) {
                iter_end(&u.it);
                return;
            }
            o = node->obj;
            o->vt->draw.fn((char *)o + o->vt->draw.delta);
            FUN_00174dc8(p);
        }
        iter_end(&u.it);
    }
    D_003F7D24 = 0;
}
