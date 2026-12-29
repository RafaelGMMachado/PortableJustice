/* Hypothesis: FUN_00305700(self, frame) is an update: plays an animation the first time, then counts
   down the time at +0x46C by frame->dt and flags the object as finished when it runs out. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef void (*UpdFn)(void *, void *);

typedef struct Frame {
    s32 f0;
    s32 f4;
    f32 dt;                /* 0x08 */
} Frame;

typedef struct Sub {
    char pad0[0x1C];
    f32 left;              /* 0x1C */
} Sub;

typedef struct Self {
    VEnt *vt;
    char pad4[0x58 - 4];
    s8 st[2];              /* 0x58 */
    char pad5A[0x450 - 0x5A];
    Sub sub;               /* 0x450 */
    char pad470[0x480 - 0x470];
    s32 f480;              /* 0x480 */
} Self;

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_0039bc38(char *, Frame *);
extern void *FUN_00305b20(Self *, char *);
extern void FUN_00106938(void *, void *, s32, f32, f32);

static inline void *vcall(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return e->f((char *)o + e->d);
}

void boss_Guardian_v30(Self *self, Frame *frame)
{
    if (self->f480 != 0 && (actor_get_flags(self) & 0x800000) == 0) {
        s8 *st = self->st;
        void *o = vcall(self, 42);
        VEnt *e = &((Obj *)o)->vt[9];
        Sub *sub;

        ((UpdFn)e->f)((char *)o + e->d, frame);
        FUN_00188fd0(self, actor_get_flags(self) | 0x400000);
        if (self->st[0] == 0 && st[1] == -1) {
            char buf[0x30];
            void *res;

            FUN_0039bc38(buf, frame);
            res = FUN_00305b20(self, buf);
            FUN_00106938(vcall(vcall(vcall(self, 36), 8), 11), res, 0x800, 0.1f, 0.1f);
        }
        sub = &self->sub;
        sub->left -= frame->dt;
        if (sub->left <= 0.0f) {
            st[1] = 1;
            FUN_00188fd0(self, actor_get_flags(self) | 0x800000);
        }
    }
}
