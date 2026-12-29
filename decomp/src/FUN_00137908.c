/* Fabrica: se o ator pode, cria o item (FUN_00137aa0, 0x338 bytes) e poe na lista do ator. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEntry__FUN_00137908 {
    s16 d;
    s16 pad;
    void *f;
} VEntry__FUN_00137908;

typedef struct Obj__FUN_00137908 {
    VEntry__FUN_00137908 *vt;
} Obj__FUN_00137908;

typedef struct Item__FUN_00137908 {
    s32 f0;
    s32 f4;
    VEntry__FUN_00137908 *vt;
} Item__FUN_00137908;

typedef Obj__FUN_00137908 *(*GetFn__FUN_00137908)(void *);
typedef s32 (*StateFn__FUN_00137908)(void *);
typedef s32 (*FindFn__FUN_00137908)(void *, void *);
typedef s32 (*AddFn__FUN_00137908)(void *, Item__FUN_00137908 *);
typedef void (*DtorFn__FUN_00137908)(void *, s32);

extern s64 actor_get_flags(Obj__FUN_00137908 *);
extern void *EffectWhirlpool_type(void);
extern void *FUN_0017b380(s32);
extern Item__FUN_00137908 *EffectWhirlpool_construct(void *, Obj__FUN_00137908 *, s32, s32, s32, f32, s32, s32, s32, s32);

#define VENT(o, off) ((VEntry__FUN_00137908 *)((char *)(o)->vt + (off)))
#define GET(o, off) (((GetFn__FUN_00137908)VENT(o, off)->f)((char *)(o) + VENT(o, off)->d))

static inline s32 List_add(Obj__FUN_00137908 *l, Item__FUN_00137908 *p)
{
    return ((AddFn__FUN_00137908)VENT(l, 0x10)->f)((char *)l + VENT(l, 0x10)->d, p);
}

static inline s32 Obj_state(Obj__FUN_00137908 *o)
{
    return ((StateFn__FUN_00137908)VENT(o, 0x98)->f)((char *)o + VENT(o, 0x98)->d);
}

s32 FUN_00137908(Obj__FUN_00137908 *self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g, s32 h, f32 time)
{
    Item__FUN_00137908 *p;
    Obj__FUN_00137908 *l;

    if (actor_get_flags(self) & ((s64)0x8000 << 23))
        return 0;
    if (Obj_state(self) & 0x1A)
        return 0;
    l = GET(self, 0x150);
    {
        VEntry__FUN_00137908 *v = VENT(l, 0x20);
        char *o = (char *)l + v->d;

        if (((FindFn__FUN_00137908)v->f)(o, EffectWhirlpool_type()))
            return 0;
    }
    p = EffectWhirlpool_construct(FUN_0017b380(0x338), self, a, b, c, time, d, e, g, h);
    if (List_add(GET(self, 0x150), p))
        return 1;
    if (p != 0)
        ((DtorFn__FUN_00137908)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    return 0;
}
