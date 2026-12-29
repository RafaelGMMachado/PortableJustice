/* FUN_0024a1d8: construtor de SpellColdBreath, derivado de FUN_0019f2c8 (vtable D_003BBA58). Zera os seis
   vetores do sopro, inicia a animacao e marca os quadros de inicio, fim e impacto; devolve self. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

/* vetor de tres palavras: o jogo o zera com o construtor inline */
typedef struct V3i { s32 x, y, z; } V3i;

typedef struct ColdBreath {
    char p00[0x10];
    void *obj;          /* +0x10 */
    char p14[0x18 - 0x14];
    s32 f18;            /* +0x18 */
    char p1C[0x2C - 0x1C];
    void *vt;           /* +0x2C */
    V3i v30;
    V3i v3C;
    V3i v48;
    V3i v54;
    V3i v60;
    V3i v6C;
    char p78[0x88 - 0x78];
    s32 start;          /* +0x88 */
    s32 stop;           /* +0x8C */
    s32 end;            /* +0x90 */
    s32 f94;            /* +0x94 */
    s32 snd;            /* +0x98 */
    s32 f9C;            /* +0x9C */
} ColdBreath;

extern char D_003BBA58[];
extern char D_003E09F0[];
extern char D_003E0A20[];
extern s32 D_003F736C;

extern void Spell_construct(ColdBreath *, s32, void *, s32, s32);
extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, void **, f32);

static inline void v3_zero(V3i *v)
{
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

ColdBreath *SpellSGColdBreath_construct(ColdBreath *self, s32 a1, s32 a2, s32 a3, void *obj, s32 a5)
{
    s32 t;

    Spell_construct(self, a3, obj, a5, 1);
    self->vt = D_003BBA58;
    v3_zero(&self->v30);
    v3_zero(&self->v3C);
    v3_zero(&self->v48);
    v3_zero(&self->v54);
    v3_zero(&self->v60);
    v3_zero(&self->v6C);
    self->f94 = 0;
    t = FUN_001f4ba0(self->obj, D_003E09F0, D_003E0A20, 1, 0x806, 0, 0.1f) + D_003F736C;
    self->f18 = 7;
    self->start = t - 5;
    self->stop = t + 0x13;
    self->end = t;
    self->f9C = 0;
    return self;
}
