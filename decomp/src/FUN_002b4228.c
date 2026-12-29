#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef struct Obj { struct VE *vt; } Obj;

typedef struct Self {
    struct VE *vt;
    char pad4[0x60 - 4];
    s32 state;
    s32 saved;
    s32 blinking;
    s32 timer;
    s32 count;
} Self;

typedef struct Msg {
    Self *owner;
    f32 amount;
    V3 dir;
    s16 kind;
    s32 extra;
} Msg;

typedef Obj *(*GetObj)(void *);
typedef void (*Send)(void *, Msg *, f32);

#define VENT(o, off) ((struct VE *)((char *)((Obj *)(o))->vt + (off)))
#define VCALL0(o, off) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); ((GetObj)e_->f)(o_ + e_->d); })

extern void FUN_002b4330(Self *);

static inline void v3zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void msg_init(Msg *m, Self *owner, f32 amount)
{
    m->owner = owner;
    m->amount = amount;
    v3zero(&m->dir);
    m->kind = 0;
    m->extra = 0;
}

void HOJGlobe_v23(Self *self)
{
    Msg msg;

    msg_init(&msg, self, 1.0f);
    {
        Obj *a = VCALL0(self, 0x120);
        Obj *b = VCALL0(a, 0x40);
        struct VE *e = VENT(b, 0x10);
        ((Send)e->f)((char *)b + e->d, &msg, 1.0f);
    }
    if (self->timer == 5) {
        FUN_002b4330(self);
        self->timer = 0;
    }
    if (self->blinking != 0) {
        s32 t = self->state ^ 1;

        self->state = t;
        if (t == 0) {
            self->count++;
        }
        if (self->count == 6) {
            self->blinking = 0;
            self->state = self->saved;
            self->count = 0;
        }
    }
    self->timer++;
}
