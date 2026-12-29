/* FUN_0023c380 (SpellSwordOfAtlantis): solta o rastro da espada, com a duração da animação do golpe.
   Nomes são hipóteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Actor Actor;

typedef struct Sword {
    char p00[8];
    s32 level;              /* 0x08 */
    void *def;              /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    void *vt;               /* 0x2C */
    s32 state;              /* 0x30 */
    s32 end;                /* 0x34 */
    s32 ev;                 /* 0x38 */
    s32 blink;              /* 0x3C */
    V3 a;                   /* 0x40 */
    V3 b;                   /* 0x4C */
    void *anim;             /* 0x58 */
} Sword;

extern s32 FUN_001085f8(void *);
extern void FUN_00122e68(Actor *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);

void FUN_0023c380(Sword *self)
{
    Actor *o = self->o;

    FUN_00122e68(o, FUN_001085f8(self->anim) - 10, 0, 18, 1000, 30, 40, 230, 0.2f, 0.15f, 0.15f, 10);
}
