#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_00268b68: avisa o objeto quando o estado 0x10 muda depois de avancar pela duracao (minimo 600).
   Nomes sao hipoteses. */

typedef struct { f32 x, y, z; } V3;

typedef struct Obj Obj;
typedef struct { s16 delta; s16 index; Obj *(*fn)(void *); } VObj;
typedef struct { s16 delta; s16 index; f32 (*fn)(void *); } VFlt;
struct Obj { char *vt; };

typedef struct {
    Obj *from;
    f32 scale;
    V3 v;
    s16 id;
    s32 extra;
} Msg;

extern s64 actor_get_flags(void *);
extern void FUN_00181f50(Obj *, s32);
extern void AnimationOnlyBehavior_v2(Obj *, Msg *);
extern void StandardEffects_v8(Obj *, Msg *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void msg_init(Msg *m, Obj *from, f32 scale)
{
    m->from = from;
    m->scale = scale;
    v3_set(&m->v, 0.0f, 0.0f, 0.0f);
    m->id = 0;
    m->extra = 0;
}

static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;

#if defined(__mips__)
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
#else
    r = a > b ? a : b;
#endif
    return r;
}

static inline Obj *vobj(Obj *o, s32 off)
{
    VObj *e = (VObj *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline f32 vflt(Obj *o, s32 off)
{
    VFlt *e = (VFlt *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

extern void FUN_00257660(void *);
void BehaviorlessTileActor_v23(Obj *self)
{
    Msg msg;
    s64 had;

    msg_init(&msg, self, 1.0f);
    had = actor_get_flags(self) & 0x10;
    FUN_00181f50(self, (s32)fmax_(vflt(vobj(vobj(self, 0x120), 0x68), 0x48), 600.0f));
    if (had) {
        if (!(actor_get_flags(self) & 0x10)) {
            msg.extra |= 2;
        }
    } else {
        if (actor_get_flags(self) & 0x10) {
            msg.extra |= 1;
        }
    }
    StandardEffects_v8((Obj *)((char *)self + 0x1BC), &msg);
    AnimationOnlyBehavior_v2((Obj *)((char *)self + 0x58), &msg);
    FUN_00257660(self);
}
