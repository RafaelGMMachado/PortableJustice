/* Fabrica: se o ator aceita, cria o item (FUN_0013c118, 0x7C bytes) e poe na lista do ator. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEntry__FUN_0013bfd0 {
    s16 d;
    s16 pad;
    void *f;
} VEntry__FUN_0013bfd0;

typedef struct Obj__FUN_0013bfd0 {
    VEntry__FUN_0013bfd0 *vt;
} Obj__FUN_0013bfd0;

typedef struct Item__FUN_0013bfd0 {
    s32 f0;
    s32 f4;
    VEntry__FUN_0013bfd0 *vt;
} Item__FUN_0013bfd0;

typedef Obj__FUN_0013bfd0 *(*GetFn__FUN_0013bfd0)(void *);
typedef s32 (*TestFn__FUN_0013bfd0)(void *);
typedef s32 (*FindFn__FUN_0013bfd0)(void *, void *);
typedef s32 (*AddFn__FUN_0013bfd0)(void *, Item__FUN_0013bfd0 *);
typedef void (*DtorFn__FUN_0013bfd0)(void *, s32);

extern void *EffectIceCube_type(void);
extern void *FUN_0017b380(s32);
extern Item__FUN_0013bfd0 *EffectIceCube_construct(void *, Obj__FUN_0013bfd0 *, s32, s32, s32);

#define VENT(o, off) ((VEntry__FUN_0013bfd0 *)((char *)(o)->vt + (off)))
#define GET(o, off) (((GetFn__FUN_0013bfd0)VENT(o, off)->f)((char *)(o) + VENT(o, off)->d))

static inline s32 List_add(Obj__FUN_0013bfd0 *l, Item__FUN_0013bfd0 *p)
{
    return ((AddFn__FUN_0013bfd0)VENT(l, 0x10)->f)((char *)l + VENT(l, 0x10)->d, p);
}

static inline s32 Obj_test(Obj__FUN_0013bfd0 *o)
{
    return ((TestFn__FUN_0013bfd0)VENT(o, 0x10)->f)((char *)o + VENT(o, 0x10)->d);
}

s32 FUN_0013bfd0(Obj__FUN_0013bfd0 *self, s32 a, s32 b, s32 c)
{
    Item__FUN_0013bfd0 *p;
    Obj__FUN_0013bfd0 *l;

    if (a != 0 && Obj_test(GET(self, 0x138))) {
        l = GET(self, 0x150);
        {
            VEntry__FUN_0013bfd0 *e = VENT(l, 0x20);
            char *o = (char *)l + e->d;

            if (((FindFn__FUN_0013bfd0)e->f)(o, EffectIceCube_type()))
                return 0;
        }
        p = EffectIceCube_construct(FUN_0017b380(0x7C), self, a, b, c);
        if (List_add(GET(self, 0x150), p))
            return 1;
        if (p != 0)
            ((DtorFn__FUN_0013bfd0)VENT(p, 0xA8)->f)((char *)p + VENT(p, 0xA8)->d, 3);
    }
    return 0;
}
