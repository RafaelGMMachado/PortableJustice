#include "../include/function_names.h"
#include "../include/common.h"

struct M {
    float a, b, c, d, tx, ty;
};
struct C {
    float v[8];
    int f20;
};
struct R {
    float f0, f4, f8, fC;
};
struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)();
};
struct Obj {
    int type;
    char pad4[0x10 - 4];
    int hidden;                 /* 0x10 */
    char pad14[0x2C - 0x14];
    struct VEnt *vtbl;          /* 0x2C */
    char pad30[0x40 - 0x30];
    float ratio;                /* 0x40 */
    char pad44[0x80 - 0x44];
    struct R bounds;            /* 0x80 */
};
struct N {
    struct Obj *obj;
    u16 depth;                  /* 0x04 */
    u64 color;                  /* 0x08 */
    u16 clip;                   /* 0x10 */
    struct M *m;                /* 0x14 */
    struct C *c;                /* 0x18 */
    struct N *prev;             /* 0x1C */
    struct N *next;             /* 0x20 */
};
struct Info {
    char pad[0x18];
    struct R q;                 /* 0x18 */
    int use;                    /* 0x28 */
};
struct L {
    struct N *head;
    char pad4[0x48];
    struct Info *info;          /* 0x4C */
};

extern struct R D_006D18A8;
asm(".extern D_003FA0F8, 2");
extern u16 D_003FA0F8;

extern int screen_safe_left(void);
extern int FUN_0019c4d0(void);
extern int screen_safe_right(void);
extern int FUN_0019c588(void);
extern float FUN_0019c268(float x);
extern void FUN_00327af8(struct Obj *o, float a, float b, float c, float d);
extern struct M *FUN_00329640(struct M *m);
extern struct M FUN_003296c0(struct M *a, struct M *b);
extern void FUN_003297d0(struct M *d, struct M *s);
extern struct C *FUN_00327c50(struct C *c);
extern struct C FUN_00327cc0(struct C *a, struct C *b);
extern void FUN_00327dd0(struct C *d, struct C *s);
extern void FUN_0032a780(struct N *n);
extern void FUN_0033d030(struct Obj *o, struct C *c);

extern float lib_floatdisf(s64 v);

/* u64 -> float do gcc (__floatdisf = FUN_00344a48). */
static inline float u64_to_float(u64 v)
{
    if ((s64)v >= 0) {
        return lib_floatdisf(v);
    } else {
        s64 low = v & 1;
        float f = lib_floatdisf(low | (v >> 1));

        return f + f;
    }
}

static inline void set_rect(struct R *r, float x0, float x1, float y0, float y1)
{
    r->f0 = x0;
    r->f4 = x1;
    r->f8 = y0;
    r->fC = y1;
}

void FUN_00328aa0(struct L *l, struct M *parent, struct C *color)
{
    struct N *n;
    struct N *tail;
    struct N *q;
    struct R *clip;
    int use;
    char tmp[16]; /* sem uso; ocupa sp+0 no quadro do original */

    if (!l->head) {
        return;
    }
    use = 0;
    clip = 0;
    screen_safe_left();
    FUN_0019c4d0();
    screen_safe_right();
    FUN_0019c588();
    if (l->info) {
        use = l->info->use;
        if (use) {
            clip = &l->info->q;
        }
    }
    for (tail = l->head; tail->next; tail = tail->next) {
    }
    for (n = tail; n; n = n->prev) {
        struct Obj *o = n->obj;

        if (o) {
            if (use && clip) {
                if (!o->hidden) {
                    FUN_00327af8(o, clip->f0, clip->f8, clip->f4, clip->fC);
                }
            } else if (o->hidden) {
                struct M m;
                struct N *p;

                FUN_00329640(&m);
                if (parent) {
                    FUN_003297d0(&m, parent);
                }
                if (n->m) {
                    struct M t = FUN_003296c0(&m, n->m);

                    FUN_003297d0(&m, &t);
                }
                if (!o->type) {
                    struct R *b = &o->bounds;
                    set_rect(&D_006D18A8,
                             b->f0 * m.a + b->f8 * m.c + m.tx,
                             b->f4 * m.a + b->fC * m.c + m.tx,
                             b->f0 * m.b + b->f8 * m.d + m.ty,
                             b->f4 * m.b + b->fC * m.d + m.ty);
                    D_006D18A8.f8 += FUN_0019c268(16.0f);
                    D_006D18A8.fC += FUN_0019c268(16.0f);
                    D_003FA0F8 = n->clip;
                }
                for (p = n->next; p; p = p->next) {
                    if (p->obj && p->obj->hidden) {
                        break;
                    }
                    {
                        struct Obj *c = p->obj;

                        if (c && !c->hidden && p->depth < D_003FA0F8) {
                            FUN_00327af8(c, D_006D18A8.f0, D_006D18A8.f8, D_006D18A8.f4, D_006D18A8.fC);
                        }
                    }
                }
            }
        }
    }
    for (q = tail; q; q = q->prev) {
        struct Obj *o = q->obj;

        if (o) {
            if (o->hidden) {
                FUN_0032a780(q);
            } else {
                struct M m;
                struct C cx;

                FUN_00329640(&m);
                FUN_00327c50(&cx);
                if (parent) {
                    FUN_003297d0(&m, parent);
                }
                /* Blocos duplos: o slot de um local so e liberado no fim do bloco de fora. */
                if (q->m) {
                    {
                        struct M t = FUN_003296c0(&m, q->m);

                        FUN_003297d0(&m, &t);
                    }
                }
                if (q->c) {
                    if (color) {
                        if (o->type == 3) {
                            {
                                struct C copy = *q->c;

                                FUN_0033d030(o, &copy);
                                {
                                    struct C t = FUN_00327cc0(&copy, color);

                                    FUN_00327dd0(&cx, &t);
                                }
                            }
                        } else {
                            struct C t = FUN_00327cc0(q->c, color);

                            FUN_00327dd0(&cx, &t);
                        }
                    } else {
                        FUN_00327dd0(&cx, q->c);
                    }
                } else if (color) {
                    FUN_00327dd0(&cx, color);
                }
                if (o->type == 1) {
                    o->ratio = u64_to_float(q->color) / 65535.0f;
                }
                ((void (*)(void *, struct N *, struct M *, struct C *))o->vtbl[24].fn)(
                    (char *)o + o->vtbl[24].delta, q, &m, &cx);
            }
        }
    }
}
