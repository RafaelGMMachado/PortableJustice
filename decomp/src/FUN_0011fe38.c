#include "../include/function_names.h"
#include "../include/common.h"

struct VEnt { s16 delta; s16 index; void *(*fn)(); };
struct VObj { struct VEnt *vt; };
struct Obj2 { char pad[8]; struct VEnt *vt; };

s64 actor_get_flags(void *a0);
extern void *FUN_0017b380(s32 size);
extern void *EffectFunctionallyStunned_construct(void *mem, void *owner);

s32 FUN_0011fe38(struct VObj *o, s32 force)
{
    struct Obj2 *h;
    struct VObj *t;
    s32 r;

    if (force == 0) {
        if (actor_get_flags(o) & 0x200000000)
            return 0;
        if (actor_get_flags(o) & 0x4000000000)
            return 0;
    }
    if ((((s32 (*)())o->vt[0x98 / 8].fn)((char *)o + o->vt[0x98 / 8].delta) ^ 1) & 1)
        return 0;
    h = EffectFunctionallyStunned_construct(FUN_0017b380(0x70), o);
    t = o->vt[0x150 / 8].fn((char *)o + o->vt[0x150 / 8].delta);
    r = ((s32 (*)())t->vt[0x10 / 8].fn)((char *)t + t->vt[0x10 / 8].delta, h);
    if (r)
        return 1;
    if (h)
        h->vt[0xA8 / 8].fn((char *)h + h->vt[0xA8 / 8].delta, 3);
    return 0;
}
