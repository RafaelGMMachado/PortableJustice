#include "../include/function_names.h"
#include "../include/common.h"

typedef void *(*VF)();
typedef struct { s16 d; s16 i; VF f; } VE;
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VCALL(o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); (void *)e_->f(o_ + e_->d); })

struct Base {
    s32 a;
    s32 b;
    void *vt;
};
struct Derived {
    s32 a;
    s32 b;
    void *vt;
    s16 x12;
    s16 x14;
    u8 x16;
};
struct Tbl;

typedef struct {
    s32 f00;
    s32 f04;
    const void *vt;
    s32 ticks;
} Self;

extern const char D_003B1CA8[];
extern char D_003B57F0[];
extern void Effect_construct(Self *, void *);
extern u64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, u64);
extern struct Tbl *FUN_0019d8e0(void);
extern void *FUN_00380ef8(void *);
extern void *FUN_0019db60(struct Tbl *, void *);
extern void ScriptFunction_construct_0019d028(struct Derived *, struct Base *);
extern void ScriptFunction_destroy(void *, s32);

Self *EffectHideAndSwitchToAction_construct(Self *self, void *actor, char *name, f32 secs)
{
    struct Derived x;
    struct Base tmp;
    struct Tbl *t;
    void *o;
    struct Base *tp;
    s32 k = 19;

    Effect_construct(self, actor);
    self->vt = D_003B1CA8;
    secs *= 60.0f;
    self->ticks = secs;
    FUN_00188fd0(actor, actor_get_flags(actor) | 0x200000);
    tp = &tmp;
    t = FUN_0019d8e0();
    o = FUN_0019db60(t, VCALL(FUN_00380ef8(VCALL(VCALL(actor, 0x140), 0x10)), 0x30));
    {
        char *o_ = (char *)o;
        VE *e_ = VENT(o_, 8);
        ((void (*)(struct Base *, char *, char *))e_->f)(tp, o_ + e_->d, name);
    }
    ScriptFunction_construct_0019d028(&x, tp);
    x.vt = D_003B57F0;
    x.x12 = 0;
    x.x14 = 0;
    x.x16 = k;
    ScriptFunction_destroy(tp, 2);
    {
        char *o_ = (char *)VCALL(VCALL(actor, 0x120), 0x38);
        VE *e_ = VENT(o_, 0x48);
        ((void (*)(char *, struct Derived *))e_->f)(o_ + e_->d, &x);
    }
    x.vt = D_003B57F0;
    ScriptFunction_destroy(&x, 2);
    return self;
}
