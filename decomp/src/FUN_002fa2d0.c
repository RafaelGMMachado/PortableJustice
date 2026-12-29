#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { f32 x, y, z; } V3;
typedef struct Ent { s16 delta; s16 index; void *fn; } Ent;
typedef struct Obj { u8 *vt; } Obj;
typedef struct Estado { s32 pad0; u8 *vt; } Estado;

typedef struct Msg {
    void *dono;             /* 0x00 */
    f32 peso;               /* 0x04 */
    V3 v;                   /* 0x08 */
    s16 h14;                /* 0x14 */
    s32 f18;                /* 0x18 */
} Msg;

typedef struct Maquina {
    s8 atual;               /* 0x00 */
    s8 prox;                /* 0x01 */
    s8 ant;                 /* 0x02 */
    Estado **tab;           /* 0x04 */
} Maquina;

typedef struct Self {
    u8 *vt;                 /* 0x000 */
    u8 pad4[0x54];
    Maquina st;             /* 0x058 */
    u8 pad60[0x458];
    u8 h4B8[0x4C];          /* 0x4B8 */
    void *h504;             /* 0x504 */
    u8 pad508[8];
    s32 f510;               /* 0x510 */
} Self;

typedef struct Slot { u8 pad0[0x70]; Obj *obj; u8 pad74[0x44]; } Slot;

extern Slot D_006C2D60[];
extern s32 D_003F85F8;
extern s32 D_003F736C;

extern s32 FUN_001ccca8(s32);
extern void StandardTarget_v5(void *, s32);
extern void FUN_002fb468(Self *);
extern void *handle_target(void *);
extern void FUN_002fabc8(Self *, V3 *, f32);
extern s32 FUN_002fb298(Self *);
extern void FUN_002fb450(Self *);
extern void FUN_002fad78(Self *);

#define ENT(o, off) ((Ent *)((o)->vt + (off)))
#define THIS(o, e) ((u8 *)(o) + (e)->delta)

static inline void *vget(void *self, u8 *vt, s32 off) {
    Ent *e = (Ent *)(vt + off);
    return ((void *(*)(void *))e->fn)((u8 *)self + e->delta);
}

static inline s32 vale(void **h) { return *h != 0; }
static inline s32 ne(s32 a, s32 b) { return a != b; }
static inline s32 resto(s32 a, s32 b) { return a % b; }
static inline void v3set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

void boss_TheKey_v23(Self *self) {
    Msg msg;
    V3 d;
    s32 i;
    void *h;
    Maquina *st;

    msg.dono = self;
    msg.peso = 1.0f;
    {
        V3 *v = &msg.v;
        v->x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
    }
    msg.h14 = 0;
    msg.f18 = 0;
    for (i = 0; i < D_003F85F8; i++) {
        if (FUN_001ccca8(i)) {
            Obj *o = D_006C2D60[i].obj;
            Ent *e = ENT(o, 0x80);
            ((void (*)(void *, f32))e->fn)(THIS(o, e), 0.5f);
        }
    }
    h = self->h4B8;
    st = &self->st;
    {
        Obj *o = (Obj *)vget(self, self->vt, 0x150);
        Ent *e = ENT(o, 0x40);
        ((void (*)(void *, Msg *))e->fn)(THIS(o, e), &msg);
    }
    {
        Obj *o = (Obj *)vget(self, self->vt, 0x120);
        Obj *p = (Obj *)vget(o, o->vt, 0x60);
        Ent *e = ENT(p, 0x20);
        ((void (*)(void *, Msg *, void *, s32))e->fn)(THIS(p, e), &msg, h, 1);
    }
    {
        Obj *o = (Obj *)vget(self, self->vt, 0x120);
        Obj *p = (Obj *)vget(o, o->vt, 0x40);
        Ent *e = ENT(p, 0x10);
        ((void (*)(void *, Msg *, f32))e->fn)(THIS(p, e), &msg, 1.0f);
    }
    switch (self->st.atual) {
    case 3:
        if (st->prox != -1 && st->prox != self->st.atual) {
            StandardTarget_v5(h, 0);
        }
    default:
        if (resto(D_003F736C, 120) == 0) {
            FUN_002fb468(self);
        }
        if (self->f510 == 0) {
            if (self->st.atual != 3) if (self->st.atual != 2) if (vale(&self->h504)) {
                Obj *o = (Obj *)handle_target(&self->h504);
                V3 *a = (V3 *)vget(o, o->vt, 8);
                v3sub(&d, a, (V3 *)vget(self, self->vt, 8));
                if (d.x != 0.0f || d.y != 0.0f || d.z != 0.0f) {
                    FUN_002fabc8(self, &d, 0.1f);
                }
            }
        }
        if (st->prox == self->st.atual) {
            st->prox = -1;
        }
        if (st->prox != -1) {
            {
                Estado *s = st->tab[self->st.atual];
                vget(s, s->vt, 0x10);
            }
            st->ant = self->st.atual;
            self->st.atual = st->prox;
            st->prox = -1;
            {
                Estado *s = st->tab[self->st.atual];
                vget(s, s->vt, 8);
            }
        }
        if (FUN_002fb298(self)) {
            FUN_002fb450(self);
        }
        {
            Estado *s = st->tab[self->st.atual];
            vget(s, s->vt, 0x18);
        }
        FUN_002fad78(self);
        break;
    case 1:
        {
            Estado *s = st->tab[1];
            vget(s, s->vt, 0x18);
        }
        break;
    }
}
