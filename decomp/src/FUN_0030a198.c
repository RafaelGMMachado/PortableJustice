/* FUN_0030a198: passo por quadro de um inimigo/ator com maquina de estados. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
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
    u8 pad60[0x18];
    u8 h78[0x58];           /* 0x078 */
    void *hD0;              /* 0x0D0 */
    u8 padD4[0x328];
    s32 f3FC;               /* 0x3FC */
    s32 f400;               /* 0x400 */
} Self;

typedef struct Slot { u8 pad0[0x6C]; Obj *obj; u8 pad70[0x48]; } Slot;

extern Slot D_006C2D60[];

extern u64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, u64);
extern void FUN_00181bb8(u64 *);
extern void FUN_00181bd0(void);
extern void *handle_target(void *);
extern void FUN_0030a938(void *, V3 *, f32);
extern void FUN_0030b158(void *);
extern s32 FUN_0030b9c0(void *);
extern void FUN_0030b9d8(void *);

#define ENT(o, off) ((Ent *)((o)->vt + (off)))
#define THIS(o, e) ((u8 *)(o) + (e)->delta)

static inline void *vget(void *self, u8 *vt, s32 off) {
    Ent *e = (Ent *)(vt + off);
    return ((void *(*)(void *))e->fn)((u8 *)self + e->delta);
}

static inline s32 vale(void **h) { return *h != 0; }
static inline void v3set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void espera(s32 n) { do { n--; __asm__ __volatile__("nop\n\tnop\n\tnop\n\tnop"); } while (n >= 0); }
static inline void troca(Self *self, Maquina *st) {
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
    {
        Estado *s = st->tab[self->st.atual];
        vget(s, s->vt, 0x18);
    }
}

void boss_WMLeader_v23(Self *self) {
    Msg msg;
    V3 d;
    u64 v;
    s32 i;
    Maquina *st;

    if (self->f3FC == 0) {
        self->f3FC = 1;
        espera(2);
    }
    FUN_00188fd0(self, actor_get_flags(self) | ((u64)0x8000 << 23));
    v = ((u64)0xA002 << 22) | 0x200;
    FUN_00181bb8(&v);
    FUN_00181bd0();
    if (self->f400 != 0) {
        for (i = 0; i < 2; i++) {
            Obj *o = D_006C2D60[i].obj;
            V3 *p = (V3 *)vget(o, o->vt, 8);
            if (p->y > 680.0f) {
                self->f400 = 0;
            }
        }
        return;
    }
    msg.dono = self;
    msg.peso = 1.0f;
    {
        V3 *w = &msg.v;
        w->x = 0.0f;
        w->y = 0.0f;
        w->z = 0.0f;
    }
    msg.h14 = 0;
    msg.f18 = 0;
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
        ((void (*)(void *, Msg *, void *, s32))e->fn)(THIS(p, e), &msg, self->h78, 1);
    }
    {
        Obj *o = (Obj *)vget(self, self->vt, 0x120);
        Obj *p = (Obj *)vget(o, o->vt, 0x40);
        Ent *e = ENT(p, 0x10);
        ((void (*)(void *, Msg *, f32))e->fn)(THIS(p, e), &msg, 1.0f);
    }
    if (st->prox == 1) {
        troca(self, st);
    } else if (self->st.atual == 1) {
    } else if (self->st.atual == 4) {
        st->prox = 4;
        troca(self, st);
    } else {
        if (self->st.atual != 2) if (self->st.atual != 3) if (vale(&self->hD0)) {
            Obj *o = (Obj *)handle_target(&self->hD0);
            V3 *a = (V3 *)vget(o, o->vt, 8);
            v3sub(&d, a, (V3 *)vget(self, self->vt, 8));
            if (d.x != 0.0f || d.y != 0.0f || d.z != 0.0f) {
                FUN_0030a938(self, &d, 0.1f);
            }
        }
        FUN_0030b158(self);
        if (FUN_0030b9c0(self)) {
            FUN_0030b9d8(self);
        }
        troca(self, st);
    }
}
