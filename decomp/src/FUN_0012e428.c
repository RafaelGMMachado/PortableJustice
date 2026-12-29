/* FUN_0012e428: põe um reforço no ator; se já houver um, soma o tempo e faz a média ponderada dos valores.
   Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* Ator: objeto polimórfico com a vtable em +0. */
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x780];
    s32 state;              /* 0x784 */
} Actor;

/* Efeito preso à lista de um ator. */
typedef struct Item {
    s32 f00, f04;
    void *vt;               /* 0x08 */
    s32 end;                /* 0x0C */
    f32 value;              /* 0x10 */
} Item;

typedef void *(*PFP)(void *);

extern struct { s32 n; } D_003F736C;

extern struct { u32 n; } D_003F7278;

extern void *FUN_0017b380(s32);

extern void *EffectRegenerate_type(void);

extern s32 FUN_0012e428(Actor *, s16, s16, f32, f32, f32);

/* Os registradores são os mesmos nas duas ordens; a do EE dá a ordem certa dos moves. */
#ifdef __mips__
extern Item *EffectRegenerate_construct(void *, Actor *, f32, f32, s16, s16, f32);
#define NEW_BOOST(m, o, a, b, x, y, t) FUN_0012e1d0(m, o, x, y, a, b, t)
#else
extern Item *EffectRegenerate_construct(void *, Actor *, f32, f32, f32, s16, s16);
#define NEW_BOOST(m, o, a, b, x, y, t) FUN_0012e1d0(m, o, x, y, t, a, b)
#endif

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void *vcall(void *o, s32 off)
{
    VE *e = VENT(o, off);
    return ((PFP)e->f)((char *)o + e->d);
}

/* Procura na lista de efeitos do ator o que tem a chave dada. */
#define FIND(o, key) ({ \
    char *l_ = vcall(o, 0x150); \
    VE *e_ = VENT(l_, 0x20); \
    char *q_ = l_ + e_->d; \
    ((void *(*)(void *, void *))e_->f)(q_, key); })

static inline s32 list_add(void *l, void *p)
{
    VE *e = VENT(l, 0x10);
    return ((s32 (*)(void *, void *))e->f)((char *)l + e->d, p);
}

static inline void destroy(void *self)
{
    if (self) {
        VE *e = VENT(&((Item *)self)->vt, 0xA8);
        ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
    }
}

s32 FUN_0012e428(Actor *self, s16 a, s16 b, f32 x, f32 y, f32 time)
{
    Item *it = FIND(self, EffectRegenerate_type());
    Item *p;

    if (it) {
        s32 n = (s32)(time * 60.0f);
        s32 rest = it->end - D_003F736C.n;

        it->end += n;
        it->value = (it->value * (f32)rest + x * (f32)n) / (f32)(rest + n);
        return 0;
    }
    p = NEW_BOOST(FUN_0017b380(0x20), self, a, b, x, y, time);
    if (list_add(vcall(self, 0x150), p))
        return 1;
    destroy(p);
    return 0;
}
