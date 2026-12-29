#include "../include/function_names.h"
#include "../include/common.h"

struct Src { s32 f0; s32 f4; };

struct Ent {                /* 0x20 bytes, a partir de 0xB0 */
    struct Src *p;          /* 0x00 (0xB0) */
    char p4[4];
    f32 f8;                 /* 0x08 (0xB8) */
    f32 fC;                 /* 0x0C (0xBC) */
    char p10[4];
    f32 f14;                /* 0x14 (0xC4) */
    f32 f18;                /* 0x18 (0xC8) */
    s16 f1C;                /* 0x1C (0xCC) */
    char p1E[2];
};

struct Obj {
    char p0[0xB0];
    struct Ent e[(0x3E8 - 0xB0) / 0x20];
    char pad[0x3E8 - 0xB0 - ((0x3E8 - 0xB0) / 0x20) * 0x20];
    s32 f3E8;
};

struct Handle { s32 id; };

struct Self {
    char p0[4];
    struct Handle h;        /* 0x04 */
    char p8[4];
    s32 idx;                /* 0x0C */
    char p10[4];
    s32 flags;              /* 0x14 */
};

extern void *handle_target(struct Handle *);

static inline s32 hvalid(struct Handle *h)
{
    return h->id != 0;
}

void FUN_00137490(struct Self *self)
{
    if (!(self->flags & 2) && hvalid(&self->h)) {
        struct Obj *o = handle_target(&self->h);
        if (o->e[self->idx].p) {
            o->e[self->idx].fC = o->e[self->idx].f14 = o->e[self->idx].f8 = 0.0f;
            o->e[self->idx].f1C = 0;
            o->e[self->idx].f18 = o->e[self->idx].p->f4;
        }
        o->f3E8 = 0;
        self->flags |= 2;
    }
    self->flags &= ~1;
}
