/* FUN_002c0120: envia a mensagem padrao de escala 1; se ninguem tratar, encerra. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct Obj Obj;
typedef struct {
    Obj *from;
    f32 scale;
    V3 v;
    s16 id;
    s32 extra;
} Msg;

extern s32 FUN_00181f50(Obj *, s32);
extern s32 FUN_00258758(Obj *, Msg *);
extern void FUN_00181e88(Obj *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void msg_init(Msg *m, Obj *from, f32 scale)
{
    m->from = from;
    m->scale = scale;
    v3_set(&m->v, 0.0f, 0.0f, 0.0f);
    m->id = 0;
    m->extra = 0;
}

void ModelEffectActor_v23(Obj *self)
{
    Msg msg;

    msg_init(&msg, self, 1.0f);
    FUN_00181f50(self, 600);
    if (!FUN_00258758(self, &msg)) {
        FUN_00181e88(self);
    }
}
