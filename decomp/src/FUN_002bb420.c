#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Derived {
    s32 a;
    s32 b;
    void *vt;
    u16 x12;
    u16 x14;
    u8 x16;
} Derived;

typedef struct Self {
    char p0[8];
    Derived cur;            /* 0x08 */
    Derived prev;           /* 0x1C */
    char p30[4];
    s32 state;              /* 0x34 */
} Self;

extern char D_003B57F0[];
extern s32 FUN_00253da0(void *actor);
extern void FUN_0019d108(Derived *d, s32 v);
extern void FUN_0019d150(Derived *d);
extern s64 actor_get_flags(void *actor);
extern void FUN_00188fd0(void *actor, s64 flags);
extern void ScriptFunction_construct_0019d000(Derived *d);
extern void FUN_0019d0c0(Derived *d, Derived *s);
extern void ScriptFunction_destroy(Derived *d, s32 flags);

static inline void derived_ctor(Derived *d)
{
    ScriptFunction_construct_0019d000(d);
    d->vt = D_003B57F0;
    d->x12 = 0;
    d->x14 = 0;
    d->x16 = 0;
}

static inline void derived_assign(Derived *d, Derived *s)
{
    FUN_0019d0c0(d, s);
    d->x12 = s->x12;
    d->x14 = s->x14;
    d->x16 = s->x16;
}

static inline void derived_dtor(Derived *d)
{
    d->vt = D_003B57F0;
    ScriptFunction_destroy(d, 2);
}

void StandardAction_v1(Self *self, void *actor)
{
    Derived t;
    Derived *cur = &self->cur;

    if (cur->b != 0x7FFFFFFF) {
        s32 state = self->state;

        FUN_0019d108(cur, FUN_00253da0(actor));
        FUN_0019d108(cur, -1);
        FUN_0019d108(cur, 0);
        FUN_0019d108(cur, state);
        FUN_0019d150(cur);
    }
    if (self->state & 0x204)
        FUN_00188fd0(actor, actor_get_flags(actor) & ~0x200);
    /* esconde do cc1 a origem de cur (sem codigo): sem isto ele sobe as leituras de t sobre os stores em cur */
    __asm__("" : "=r"(cur) : "0"(cur));
    derived_ctor(&t);
    derived_assign(cur, &t);
    derived_dtor(&t);
    derived_ctor(&t);
    derived_assign(&self->prev, &t);
    derived_dtor(&t);
    self->state = 1;
}
