/* FUN_0039cdb0 (casou 31/31): construtor de um temporizador (base FUN_0011b358): início, fim = início + segundos*60. */
#include "../include/function_names.h"
typedef int s32;
typedef float f32;

typedef struct {
    char pad0[8];
    void *vtbl;   /* 0x08 */
    s32 start;    /* 0x0C */
    s32 end;      /* 0x10 */
    s32 count;    /* 0x14 */
    void *owner;  /* 0x18 */
} Timer;

extern void Effect_construct(Timer *self, void *owner);
extern char D_003C6530[];
extern struct { s32 now; } D_003F736C;

Timer *boss_EffectSuperNova_construct(Timer *self, void *owner, f32 seconds) {
    Effect_construct(self, owner);
    self->vtbl = D_003C6530;
    self->start = D_003F736C.now;
    self->owner = owner;
    self->count = 0;
    self->end = self->start + (s32)(seconds * 60.0f);
    return self;
}
