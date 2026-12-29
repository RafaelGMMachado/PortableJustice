#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;

struct Self {
    Obj o;
    char p4[0x484];
    s32 state;        /* 0x488 */
    char p48C[0x3C];
    s32 f4C8;         /* 0x4C8 */
};

extern s32 D_003FAC0C;

extern void FUN_00259670(void *, u32, V3 *);
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern void FUN_002de200(void *);
extern void ScriptActor_v24(void *);

#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void boss_Darkseid_v24(struct Self *self)
{
    if (self->state == 9) {
        V3 a, b;

        v3_set(&a, 0.0f, 0.0f, 0.0f);
        v3_set(&b, 0.0f, 0.0f, 0.0f);
        FUN_00259670(self, 9, &a);
        FUN_00259670(self, 0x13, &b);
        face_sprite_add(BYREF_ARG(a), 10.0f, 1800.0f, 0xFF, 0x82, 0, 0xC8, D_003FAC0C, 0, 2);
        face_sprite_add(BYREF_ARG(b), 10.0f, 1800.0f, 0xFF, 0x82, 0, 0xC8, D_003FAC0C, 0, 2);
    }
    if (self->state != 0xF) {
        Obj *o = VC(Obj *, self, 39);
        VE *e = &o->vt[11];
        ((void (*)(void *, s32))e->fn)((char *)o + e->delta, self->f4C8);
    }
    FUN_002de200(self);
    ScriptActor_v24(self);
}
