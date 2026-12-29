#include "../include/function_names.h"
typedef short s16;
typedef int s32;
typedef int s64 __attribute__((mode(DI)));

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *(*fn)();
} VEnt;

typedef struct Self {
    char pad0[4];
    s32 handle;
    VEnt *vt;
    s32 wait;
} Self;

extern void *handle_target(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);

/* Espera o alvo terminar (bit 23), limpa o bit 21 e se destroi. */
s32 EffectHideAndSwitchToAction_v2(Self *self)
{
    if ((actor_get_flags(handle_target(&self->handle)) & 0x800000) == 0) {
        if (self->wait > 0) {
            self->wait--;
            return 1;
        }
        asm("" : : "r"(self));
        FUN_00188fd0(handle_target(&self->handle), actor_get_flags(handle_target(&self->handle)) & ~(s64)0x200000);
    }
    if (self != 0) {
        self->vt[21].fn((char *)self + self->vt[21].d, 3);
    }
    return 0;
}
