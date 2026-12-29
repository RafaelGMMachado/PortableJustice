#include "../include/function_names.h"
#include "../include/common.h"

struct Obj132830;

typedef struct VTY132830 {
    char pad0[0x10];
    s16 d10;
    s16 pad12;
    s32 (*f14)(void *, void *);
} VTY132830;

typedef struct Obj132830 {
    VTY132830 *vt;
} Obj132830;

typedef struct VTX132830 {
    char pad0[0x150];
    s16 d150;
    s16 pad152;
    Obj132830 *(*f154)(void *);
} VTX132830;

typedef struct VTD132830 {
    char padA8[0xA8];
    s16 dA8;
    s16 padAA;
    void (*fAC)(void *, s32);
} VTD132830;

typedef struct S132830 {
    char pad0[8];
    VTD132830 *vt;
} S132830;

typedef struct O132830 {
    VTX132830 *vt;
    char pad4[0x784 - 4];
    s32 f784;
} O132830;

extern void *FUN_0017b380(s32);
extern S132830 *EffectAquamanBlock_construct(void *, void *);

s32 FUN_00132830(O132830 *o) {
    S132830 *s = 0;
    if (o->f784 == 0xF) {
        Obj132830 *x;
        s = EffectAquamanBlock_construct(FUN_0017b380(0x10), o);
        x = o->vt->f154((char *)o + o->vt->d150);
        if (x->vt->f14((char *)x + x->vt->d10, s) != 0)
            return 1;
    }
    if (s != 0)
        s->vt->fAC((char *)s + s->vt->dA8, 3);
    return 0;
}
