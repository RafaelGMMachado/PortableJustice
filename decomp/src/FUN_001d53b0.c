#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *f;
} VEnt;

typedef struct Base {
    VEnt *vt;
} Base;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Row {
    s32 a;
    void *res;
} Row;

typedef struct Owner {
    VEnt *vt;
    char pad4[0x260 - 4];
    Row *rows;
} Owner;

typedef struct Self {
    Owner *owner;
    char pad4[4];
    s32 time;
    char padC[4];
    s32 slot;
} Self;

typedef Base *(*GetFn)(void *);
typedef void (*PutFn)(void *, void *, V3 *);
typedef void (*SetFn)(void *, f32);

extern s32 D_003F736C;
extern f32 D_003F737C;
extern s32 FUN_001085f8(void *);
extern void FUN_00106938(void *, void *, s32, f32, f32);

void PlayerStateGetUp_v1(Self *self) {
    void *res;

    res = self->owner->rows[self->slot].res;
    self->time = D_003F736C + FUN_001085f8(res);
    FUN_00106938((char *)self->owner + 0xA8, res, 0x802, 0.1f, 0.1f);
    {
        VEnt *e = (VEnt *)((char *)self->owner->vt + 0x118);
        Base *o = ((GetFn)e->f)((char *)self->owner + e->d);
        VEnt *e2 = (VEnt *)((char *)o->vt + 0x30);
        char *th = (char *)o + e2->d;
        V3 v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        ((PutFn)e2->f)(th, self->owner, &v);
    }
    {
        VEnt *e = (VEnt *)((char *)self->owner->vt + 0x118);
        Base *o = ((GetFn)e->f)((char *)self->owner + e->d);
        VEnt *e2 = (VEnt *)((char *)o->vt + 0x50);
        ((SetFn)e2->f)((char *)o + e2->d, -D_003F737C / 60.0f);
    }
}
