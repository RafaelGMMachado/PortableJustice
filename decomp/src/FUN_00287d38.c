/* Construtor derivado: chama o construtor base, grava a vtable, liga o bit 2 das flags
 * e define um raio/limite (35.0) no objeto auxiliar. */
#include "../include/function_names.h"
typedef struct Aux00287d38 {
    char pad0[0xC];
    float unkC;
} Aux00287d38;

typedef struct Obj00287d38 {
    int unk0;
    Aux00287d38 *aux;
    int flags;
    int unkC;
    void *vtable;
} Obj00287d38;

extern void ProjectileEffect_construct(Obj00287d38 *self, int a1, int a2);
extern char D_003BF328[];

Obj00287d38 *QueenBeeGoopShot_construct(Obj00287d38 *self, int a1, int a2)
{
    ProjectileEffect_construct(self, a1, a2);
    self->vtable = D_003BF328;
    self->flags |= 4;
    self->aux->unkC = 35.0f;
    return self;
}
