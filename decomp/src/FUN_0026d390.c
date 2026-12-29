#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct VE { s16 d; s16 i; void *f; };
struct H { char p[12]; char *w; };
typedef struct H H;
typedef struct V3 { f32 x, y, z; } V3;

struct Hit {
    H *a;
    H *b;
    f32 amt;
    f32 amt2;
    u32 flags;
    V3 pos;
    s32 x20;
    s32 x24;
};

struct Obj {
    char *vt;
    char p[0xC4];
    s16 n;      /* 0xC8 */
    s16 cur;    /* 0xCA */
    s16 pc;     /* 0xCC */
    s16 amt;    /* 0xCE */
};

void handle_set(H **a0, char *a1);
void FUN_0026e818(void *, s32);
void FUN_0026ebf0(void *);
void FUN_0026ef58(void *);
void FUN_0026f730(void *);
void FUN_00380f70(void *a0, s32 a1);

static inline void hzero(H **h) { *h = 0; }
static inline void hset(H **h, char *x) { handle_set(h, x); }

static inline void vzero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void hit_init(struct Hit *h, void *a, void *b)
{
    hzero(&h->a);
    hset(&h->a, (char *)a);
    hzero(&h->b);
    hset(&h->b, (char *)b);
    h->amt = 0.0f;
    h->flags = 0;
    vzero(&h->pos);
    h->x20 = 0;
    h->x24 = 1;
}

void FUN_0026d390(struct Obj *o, s32 arg1)
{
    struct Hit hit;

    FUN_0026ef58(o);
    if (arg1 != 0) {
        FUN_0026e818(o, 1);
    }
    FUN_0026f730(o);
    if (o->cur < o->n - 1) {
        struct VE *e;
        char *self;

        hit_init(&hit, o, 0);
        hit.amt = (f32)o->amt;
        e = (struct VE *)(o->vt + 0xF0);
        self = (char *)o + e->d;
        ((void (*)(void *, void *))e->f)(self, &hit);
        FUN_00380f70(&hit, 2);
        return;
    }
    FUN_0026ebf0(o);
}
