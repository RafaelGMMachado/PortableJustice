/* Update de um efeito que repete a cada 120 quadros: no quadro 90 cria um anel na posicao do dono e
   pisca o sprite ate o fim do ciclo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void (*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    VEnt *vt;
    char pad4[0x114];
    s32 t;              /* 0x118 */
    char pad11C[4];
    char spr[4];        /* 0x120 */
} Self;

extern void Breakable_v23(Self *);
extern void *FUN_0017b380(s32);
extern void *LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void StandardModel_v11(void *, s32);

static inline Obj *vget(void *o, s32 slot)
{
    VEnt *e = &((Obj *)o)->vt[slot];

    return ((Obj *(*)(void *))e->fn)((char *)o + e->d);
}

static inline s32 vint(void *o, s32 slot)
{
    VEnt *e = &((Obj *)o)->vt[slot];

    return ((s32 (*)(void *))e->fn)((char *)o + e->d);
}

static inline f32 vfloat(void *o, s32 slot)
{
    VEnt *e = &((Obj *)o)->vt[slot];

    return ((f32 (*)(void *))e->fn)((char *)o + e->d);
}

void BreakableAlarm_v23(Self *self)
{
    Breakable_v23(self);
    if (vint(vget(self, 39), 8) != 0) {
        return;
    }
    if (*(s32 *)vget(vget(self, 38), 6) != 0) {
        return;
    }
    if (++self->t == 0x5A) {
        V3 pos = *(V3 *)vget(self, 1);

        pos.z += vfloat(self, 7) * 0.5f;
        LightEffect_construct(FUN_0017b380(200), &pos, 0, 0, 255.0f, 100.0f, 100.0f, 32.0f, 255.0f, 100.0f, 100.0f, 0.0f, 80.0f, 80.0f, 1.0f, 0.5f);
        StandardModel_v11(self->spr, 0xFFFFFF);
    } else if (self->t > 0x5A && self->t < 0x78) {
        StandardModel_v11(self->spr, 0xFFFFFF);
    }
    if (self->t == 0x78) {
        self->t = 0;
        StandardModel_v11(self->spr, 0);
    }
}
