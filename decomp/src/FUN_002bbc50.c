/* FUN_002bbc50: reage a um contato: entra no estado 11/12 e, se estiver perto, avisa o alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void *f;
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Self {
    VEnt *vt;           /* 0x0 */
    char p4[0x30];
    s32 f34;            /* 0x34 */
} Self;

typedef struct Info {
    char p0[0x10];
    u8 type;            /* 0x10 */
} Info;

typedef struct Msg {
    Obj *other;         /* 0x0 */
    s32 f4;             /* 0x4 */
    s32 f8;
    s32 fC;             /* 0xC */
} Msg;

typedef Info *(*InfoFn)(void *);
typedef void (*StateFn)(void *, Obj *, s32);
typedef Obj *(*BodyFn)(void *);
typedef V3 (*PosFn)(void *);
typedef void (*PosOut)(V3 *, void *);
typedef void (*SendFn)(void *, Obj *, V3 *);

static inline void set_state(Self *o, Obj *other, s32 st) {
    VEnt *e = &o->vt[5];
    ((StateFn)e->f)((char *)o + e->d, other, st);
}

static inline Obj *body(Obj *o) {
    VEnt *e = &o->vt[35];
    return ((BodyFn)e->f)((char *)o + e->d);
}

static inline V3 pos(Obj *o) {
    VEnt *e = &o->vt[5];
    return ((PosFn)e->f)((char *)o + e->d);
}

/* Mesma chamada de pos(), mas gravando direto no destino (no EE o retorno de struct vai pelo ponteiro em a0). */
static inline void pos_to(V3 *r, Obj *o) {
    VEnt *e = &o->vt[5];
#ifdef __mips__
    ((PosOut)e->f)(r, (char *)o + e->d);
#else
    *r = ((PosFn)e->f)((char *)o + e->d);
#endif
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

void StandardAction_v4(Self *self, Msg *msg) {
    VEnt *e = &self->vt[10];
    u8 type = ((InfoFn)e->f)((char *)self + e->d)->type;
    s32 flags = msg->fC;
    Obj *other = msg->other;

    if (flags & 3) {
        if (type == 15 || type == 16 || type == 17) {
            if (flags & 1)
                set_state(self, other, 12);
            else if (flags & 2)
                set_state(self, other, 11);
        }
    } else if (msg->f4 & 4) {
        if (self->f34 & 0x40) {
            set_state(self, other, 12);
        } else if (type == 15 || type == 16) {
            V3 d = pos(body(other));
            V3 m;
            if (d.x * d.x + d.y * d.y < 40000.0f) {
                Obj *o;
                VEnt *f;
                char *adj;
                V3 p;

                set_state(self, other, 12);
                o = body(other);
                {
                    V3 *r = &p;
                    f = &o->vt[6];
                    adj = (char *)o + f->d;
                    pos_to(r, body(other));
                    v3_set(&m, 0.0f, 0.0f, p.z);
                }
                ((SendFn)f->f)(adj, other, &m);
            }
        }
    }
}
