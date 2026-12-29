/* Se o alvo da mensagem é o jogador consultado, ajusta a altura antes de repassá-la. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *(*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef f32 (*GetF)(void *);

typedef struct Msg {
    s32 f0;
    s32 ref;
    f32 z;
} Msg;

extern s32 StandardSlave_v10(void *);
extern void *handle_target(s32 *);
extern void *FUN_0030be48(void);
extern void ScriptActor_v30(Obj *, Msg *);

void boss_WMLeaderCritter_v30(Obj *self, Msg *msg)
{
    if (StandardSlave_v10((char *)self + 0x488) == 0) {
        if (handle_target(&msg->ref) == FUN_0030be48()) {
            VEnt *e = &self->vt[41];
            Obj *o = (Obj *)e->fn((char *)self + e->delta);
            VEnt *f = &o->vt[11];

            msg->z = ((GetF)f->fn)((char *)o + f->delta) + 10.0f;
        }
        ScriptActor_v30(self, msg);
    }
}
