/* FUN_00270030: atualizacao do objeto: move os pontos ou avisa o alvo e solta os eventos
 * pendentes. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Clip { s32 a, b, c, d; } Clip;
typedef struct Self {
    VEnt *vt;
    char padA[0xC4];
    s16 cur;            /* 0xC8 */
    s16 end;            /* 0xCA */
    s16 value;          /* 0xCC */
    char padCE[0x1A];
    s8 pending;         /* 0xE8 */
    char padE9[0x13];
    s32 dead;           /* 0xFC */
    char pad100[0x6C];
    f32 gravity;        /* 0x16C */
    char pad170[0xB0];
    s32 life;           /* 0x220 */
} Self;

typedef struct Msg {
    Self *owner;
    f32 scale;
    V3 v;
    s16 kind;           /* 0x14 */
    s32 flags;          /* 0x18 */
} Msg;

typedef struct Handle { void *p; } Handle;

typedef struct Evt {
    Handle from;        /* 0x00 */
    Handle to;          /* 0x04 */
    f32 value;          /* 0x08 */
    s32 f0C;
    s32 f10;            /* 0x10 */
    V3 v;               /* 0x14 */
    s32 f20;            /* 0x20 */
    s32 type;           /* 0x24 */
} Evt;

extern void FUN_00182110(Self *self);
extern s32 FUN_00181f50(Self *self, s32 ticks);
extern void FUN_0026c7b8(Self *self);
extern void FUN_00258758(Self *self, Msg *m);
extern void FUN_00270b18(Self *self, V3 *spin, V3 *move);
extern void FUN_00271458(Self *self);
extern void FUN_00270c88(Self *self);
extern void FUN_00271660(Self *self);
extern void handle_set(Handle *h, void *obj);
extern void FUN_00380f70(void *p, s32 n);

static inline void *vcall(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((void *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void vcall2(void *o, s32 i, void *a) {
    VEnt *e = &((Obj *)o)->vt[i];
    ((void (*)(void *, void *))e->fn)((char *)o + e->delta, a);
}

static inline void v3set(V3 *o, f32 x, f32 y, f32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline s32 has_clip(Clip **p) {
    Clip *c = *p;
    s32 r = 0;

    if (c != 0)
        r = c->d != 0;
    return r;
}

static inline void msg_init(Msg *m, Self *self) {
    m->owner = self;
    m->scale = 1.0f;
    v3set(&m->v, 0.0f, 0.0f, 0.0f);
    m->kind = 0;
    m->flags = 0;
}

static inline void handle_init(Handle *h, void *obj) {
    h->p = 0;
    handle_set(h, obj);
}

static inline void evt_init(Evt *e, Self *self) {
    handle_init(&e->from, self);
    handle_init(&e->to, 0);
    e->value = 0.0f;
    e->f10 = 0;
    v3set(&e->v, 0.0f, 0.0f, 0.0f);
    e->f20 = 0;
    e->type = 1;
    e->value = self->value;
}

typedef union Locals {
    Msg m;
    Evt e;
    struct {
        Msg m;
        V3 spin __attribute__((aligned(16)));
        V3 move __attribute__((aligned(16)));
    } s;
} Locals;

void BreakableCar_v23(Self *self) {
    Locals u;

    if (self->dead != 0) {
        FUN_00182110(self);
        return;
    }
    self->life = FUN_00181f50(self, 0x258);

    if (has_clip((Clip **)vcall(vcall(self, 38), 6))) {
        FUN_0026c7b8(self);
        msg_init(&u.m, self);
        FUN_00258758(self, &u.m);
    } else {
        msg_init(&u.m, self);
        vcall2(vcall(self, 42), 8, &u.m);
        v3set(&u.s.spin, 0.0f, 0.0f, 0.0f);
        v3set(&u.s.move, 0.0f, 0.0f, self->gravity * -10.0f);
        FUN_00270b18(self, &u.s.spin, &u.s.move);
        FUN_00271458(self);
        FUN_00270c88(self);
    }

    while (self->pending != 0 && self->end != self->cur) {
        evt_init(&u.e, self);
        vcall2(self, 30, &u.e);
        self->pending--;
        FUN_00380f70(&u.e, 2);
    }
    FUN_00271660(self);
}
