/* FUN_001e0710: um passo da IA contra o alvo: troca de modo pela altura, para ao chegar perto e senao converte a
 * direcao ate o alvo em eixos da camera (irma de FUN_001e0358). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 x, y; } V2;

typedef struct Ent { s16 delta; s16 index; void *fn; } Ent;

typedef struct Modo {
    u8 pad0[0xC];
    u8 *vt;                 /* 0x0C */
} Modo;

typedef struct Obj {
    u8 *vt;                 /* 0x000 */
    u8 pad4[0x364];
    void *h368;             /* 0x368 */
    u8 pad36C[0x70];
    s32 f3DC;               /* 0x3DC */
    u8 pad3E0[0x27];
    u8 f407;                /* 0x407 */
    u8 pad408[0x1CC];
    s32 f5D4;               /* 0x5D4 */
    u8 pad5D8[0x58];
    s32 f630;               /* 0x630 */
    u8 pad634[0xF8];
    Modo *modos[22];        /* 0x72C */
    s32 modo;               /* 0x784 */
    s32 pad788;
    s32 prox;               /* 0x78C */
} Obj;

typedef struct Saida { u8 pad0[0x18]; f32 x, y; } Saida;

typedef struct Self {
    u8 pad0[0x13C];
    Obj *obj;               /* 0x13C */
    s32 pad140;
    Saida *saida;           /* 0x144 */
    s32 alvo;               /* 0x148 */
    u8 pad14C[0x18];
    s32 quando;             /* 0x164 */
    u8 pad168[0x8C];
    u16 espera;             /* 0x1F4 */
} Self;

typedef struct Ator { u8 *vt; } Ator;
extern s32 D_003F736C;
extern void handle_set(void *, void *);

typedef struct Mtx { u8 pad0[8]; f32 m02; u8 padC[8]; f32 m12; } Mtx;
extern Mtx D_006BC800;

extern s32 FUN_001cd490(void *);
extern s32 lib_fixunssfsi(f32 v); /* float para inteiro sem sinal (libgcc) */
extern void FUN_001df2f0(Self *, s32);

static inline s32 pode(Modo *m, s32 n) {
    Ent *e = (Ent *)(m->vt + 0x28);
    return ((s32 (*)(void *, s32))e->fn)((u8 *)m + e->delta, n);
}

static inline void troca(Obj *o, s32 n) {
    if (pode(o->modos[o->modo], n)) {
        o->prox = n;
    }
}

static inline void v3set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline f32 rsqrt_(f32 v) {
    union { f32 f; u32 u; } c;
    c.f = v;
    c.u = lib_fixunssfsi((f32)c.u * -0.5f + 1.5973587e9f);
    return c.f;
}

static inline void v2set(V2 *r, f32 x, f32 y) { r->x = x; r->y = y; }
static inline void v2scale(V2 *r, f32 k) { v2set(r, r->x * k, r->y * k); }
static inline V2 *v2norm(V2 *v) {
    v2scale(v, rsqrt_(v->x * v->x + v->y * v->y));
    return v;
}
static inline f32 v2dot(V2 *a, V2 *b) { return a->x * b->x + a->y * b->y; }

static inline void *vent(void *o, s32 off) { return *(u8 **)o + off; }
static inline V3 *o_pos(void *o) { Ent *e = vent(o, 0x8); return ((V3 *(*)(void *))e->fn)((u8 *)o + e->delta); }
static inline f32 o_f(void *o, s32 off) { Ent *e = vent(o, off); return ((f32 (*)(void *))e->fn)((u8 *)o + e->delta); }

s32 FUN_001e0710(Self *self, Ator *other) {
    V3 pos;
    V3 d;
    V2 v;
    V2 f;
    V2 n;
    V2 g;
    V2 m;
    V2 r;
    Saida *s;
    f32 alto;
    f32 raio;
    f32 dist2;

    pos = *o_pos(other);
    v3sub(&d, &pos, o_pos(self->obj));
    alto = o_f(self->obj, 0x38);
    alto += o_f(other, 0x38) * 0.5f;
    if (self->espera == 0) {
        if (d.z < -48.0f) {
            if (self->obj->f3DC != 0 && FUN_001cd490(self->obj->h368) != 0) {
                Obj *o = self->obj;
                troca(o, 10);
                self->obj->f630 = 0;
            }
        }
        if (alto < d.z) {
            Obj *o = self->obj;
            if (o->f3DC == 0 && (o->f407 & 1) && o->modo == 0) {
                if (pode(o->modos[0], 6)) {
                    o->prox = 6;
                }
                self->obj->f5D4 = 0;
                FUN_001df2f0(self, 5);
            }
        }
    } else {
        self->espera--;
    }
    v2set(&v, d.x, d.y);
    dist2 = v2dot(&v, &v);
    raio = o_f(self->obj, 0x28);
    raio += o_f(other, 0x28);
    raio += 12.0f;
    if (dist2 < raio * raio) {
        self->quando = D_003F736C;
        handle_set(&self->alvo, other);
        {
            Obj *o = self->obj;
            Ent *e = (Ent *)(o->vt + 0x180);
            ((void (*)(void *, s32, V3 *))e->fn)((u8 *)o + e->delta, 0, &pos);
        }
        return 0;
    }
    f = *v2norm(&v);
    f = v;
    v2set(&m, D_006BC800.m02, D_006BC800.m12);
    s = self->saida;
    g = *v2norm(&m);
    v2set(&n, -g.x, -g.y);
    v2set(&g, g.y, -g.x);
    v2set(&r, v2dot(&f, &g), v2dot(&f, &n));
    if (__builtin_fabsf(r.x) < 0.1f) {
        r.x = 0.0f;
    }
    if (__builtin_fabsf(r.y) < 0.1f) {
        r.y = 0.0f;
    }
    s->x = r.x;
    s->y = r.y;
    return 1;
}
