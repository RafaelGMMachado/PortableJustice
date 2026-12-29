/* FUN_001f12a0 (EffectTimestop): destrutor: solta os 32 alvos e chama o da base. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char anim[0x2C0];       /* 0x0A8 */
    s32 player;             /* 0x368 */
    char p36C[0x38C];
    char powers[0x8C];      /* 0x6F8 */
    s32 action;             /* 0x784 */
} Actor;

/* EffectTimestop (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Self {
    s32 f00;
    Handle owner;           /* 0x04 */
    char *vt;               /* 0x08 */
    s32 state;              /* 0x0C */
    V3 pos;                 /* 0x10 */
    f32 radius;             /* 0x1C */
    f32 maxRadius;          /* 0x20 */
    s32 height;             /* 0x24 */
    s32 power;              /* 0x28 */
    s32 timer;              /* 0x2C */
    s32 end;                /* 0x30 */
    s32 duration;           /* 0x34 */
    s32 sound;              /* 0x38 */
    f32 f3C;                /* 0x3C */
    char p40[0x18];
    Handle target[32];      /* 0x58 */
    Actor *o;               /* 0xD8 */
} Self;

typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
extern char D_003B8490[];
extern void Effect_destroy(void *, s32);
extern void FUN_0017b3b0(void *);
extern void list_free_all(void *);

void Power_EffectTimestop_destroy(Self *self, s32 flags)
{
    Handle *h = self->target;

    self->vt = D_003B8490;
    if (h) {
        Handle *p = h + 32;

        while (h != p) {
            p--;
            list_free_all(p);
        }
    }
    Effect_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
