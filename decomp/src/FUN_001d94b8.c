/* PlayerStateKnockDown: depois do tempo mínimo, levanta o herói quando ele para de se mover.
 * Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct State { char pad0[0xC]; VEnt *vt; } State;
typedef struct Hero {
    VEnt *vt;
    char pad4[0x728];
    State *state[22];   /* 0x72C */
    s32 cur;            /* 0x784 */
    char pad788[4];
    s32 next;           /* 0x78C */
} Hero;
typedef struct Self {
    Hero *hero;
    s32 f4;
    s32 end;            /* 0x8 */
} Self;

extern s32 D_003F736C;
extern s32 D_003FAA60;

extern f32 sqrtf(f32);
extern void FUN_001c5478(Hero *, s32, s32, s32);

static inline Obj *get_phys(Hero *h)
{
    VEnt *e = &h->vt[35];

    return ((Obj *(*)(void *))e->fn)((char *)h + e->delta);
}

static inline s32 can_go(State *s, s32 id)
{
    VEnt *e = &s->vt[5];

    return ((s32 (*)(void *, s32))e->fn)((char *)s + e->delta, id);
}

static inline void change_state(Hero *h, s32 id)
{
    if (can_go(h->state[h->cur], id))
        h->next = id;
}

static inline f32 v3_len(V3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline f32 fabs_(f32 a)
{
#ifdef __mips__
    asm("abs.s %0,%0" : "=f"(a) : "0"(a));
    return a;
#else
    return __builtin_fabsf(a);
#endif
}

void PlayerStateKnockDown_v3(Self *self, s32 a1)
{
    FUN_001c5478(self->hero, 5, a1, 0);
    if (D_003F736C >= self->end) {
        if (!(D_003FAA60 & 0x400)) {
            Obj *o = get_phys(self->hero);
            V3 v = ((V3 (*)(void *))o->vt[5].fn)((char *)o + o->vt[5].delta);

            f32 d = v3_len(&v);
            f32 k;

            k = 1.0f;
            d = fabs_(d);
            if (!(d < k))
                return;
        }
        change_state(self->hero, 5);
    }
}
