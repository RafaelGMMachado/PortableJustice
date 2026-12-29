/* FUN_002d7658: atualização de um chefe elétrico: anima as peças, abre e fecha a armadura (+0x198) e solta luzes,
 * raios, efeitos e faíscas entre dois pontos do corpo (hipótese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef union V4 { V3 v; f32 pad[4]; } V4; /* vaga de 16 bytes da pilha */
typedef struct VEnt { s16 delta; s16 pad; void *(*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Msg { void *owner; f32 k; V3 v; s16 f14; s32 f18; } Msg;
typedef struct Name19 { char c[19]; } Name19;

typedef union Fr { /* os ramos dividem as vagas */
    V4 s[5];
    struct { char name[32]; } n0;
    struct { V4 a; char name[32]; } n1;
} Fr;
#define S(off) (fr.s[((off) - 0x40) >> 4].v)

/* Raio entre dois pontos. */
typedef struct Bolt { s32 id; V3 a; V3 b; s32 life; void *h; } Bolt; /* 0x24 */
/* Efeito com atraso. */
typedef struct Fx { void (*fn)(); s32 delay; f32 size; V3 pos; void *obj; } Fx; /* 0x1C */

typedef struct FxMgr {
    u8 p0[0x58];
    s32 nFx;                /* 0x58 */
    s32 nBolt;              /* 0x5C */
    u8 p60[4];
    Fx *fx[100];            /* 0x64 */
    Bolt *bolt[60];         /* 0x1F4 */
} FxMgr;

typedef struct Anim { s32 f0; s32 frames; } Anim;

typedef struct Armor {
    VEnt *vt;
    u8 p4[0x140];
    Anim *anim;             /* 0x144 */
    u8 p148[0x14];
    f32 time;               /* 0x15C */
    s32 f160;
    f32 speed;              /* 0x164 */
    u8 p168[8];
    s32 done;               /* 0x170 */
} Armor;

typedef struct Self {
    VEnt *vt;
    u8 p4[0x144];
    V3 a;                   /* 0x148 */
    V3 b;                   /* 0x154 */
    u8 f160[0x28];
    f32 speed;              /* 0x188 */
    s32 state;              /* 0x18C */
    s32 f190;
    s32 f194;
    Armor *armor;           /* 0x198 */
} Self;

typedef struct Phase { u8 p0[0x88]; u32 f88; } Phase;
typedef struct Boss { VEnt *vt; u8 p4[0x490]; Phase *phase; } Boss;

extern Boss *D_003F9A88;
extern char D_003E7418[], D_003E7440[], D_003E7490[], D_003E74A8[], D_003E74B8[];
extern char D_006CBDC8[];

extern void FUN_00258758(void *, Msg *);
extern s32 FUN_00181f50(void *, s32);
extern s32 anim_advance(void *, f32, V3 *, void *, s32);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00188c88(void *);
extern void FUN_00188d68(V3 *, void *);
extern void *FUN_0017b380(s32);
#ifdef __mips__
extern void *LightEffect_construct(void *, V3 *, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, f32, f32, f32);
#define LUZ(l, p) FUN_00150380(l, p, 140.0f, 149.0f, 200.0f, 16.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 140.0f, 140.0f, 1.0f, 0.25f)
#else
extern void *LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
#define LUZ(l, p) FUN_00150380(l, p, 0, 0, 140.0f, 149.0f, 200.0f, 16.0f, 0.0f, 0.0f, 0.0f, 0.0f, 140.0f, 140.0f, 1.0f, 0.25f)
#endif
extern FxMgr *FUN_00296300(void);
#ifdef __mips__ /* operator new: o gcc 2.95 marca o retorno como sem alias só pelo nome */
extern void *__builtin_new(s32) __asm__("FUN_0017c778");
#else
extern void *FUN_0017c778(s32);
#define __builtin_new FUN_0017c778
#endif
extern void handle_set(void *, void *);
extern void *handle_target(void *);
#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern void FUN_00297f10();
extern void lib_memset(void *, s32, s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_002d8ca8(void *, s32);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_acc(V3 *r, V3 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }
static inline void v3_mul(V3 *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; }
static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void msg_init(Msg *m, void *o, f32 k) {
    m->owner = o;
    m->k = k;
    v3_zero(&m->v);
    m->f14 = 0;
    m->f18 = 0;
}

static inline f32 rsqrt_(f32 x) {
    union { f32 f; u32 i; } u;
    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}

static inline V3 *v3_norm(V3 *v) {
    f32 k = rsqrt_(v->x * v->x + v->y * v->y + v->z * v->z);
    v3_mul(v, k);
    return v;
}

static inline V3 *get_pos(void *o) {
    VEnt *e = &((Obj *)o)->vt[1];
    return (V3 *)e->fn((char *)o + e->delta);
}

static inline s32 get_yaw(void *o) {
    VEnt *e = &((Obj *)o)->vt[3];
    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline Bolt *new_bolt(V3 *a, V3 *b, s32 life, V3 *ta, V3 *tb) {
    Bolt *t = __builtin_new(sizeof(Bolt));
    void *h;

    v3_zero(&t->a);
    v3_zero(&t->b);
    t->h = 0;
    handle_set(&t->h, 0);
    t->a = *a;
    t->b = *b;
    t->life = life;
    handle_set(&t->h, 0);
    h = t->h;
    *ta = *a;
    *tb = *b;
    if (h) {
        v3_acc(ta, get_pos(handle_target(&t->h)));
        v3_acc(tb, get_pos(handle_target(&t->h)));
    }
#ifdef __mips__
    t->id = FUN_0018eb40(ta, tb, 40.0f, 0xFA, 8, 0xC87864FF, 0.5f);
#else
    t->id = FUN_0018eb40(ta, tb, 0xFA, 8, 0xC87864FF, 40.0f, 0.5f);
#endif
    return t;
}

static inline void add_bolt(FxMgr *m, V3 *a, V3 *b, s32 life, V3 *ta, V3 *tb) {
    s32 i;

    for (i = 0; i < 60; i++) {
        if (!m->bolt[i]) {
            m->bolt[i] = new_bolt(a, b, life, ta, tb);
            m->nBolt++;
            break;
        }
    }
}

/* cria um efeito em `src`; `tmp` é a cópia do parâmetro por valor do C++ */
#define ADDFX(m, src, sz, del, tmp) { \
    FxMgr *m_ = m; \
    void (*fn_)() = FUN_00297f10; \
    f32 sz_ = sz; \
    s32 i_; \
    for (i_ = 0; i_ < 100; i_++) { \
        if (!m_->fx[i_]) { \
            Fx *t_ = __builtin_new(sizeof(Fx)); \
            tmp = src; \
            v3_zero(&t_->pos); \
            t_->fn = fn_; \
            t_->delay = (f32)(del); \
            t_->size = sz_; \
            t_->pos = tmp; \
            t_->obj = 0; \
            m_->fx[i_] = t_; \
            if (fn_) t_->obj = 0; \
            m_->nFx++; \
            break; \
        } \
    } }

/* luz: `tmp` é a cópia da posição */
#define LIGHT(tmp) { \
    void *l_ = FUN_0017b380(0xC8); \
    tmp = self->a; \
    LUZ(l_, &tmp); \
    }

#define PLAY(file, anim) FUN_001a43f8(FUN_00176f38(file, anim, 1), self, 1.0f)

/* faísca com uma das três animações: bra_dspark{a,b,c}_lp.anm */
#define SPARK(name) { \
    u16 n_ = FUN_00188c60(self) % 3; \
    *(Name19 *)name = *(Name19 *)D_003E7490; \
    FUN_00374bec(name + 19, 0, 13); \
    if (n_ == 1) name[10] = 'b'; \
    if (n_ == 2) name[10] = 'c'; \
    PLAY(D_003E7440, name); \
    }

void boss_SparkPlug_v23(Self *self) {
    Msg msg;
    Fr fr;

    msg_init(&msg, self, 1.0f);
    FUN_00258758(self, &msg);
    if (self->f190 == 0) {
        if (!FUN_00181f50(self, 600)) return;
        anim_advance(self->f160, 1.0f, 0, 0, 0);
        if (FUN_00188c60(self) % 150 < 5) {
            LIGHT(S(0x40))
            add_bolt(FUN_00296300(), &self->a, &self->b, 15, &S(0x50), &S(0x60));
            {
                FxMgr *m = FUN_00296300();
                S(0x40) = self->a;
                ADDFX(m, S(0x40), 2.0f, 0, S(0x80))
            }
            {
                FxMgr *m = FUN_00296300();
                S(0x40) = self->b;
                ADDFX(m, S(0x40), 2.0f, 0, S(0x60))
            }
            if (FUN_00188c60(self) % 100 < 50) SPARK(fr.n0.name)
        }
    }
    if (D_003F9A88 == 0) return;
    if (self->armor) {
        VEnt *e = &self->armor->vt[4];
        char *o = (char *)self->armor + e->delta;
        e->fn(o, get_yaw(self));
    }
    if (self->state == 0) {
        anim_advance(self->f160, self->speed, 0, 0, 0);
        if (self->armor && !(actor_get_flags(self) & 0x800000)) {
            if (actor_get_flags(self->armor) & 0x200) {
                FUN_00188fd0(self->armor, actor_get_flags(self->armor) & ~0x200);
                self->armor->done = 0;
                self->armor->speed = -1.0f;
                PLAY(D_003E7418, D_003E74A8);
            }
            if (self->armor->time <= 0.0f) self->armor->done = 1;
        }
        if (D_003F9A88->phase->f88 < 2) {
            if (FUN_00188c60(self) % 100 < 5) {
                s32 i;
                LIGHT(S(0x40))
                {
                    FxMgr *m = FUN_00296300();
                    u16 d = FUN_00188c60(self) % 5;
                    S(0x40) = self->a;
                    ADDFX(m, S(0x40), 2.0f, d, S(0x60))
                }
                {
                    FxMgr *m = FUN_00296300();
                    S(0x40) = self->a;
                    ADDFX(m, S(0x40), 3.0f, 0, S(0x60))
                }
                v3_sub(&S(0x40), get_pos(D_003F9A88), get_pos(self));
                S(0x50) = *v3_norm(&S(0x40));
                v3_mul(&S(0x40), 175.0f);
                S(0x40).z += FUN_00188c88(self) * 250.0f;
                v3_acc(&S(0x40), get_pos(self));
                add_bolt(FUN_00296300(), &self->a, &S(0x40), 15, &S(0x50), &S(0x60));
                if (FUN_00188c60(self) % 150 < 5) SPARK(fr.n1.name)
                for (i = 24; i >= 0; i--) {
                    FUN_00188d68(&S(0x60), self);
                    v3_scale(&S(0x50), &S(0x60), 10.0f);
                    particle_add(D_006CBDC8, &S(0x40), &S(0x50), 0.0f);
                }
            }
        } else if (FUN_00188c60(self) % 150 < 5) {
            LIGHT(S(0x40))
            add_bolt(FUN_00296300(), &self->a, &self->a, 15, &S(0x40), &S(0x50));
            {
                FxMgr *m = FUN_00296300();
                S(0x40) = self->a;
                ADDFX(m, S(0x40), 2.0f, 0, S(0x60))
            }
        }
    } else {
        if (FUN_00188c60(self) % 150 < 5) {
            LIGHT(S(0x40))
            add_bolt(FUN_00296300(), &self->a, &self->a, 15, &S(0x40), &S(0x50));
            {
                FxMgr *m = FUN_00296300();
                S(0x40) = self->a;
                ADDFX(m, S(0x40), 2.0f, 0, S(0x60))
            }
        }
        if (self->state == 2) {
            anim_advance(self->f160, self->speed * 0.5f, 0, 0, 0);
            if (self->armor && !(actor_get_flags(self) & 0x800000)) {
                if (!(actor_get_flags(self->armor) & 0x200)) {
                    FUN_00188fd0(self->armor, actor_get_flags(self->armor) | 0x200);
                    PLAY(D_003E7418, D_003E74B8);
                }
                if (self->armor->time >= (f32)self->armor->anim->frames) {
                    self->armor->done = 1;
                    FUN_002d8ca8(self, 1);
                }
            } else {
                FUN_002d8ca8(self, 1);
            }
        } else if (self->state == 1) {
            anim_advance(self->f160, self->speed * 0.5f, 0, 0, 0);
        }
    }
}
