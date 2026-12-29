#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
struct VE { s16 d; s16 i; void *f; };
typedef struct Obj { struct VE *vt; } Obj;
typedef struct Self {
    struct VE *vt;
    char pad[0x48C - 4];
    V2 target;
    char pad2[0x5CC - 0x494];
    s32 f5CC;
} Self;

typedef V2 *(*GetPos)(void *);
typedef Obj *(*GetObj)(void *);
typedef void (*Notify)(void *, void *, s32);

#define VCALL0(T, o, off) ({ char *o_ = (char *)(o); struct VE *e_ = (struct VE *)((char *)((Obj *)o_)->vt + (off)); ((T)e_->f)(o_ + e_->d); })

extern float sqrtf(float);
extern void FUN_002cb640(void *, V2 *, f32);

void FUN_002c87e8(Self *self)
{
    V2 *t = &self->target;
    V2 *p = VCALL0(GetPos, self, 0x8);
    f32 dx = p->x - self->target.x;
    f32 dy = p->y - t->y;

    if (64.0f < sqrtf(dx * dx + dy * dy)) {
        Obj *a;
        Obj *b;
        FUN_002cb640(self, t, 100.0f);
        a = VCALL0(GetObj, self, 0x120);
        b = VCALL0(GetObj, a, 0x38);
        {
            struct VE *e = (struct VE *)((char *)b->vt + 0x28);
            ((Notify)e->f)((char *)b + e->d, self, 2);
        }
    }
    self->f5CC = 1;
}
