#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Item { char p0[8]; VE *vt; char pC[0x10]; s32 f1C; } Item;

extern void *FUN_0017b380(s32);
#ifdef __mips__
extern Item *EffectScale_construct(void *, Obj *, f32, f32, s32, s32);
#else
extern Item *EffectScale_construct(void *, Obj *, s32, s32, f32, f32);
#endif
extern void *EffectScale_type(void);

static inline Obj *get_list(Obj *a)
{
    VE *e = &a->vt[42];
    return ((Obj *(*)(void *))e->fn)((char *)a + e->delta);
}

static inline void item_delete(Item *p)
{
    VE *e = &p->vt[21];
    ((void (*)(void *, s32))e->fn)((char *)p + e->delta, 3);
}

s32 FUN_001230f0(Obj *self, f32 x, f32 y, s32 a, s32 b)
{
    Item *p;

    {
        Obj *l = get_list(self);
        VE *e = &l->vt[4];
        char *t = (char *)l + e->delta;
        Item *found = ((Item *(*)(void *, void *))e->fn)(t, EffectScale_type());

        if (found && found->f1C == b) {
            item_delete(found);
        }
    }
#ifdef __mips__
    p = EffectScale_construct(FUN_0017b380(0x20), self, x, y, a, b);
#else
    p = EffectScale_construct(FUN_0017b380(0x20), self, a, b, x, y);
#endif
    {
        Obj *l = get_list(self);
        VE *e = &l->vt[2];

        if (!((s32 (*)(void *, Item *))e->fn)((char *)l + e->delta, p)) {
            if (p) {
                item_delete(p);
            }
            return 0;
        }
    }
    return 1;
}
