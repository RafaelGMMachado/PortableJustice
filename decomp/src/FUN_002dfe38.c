#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { char *vt; } Obj;

typedef struct Self {
    char *vt;           /* 0x0 */
    char pad4[0xC4];
    s16 xC8;            /* 0xC8 */
    s16 xCA;            /* 0xCA */
    s16 xCC;            /* 0xCC */
    char padCE[0x1A];
    s8 count;           /* 0xE8 */
    char padE9[0x97];
    s32 x180;           /* 0x180 */
    s32 x184;
    s32 x188;           /* 0x188 */
} Self;

typedef struct World {
    char pad0[0x4A4];
    s32 state;          /* 0x4A4 */
} World;

typedef struct Ref {
    void *obj;
} Ref;

typedef struct Start {
    Self *owner;        /* 0x0 */
    f32 scale;          /* 0x4 */
    s32 x8;
    s32 xC;
    s32 x10;
    s16 x14;
    s32 x18;
} Start;

typedef struct Hit {
    Ref source;         /* 0x0 */
    Ref target;         /* 0x4 */
    f32 amount;         /* 0x8 */
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 kind;           /* 0x24 */
} Hit;

extern World *D_003F9AB0;
extern char D_006CC0A8[];

extern World *handle_target(void *);
extern void SimpleAnimatedObject_v23(Self *);
extern void FUN_00258758(Self *, Start *);
extern void handle_set(Ref *, Self *);
extern void FUN_00380f70(Hit *, s32);

static inline void *vcall(void *obj, char *vt, s32 off)
{
    VE *e = (VE *)(vt + off);
    return ((void *(*)(void *))e->fn)((char *)obj + e->delta);
}

static inline void vcall1(void *obj, char *vt, s32 off, void *arg)
{
    VE *e = (VE *)(vt + off);
    ((void (*)(void *, void *))e->fn)((char *)obj + e->delta, arg);
}

static inline void ref_set(Ref *r, Self *obj)
{
    r->obj = 0;
    handle_set(r, obj);
}

static inline void start_init(Start *s, Self *owner)
{
    s->owner = owner;
    s->scale = 1.0f;
    s->x8 = 0;
    s->xC = 0;
    s->x10 = 0;
    s->x14 = 0;
    s->x18 = 0;
}

/* Atualiza o objeto: limites da fase e disparo dos eventos pendentes. Nomes são hipóteses. */
void boss_PortalBall_v23(Self *self)
{
    if (D_003F9AB0 && D_003F9AB0->state == 2 && !self->x180) {
        V3 pos = *(V3 *)vcall(self, self->vt, 8);
        s32 left = pos.x < -305.0f;
        s32 above = pos.y > 546.0f;
        s32 below = pos.y < -673.0f;

        if (left || above || below)
            vcall1(self, self->vt, 0x10, D_006CC0A8);
    }
    {
        Obj *a = vcall(self, self->vt, 0x130);

        if (vcall(a, a->vt, 0x50)) {
            Obj *b;
            Obj *c;

            self->x180 = 1;
            b = vcall(self, self->vt, 0x130);
            c = vcall(b, b->vt, 0x30);
            if (handle_target(c) == D_003F9AB0)
                self->x188 = 1;
        }
    }
    SimpleAnimatedObject_v23(self);
    {
        Start start;

        start_init(&start, self);
        FUN_00258758(self, &start);
    }
    while (self->count) {
        Hit hit;
        Hit *h;

        if (self->xCA == self->xC8)
            break;
        h = &hit;
        ref_set(&h->source, self);
        ref_set(&hit.target, 0);
        hit.amount = 0.0f;
        hit.x10 = 0;
        hit.x14 = 0;
        hit.x18 = 0;
        hit.x1C = 0;
        hit.x20 = 0;
        h->kind = 1;
        hit.amount = (f32)self->xCC;
        vcall1(self, self->vt, 0xF0, h);
        self->count--;
        FUN_00380f70(h, 2);
    }
}
