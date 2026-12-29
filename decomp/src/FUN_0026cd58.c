/* APCSpawnerCar: recebe um golpe; escala o dano, avisa os efeitos, tira da vida e avanca os
 * estagios de dano enquanto a reserva do estagio estiver esgotada. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; } Obj;
typedef struct Link { char pad[0xC]; void *target; } Link;

typedef struct Prop {
    VE *vt;             /* 0x00 */
    char pad4[0x8C];
    char script[0x2C];  /* 0x90 */
    char effects[0xC];  /* 0xBC */
    s16 stages;         /* 0xC8 */
    s16 stage;          /* 0xCA */
    s16 perStage;       /* 0xCC */
    s16 reserve;        /* 0xCE */
    char padD0[0x2C];
    s32 broken;         /* 0xFC */
} Prop;

typedef struct Hit {
    s32 f0;
    void *from;         /* 0x04: handle */
    f32 damage;         /* 0x08 */
} Hit;

extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern s32 StandardSlave_v10(void *);
extern s32 StandardSlave_v9(void *);
extern Link **StandardSlave_v6(void *);
extern void FUN_0026ebf0(Prop *);
extern void *handle_target(void *);
extern f32 FUN_00165b78(void *);
extern void StandardEffects_v9(void *, Hit *);
/* No EE a ordem (dt antes de from) so muda o escalonamento; fora dele vale a da definicao. */
#ifdef __mips__
extern void FUN_0026d4a8(Prop *, f32, void *);
#define DAMAGE_STAGE(o, dt, from) FUN_0026d4a8(o, dt, from)
#else
extern void FUN_0026d4a8(Prop *, void *, f32);
#define DAMAGE_STAGE(o, dt, from) FUN_0026d4a8(o, from, dt)
#endif
/* As definicoes usam menos argumentos; a chamada do jogo passa os tres. */
#ifdef __mips__
extern void FUN_0026de40(Prop *, f32, void *);
extern void FUN_0026e2d8(Prop *, f32, void *);
#define AFTER_HIT(o, dt, from) FUN_0026de40(o, dt, from)
#define AFTER_HIT2(o, dt, from) FUN_0026e2d8(o, dt, from)
#else
extern void FUN_0026de40(Prop *, void *);
extern void FUN_0026e2d8(Prop *);
#define AFTER_HIT(o, dt, from) FUN_0026de40(o, from)
#define AFTER_HIT2(o, dt, from) FUN_0026e2d8(o)
#endif
extern void FUN_00258bf8(Prop *);

static inline Obj *stats(Prop *o)
{
    VE *e = &o->vt[41];
    return ((Obj *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline f32 health(Obj *o)
{
    VE *e = &o->vt[11];
    return ((f32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline s32 same(Link **h, void *o)
{
    s32 r = 0;

    if ((*h == 0 && o != 0) || (*h)->target == o)
        r = 1;
    return r;
}

void Breakable_v30(Prop *self, Hit *hit)
{
    void *from;
    f32 dt;

    if (actor_get_flags(self) & 0x800000)
        return;
    if (StandardSlave_v10(self->script))
        return;
    FUN_0026ebf0(self);
    dt = hit->damage;
    from = handle_target(&hit->from);
    dt *= FUN_00165b78(from);
    hit->damage = dt;
    if ((StandardSlave_v10(self->script) || StandardSlave_v9(self->script)) && from != self) {
        if (same(StandardSlave_v6(self->script), from))
            return;
    }
    StandardEffects_v9(self->effects, hit);
    dt = hit->damage;
    {
        Obj *o = stats(self);
        VE *e = &o->vt[10];
        char *p = (char *)o + e->delta;

        ((void (*)(void *, f32))e->fn)(p, health(stats(self)) - dt);
    }
    self->reserve -= (s32)dt;
    while (self->reserve <= 0) {
        DAMAGE_STAGE(self, dt, from);
        if (self->stage == self->stages) {
            FUN_00258bf8(self);
            FUN_00188fd0(self, actor_get_flags(self) | 0xA00200);
            self->broken = 1;
            FUN_00188fd0(self, actor_get_flags(self) | 0x10);
            break;
        }
        self->reserve += self->perStage;
    }
    AFTER_HIT(self, dt, from);
    AFTER_HIT2(self, dt, from);
}
