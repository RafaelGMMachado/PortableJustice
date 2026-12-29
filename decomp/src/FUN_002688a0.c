#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;

struct Self {
    Obj o;
    char p4[0x58];
    Obj sub;          /* 0x5C */
};

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00181e88(void *);

#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

/* leitura do fluxo: o cursor avanca antes da carga (lw -4) */
#define RD(T, p) ((p)++, *(T *)((p) - 1))

s32 TileActor_v27(struct Self *self, s32 *data)
{
    s32 *start = data;

    {
        Obj *o = VC(Obj *, self, 39);
        VE *e = &o->vt[9];
        ((void (*)(void *, s32))e->fn)((char *)o + e->delta, RD(s32, data));
    }
    {
        Obj *o = VC(Obj *, self, 41);
        VE *e = &o->vt[10];
        char *t = (char *)o + e->delta;
        f32 f = VC(f32, VC(Obj *, self, 41), 9);
        f32 k = RD(f32, data);
        ((void (*)(void *, f32))e->fn)(t, f * k);
    }
    if (RD(s32, data) == 0x12) {
        Obj *s = &self->sub;
        VE *e = &s->vt[5];
        ((void (*)(void *, void *, s32))e->fn)((char *)s + e->delta, self, 0x12);
        FUN_00188fd0(self, actor_get_flags(self) | 0x2A00200);
        FUN_00181e88(self);
    }
    return (char *)data - (char *)start;
}
