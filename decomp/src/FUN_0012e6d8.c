/* FUN_0012e6d8: regenera a energia e a vida do herói a cada quadro, respeitando o máximo de cada uma. Devolve 1.
 * Nomes e layout são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VE { s16 d; s16 pad; void *f; } VE;
typedef struct Handle { s32 v[3]; } Handle;
typedef struct Regen {
    s32 _00;
    Handle h;           /* 0x04 */
    f32 lifeRate;       /* 0x10 */
    f32 lifeStep;       /* 0x14 */
    s32 _18;
    s16 lifeDelay;      /* 0x1C */
    s16 _1E;
    f32 powerRate;      /* 0x20 */
    f32 powerStep;      /* 0x24 */
    s16 powerWait;      /* 0x28 */
    s16 _2A;
    s32 _2C;
    f32 lifeScale;      /* 0x30 */
    f32 powerScale;     /* 0x34 */
} Regen;
typedef struct Sub { VE *vt; } Sub;
typedef struct Hero {
    char _000[0x58];
    Sub sub;            /* 0x58 */
    char _05C[0x30C];
    s32 player;         /* 0x368 */
    char _36C[0x58];
    s16 hitWait;        /* 0x3C4 */
    char _3C6[0xC];
    s16 f3D2;           /* 0x3D2 */
    char _3D4[0x3B0];
    s32 state;          /* 0x784 */
} Hero;
typedef struct Slot {
    char _00[0xC];
    f32 life;           /* 0x0C */
    f32 lifeMax;        /* 0x10 */
    f32 _14;
    f32 lifePending;    /* 0x18 */
    char _1C[0x28];
    f32 power;          /* 0x44 */
    f32 powerMax;       /* 0x48 */
    f32 powerPending;   /* 0x4C */
    char _50[0x1C];
    Hero *hero;         /* 0x6C */
    char _70[0x48];
} Slot;

extern Slot D_006C2D60[];
extern void *handle_target(Handle *);
extern s64 actor_get_flags(void *);

static inline f32 sub_life(Sub *o)
{
    VE *e = (VE *)((char *)o->vt + 0x58);
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}
static inline s32 state_not(Hero *h, s32 s) { return h->state != s; }
static inline s32 can_heal(Hero *h)
{
    s32 r = 0;
    s32 yes = 1;
    if (state_not(h, 1) && state_not(h, 15) && state_not(h, 17))
        r = yes;
    return r;
}

s32 EffectPlayerRegenerate_v2(Regen *self)
{
    Hero *h = handle_target(&self->h);
    Slot *p;
    f32 amt, power;

    if (h->state == 12)
        return 1;
    if (sub_life(&h->sub) <= 0.0f)
        return 1;
    if (actor_get_flags(h) & 8)
        return 1;
    p = &D_006C2D60[h->player];
    if (state_not(h, 17) && p->power < p->powerMax && p->powerPending == 0.0f) {
        self->powerWait--;
        if (self->powerWait <= 0)
            p->powerPending = p->powerMax - p->power;
    }
    amt = 0.0f;
    power = p->power;
    if (p->powerPending > 0.0f) {
        amt = self->powerRate * self->powerStep * self->powerScale;
        p->power += amt;
        p->powerPending -= amt;
        if (p->power > p->powerMax)
            p->power = p->powerMax;
        if (p->powerPending < 0.0f)
            p->powerPending = 0.0f;
    }
    if (amt < 0.005f && p->power < p->powerMax) {
        amt = p->powerMax / 3840.0f * self->powerStep * self->powerScale;
        p->power += amt;
        p->powerPending -= amt;
        if (p->power > p->powerMax)
            p->power = p->powerMax;
        if (p->powerPending < 0.0f)
            p->powerPending = 0.0f;
    }
    if (can_heal(h)) {
        amt = 0.0f;
        if (p->life < p->lifeMax && p->hero) {
            Hero *o = p->hero;
            if (o->hitWait++ >= self->lifeDelay) {
                amt = self->lifeRate * self->lifeStep * self->lifeScale;
                p->life += amt;
                p->lifePending -= amt;
                if (p->life > p->lifeMax) {
                    p->life = p->lifeMax;
                    o->hitWait = 0;
                    o->f3D2 = 0;
                }
                if (p->lifePending < 0.0f)
                    p->lifePending = 0.0f;
            }
        }
    }
    if (amt < 0.005f && p->life < p->lifeMax) {
        amt = p->lifeMax / 2880.0f * self->lifeStep * self->lifeScale;
        p->life += amt;
        p->lifePending -= amt;
        if (p->life > p->lifeMax)
            p->life = p->lifeMax;
        if (p->lifePending < 0.0f)
            p->lifePending = 0.0f;
    }
    if (h->state == 17)
        p->power = power;
    return 1;
}
