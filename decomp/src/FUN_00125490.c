#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef struct V3 {
    float x, y, z;
} V3;

typedef struct Timer {
    int start;
    float len;
} Timer;

typedef struct Obj {
    char pad0[8];
    char *vt;
    float fC;
    Timer timer;
    V3 f18;
    V3 f24;
    int f30;
    int f34;
} Obj;

extern char D_003B4D00[];
/* O construtor base ignora o segundo argumento (já está em a1; não gera código). */
extern void Effect_construct(void *, int);
extern void FUN_003837c8(Timer *, float);

Obj *EffectHydrantWaterSpray_construct(Obj *self, int a1, BYREF_PARAM(V3, a), BYREF_PARAM(V3, b))
{ BYREF_LOCAL(V3, a) BYREF_LOCAL(V3, b)
    Effect_construct(self, a1);
    self->vt = D_003B4D00;
    self->fC = 6.0f;
    FUN_003837c8(&self->timer, 0.0f);
    self->f18 = a;
    self->f24 = b;
    self->f34 = -1;
    self->f30 = 0;
    return self;
}
