/* FUN_0012b5f8: construtor de EffectSteadyParticleStream; cria o emissor conforme o tipo (0 a 3). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    s16 d;
    s16 i;
    void *f;
} VEnt;
typedef struct V3 {
    f32 x, y, z;
} V3;
/* Ator: objeto polimórfico com a vtable em +0. */
typedef struct Actor {
    VEnt *vt;
} Actor;
typedef struct Handle {
    Actor *p;
} Handle;
/* Emissor do jato: a vtable fica em +0x10. */
typedef struct Jet {
    u8 pad00[0x10];
    VEnt *vt;
} Jet;
/* Três ossos de onde sai o jato (negativo = sem uso). */
typedef struct Bones {
    s32 id[3];
} Bones;
/* EffectSteadyParticleStream */
typedef struct Stream {
    s32 f0;
    Handle owner; /* 0x04 */
    VEnt *vt;     /* 0x08 */
    Jet *jet;     /* 0x0C */
    s32 kind;     /* 0x10 */
    f32 radius;   /* 0x14 */
    s32 spread;   /* 0x18: meia abertura, em 1/91 de volta de 0x8000 */
    s32 period;   /* 0x1C: quadros entre emissões */
    s32 tick;     /* 0x20 */
    s32 left;     /* 0x24 */
    Bones bones;  /* 0x28 */
} Stream;

extern VEnt D_003B4518[];

extern Stream *Effect_construct(Stream *self, void *owner);
extern void *FUN_00294700(void);
extern Jet *FUN_002947c8(void *mgr, void *owner, s32 id);

Stream *EffectSteadyParticleStream_construct(Stream *self, void *owner, s32 kind, Bones *bones, s32 period, s32 spread, f32 radius)
{
    Effect_construct(self, owner);
    self->vt = D_003B4518;
    self->kind = kind;
    self->radius = radius;
    self->spread = spread;
    self->period = period;
    self->tick = 0;
    self->left = 0;
    self->bones.id[0] = bones->id[0];
    self->bones.id[1] = bones->id[1];
    self->bones.id[2] = bones->id[2];
    switch (kind) {
    case 0:
        self->jet = FUN_002947c8(FUN_00294700(), owner, 1);
        self->left = 15;
        break;
    case 1:
        self->jet = FUN_002947c8(FUN_00294700(), owner, 0x15);
        self->left = 9;
        break;
    case 2:
        self->jet = FUN_002947c8(FUN_00294700(), owner, 0x19);
        self->left = 9;
        break;
    case 3:
        self->jet = FUN_002947c8(FUN_00294700(), owner, 0x1A);
        break;
    }
    return self;
}
