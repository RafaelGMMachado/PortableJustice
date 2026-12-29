#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { s16 d; s16 i; void *(*f)(); } VE;
typedef struct { VE *vt; } Obj;
typedef struct { s32 a; s32 b; VE *vt; } Item;
extern void *EffectPlayerRegenerate_type(void);

static inline Obj *get_list(Obj *a) {
    VE *e = &a->vt[42];
    return (Obj *)e->f((char *)a + e->d);
}
static inline Item *find_item(Obj *a) {
    Obj *o = get_list(a);
    VE *e = &o->vt[4];
    char *t = (char *)o + e->d;
    return (Item *)e->f(t, EffectPlayerRegenerate_type());
}

void FUN_001c4ff0(Obj *self) {
    Item *it = find_item(self);
    if (it) {
        VE *vt = it->vt;
        VE *e = &vt[34];
        char *t = (char *)it + e->d;
        e->f(t, vt[31].f((char *)it + vt[31].d));
    }
}
