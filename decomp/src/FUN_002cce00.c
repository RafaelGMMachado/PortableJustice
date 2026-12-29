/* FUN_002cce00: passo do ator; repassa a mensagem aos componentes e, se nenhum assumiu o
 * movimento, acumula o giro (dispara animacao de virada) e move. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

typedef struct Obj Obj;
typedef struct { s16 delta; s16 index; Obj *(*fn)(void *); } VObj;
typedef struct { s16 delta; s16 index; f32 (*fn)(void *); } VFlt;
typedef struct { s16 delta; s16 index; s32 (*fn)(void *); } VInt;
typedef struct { s16 delta; s16 index; void (*fn)(void *, s16); } VSet;
struct Obj {
    char *vt;
    char p4[0x484];
    s32 turn;               /* 0x488 */
    char p48C[4];
    s32 cooldown;           /* 0x490 */
    char p494[0x70];
    s32 state;              /* 0x504 */
};

typedef struct {
    Obj *from;
    f32 scale;
    V3 v;
    s16 id;
    s32 extra;
    s32 reserved[4];        /* nao usados aqui; o original reserva o espaco */
} Msg;

typedef struct { s16 delta; s16 index; s32 (*fn)(void *, Msg *); } VMsg;

extern s64 actor_get_flags(void *);
extern void FUN_00181f50(Obj *, s32);
extern void FUN_00257660(Obj *);
extern s32 FUN_002cb490(Obj *);
extern void FUN_002cae10(Obj *, char *);
extern void FUN_00186828(Obj *, V3 *, s32, s32, s32, s32);
extern char D_003E71F0[];
extern char D_003E7200[];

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

static inline s32 vmsg(Obj *o, s32 off, Msg *m)
{
    VMsg *e = (VMsg *)(o->vt + off);

    return e->fn((char *)o + e->delta, m);
}

static inline void set_id(Obj *o, Msg *m)
{
    VSet *e = (VSet *)(o->vt + 0x20);
    char *obj = (char *)o + e->delta;

    e->fn(obj, m->id + vint(o, 0x18));
}

void FUN_002cce00(Obj *self)
{
    Msg msg;
    s32 lim;
    s64 had;

    lim = 0x1555;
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
    vmsg(vobj(self, 0x118), 0x10, &msg);
    FUN_00257660(self);
    vmsg(vobj(self, 0x120), 0x10, &msg);
    vmsg(vobj(self, 0x150), 0x40, &msg);
    if (!vint(vobj(self, 0x130), 0x50)) {
        if (FUN_002cb490(self) && self->state != 7) {
            self->turn += msg.id;
            if (self->turn > lim) {
                FUN_002cae10(self, D_003E71F0);
                self->turn = 0;
                self->cooldown = 60;
            } else if (self->turn < -0x1555) {
                FUN_002cae10(self, D_003E7200);
                self->turn = 0;
                self->cooldown = 60;
            }
        }
        set_id(self, &msg);
        FUN_00186828(self, &msg.v, 0, 0, 0, 0);
    }
    vmsg(vobj(self, 0x128), 0x30, &msg);
}
