#include "../include/function_names.h"
typedef short s16;
typedef int s32;
typedef float f32;
typedef int s64 __attribute__((mode(DI)));

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Self {
    char pad0[0x488];
    s32 waiting;
    s32 pending;
    s32 state;
} Self;

typedef struct Msg {
    Self *from;
    f32 scale;
    V3 pos;
    s16 kind;
    s32 extra;
} Msg;

extern char D_003EB820[];
extern s64 actor_get_flags(Self *);
extern void FUN_002cae10(Self *, char *);
extern void FUN_003186a8(Self *);
extern s32 FUN_002cb490(Self *);
extern void FUN_00258758(Self *, Msg *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

/* Atualiza o estado do personagem e envia a mensagem de quadro. */
void boss_DDCloneFromCloner_v23(Self *self)
{
    Msg msg;
    V3 *p;

    if (actor_get_flags(self) & 0x800000) {
        if (self->state == 0) {
            self->state = 1;
            FUN_002cae10(self, D_003EB820);
        }
    } else {
        if (self->pending != 0) {
            FUN_003186a8(self);
        }
        if (self->waiting != 0) {
            if (FUN_002cb490(self) != 0) {
                self->waiting = 0;
            }
        }
    }
    p = &msg.pos;
    msg.from = self;
    msg.scale = 1.0f;
    msg.pos.x = 0.0f;
    p->y = 0.0f;
    p->z = 0.0f;
    msg.kind = 0;
    msg.extra = 0;
    FUN_00258758(self, &msg);
}
