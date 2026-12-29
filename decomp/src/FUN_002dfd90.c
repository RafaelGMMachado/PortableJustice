/* Cria, uma única vez, o objeto de 0x198 bytes na posição do ator. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; V3 *(*fn)(); } VEnt;

typedef struct Self {
    VEnt *vt;
    char pad4[0x180 - 4];
    s32 active;
    char pad184[0x18C - 0x184];
    s32 done;
} Self;

typedef struct Msg {
    s32 f0;
    s32 ref;
} Msg;

extern void *handle_target(s32 *);
extern void FUN_00182110(Self *);
extern void *FUN_0017b380(s32);
extern void *boss_PortalBall_construct(void *, V3 *);

static inline V3 get_pos(Self *self)
{
    VEnt *e = &self->vt[1];

    return *e->fn((char *)self + e->delta);
}

static inline void spawn(void *obj, V3 pos)
{
    boss_PortalBall_construct(obj, &pos);
}

void boss_PortalBall_v30(Self *self, Msg *msg)
{
    if (self->active != 0 && handle_target(&msg->ref) != self && self->done == 0) {
        void *obj;

        FUN_00182110(self);
        obj = FUN_0017b380(0x198);
        spawn(obj, get_pos(self));
        self->done = 1;
    }
}
