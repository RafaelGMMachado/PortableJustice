#include "../include/function_names.h"
typedef short s16;
typedef int s32;
typedef float f32;

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Info {
    char pad0[0x24];
    f32 x;
    f32 y;
    f32 z;
} Info;

typedef struct VEnt {
    s16 d;
    s16 pad;
    f32 (*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    char pad0[0xC];
    Obj *obj;
} Self;

extern s32 D_003FAC1C;
extern void *lib_memset(void *, s32, s32);
extern void FUN_00259510(Obj *, Info *);
extern void face_sprite_add(V3 *, f32, f32, s32, s32, s32, s32, s32, s32, s32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

/* Desenha a barra/marcador acima do objeto (metade da altura somada ao z). */
void EffectHyperCube_v1(Self *self)
{
    Info info;
    V3 pos;

    lib_memset(&info, 0, 0x30);
    FUN_00259510(self->obj, &info);
    v3_set(&pos, info.x, info.y, 0.0f);
    pos.z = info.z + self->obj->vt[7].fn((char *)self->obj + self->obj->vt[7].d) * 0.5f;
    face_sprite_add(&pos, 10.0f, 35000.0f, 0xFA, 0xBE, 0x32, 0x48, D_003FAC1C, 0, 2);
}
