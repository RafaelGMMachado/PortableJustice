#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Sub { char pad0[0xC]; char *vt; } Sub;
typedef struct Actor {
    char *vt;               /* 0x000 */
    char pad4[0x364];
    s32 slot;               /* 0x368 */
    char pad36C[0x9B];
    u8 f407;                /* 0x407 */
    char pad408[0x1CC];
    s32 busy;               /* 0x5D4 */
    char pad5D8[0x154];
    Sub *subs[21];          /* 0x72C */
    char pad780[4];
    s32 kind;               /* 0x784 */
    char pad788[4];
    s32 next;               /* 0x78C */
} Actor;
typedef struct Anim { char pad0[0xC]; u32 a, b, c; } Anim;
typedef struct { void *p; } Handle;

typedef struct Self {
    char pad0[0xD0];
    Handle h;               /* 0xD0 */
    char padD4[0x68];
    Actor *actor;           /* 0x13C */
    char pad140[4];
    Anim *anim;             /* 0x144 */
    char pad148[0x10];
    s32 idx;                /* 0x158 */
    char pad15C[0x10];
    s32 wait;               /* 0x16C */
    char pad170[0xC];
    u32 flags;              /* 0x17C */
} Self;

extern u32 D_003FAD00[2];
extern u32 D_003FAD20[2];
extern u32 FUN_001cd158(s32, s32);
extern s32 FUN_001c76f0(Actor *);
extern void *handle_target(Handle *);
extern s32 FUN_001ca4f0(Actor *);
extern void FUN_001cba28(Actor *, f32, f32);
extern void FUN_001ca4e8(Actor *, s32);
extern void FUN_001caf90(Actor *, s32);

static inline s32 ne(s32 a, s32 b)
{
    return a != b;
}

static inline void request(Actor *a, s32 st)
{
    Sub *s = a->subs[a->kind];
    VE *e = (VE *)(s->vt + 0x28);

    if (((s32 (*)(void *, s32))e->fn)((char *)s + e->delta, st))
        a->next = st;
}

/* Executa o estado atual da IA sobre o ator (nomes sao hipoteses). */
void FUN_001dfea0(Self *self)
{
    s32 state = self->flags & 0x1E;

    if (state == 4) {
        s32 i = self->idx;
        Anim *an = self->anim;
        u32 bit = FUN_001cd158(i, (self->flags >> 5) & 7);
        u32 *m = &D_003FAD20[i];

        u32 a = an->a | *m;
        u32 b = an->b;
        u32 c;

        an->a = a;
        a |= bit;
        b |= *m;
        c = an->c;
        an->b = b;
        b |= bit;
        c |= *m;
        an->a = a;
        an->b = b;
        an->c = c | bit;
    } else if (state == 6) {
        if (!FUN_001c76f0(self->actor) || (self->actor->f407 & 1)) {
            Actor *a = self->actor;

            if (a->kind == 10) {
                if (!self->wait) {
                    request(a, 6);
                    self->actor->busy = 1;
                }
            } else {
                self->wait = 2;
            }
        }
    } else if (state == 8) {
        u32 m = D_003FAD00[self->actor->slot];
        Anim *an = self->anim;

        an->a |= m;
        an->b |= m;
        an->c |= m;
    } else if (state == 0xE) {
        u32 m = D_003FAD00[self->actor->slot];
        Anim *an = self->anim;
        Actor *a;
        VE *e;
        char *th;

        an->a |= m;
        an->b |= m;
        an->c |= m;
        a = self->actor;
        e = (VE *)(a->vt + 0x180);
        th = (char *)a + e->delta;
        {
            Sub *o = (Sub *)handle_target(&self->h);
            V3 *v;
            V3 p;
            VE *f = (VE *)(*(char **)o + 8);

            v = ((V3 *(*)(void *))f->fn)((char *)o + f->delta);
            p = *v;
            ((void (*)(void *, s32, V3 *))e->fn)(th, 0, &p);
        }
        if (ne(self->actor->kind, 0xF)) {
            if (FUN_001ca4f0(self->actor) == 1) {
                FUN_001cba28(self->actor, 0.85f, 100.0f);
                FUN_001ca4e8(self->actor, 0);
            } else if (FUN_001ca4f0(self->actor) == 4) {
                FUN_001caf90(self->actor, 0);
            }
            request(self->actor, 0xF);
        }
    }
}
