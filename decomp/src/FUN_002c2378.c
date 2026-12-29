/* FUN_002c2378 (casou 40/40): construtor de classe derivada (base FUN_002c0190), guarda a posição inicial. */
#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef short s16;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    void *vtbl;             /* 0x000 */
    char pad4[0x34];
    V3 pos;                 /* 0x038 */
    char pad44[0x488 - 0x44];
    s32 f488;               /* 0x488 */
    V3 home;                /* 0x48C */
    s32 f498;               /* 0x498 */
    s32 f49C;
    s32 f4A0;               /* 0x4A0 */
} Obj;

extern void ScriptActor_construct(Obj *self, void *owner, BYREF(V3) pos, s16 kind, s32 arg5);
extern void FUN_00181ce8(Obj *self);
extern s32 FUN_002c2498(Obj *self);
extern char D_003C3950[];

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

Obj *Superbot_construct(Obj *self, void *owner, BYREF_PARAM(V3, pos), s16 kind, s32 arg5) { BYREF_LOCAL(V3, pos)
    ScriptActor_construct(self, owner, BYREF_ARG(pos), kind, arg5);
    self->vtbl = D_003C3950;
    v3_set(&self->home, 0.0f, 0.0f, 0.0f);
    self->f4A0 = 0;
    FUN_00181ce8(self);
    self->f488 = FUN_002c2498(self);
    self->home = self->pos;
    self->f498 = 0;
    return self;
}
