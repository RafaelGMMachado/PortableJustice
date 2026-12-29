/* Construtor do SpellBlowBackBreath: base FUN_0019f2c8, vetores do cone zerados e animação de sopro.
 * Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Breath {
    char p00[0x18];
    s32 x18;                /* 0x18 */
    char p1C[0x10];
    char *vt;               /* 0x2C */
    void *actor;            /* 0x30 */
    V3 org;                 /* 0x34 */
    f32 len;                /* 0x40 */
    f32 reach;              /* 0x44 */
    V3 axis;                /* 0x48 */
    V3 side;                /* 0x54 */
    V3 side2;               /* 0x60 */
    V3 up;                  /* 0x6C */
    s32 tStart;             /* 0x78 */
    s32 tAnim;              /* 0x7C */
    s32 tEnd;               /* 0x80 */
    s32 snd;                /* 0x84 */
} Breath;

extern char D_003B8F00[];
extern char D_003DAA88[], D_003DABC0[], D_003DABF0[];
extern struct { s32 t; } D_003F736C;

extern Breath *Spell_construct(Breath *, s32, void *, void *, s32);
extern void debug_print(s32, char *, ...);
extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, void **, f32);

static inline void v3_ctor(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

Breath *SpellBlowBackBreath_construct(Breath *self, s32 yaw, void *pos, s32 a3, void *actor, void *sheet)
{
    s32 t;
    s32 r;

    Spell_construct(self, a3, actor, sheet, 1);
    self->vt = D_003B8F00;
    v3_ctor(&self->org);
    v3_ctor(&self->axis);
    v3_ctor(&self->side);
    v3_ctor(&self->side2);
    v3_ctor(&self->up);
    self->snd = -1;
    debug_print(0x800000, D_003DAA88, D_003F736C.t);
    self->actor = actor;
    r = FUN_001f4ba0(actor, D_003DABC0, D_003DABF0, 1, 0x806, 0, 0.2f);
    t = D_003F736C.t + r;
    self->x18 = 7;
    self->tStart = t - 5;
    self->tEnd = t + 19;
    self->tAnim = t;
    return self;
}
