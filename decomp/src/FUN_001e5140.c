/* FUN_001e5140: controle por quadro do heroi guiado pela IA (parado, seguindo ponto, seguindo alvo). Nomes sao
 * hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Any { VE *vt; } Any;

typedef struct State {
    char p0[0xC];
    VE *vt;                 /* 0x0C */
} State;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p4[0x3D8];
    s32 busy;               /* 0x3DC */
    char p3E0[0x27];
    u8 b407;                /* 0x407 */
    char p408[0x324];
    State *states[19];      /* 0x72C */
    f32 f778;               /* 0x778 */
    char p77C[8];
    s32 state;              /* 0x784 */
    char p788[4];
    s32 next;               /* 0x78C */
} Actor;

typedef struct Ai {
    VE *vt;                 /* 0x000 */
    char p4[0x110];
    f32 f114;               /* 0x114 */
    char p118[0xC];
    V3 goal;                /* 0x124 */
    char p130[0x2C];
    s32 state;              /* 0x15C */
} Ai;

typedef struct Box { char p0[0x50]; f32 f50; } Box;
typedef struct In { char p0[0x18]; f32 x, y; } In;

typedef struct Self {
    Actor *actor;           /* 0x00 */
    char p4[0xC];
    Box *box;               /* 0x10 */
    char p14[4];
    Ai *ai;                 /* 0x18 */
    s32 mode;               /* 0x1C */
} Self;

extern s32 D_003F736C;
extern s32 D_003F7368;

extern f32 sqrtf(f32);
extern void FUN_001cd560(Actor *);
extern f32 FUN_001b59c8(s32, void *);
extern s32 FUN_001ca4f0(Actor *);
extern s32 FUN_001c8be8(Actor *, f32);
extern s32 FUN_001c5478(Actor *, s32, In *, V3 *);
extern void FUN_001cba28(Actor *, f32, f32);
extern void FUN_001cb380(Actor *);
extern void FUN_001ca4e8(Actor *, s32);
extern s32 FUN_001e3478(Ai *);
extern void FUN_001e5cc8(Self *, In *);
extern s32 FUN_001c5090(V3 *, f32);
extern void FUN_001df2f0(Ai *, s32);
extern s32 FUN_001e17c0(Ai *);
extern void FUN_001e5868(Self *, s32, V3 *);
extern s32 FUN_001e1ff0(Ai *);
extern void FUN_001e13c0(Ai *);

static inline void *vget(void *o, s32 n)
{
    VE *e = &((Any *)o)->vt[n];

    return ((void *(*)(void *))e->f)((char *)o + e->d);
}
static inline f32 vflt(void *o, s32 n)
{
    VE *e = &((Any *)o)->vt[n];

    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}
static inline V3 *getpos(void *o) { return (V3 *)vget(o, 1); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline void request(Actor *a, s32 kind)
{
    State *s = a->states[a->state];
    VE *e = &s->vt[5];

    if (((s32 (*)(void *, s32))e->f)((char *)s + e->d, kind))
        a->next = kind;
}
/* vira o heroi para o alvo da IA */
#define FACE_TARGET() { \
    void *o = vget(self->ai, 8); \
    if (o) { \
        Actor *a = self->actor; \
        VE *e = &a->vt[48]; \
        char *t = (char *)a + e->d; \
        p = *getpos(o); \
        ((void (*)(void *, s32, V3 *))e->f)(t, 0, &p); \
    } \
}

void PlayerBotStateNormal_v3(Self *self, In *in)
{
    V3 p;
    V3 d;
    s32 r;

    if (self->actor->busy) {
        f32 z;

        if ((D_003F736C ^ 1) & 1)
            FUN_001cd560(self->actor);
        z = getpos(self->actor)->z - self->actor->f778;
        if ((self->actor->b407 ^ 1) & 1) {
            if (D_003F736C & 1) {
                V3 *q = getpos(self->actor);
                f32 h = FUN_001b59c8(D_003F7368, self->actor);

                h = q->z - h;
                if (h < vflt(self->actor, 7) * 0.5f) {
                    request(self->actor, 10);
                    return;
                }
            }
        } else {
            Actor *a = self->actor;
            VE *e = &a->vt[2];
            char *t = (char *)a + e->d;
            V3 *q = getpos(a);

            v3_set(&d, 0.0f, 0.0f, z * 0.025f);
            v3_sub(&p, q, &d);
            ((void (*)(void *, V3 *))e->f)(t, &p);
        }
    }
    if (FUN_001ca4f0(self->actor) == 2) {
        FACE_TARGET()
        r = FUN_001c8be8(self->actor, 1.0f);
        FUN_001c5478(self->actor, 5, in, 0);
        if (r & 0x10)
            FUN_001cba28(self->actor, sqrtf(in->x * in->x + in->y * in->y), 0.0f);
        if (r & 0x20)
            FUN_001ca4e8(self->actor, 0);
        return;
    }
    if (FUN_001ca4f0(self->actor) == 5) {
        FACE_TARGET()
        r = FUN_001c8be8(self->actor, 1.0f);
        FUN_001c5478(self->actor, 5, in, 0);
        if (r & 0x10)
            FUN_001cb380(self->actor);
        if (r & 0x20)
            FUN_001ca4e8(self->actor, 0);
        return;
    }
    {
        s32 req = FUN_001e3478(self->ai);

        if (req == 3) {
            self->mode = req;
        } else if (req) {
            FUN_001e5cc8(self, in);
            return;
        }
    }
    switch (self->mode) {
    case 0:
        p = *getpos(self->actor);
        if (self->ai->f114 + 24.0f < self->box->f50 || FUN_001c5090(&p, 0.0f)) {
            FUN_001df2f0(self->ai, 1);
            self->mode = 1;
        } else if (FUN_001e17c0(self->ai)) {
            self->mode = 2;
            FUN_001df2f0(self->ai, 2);
        }
        break;
    case 1:
        if (self->box->f50 < self->ai->f114 + 24.0f && FUN_001e17c0(self->ai)) {
            self->mode = 2;
            FUN_001df2f0(self->ai, 2);
            return;
        }
        if (self->ai->state == 0)
            FUN_001df2f0(self->ai, 1);
        p = self->ai->goal;
        FUN_001e5868(self, 1, &p);
        p = *getpos(self->actor);
        if (self->box->f50 <= self->ai->f114 - 24.0f && !FUN_001c5090(&p, 0.0f)) {
            if (self->ai->state == 4)
                vget(vget(vget(self->actor, 36), 12), 2);
            FUN_001df2f0(self->ai, 0);
            self->mode = 0;
        }
        break;
    case 2:
        if (vget(self->ai, 8)) {
            if (FUN_001e1ff0(self->ai)) {
                FUN_001e13c0(self->ai);
                self->mode = 0;
                return;
            }
            if (self->ai->state == 0) {
                self->mode = 0;
                return;
            }
            FUN_001e5868(self, 2, getpos(vget(self->ai, 8)));
        } else {
            if (FUN_001e1ff0(self->ai))
                FUN_001e13c0(self->ai);
            self->mode = 0;
            FUN_001df2f0(self->ai, 0);
        }
        break;
    case 3:
        if (self->ai->state == 0)
            self->mode = 0;
        break;
    }
    FUN_001e5cc8(self, in);
}
