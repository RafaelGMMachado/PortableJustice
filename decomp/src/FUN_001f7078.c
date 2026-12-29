/* FUN_001f7078: reforça um ator: jogador ganha o efeito por tempo; os outros têm duas propriedades
   multiplicadas. Nomes são hipóteses. */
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

extern s64 actor_get_flags(void *);

extern void *EffectPlayerRegenerate_type(void);

extern void FUN_001f7078(Actor *, f32, f32, f32);

extern s32 FUN_0012e428(Actor *, s16, s16, f32, f32, f32);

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

/* set(get() * k) em uma propriedade do efeito. */
#define SCALE_PROP(it, set, get, k) { \
    VE *s_ = VENT(&(it)->vt, set); \
    char *t_ = (char *)(it) + s_->d; \
    VE *g_ = VENT(&(it)->vt, get); \
    ((void (*)(void *, f32))s_->f)(t_, ((f32 (*)(void *))g_->f)((char *)(it) + g_->d) * (k)); }

void FUN_001f7078(Actor *o, f32 a, f32 time, f32 b)
{
    if (actor_get_flags(o) & 0x100000) {
        Item *it = FIND(o, EffectPlayerRegenerate_type());

        if (it) {
            SCALE_PROP(it, 0xD8, 0xE0, a);
            SCALE_PROP(it, 0x128, 0x130, b);
        }
    } else {
        FUN_0012e428(o, 0, 0, 1.0f, a, time * 0.016666668f);
    }
}
