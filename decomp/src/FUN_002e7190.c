/* Monta a mensagem e a repassa aos componentes; devolve 1 se algum a aceitou. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

typedef struct Obj Obj;
typedef struct { s16 delta; s16 index; Obj *(*fn)(void *); } VObj;
typedef struct { s16 delta; s16 index; f32 (*fn)(void *); } VFlt;
typedef struct { s16 delta; s16 index; s32 (*fn)(void *); } VInt;
typedef struct { s16 delta; s16 index; void (*fn)(void *, s16); } VSet;
struct Obj { char *vt; };

typedef struct {
    Obj *from;
    f32 scale;
    V3 v;
    u16 id;
    s32 extra;
} Msg;

extern s64 actor_get_flags(void *);
extern void FUN_00181f50(Obj *, s32);
extern void FUN_00257660(Obj *);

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

static inline s32 vint(Obj *o, s32 off)
{
    VInt *e = (VInt *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

typedef struct { s16 delta; s16 index; s32 (*fn)(void *, Msg *); } VMsg;

static inline s32 vmsg(Obj *o, s32 off, Msg *m)
{
    VMsg *e = (VMsg *)(o->vt + off);

    return e->fn((char *)o + e->delta, m);
}

s32 FUN_002e7190(Obj *self)
{
    Msg msg;
    s64 had;
    s32 r;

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
    r = 0;
    if (vmsg(vobj(self, 0x118), 0x10, &msg))
        r = 1;
    FUN_00257660(self);
    vmsg(vobj(self, 0x120), 0x10, &msg);
    if (vmsg(vobj(self, 0x150), 0x40, &msg))
        r = 1;
    vmsg(vobj(self, 0x128), 0x30, &msg);
    return r;
}
