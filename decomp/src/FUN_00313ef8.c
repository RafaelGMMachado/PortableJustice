#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef s32 (*PFI)();
#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))

typedef struct Actor {
    char *vt;
    char pad4[0x4AC - 4];
    s32 prev;
    s32 state;
    s32 pad4b4;
    s32 timer;
} Actor;

typedef struct Item {
    s32 a;
    s32 b;
    char *vt;
} Item;

extern void *EffectLoopedSound_type(void);
extern void FUN_002cb4d0(Actor *);

static inline void *get_list(Actor *a)
{
    VE *e = VENT(a, 0x150);
    return e->f((char *)a + e->d);
}

static inline Item *find_item(Actor *a)
{
    void *obj = get_list(a);
    VE *e = VENT(obj, 0x20);
    char *self = (char *)obj + e->d;
    return (Item *)e->f(self, EffectLoopedSound_type());
}

void FUN_00313ef8(Actor *a)
{
    Item *it;

    a->timer = 0;
    a->prev = a->state;
    a->state = 2;
    FUN_002cb4d0(a);
    it = find_item(a);
    if (it != 0) {
        VE *e = (VE *)(it->vt + 0xA8);
        ((PFI)e->f)((char *)it + e->d, 3);
    }
}
