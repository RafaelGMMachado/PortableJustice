/* FUN_00272318: pisca tres luzes do objeto em ritmos diferentes (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct VE {
    s16 delta;
    s16 index;
    void *fn;
} VE;

typedef struct Sub {
    VE *vt;
} Sub;

typedef struct Lamp {
    char pad[0x30];
} Lamp;

typedef struct Self {
    VE *vt;
    char pad4[0x224];
    Lamp l0;            /* 0x228 */
    Lamp l1;            /* 0x258 */
    Lamp l2;            /* 0x288 */
    s32 t0;             /* 0x2B8 */
    s32 t1;             /* 0x2BC */
    s32 t2;             /* 0x2C0 */
    V3 p0;              /* 0x2C4 */
    V3 p1;              /* 0x2D0 */
} Self;

typedef Sub *(*GetFn)(void *);
typedef s32 (*TestFn)(void *);

extern struct { u32 v; } D_003FAA5C;

extern void BreakableCar_v23(Self *);
extern void StandardModel_v11(Lamp *, u32);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, u32, s32, s32);

#define VCALL(T, o, n) (((T)(o)->vt[n].fn)((char *)(o) + (o)->vt[n].delta))

void PoliceCar_v23(Self *self)
{
    Sub *s;
    Sub *a;
    Sub *b;
    V3 p;

    BreakableCar_v23(self);
    s = VCALL(GetFn, self, 39);
    if (VCALL(TestFn, s, 8))
        return;
    self->t0++;
    self->t1++;
    self->t2++;
    if (self->t0 >= 0x19) {
        a = VCALL(GetFn, self, 38);
        if (!VCALL(TestFn, a, 10)) {
            p = self->p0;
            face_sprite_add(&p, 10.0f, 30000.0f, 0xFF, 0x32, 0x32, 0x28, D_003FAA5C.v, 0, 2);
        }
        StandardModel_v11(&self->l0, 0xFFFFFF);
    }
    if (self->t0 >= 0x32) {
        StandardModel_v11(&self->l0, 0);
        self->t0 = 0;
    }
    if (self->t1 >= 0x19) {
        b = VCALL(GetFn, self, 38);
        if (!VCALL(TestFn, b, 10)) {
            p = self->p1;
            face_sprite_add(&p, 10.0f, 30000.0f, 0x32, 0x32, 0xFF, 0x28, D_003FAA5C.v, 0, 2);
        }
        StandardModel_v11(&self->l1, 0xFFFFFF);
    }
    if (self->t1 >= 0x32) {
        StandardModel_v11(&self->l1, 0);
        self->t1 = 0;
    }
    if (self->t2 >= 0x14)
        StandardModel_v11(&self->l2, 0xFFFFFF);
    if (self->t2 == 0x32) {
        StandardModel_v11(&self->l2, 0);
        self->t2 = 0;
    }
}
