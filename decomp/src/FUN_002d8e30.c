/* FUN_002d8e30: maquina de estados de um objeto destrutivel (nomes sao hipoteses).
 * Fase 0: quando a vida acaba (ou marcado), emite um efeito. Fase 1: conforme o
 * tipo, so arma um tempo (1) ou explode (2): 35 temporizadores escalonados de 8 em 8,
 * onda de choque, troca de modelo e efeito final. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj { VE *vt; } Obj;

typedef struct Timer {
    void (*fn)(void);
    s32 delay;
    f32 period;
    V3 pos;
    s32 f18;
} Timer;

typedef struct Mgr {
    char p0[0x58];
    s32 count;
    char p5c[8];
    Timer *slot[100];
} Mgr;

typedef struct AnimDef { s32 f0; s32 length; } AnimDef;
typedef struct Anim { char p0[8]; AnimDef *def; char pc[0x14]; f32 end; } Anim;

typedef struct Sub {
    VE *vt;
    char p4[0x138];
    Anim anim;
    char p160a;
} Sub;

typedef struct Self {
    VE *vt;
    char p4[0x184];
    f32 wait;
    s32 state;
    s32 phase;
    s32 f194;
    char *sub;
} Self;

typedef struct World { char p0[0x510]; s32 destroyed; } World;

extern char *D_003F9A88;
extern char D_003F9AF0[];
extern char D_003E7388[];

extern void Breakable_v30(void *self, void *hit);
extern s64 actor_get_flags(void *self);
extern void FUN_00188fd0(void *self, s64 flags);
extern void *lump_get_entry(void *table, void *name, s32 n);
extern void FUN_001a4640(void *fx, V3 *pos, f32 k);
extern void FUN_00182110(void *self);
extern Mgr *FUN_00296300(void);
extern void FUN_00296c90(void);
/* operator new do jogo; o gcc 2.95 so' marca o retorno como "sem alias" pelo nome da funcao */
#ifdef __mips__
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32 size);
#define __builtin_new FUN_0017c778
#endif
extern s32 FUN_00188c60(void *self);
extern void floor_sprite_add_rotated(V3 *pos, s16 team, s32 a, s32 b, s32 c, f32 r);
extern void FUN_00296e58(V3 *pos, f32 k);
extern void FUN_00155c80(V3 *pos, f32 k, s32 a, s32 b, s32 c, s32 d);
extern void FUN_002d4290(char *w);

#define VENT(o, n) (&((Obj *)(o))->vt[n])

static inline void *vget(void *o, s32 n) {
    VE *e = VENT(o, n);
    return ((void *(*)(void *))e->f)((char *)o + e->d);
}

static inline s32 vint(void *o, s32 n) {
    VE *e = VENT(o, n);
    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}

static inline f32 vflt(void *o, s32 n) {
    VE *e = VENT(o, n);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline void v3set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void timer_init(Timer *t, void (*fn)(void), V3 pos, f32 delay, f32 period) {
    t->delay = (s32)delay;
    t->period = period;
    t->fn = fn;
    t->pos = pos;
    t->f18 = 0;
}

static inline void mgr_add(Mgr *m, void (*fn)(void), V3 pos, s32 delay, f32 period) {
    s32 j;

    for (j = 0; j < 100; j++) {
        if (m->slot[j] == 0) {
            Timer *t = (Timer *)__builtin_new(sizeof(Timer));

            v3set(&t->pos, 0.0f, 0.0f, 0.0f);
            timer_init(t, fn, pos, delay, period);
            m->slot[j] = t;
            if (fn) {
                t->f18 = 0;
            }
            m->count++;
            break;
        }
    }
}

static inline void *load_fx(char *name) {
    return lump_get_entry(D_003F9AF0, name, 1);
}

static inline void world_step(void) {
    FUN_002d4290(D_003F9A88);
}

void boss_SparkPlug_v30(Self *self, void *hit) {
    if (self->phase == 0) {
        Breakable_v30(self, hit);
        if (vflt(vget(self, 41), 11) <= 0.0f || (actor_get_flags(self) & 0x800000)) {
            void *fx = load_fx(D_003E7388);
            V3 p = *(V3 *)vget(self, 1);

            FUN_001a4640(fx, &p, 1.0f);
            FUN_00182110(self);
        }
        return;
    }
    switch (self->state) {
    case 0:
        break;
    case 1:
        Breakable_v30(self, hit);
        break;
    }
    if (vint(vget(self, 39), 8) == 1) {
        self->wait = 1.5f;
    } else if (vint(vget(self, 39), 8) == 2) {
        V3 p = *(V3 *)vget(self, 1);
        s32 i;

        p.z += 5.0f;
        for (i = 0; i < 35; i++) {
            mgr_add(FUN_00296300(), FUN_00296c90, p, i * 8, 0.7f);
        }
        {
            V3 q = *(V3 *)vget(self, 1);

            floor_sprite_add_rotated(&q, FUN_00188c60(self), 0, 0, 0, 140.0f);
        p.z += vflt(self, 7) * 0.5f;
        FUN_00296e58(&p, 2.5f);
        FUN_00155c80(&p, 1.25f, 0, 0, 0, 0);
        if (D_003F9A88 != 0) {
            void *fx;

            FUN_00188fd0(self, actor_get_flags(self) | 0x800000);
            *(s32 *)(D_003F9A88 + 0x510) += 1;
            world_step();
            if (self->sub != 0) {
                *(f32 *)(self->sub + 0x14C) = 1.0f;
                *(f32 *)(self->sub + 0x154) = 1.0f;
                *(s16 *)(self->sub + 0x160) = 0x3000;
                {
                    Anim *a = (Anim *)(self->sub + 0x13C);

                    a->end = (f32)a->def->length;
                }
                self->sub[0x140] = 1;
                {
                    char *o = self->sub;
                    VE *e = VENT(o, 4);
                    void *t = o + e->d;

                    ((void (*)(void *, void *))e->f)(t, vget(self, 3));
                }
                FUN_00188fd0(self->sub, 0x200008200LL);
                *(s32 *)(self->sub + 0x170) = 1;
            }
            fx = load_fx(D_003E7388);
            q = *(V3 *)vget(self, 1);
            FUN_001a4640(fx, &q, 1.0f);
            FUN_00182110(self);
        }
        }
    }
}
