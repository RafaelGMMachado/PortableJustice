/* Hipotese: FUN_0030a618(self, frame) atualiza um golpe: anima, dispara o efeito uma vez, desconta o
   tempo restante e marca o fim. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Frame {
    s32 f0;
    s32 target;         /* 0x4: handle */
    f32 dt;             /* 0x8 */
    s32 fC;
    s32 flags;          /* 0x10 */
} Frame;

typedef struct Sub {
    char p0[0x1C];
    f32 left;           /* 0x1C */
} Sub;

typedef struct Self {
    VEnt *vt;
    char p4[0x58 - 4];
    s8 st[2];           /* 0x58 */
    char p5A[0xD8 - 0x5A];
    Sub sub;            /* 0xD8 */
} Self;

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void *handle_target(s32 *);
extern void effect_on_fire_add(void *, s32, void *);
extern void *FUN_0030a9e0(Self *, s32);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern void *FUN_0030be48(void);
extern void FUN_0011dd38(void *, f32, s32, s32, s32, s32, s32);

#define VT(o, n) (&((Obj *)(o))->vt[n])
#define VTHIS(o, e) ((void *)((char *)(o) + (e)->d))
#define VCALL(T, o, n) ({ void *o_ = (o); VEnt *e_ = VT(o_, n); ((T (*)(void *))e_->f)(VTHIS(o_, e_)); })

typedef void (*UpdFn)(void *, void *);

void boss_WMLeader_v30(Self *self, Frame *frame)
{
    s8 *st;
    Sub *sub;

    if (actor_get_flags(self) & 0x800000)
        return;
    if (frame->flags & 0x10)
        effect_on_fire_add(self, 0x78, handle_target(&frame->target));
    st = self->st;
    {
        void *o = VCALL(void *, self, 42);
        VEnt *e = VT(o, 9);

        ((UpdFn)e->f)(VTHIS(o, e), frame);
    }
    if ((self->st[0] == 2 || self->st[0] == 0) && st[1] == -1) {
        void *res = FUN_0030a9e0(self, frame->flags);

        if (res)
            FUN_00106938(VCALL(void *, VCALL(void *, VCALL(void *, self, 36), 8), 11), res, 0x800, 0.05f, 0.1f);
    }
    asm("" : : "r"(frame->flags & 0x10));
    if (handle_target(&frame->target) == FUN_0030be48()) {
        frame->dt *= 20.0f;
        FUN_0011dd38(self, 0.0f, 0xB4, 0, 0xFF, 0x64, 0x78);
    }
    sub = &self->sub;
    sub->left -= frame->dt;
    if (sub->left <= 0.0f) {
        st[1] = 1;
        FUN_00188fd0(self, actor_get_flags(self) | 0x800200);
    }
}
