/* FUN_002bca68: trata os eventos em `flags`: limpa os estados, reinicia o registro de
 * animacao quando preciso e avisa o objeto. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
extern char D_003B57F0[];

#ifdef __mips__
extern s32 actor_get_flags(void *);
#else
extern long long actor_get_flags(void *); /* 64 bits: a metade de cima também volta para as marcas */
#endif
#ifdef __mips__
extern void FUN_00188fd0(void *, s32);
#else
extern void FUN_00188fd0(void *, long long);
#endif
extern void ScriptFunction_construct_0019d000(void *);
extern void FUN_0019d0c0(void *, void *);
extern void ScriptFunction_destroy(void *, s32);

typedef struct Msg {
    s32 base[2];
    void *vt; /* 0x08 */
    u16 a;    /* 0x0C */
    u16 b;    /* 0x0E */
    u8 kind;  /* 0x10 */
} Msg;

typedef struct Actor {
    VEnt *vt;           /* 0x00 */
    char pad4[4];
    char msg[0x10];     /* 0x08 */
    u8 kind;            /* 0x18 */
    char pad19[0x1B];
    u32 flags;          /* 0x34 */
} Actor;

typedef struct Info {
    char pad0[0x10];
    u8 type;
} Info;

static inline Info *info(Actor *o) {
    VEnt *e = &o->vt[10];
    return ((Info *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void msg_ctor(Msg *m) {
    ScriptFunction_construct_0019d000(m);
    m->vt = D_003B57F0;
    m->a = 0;
    m->b = 0;
    m->kind = 0;
}

static inline void msg_assign(Msg *d, Msg *s) {
    FUN_0019d0c0(d, s);
    d->a = s->a;
    d->b = s->b;
    d->kind = s->kind;
}

static inline void msg_dtor(Msg *m) {
    m->vt = D_003B57F0;
    ScriptFunction_destroy(m, 2);
}

static inline void reset(Actor *self) {
    Msg m;

    msg_ctor(&m);
    msg_assign((Msg *)self->msg, &m);
    msg_dtor(&m);
}

/* os tipos 0xF, 0xB e 0xC nao pedem reinicio */
static inline void check_kind(u8 kind, s32 *state) {
    if (kind != 0xF && kind != 0xB && kind != 0xC) {
        *state = 1;
    }
}

void StandardAction_v7(Actor *self, void *obj, s32 flags) {
    s32 state = 0;

    if (flags & 2) {
        self->flags = (self->flags & 0xFFFFFDB9) | 1;
    } else if (flags & 1) {
    } else if (flags & 0x204) {
        self->flags = (self->flags & 0xFFFFFDB9) | 1;
        FUN_00188fd0(obj, actor_get_flags(obj) & ~0x200);
    } else if (flags & 0x40) {
        self->flags = (self->flags & 0xFFFFFDB9) | 1;
    }
    if (flags & 8) {
        state = 1;
        self->flags &= ~8;
    }
    if (flags & 0x10) {
        self->flags &= 0xFFFFFFEF;
        check_kind(self->kind, &state);
    }
    if (flags & 0x20) {
        state = 1;
        self->flags &= 0xFFFFFFDF;
    }
    if (flags & 0x80) {
        self->flags &= 0xFFFFFF7F;
    }
    if (flags & 0x100) {
        self->flags &= 0xFFFFFEFF;
    }
    if (flags & 0x400) {
        self->flags &= 0xFFFFFBFF;
    }
    if (flags & 0x400000) {
        self->flags &= 0xFFBFFFFF;
        if (info(self)->type == 1) {
            state = 1;
        } else {
            u8 t = info(self)->type;

            if (t == 2) {
                state = t;
            }
        }
    }
    if (self->flags == 0) {
        self->flags = 1;
    }
    if (state == 1 && info(self)->type == state) {
        reset(self);
    } else if (state == 2 && info(self)->type == state) {
        reset(self);
    }
    if (state != 0) {
        VEnt *e = &self->vt[5];

        ((void (*)(void *, void *, s32))e->fn)((char *)self + e->delta, obj, state);
    }
}
