#include "../include/function_names.h"
#include "../include/common.h"

struct Obj11b680;

typedef struct VT11b680 {
    char pad0[0x58];
    s16 d58;
    s16 pad5A;
    void (*f5C)(void *, s32);
    char pad60[0xA8 - 0x60];
    s16 dA8;
    s16 padAA;
    void (*fAC)(void *, s32);
    char padB0[0x138 - 0xB0];
    s16 d138;
    s16 pad13A;
    struct Obj11b680 *(*f13C)(void *);
} VT11b680;

typedef struct Obj11b680 {
    VT11b680 *vt;
} Obj11b680;

typedef struct O11b680 {
    char pad0[4];
    s32 h4;
    VT11b680 *vt;
    char padC[0x30 - 0xC];
    s32 f30;
    s32 f34;
} O11b680;

extern s32 D_003F736C;
extern int abs(int);
extern Obj11b680 *handle_target(void *);

void EffectOnFire_v1(O11b680 *o) {
    Obj11b680 *p;
    Obj11b680 *q;
    s32 d;
    p = handle_target(&o->h4);
    q = p->vt->f13C((char *)p + p->vt->d138);
    q->vt->f5C((char *)q + q->vt->d58, 0x3C);
    d = abs(o->f34 - D_003F736C);
    if (d >= 3) {
        o->f30 = o->f30 - 1;
        if (o->f30 <= 0) {
            if (o != 0)
                o->vt->fAC((char *)o + o->vt->dA8, 3);
        }
    }
}
