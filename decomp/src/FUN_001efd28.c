/* FUN_001efd28: Power::EffectFlashEvade: quatro rastros nos membros do dono. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* Nó de controle do handle; obj é nulo quando o objeto já morreu. */
typedef struct Node { s32 f0, f4, f8; void *obj; } Node;

typedef struct Handle { Node *p; } Handle;

/* Power::EffectFlashEvade */
typedef struct Evade {
    s32 f00;
    Handle owner;           /* 0x04 */
    void *vt;               /* 0x08 */
    s32 f0C;
    Handle target;          /* 0x10 */
    s32 end;                /* 0x14: quadro em que acaba */
    s32 timer;              /* 0x18: quadro em que a animação acaba */
    s32 state;              /* 0x1C */
    V3 from;                /* 0x20 */
    V3 to;                  /* 0x2C */
    void *sound;            /* 0x38 */
    f32 damage;             /* 0x3C */
    s32 lastSound;          /* 0x40: quadro do último som de passo */
} Evade;

extern void *handle_target(Handle *);

extern void FUN_00122e68(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);

extern void FUN_001efd28(Evade *);

void FUN_001efd28(Evade *self)
{
    FUN_00122e68(handle_target(&self->owner), 15, 9, 6, 1000, 0x40, 0xF, 0xF, 0.2f, 1.0f, 1.0f, 0xB9);
    FUN_00122e68(handle_target(&self->owner), 15, 9, 7, 1000, 0x40, 0xF, 0xF, 0.2f, 1.0f, 1.0f, 0xB9);
    FUN_00122e68(handle_target(&self->owner), 15, 6, 2, 250, 0x41, 0x41, 0, 0.2f, 0.2f, 0.2f, 200);
    FUN_00122e68(handle_target(&self->owner), 15, 7, 3, 250, 0x41, 0x41, 0, 0.2f, 0.2f, 0.2f, 200);
}
