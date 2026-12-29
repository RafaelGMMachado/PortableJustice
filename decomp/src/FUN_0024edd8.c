/* FUN_0024edd8: destrutor de SpellHeatVision (vtable D_003BBB90). Remove o componente do dono, para o som de
   +0x70, apaga a luz, zera o raio D_006C72A0, solta o alvo e chama o destrutor da base. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct VGet {
    s16 d;
    s16 pad;
    void *(*f)(void *);
} VGet;

typedef struct Mgr {
    VGet *vt;
} Mgr;

typedef struct VQuery {
    s16 d;
    s16 pad;
    void *(*f)(void *, s32);
} VQuery;

typedef struct Comp {
    VQuery *vt;
} Comp;

typedef struct Light {
    u8 raw[0x3C];
} Light;

typedef struct HeatVision {
    u8 pad0[0x10];
    Mgr *mgr;      /* 0x10 */
    u8 pad14[0x18];
    char *vt;      /* 0x2C */
    s32 f30;
    void *target;  /* 0x34 */
    u8 pad38[0x70 - 0x38];
    s32 snd;       /* 0x70 */
    u8 pad74[0xB4 - 0x74];
    Light light;   /* 0xB4 */
} HeatVision;

extern char D_003BBB90[];
extern char D_006C72A0[];
extern s32 EffectFootShuffle_type(void);
extern void FUN_00137490(void *);
extern void FUN_001a4038(s32);
extern void FUN_00173278(Light *);
extern void FUN_001730e0(Light *, s32);
extern void FUN_0018b530(char *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void list_free_all(void **);
extern void Spell_destroy(HeatVision *, s32);
extern void FUN_0017b3b0(HeatVision *);

static inline Comp *mgr_get(Mgr *m)
{
    return (Comp *)m->vt[42].f((u8 *)m + m->vt[42].d);
}

static inline void *comp_query(Comp *c)
{
    VQuery *e = &c->vt[4];
    u8 *p = (u8 *)c + e->d;
    return e->f(p, EffectFootShuffle_type());
}

void SpellSGHeatVision_destroy(HeatVision *self, s32 flags)
{
    void *x;

    self->vt = D_003BBB90;
    x = comp_query(mgr_get(self->mgr));
    if (x)
        FUN_00137490(x);
    if (self->snd >= 0) {
        FUN_001a4038(self->snd);
        self->snd = -1;
    }
    FUN_00173278(&self->light);
    FUN_0018b530(D_006C72A0, 255, 0, 0, 0, 200, 20, 10, 20.0f, 20.0f, 0.0f, 0, 0, 0, 6, 0);
    FUN_001730e0(&self->light, 2);
    list_free_all(&self->target);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
