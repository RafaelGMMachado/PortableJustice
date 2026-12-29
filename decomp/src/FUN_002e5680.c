/* FUN_002e5680: construtor de classe derivada (base FUN_002c0190) com duas matrizes [2][50] de vetores. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    void *vtbl;             /* 0x000 */
    char pad4[0x484];
    V3 v488;                /* 0x488 */
    s32 f494;
    s32 f498;
    s32 f49C;
    s32 f4A0;
    s32 f4A4;
    V3 v4A8;                /* 0x4A8 */
    V3 v4B4;                /* 0x4B4 */
    V3 v4C0;                /* 0x4C0 */
    f32 f4CC;
    f32 f4D0;
    s32 f4D4;
    s32 pad4D8;
    s32 f4DC;
    s32 pad4E0;
    s32 f4E4;
    V3 a4E8[2][50];         /* 0x4E8 */
    V3 a998[2][50];         /* 0x998 */
    char padE48[0x12F8 - 0xE48];
    s32 f12F8;              /* 0x12F8 */
    s32 f12FC;
    s32 f1300;
    s32 f1304;
} Obj;

extern void ScriptActor_construct(Obj *self, void *owner, BYREF(V3) pos, s16 kind, void *env);
extern s32 FUN_0013bc30(Obj *self, s32 a, s32 b, s32 c);
extern char D_003C4910[];

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_array(V3 (*row)[50]) {
    s32 i = 1;

    do {
        V3 *p = *row;
        s32 j = 49;

        do {
            v3_set(p, 0.0f, 0.0f, 0.0f);
            p++;
            j--;
        } while (j != -1);
        row++;
        i--;
    } while (i != -1);
}

Obj *boss_FlyingHead_construct(Obj *self, void *owner, BYREF_PARAM(V3, pos), s16 kind, void *env) { BYREF_LOCAL(V3, pos)
    ScriptActor_construct(self, owner, BYREF_ARG(pos), kind, env);
    self->v488.x = 0.0f;
    self->v488.y = 0.0f;
    self->vtbl = D_003C4910;
    self->v488.z = 0.0f;
    self->f494 = 0;
    self->f498 = 0;
    self->f49C = 0;
    self->f4A0 = 0;
    self->f4A4 = 0;
    v3_set(&self->v4A8, 0.0f, 0.0f, 0.0f);
    v3_set(&self->v4B4, 0.0f, 0.0f, 0.0f);
    v3_set(&self->v4C0, 0.0f, 0.0f, 0.0f);
    self->f4CC = 1.0f;
    self->f4D0 = 1.0f;
    self->f4D4 = 0;
    self->f4DC = 0;
    self->f4E4 = 0;
    v3_array(self->a4E8);
    v3_array(self->a998);
    self->f12F8 = -1;
    self->f12FC = -1;
    self->f1300 = -1;
    self->f1304 = -1;
    FUN_0013bc30(self, 1, 1, 1);
    return self;
}
