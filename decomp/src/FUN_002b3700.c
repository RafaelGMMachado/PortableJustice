#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 d; s16 i; void *(*f)(void *); } VEnt;
typedef struct { VEnt *vt; } Obj;

typedef struct {
    VEnt *vt;
    char pad004[0x250];
    s32 on;
    s32 handle;
    s32 f25C;
} Self;

extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void FUN_00106b78(void *, void *, s32);
extern void FUN_001a4038(s32);
extern char D_003E5AC0[];
extern char D_003E5AD0[];
extern char D_003E5AF0[];

static inline void *vcall(void *o, s32 slot)
{
    VEnt *e = &((Obj *)o)->vt[slot];
    return e->f((char *)o + e->d);
}

void BigFan_v34(Self *self, s32 on)
{
    if (on) {
        void *h;

        self->on = 1;
        h = lump_get_entry(D_003E5AC0, D_003E5AD0, 1);
        FUN_00106a88(0.1f, vcall(vcall(vcall(self, 36), 8), 11), h, 3);
    } else {
        void *h = lump_get_entry(D_003E5AC0, D_003E5AF0, 1);

        FUN_00106b78(vcall(vcall(vcall(self, 36), 8), 11), h, 6);
        self->on = 0;
        FUN_001a4038(self->handle);
        self->f25C = 0;
        self->handle = -1;
    }
}
