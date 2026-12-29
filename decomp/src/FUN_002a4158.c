/* FUN_002a4158 (SimpleAnimatedObject): entrega um golpe do proprio objeto e avanca a animacao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2 __attribute__((aligned(16)));
typedef struct VE { s16 d; s16 pad; void *(*fn)(); } VE;
typedef struct Any { VE *vt; } Any;

typedef struct Obj {
    VE *vt;
    char p4[0x138];
    s32 anim[2];        /* 0x13C */
    s32 playing;        /* 0x144 */
    char p148[0x1C];
    f32 dt;             /* 0x164 */
    char p168[8];
    s32 off;            /* 0x170 */
    s32 x174;
    s32 timed;          /* 0x178 */
    s16 events;         /* 0x17C */
} Obj;

typedef struct Hit {
    Obj *owner;
    f32 amount;
    V3 pos;
    u16 flags;
    s32 extra;
} Hit;

extern s32 FUN_00181f50(Obj *self, s32 n);
extern s16 anim_advance(void *anim, f32 dt, void *pos, V2 *move, u16 *turn);

static inline void vzero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void hit_init(Hit *h, Obj *owner, f32 amount)
{
    h->owner = owner;
    h->amount = amount;
    vzero(&h->pos);
    h->flags = 0;
    h->extra = 0;
}

static inline Any *part(Obj *o) { VE *e = &o->vt[42]; return e->fn((char *)o + e->d); }
static inline void take(Any *o, Hit *h) { VE *e = &o->vt[8]; e->fn((char *)o + e->d, h); }

void SimpleAnimatedObject_v23(Obj *self)
{
    Hit hit;
    V2 move;
    u16 turn __attribute__((aligned(16)));

    if (self->off)
        return;
    if (self->timed && !FUN_00181f50(self, 600))
        return;
    hit_init(&hit, self, 1.0f);
    take(part(self), &hit);
    if (self->playing) {
        move.x = 0.0f;
        move.y = 0.0f;
        self->events = anim_advance(self->anim, self->dt, 0, &move, &turn);
    }
}
