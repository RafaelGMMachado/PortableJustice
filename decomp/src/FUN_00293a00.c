#include "../include/function_names.h"
#include "../include/common.h"

struct Obj293a00;

typedef struct Ent293a00 {
    s16 d;
    s16 pad;
    void *fn;
} Ent293a00;

typedef struct VT293a00 {
    char pad0[0x50];
    s16 d50;
    s16 pad52;
    void (*f54)(void *, f32);
    char pad58[0x78 - 0x58];
    s16 d78;
    s16 pad7A;
    f32 (*f7C)(void *);
    Ent293a00 e80;
    char pad88[0x118 - 0x88];
    s16 d118;
    s16 pad11A;
    struct Obj293a00 *(*f11C)(void *);
} VT293a00;

typedef struct Obj293a00 {
    VT293a00 *vt;
} Obj293a00;

typedef struct Top293a00 {
    Obj293a00 *p;
} Top293a00;

void GuardianLauncherEffect_v2(Top293a00 *self) {
    Obj293a00 *q;
    Obj293a00 *p;
    char *s0;
    Ent293a00 *e;
    q = self->p->vt->f11C((char *)self->p + self->p->vt->d118);
    q->vt->f54((char *)q + q->vt->d50, -10.0f);
    p = self->p;
    s0 = (char *)p + p->vt->e80.d;
    e = &p->vt->e80;
    ((void (*)(void *, f32))e->fn)(s0, p->vt->f7C((char *)p + p->vt->d78) * 0.7f);
}
