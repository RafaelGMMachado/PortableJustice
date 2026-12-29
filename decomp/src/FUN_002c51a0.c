/* FUN_002c51a0: atualizacao por quadro: envia mensagem a si mesmo, conta e despacha dois estados. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct Obj {
    char pad0[0x4B0];
    s32 state;              /* 0x4B0 */
    s32 sub;                /* 0x4B4 */
    s32 f4B8;               /* 0x4B8 */
    s32 f4BC;               /* 0x4BC */
} Obj;

typedef struct {
    Obj *from;              /* 0x00 */
    f32 scale;              /* 0x04 */
    V3 v;                   /* 0x08 */
    s16 id;                 /* 0x14 */
    s32 extra;              /* 0x18 */
} Msg;

extern void FUN_00258758(Obj *self, Msg *msg);
extern void FUN_002c5a20(Obj *self);
extern void FUN_002c58b8(Obj *self);
extern void FUN_002c5cd0(Obj *self);
extern void FUN_002c63e8(Obj *self);
extern void FUN_002c7140(Obj *self);
extern void FUN_002c74e8(Obj *self);
extern void FUN_002c76d0(Obj *self);
extern void FUN_002c7878(Obj *self);
extern void FUN_002c79c8(Obj *self);
extern void FUN_002c7b68(Obj *self);
extern void FUN_002c7b70(Obj *self);
extern void FUN_002c7e50(Obj *self);
extern void FUN_002c7ec0(Obj *self);
extern void FUN_002c7f10(Obj *self);
extern void FUN_002c7f60(Obj *self);
extern void FUN_002c81d8(Obj *self);
extern void FUN_002c88e8(Obj *self);
extern void FUN_002c8ae8(Obj *self);
extern void FUN_002c9290(Obj *self);
extern void FUN_002c9298(Obj *self);
extern void FUN_002c92a0(Obj *self);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void msg_init(Msg *m, Obj *from, f32 scale) {
    m->from = from;
    m->scale = scale;
    v3_set(&m->v, 0.0f, 0.0f, 0.0f);
    m->id = 0;
    m->extra = 0;
}

void boss_BigBrainiac_v23(Obj *self) {
    Msg msg;

    msg_init(&msg, self, 1.0f);
    FUN_00258758(self, &msg);
    self->f4B8++;
    self->f4BC++;
    switch ((u32)self->state) {
    case 0:
        FUN_002c81d8(self);
        break;
    case 2:
        FUN_002c88e8(self);
        break;
    case 3:
        FUN_002c8ae8(self);
        break;
    case 4:
        FUN_002c7140(self);
        break;
    case 5:
        FUN_002c5cd0(self);
        break;
    case 6:
        FUN_002c63e8(self);
        break;
    case 7:
        FUN_002c74e8(self);
        break;
    case 8:
        FUN_002c76d0(self);
        break;
    case 9:
        FUN_002c7878(self);
        break;
    case 10:
        FUN_002c9290(self);
        break;
    }
    switch ((u32)self->sub) {
    case 0:
        FUN_002c7b70(self);
        break;
    case 1:
        FUN_002c7e50(self);
        break;
    case 2:
        FUN_002c7ec0(self);
        break;
    case 3:
        FUN_002c7f10(self);
        break;
    case 4:
        FUN_002c7f60(self);
        break;
    case 5:
        FUN_002c7b68(self);
        break;
    }
    FUN_002c9298(self);
    FUN_002c92a0(self);
    FUN_002c79c8(self);
    FUN_002c58b8(self);
    FUN_002c5a20(self);
}
