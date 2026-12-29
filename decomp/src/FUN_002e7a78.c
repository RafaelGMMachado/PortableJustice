#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 d; s16 i; V3 *(*f)(void *); } VEnt;
typedef struct { VEnt *vt; char pad004[0x4F4]; V3 goal; } Obj;

extern void FUN_002cb640(void *, V3 *, f32);
extern void FUN_002cc2f0(void *);
extern void FUN_002cb8b0(void *);
extern void FUN_002e97a0(void *);
extern s32 FUN_002cb490(void *);
extern void FUN_002cb4d0(void *);
extern void FUN_002caaf0(void *, s32);
extern void FUN_002e8960(void *);
extern f32 sqrtf(f32);
typedef struct { s32 v; } Counter;
extern Counter D_003F9B84;
extern f32 D_003FBCD4;
asm(".extern D_003F9B84, 4");

static inline f32 dist_xy(V3 *a, V3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    return sqrtf(dx * dx + dy * dy);
}

static inline V3 get_pos(Obj *self)
{
    VEnt *e = &self->vt[1];
    return *e->f((char *)self + e->d);
}

void FUN_002e7a78(Obj *self)
{
    FUN_002cb640(self, &self->goal, 60.0f);
    D_003F9B84.v++;
    {
        V3 *g = &self->goal;
        V3 pos = get_pos(self);
        if (dist_xy(&pos, g) <= D_003FBCD4) {
            FUN_002cc2f0(self);
            FUN_002cb8b0(self);
            FUN_002e97a0(self);
        } else if (FUN_002cb490(self) && D_003F9B84.v >= 6) {
            FUN_002cb4d0(self);
            FUN_002caaf0(self, 3);
            FUN_002e8960(self);
        }
    }
}
