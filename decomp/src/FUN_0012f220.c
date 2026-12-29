#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VT12f220 {
    char pad0[0xA8];
    s16 delta;
    s16 padAA;
    void (*fn)(void *, s32);
} VT12f220;

typedef struct P12f220 {
    char pad[0x784];
    s32 f784;
    char pad788[4];
    s32 f78C;
} P12f220;

typedef struct O12f220 {
    char pad0[4];
    s32 h4;
    VT12f220 *vt;
    s32 fC;
    s32 f10;
} O12f220;

extern P12f220 *handle_target(void *);

s32 EffectFlashBlock_v2(O12f220 *o) {
    P12f220 *p = handle_target(&o->h4);
    s32 r;
    s32 t;
    r = 0;
    if (!(o->fC & 1) || (p->f784 ^ 0xF) != 0 || ((t = p->f78C), ~t != 0 && (t ^ 0xF) != 0))
        r = 1;
    if (r != 0) {
        if (o != 0)
            o->vt->fn((char *)o + o->vt->delta, 3);
        return 0;
    }
    o->f10 = o->f10 - 1;
    return 1;
}
