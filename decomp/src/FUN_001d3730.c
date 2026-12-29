#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEntry {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct Target {
    char pad[0x390];
    V3 pos;
} Target;

typedef struct Owner {
    VEntry *vt;
    char pad0[0x1B4 - 4];
    char h1B4[0x49C - 0x1B4];
    Target *tgt;
} Owner;

typedef struct Self {
    Owner *owner;
    char pad[0x1C - 4];
    s32 f1C;
} Self;

typedef struct Obj {
    VEntry *vt;
} Obj;

typedef Obj *(*GetFn)(void *);
typedef void (*SetFn)(void *, f32);

extern f32 D_003F737C;
extern void list_free_all(void *h);

void PlayerStateFalling_v2(Self *self) {
    Obj *r;
    VEntry *e;

    if (self->owner->tgt != 0) {
        V3 z;

        z.x = 0.0f;
        z.y = 0.0f;
        z.z = 0.0f;
        self->owner->tgt->pos = z;
    }
    self->f1C = 0;
    list_free_all((char *)self->owner + 0x1B4);
    e = (VEntry *)((char *)self->owner->vt + 0x118);
    r = ((GetFn)e->f)((char *)self->owner + e->d);
    e = (VEntry *)((char *)r->vt + 0x50);
    ((SetFn)((VEntry *)((char *)r->vt + 0x50))->f)((char *)r + e->d, -D_003F737C / 60.0f);
}
