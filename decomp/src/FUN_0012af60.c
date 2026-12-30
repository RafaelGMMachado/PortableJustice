/* Fabrica: cria o item (FUN_0012b090, 0x20 bytes) e poe na lista do ator. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct VEntry__FUN_0012d858 {
    s16 d;
    s16 pad;
    void *f;
} VEntry__FUN_0012d858;

typedef struct Obj__FUN_0012d858 {
    VEntry__FUN_0012d858 *vt;
} Obj__FUN_0012d858;

typedef struct Item__FUN_0012d858 {
    s32 f0;
    s32 f4;
    VEntry__FUN_0012d858 *vt;
} Item__FUN_0012d858;

typedef Obj__FUN_0012d858 *(*GetListFn__FUN_0012d858)(void *);
typedef s32 (*FindFn__FUN_0012d858)(void *, void *);
typedef s32 (*AddFn__FUN_0012d858)(void *, Item__FUN_0012d858 *);
typedef void (*DtorFn__FUN_0012d858)(void *, s32);

extern void *EffectExplodeOnDeath_type(void);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern Item__FUN_0012d858 *EffectExplodeOnDeath_construct(void *, Obj__FUN_0012d858 *, f32, f32, s32, s32);
#else
extern Item__FUN_0012d858 *EffectExplodeOnDeath_construct(void *, Obj__FUN_0012d858 *, s32, long long, f32, f32);
#endif

#define VENT(o, off) ((VEntry__FUN_0012d858 *)((char *)(o)->vt + (off)))
#define GETLIST(o) (((GetListFn__FUN_0012d858)VENT(o, 0x150)->f)((char *)(o) + VENT(o, 0x150)->d))

static inline s32 List_add(Obj__FUN_0012d858 *l, Item__FUN_0012d858 *p)
{
    return ((AddFn__FUN_0012d858)VENT(l, 0x10)->f)((char *)l + VENT(l, 0x10)->d, p);
}

s32 FUN_0012af60(Obj__FUN_0012d858 *self, f32 x, f32 y, s32 a, TargetMask b)
{
    Item__FUN_0012d858 *p = 0;
    Obj__FUN_0012d858 *l;
    s32 r;

    l = GETLIST(self);
    {
        VEntry__FUN_0012d858 *e = VENT(l, 0x20);
        char *o = (char *)l + e->d;

        r = ((FindFn__FUN_0012d858)e->f)(o, EffectExplodeOnDeath_type());
    }
    if (!r) {
#ifdef __mips__
        p = EffectExplodeOnDeath_construct(FUN_0017b380(0x20), self, x, y, a, b);
#else
        p = EffectExplodeOnDeath_construct(FUN_0017b380(0x20), self, a, b, x, y);
#endif
        if (List_add(GETLIST(self), p))
            return 1;
    }
    if (p != 0)
        ((DtorFn__FUN_0012d858)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    return 0;
}
