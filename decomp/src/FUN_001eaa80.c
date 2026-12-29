/* FUN_001eaa80: poe no ator o efeito FUN_001eabf0 (mudanca de forma); se ja existe, soma o tempo.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 d; s16 i; void *f; } VE;
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
typedef struct Actor { VE *vt; } Actor;
typedef struct Effect { char p00[8]; VE *vt; char p0C[0x3E4]; f32 time; char p3F4[0x10]; } Effect;
extern void *Power_EffectShapeShift_type(void);
extern void *FUN_0017b380(s32);
extern Effect *Power_EffectShapeShift_construct(void *, Actor *, char *, char *, f32, f32);
extern void FUN_001ec8c8(Effect *, f32);
extern void FUN_001ec8d0(Effect *, f32);

static inline Actor *o_fx(Actor *o) { VE *e = VENT(o, 0x150); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
static inline Effect *fx_get(Actor *l)
{
    VE *e = VENT(l, 0x20);
    char *t = (char *)l + e->d;

    return ((Effect *(*)(void *, void *))e->f)(t, Power_EffectShapeShift_type());
}
static inline s32 fx_add(Actor *l, Effect *x)
{
    VE *e = VENT(l, 0x10);

    return ((s32 (*)(void *, Effect *))e->f)((char *)l + e->d, x);
}

s32 FUN_001eaa80(Actor *self, char *a, char *b, f32 time, f32 lo, f32 hi, f32 speed)
{
    Effect *x;
    Effect *old = fx_get(o_fx(self));

    if (!old) {
        x = Power_EffectShapeShift_construct(FUN_0017b380(0x404), self, a, b, time, speed);
        FUN_001ec8c8(x, lo);
        FUN_001ec8d0(x, hi);
        if (fx_add(o_fx(self), x))
            return 1;
    } else {
        old->time += time;
        return 1;
    }
    if (x)
        ((void (*)(void *, s32))VENT(x, 0xA8)->f)((char *)x + VENT(x, 0xA8)->d, 3);
    return 0;
}
