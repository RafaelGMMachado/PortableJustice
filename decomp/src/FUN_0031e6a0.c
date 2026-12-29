/* Construtor derivado do C++ (hipótese): base FUN_00188550, liga as flags e copia a posição para o
 * global D_004D5B00. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; V3 *(*fn)(void *); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct G { char p0[0xC]; s32 x, y, z; } G;

extern char D_003C7540[];
extern G D_004D5B00;
extern void GameObject_construct_00188550(Obj *, s32, V3 *, s32);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);

static __inline__ V3 *pos_of(Obj *o)
{
    VEnt *e = &o->vt[1];
    return e->fn((char *)o + e->delta);
}

Obj *charDirectional_Light_construct(Obj *self, V3 *pos)
{
    V3 t = *pos;

    GameObject_construct_00188550(self, 0, &t, 0);
    self->vt = (VEnt *)D_003C7540;
    FUN_00188fd0(self, actor_get_flags(self) | 0x200200);
    D_004D5B00.x = (s32)(pos_of(self)->x * 0.5f);
    D_004D5B00.y = (s32)(pos_of(self)->y * 0.5f);
    D_004D5B00.z = (s32)(pos_of(self)->z * 0.5f);
    return self;
}
