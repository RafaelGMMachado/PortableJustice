/* Hipotese: FUN_002e74d8(self, m) ajusta o comando de movimento m conforme o alvo travado. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Move {
    s32 pad0;
    s32 target;         /* 0x4: handle */
    f32 speed;          /* 0x8 */
    s32 padC;
    s32 flags;          /* 0x10 */
    V3 dir;             /* 0x14 */
} Move;

typedef struct Self {
    char p0[0x488];
    s32 f488;           /* 0x488 */
    char p48C[0x10];
    s32 f49C;           /* 0x49C */
    s32 f4A0;           /* 0x4A0 */
    s32 f4A4;           /* 0x4A4 */
    s32 f4A8;
    s32 state;          /* 0x4AC */
} Self;

extern V3 D_004D5838;
extern char D_003E8390[];
extern char D_003E83A0[];

extern void FUN_002e77e0(Self *self);
extern Obj *handle_target(s32 *handle);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern s32 FUN_002ca5a0(Self *self, V3 *pos);
extern void ScriptActor_v30(Self *self, Move *m);
extern s32 FUN_002caf98(Self *self, char *name);
extern void FUN_002cae10(Self *self, char *name);

static inline V3 *get_pos(Obj *o)
{
    VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

void boss_GorillaGrodd_v30(Self *self, Move *m)
{
    if (self->f4A0 || self->state == 2) {
        FUN_002e77e0(self);
        self->f4A0 = 0;
        return;
    }
    if (self->f4A4 && (actor_get_flags(handle_target(&m->target)) & 0x100000)
        && FUN_002ca5a0(self, get_pos(handle_target(&m->target))) < 0x5B) {
        FUN_00188fd0(self, actor_get_flags(self) | 0x400000);
        m->speed *= 0.5f;
        m->dir = D_004D5838;
        m->flags &= 0x83FFFFFF;
        ScriptActor_v30(self, m);
        if (FUN_002caf98(self, D_003E8390))
            FUN_002cae10(self, D_003E83A0);
    } else if (self->f49C) {
        m->dir = D_004D5838;
    } else {
        if (self->f488)
            m->speed *= 0.3f;
        m->flags &= 0x83FFFFFF;
        m->dir = D_004D5838;
        ScriptActor_v30(self, m);
    }
}
