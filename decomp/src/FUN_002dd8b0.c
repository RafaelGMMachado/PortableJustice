/* FUN_002dd8b0: preenche uma mensagem de animacao (vetor zerado e tempo limitado pela
 * duracao do clipe) e a repassa. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 index; Obj *(*fn)(void *); } VObj;
typedef struct { s16 delta; s16 index; f32 (*fn)(void *); } VFlt;

typedef struct Self {
    Obj base;
    char pad4[0x484];
    s32 state;
    char pad48C[0x18];
    s32 f4A4;
    char pad4A8[8];
    s32 f4B0;
} Self;

typedef struct Msg {
    char pad0[8];
    f32 time;
    char padC[4];
    s32 f10;
    V3 v;
} Msg;

extern void ScriptActor_v30(Self *, Msg *);

static inline Obj *vobj(Obj *o, s32 off) {
    VObj *e = (VObj *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline f32 vflt(Obj *o, s32 off) {
    VFlt *e = (VFlt *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void boss_Darkseid_v30(Self *self, Msg *msg) {
    V3 zero;
    f32 dur;
    f32 t;
    f32 left;
    f32 k;

    if (self->f4B0 == 0) {
        msg->time = 0.0f;
    }
    v3_set(&zero, 0.0f, 0.0f, 0.0f);
    msg->v = zero;
    msg->f10 = 0;
    dur = vflt(vobj(&self->base, 0x148), 0x58);
    t = msg->time;
    k = 2.0f;
    left = dur - t;
    if (left < k) {
        s32 s = self->state;

        if ((u32)(s - 10) < 4 || s == 4) {
            t = dur - k;
        } else {
            f32 k2 = 1.0f;
            if (left < k2 && self->f4A4 != 4) {
                t = dur - k2;
            }
        }
    }
    if (t < 0.0f) {
        t = 0.0f;
    }
    msg->time = t;
    ScriptActor_v30(self, msg);
}
