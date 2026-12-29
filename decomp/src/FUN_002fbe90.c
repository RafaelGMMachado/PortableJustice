/* Hypothesis: FUN_002fbe90(self): when flag 0x40000 is set, gets a bone position and spawns an
   effect there; then forwards to a sub-object and to FUN_00256c10. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct M {
    s32 m[9];
    V3 t;
} M;

typedef struct Self {
    VEnt *vt;
    char pad4[0x290 - 4];
    u64 flags;              /* 0x290 */
} Self;

extern void FUN_0017e1f0(void *, void *, u32, V3 *, V3 *);
extern void *lib_memset(void *, s32, s32); /* memset */
extern void FUN_00259510(Self *, M *);
extern void FUN_00142640(V3 *, M *, V3 *);
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern void FUN_00256c10(Self *, s32, s32, s32);
extern s32 D_003FAC0C;

static inline void clear_m(M *m)
{
    lib_memset(m, 0, 0x30);
}

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void *vcall(void *o, s32 n)
{
    VEnt *e = &((Obj *)o)->vt[n];

    return e->f((char *)o + e->d);
}

void boss_TheKeyGrenade_v24(Self *self)
{
    if (self->flags & 0x40000) {
        V3 pos;
        V3 dir;
        M buf;

        v3_zero(&pos);
        v3_zero(&dir);
        FUN_0017e1f0(vcall(vcall(self, 39), 2), vcall(vcall(vcall(self, 36), 8), 11), 0, &pos, &dir);
        clear_m(&buf);
        FUN_00259510(self, &buf);
        FUN_00142640(&pos, &buf, &pos);
        face_sprite_add(BYREF_ARG(pos), 0.0f, 3000.0f, 0xFF, 0, 0, 0x80, D_003FAC0C, 0, 0);
    }
    vcall(vcall(self, 42), 7);
    FUN_00256c10(self, 0, 1, 1);
}
