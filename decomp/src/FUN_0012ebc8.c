#include "../include/function_names.h"
#include "../include/common.h"

typedef struct O12ebc8 {
    char pad0[8];
    void *vt;
    s32 fC;
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    s32 f20;
} O12ebc8;

extern char D_003B3DD0[];
extern O12ebc8 *Effect_construct(O12ebc8 *, void *);

/* Os f32 ficam nestas posicoes do prototipo: decide a alocacao de s1/s2 (registradores iguais para quem chama). */
O12ebc8 *EffectSparkles_construct(O12ebc8 *self, f32 x, void *actor, s32 a2, s32 a3, f32 y, s32 a4) {
    Effect_construct(self, actor);
    self->vt = D_003B3DD0;
    self->fC = a2;
    self->f10 = a3;
    self->f14 = 0;
    self->f18 = x;
    self->f1C = y - x;
    self->f20 = a4;
    if (a3 < 0)
        self->f14 = 1;
    return self;
}
