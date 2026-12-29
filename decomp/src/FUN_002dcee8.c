#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 d; s16 i; void (*f)(); } VE;
typedef void (*PFV)(void *, V3 *);
typedef void (*PFF)(void *, f32);
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct Sub508 {
    char pad[0x190];
    s32 f190;
} Sub508;

typedef struct Sub50C {
    char pad[0x64];
    s32 f64;
} Sub50C;

typedef struct Obj {
    char *vt;
    char pad4[0x48C];
    s32 frame;              /* 0x490 */
    char pad494[0x1C];
    s32 f4B0;               /* 0x4B0 */
    f32 f4B4;               /* 0x4B4 */
    char pad4B8[0x34];
    s32 f4EC;               /* 0x4EC */
    char pad4F0[0x18];
    Sub508 *f508;           /* 0x508 */
    Sub50C *f50C;           /* 0x50C */
    char pad510[4];
    V3 from;                /* 0x514 */
    V3 to;                  /* 0x520 */
} Obj;

extern void FUN_002dd048(Obj *self);
extern void FUN_002dd2d8(Obj *self);

static inline void v3_scale(V3 *r, V3 v, f32 s)
{
    r->x = v.x * s;
    r->y = v.y * s;
    r->z = v.z * s;
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

static inline void set_time(Obj *o, f32 t)
{
    VE *e = VENT(o, 0x40);
    ((PFF)e->f)((char *)o + e->d, t);
}

void FUN_002dcee8(Obj *self)
{
    f32 t = (f32)self->frame / 260.0f;
    VE *e = VENT(self, 0x10);
    char *obj = (char *)self + e->d;
    V3 pos;
    V3 a;

    v3_scale(&a, self->from, 1.0f - t);
    {
        V3 b;

        v3_scale(&b, self->to, t);
        v3_add(&pos, &a, &b);
    }
    ((PFV)e->f)(obj, &pos);
    if (self->frame >= 0x104) {
        if (!self->f4EC) {
            FUN_002dd048(self);
        } else {
            self->f4B0 = 1;
            self->f508->f190 = 1;
            set_time(self, self->f4B4 / 3.0f);
            self->f50C->f64 = 0;
            FUN_002dd2d8(self);
        }
    }
}
