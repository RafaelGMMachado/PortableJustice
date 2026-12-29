/* FUN_001efc80: Power::EffectFlashEvade, estado 0: toca a animação de saída e escolhe o estado seguinte. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8A6C, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* Nó de controle do handle; obj é nulo quando o objeto já morreu. */
typedef struct Node { s32 f0, f4, f8; void *obj; } Node;

typedef struct Handle { Node *p; } Handle;

typedef struct StrRef { char *p; } StrRef;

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

extern StrRef D_003F8A6C;

extern s32 D_003F736C;

extern void *handle_target(Handle *);

/* No EE a ordem dos moves pede o float em segundo; os registradores são os mesmos. */
#ifdef __mips__
extern s32 FUN_001f4ba0(void *, f32, char *, char *, s32, s32, void *);
#define PLAY(o, a, b, c, d, e, t) FUN_001f4ba0(o, t, a, b, c, d, e)
#else
extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, void *, f32);
#define PLAY(o, a, b, c, d, e, t) FUN_001f4ba0(o, a, b, c, d, e, t)
#endif

extern void FUN_001efd28(Evade *);

extern void FUN_001efc80(Evade *);

void FUN_001efc80(Evade *self)
{
    if (!self->timer) {
        s32 k = PLAY(handle_target(&self->owner), D_003F8A6C.p, D_003F8A6C.p, 1, 0x802, 0, 0.1f);

        self->timer = D_003F736C + k;
        FUN_001efd28(self);
    } else if (D_003F736C >= self->timer) {
        self->timer = 0;
        FUN_001efd28(self);
        if (self->target.p)
            self->state = 1;
        else
            self->state = 3;
    }
}
