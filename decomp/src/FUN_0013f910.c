/* FUN_0013f910: construtor de efeito (base FUN_0011b358): dois nomes, e a posicao do ator quando pedido. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8; typedef short s16; typedef int s32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; V3 *(*fn)(void *); } VEnt;
typedef struct Actor { VEnt *vt; } Actor;
typedef struct Obj {
    s32 f0;
    s32 f4;
    char *vt;
    s32 fC;
    s32 f10;
    char name1[0x20];
    char name2[0x20];
    V3 pos;
} Obj;

extern char D_003B1B38[];
extern void Effect_construct(Obj *, Actor *);
extern char *lib_strcpy(char *, const char *);

static inline void v3zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

Obj *EffectLoopedSound_construct(Obj *self, Actor *actor, const char *a, const char *b, s32 usePos)
{
    Effect_construct(self, actor);
    self->vt = D_003B1B38;
    v3zero(&self->pos);
    self->fC = usePos;
    self->f10 = -1;
    lib_strcpy(self->name1, a);
    lib_strcpy(self->name2, b);
    if (usePos != 0) {
        VEnt *e = &actor->vt[1];
        self->pos = *e->fn((char *)actor + e->delta);
    }
    return self;
}
