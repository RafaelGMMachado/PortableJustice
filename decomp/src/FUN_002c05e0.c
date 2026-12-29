/* FUN_002c05e0: atualizacao por quadro do personagem: conta o tempo de atordoamento e, se houver
 * alvo, vira-se para ele. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

struct VEnt { s16 delta; s16 index; void (*fn)(void *, ...); };
typedef struct { struct VEnt *vt; } Obj;

typedef struct Flag {
    char pad0[0xC];
    s32 fC;
} Flag;

typedef struct Ref {
    Flag *p;
} Ref;

typedef struct Ctx {
    s32 f0;
    Ref target;             /* 0x04 */
    f32 dt;                 /* 0x08 */
    s32 fC;
    s32 flags;              /* 0x10 */
} Ctx;

typedef struct Stun {
    char pad0[0x10];
    u64 flags;              /* 0x10 */
    char pad18[4];
    f32 time;               /* 0x1C */
} Stun;

typedef struct Self {
    struct VEnt *vt;        /* 0x00 */
    char pad4[0x54];
    char sub58[0x2DC];      /* 0x58 */
    char sub334[0x9C];      /* 0x334 */
    char sub3D0[0x58];      /* 0x3D0 */
    Stun stun;              /* 0x428 */
    char pad448[0x30];
    char sub478[4];         /* 0x478 */
} Self;

extern s32 StandardSlave_v10(void *);
extern void StandardEffects_v9(void *, Ctx *);
extern u64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, u64);
extern void StandardExternalForce_v3(void *, Ctx *);
extern void StandardBehavior_v3(void *, Ctx *);
extern void FUN_00258bf8(Self *);
extern Obj *handle_target(Ref *);
extern short FUN_00142d70(f32, f32);

#define VCALL0(o, n, type) \
    (((type (*)(void *))(o)->vt[n].fn)((char *)(o) + (o)->vt[n].delta))

static inline s32 busy(Flag *f)
{
    s32 r = 0;

    if (f != 0)
        r = f->fC != 0;
    return r;
}

static inline void stun_update(Self *self, Stun *t, Ctx *ctx)
{
    if (t->time > 0.0f && !(t->flags & ((u64)0x8000 << 17))) {
        t->time -= ctx->dt;
        if (ctx->dt > 0.0f && t->time > 0.0f) {
            FUN_00188fd0(self, actor_get_flags(self) | 0x400000);
        } else if (t->time <= 0.0f) {
            FUN_00188fd0(self, actor_get_flags(self) | 0x2800200);
        }
    }
}

void ScriptActor_v30(Self *self, Ctx *ctx)
{
    Stun *t = &self->stun;
    f32 old = t->time;
    Obj *o;

    if (StandardSlave_v10(self->sub334))
        return;
    StandardEffects_v9(self->sub478, ctx);
    stun_update(self, t, ctx);
    StandardExternalForce_v3(self->sub3D0, ctx);
    StandardBehavior_v3(self->sub58, ctx);
    if (self->stun.time < old && self->stun.time <= 0.0f) {
        FUN_00258bf8(self);
    }
    o = VCALL0(self, 41, Obj *);
    if (VCALL0(o, 11, f32) > 0.0f && (ctx->flags & 0x7C000000)) {
        Ref *r = &ctx->target;

        if (busy(r->p)) {
            if (VCALL0(self, 9, s32) < 2 || !(ctx->flags & 0x4000000)) {
                Obj *a = handle_target(r);
                V3 *p = VCALL0(a, 1, V3 *);
                f32 dy = p->y - VCALL0(self, 1, V3 *)->y;
                Obj *b = handle_target(r);
                V3 *q = VCALL0(b, 1, V3 *);
                s32 ang = FUN_00142d70(dy, q->x - VCALL0(self, 1, V3 *)->x);

                ((void (*)(void *, s32))self->vt[4].fn)((char *)self + self->vt[4].delta, ang);
            }
        }
    }
}
