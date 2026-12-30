/* FUN_002f5670: tres quedas de um chefe: marca o ponto do alvo, solta poeira enquanto cai, explode ao tocar o chao e,
 * se acertar a si mesmo, espalha destrocos; no fim escolhe a proxima etapa. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct P4 { V3 v; s32 pad; } P4;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Any { VE *vt; } Any;
typedef struct Times { s32 v[3]; s32 pad; } Times;
typedef struct T3 { s32 a, b, c; } T3;
typedef struct Kinds { s32 v[5]; } Kinds;
typedef struct Probe { char *vt; char p4[0x5C]; } Probe;
typedef struct Node { char p0[0x58]; s32 f58; char p5C[8]; V3 pos; s32 p70; char sound[4]; } Node;
typedef struct Debris { char p0[0xF4]; f32 vx, vy; } Debris;

typedef struct Self {
    VE *vt;
    char p4[0x48C];
    s32 timer;              /* 0x490 */
    char p494[0xC];
    s32 phase;              /* 0x4A0 */
    char p4A4[0x6C];
    s32 hit;                /* 0x510 */
    s32 count;              /* 0x514 */
    char p518[0x10];
    s32 done;               /* 0x528 */
    V3 at[3];               /* 0x52C */
    Node *node;             /* 0x550 */
    void *model;            /* 0x554 */
} Self;

/* quadro da funcao: os dois ramos dividem o mesmo espaco */
typedef struct Frame {
    union { T3 t; P4 p; s32 v[3]; } tm;            /* 0x00 */
    union { T3 t; P4 p; } copy;             /* 0x10 */
    union { T3 t; P4 p; } f20;
    P4 f30, f40, f50;
    union {
        struct { P4 f60, f70, f80, f90; } a;
        Kinds kinds;
    } u;
    Probe probe;                            /* 0xA0 */
    P4 f100, f110;
} Frame;

extern char D_006CCB18[];
extern V3 D_006CCA70;
extern char D_003B7AA8[];
extern Kinds D_003E8DD0;
extern char D_003E8D20[], D_003E8DE8[], D_003E8DF8[];

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
#ifdef __mips__
extern void FUN_00155c80(V3, f32, void *, void *, void *, s32);
#else
extern void FUN_00155c80(BYREF(V3), f32, void *, void *, void *, s32);
#endif
extern void FUN_0015ead0(s32, f32);
extern void *FUN_0017b380(s32);
extern s64 FUN_0017d9b0(void *, s32);
extern void *GameObject_construct_00188710(void *, s32);
extern u32 FUN_00188c60(void *);
/* devolve um V3: no gcc 2.95 o retorno e' escrito direto no destino, sem copia */
#ifdef __mips__
extern void FUN_00188d68(V3 *, void *);
#define DIR(r, o) FUN_00188d68(&(r), o)
#else
extern V3 FUN_00188d68(void *);
#define DIR(r, o) ((r) = FUN_00188d68(o))
#endif
extern void GameObject_v2(void *, V3 *);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_001a5bd0(void *);
#ifdef __mips__
extern void FUN_00259900(void *, f32, u32, f32, f32, f32, f32);
#else
extern void FUN_00259900(void *, u32, f32, f32, f32, f32, f32);
#endif
#ifdef __mips__
extern Debris *PhProp_construct_0029e230(void *, V3 *, f32, char *, char *, char *, s64, s32, s32);
#else
extern Debris *PhProp_construct_0029e230(void *, V3 *, f32, char *, char *, char *, TargetMask, s32, s32);
#endif
extern void FUN_0029e7b0(void *, s32);
extern void FUN_002f4950(Self *);
extern void FUN_002f5160(Self *);
extern void FUN_002f5df0(Self *);
extern void FUN_002f65c8(Self *);
extern void boss_DummyObj_v21(void *, s32);

static inline s32 off(s32 m) { return !(m & 1); }
static inline s32 lt(s32 a, s32 b) { return a < b; }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline V3 *getpos(void *o)
{
    VE *e = &((Any *)o)->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}
static inline void probe_ctor(Probe *p) { GameObject_construct_00188710(p, 0); p->vt = D_003B7AA8; }

void FUN_002f5670(Self *self)
{
    Frame l;
    s32 i;

#define times l.tm.v
#define v20 l.f20.p.v
#define v30 l.f30.v
#define v40 l.f40.v
#define v50 l.f50.v
#define v60 l.u.a.f60.v
#define v70 l.u.a.f70.v
#define v80 l.u.a.f80.v
#define v90 l.u.a.f90.v
#define v100 l.f100.v
#define v110 l.f110.v
    l.f20.t.a = 90;
    l.f20.t.b = 120;
    l.f20.t.c = 150;
    l.copy.t = l.f20.t;
    l.tm.t = l.copy.t;
    FUN_002f65c8(self);
    for (i = 0; i < 3; i++) {
        if (self->timer == times[i] - 40) {
            self->at[i] = self->node->pos;
        } else if (times[i] - 40 < self->timer && self->timer < times[i]) {
            s32 n;

            v20 = self->at[i];
            v3_set(&v30, 0.0f, 0.0f, (times[i] - self->timer) * 16.0f);
            v3_add(&v40, &v20, &v30);
            for (n = 0; n < 20; n++) {
                DIR(v70, self);
                v3_set(&v80, 0.0f, 0.0f, 2.0f);
                v3_add(&v60, &v70, &v80);
                v3_mul(&v50, &v60, 20.0f);
                DIR(v90, self);
                v3_mul(&v70, &v90, 8.0f);
                v3_add(&v60, &v40, &v70);
                particle_add(D_006CCB18, &v60, &v50, 0.0f);
            }
        } else if (self->timer == times[i]) {
            Probe *pp;

            v3_set(&v20, 0.0f, 0.0f, 1.0f);
            v30 = self->at[i];
#ifdef __mips__
            FUN_00155c80(v30, 50.0f, 0, 0, 0, 1);
#else
            FUN_00155c80(BYREF_ARG(v30), 50.0f, 0, 0, 0, 1);
#endif
            v3_mul(&v50, &v20, 96.0f);
            v3_add(&v40, &v30, &v50);
#ifdef __mips__
            FUN_00155c80(v40, 50.0f, 0, 0, 0, 0);
#else
            FUN_00155c80(BYREF_ARG(v40), 50.0f, 0, 0, 0, 0);
#endif
            v3_mul(&v50, &v20, 192.0f);
            v3_add(&v40, &v30, &v50);
#ifdef __mips__
            FUN_00155c80(v40, 50.0f, 0, 0, 0, 1);
#else
            FUN_00155c80(BYREF_ARG(v40), 50.0f, 0, 0, 0, 1);
#endif
            FUN_0015ead0(0, 20.0f);
            self->hit = 0;
            probe_ctor(&l.probe);
            pp = &l.probe;
            GameObject_v2(pp, &v30);
#ifdef __mips__
            FUN_00259900(pp, 350.0f, 0x12000020, 84.0f, 360.0f, 0.0f, 1200.0f);
#else
            FUN_00259900(pp, 0x12000020, 350.0f, 84.0f, 360.0f, 0.0f, 1200.0f);
#endif
            if (self->hit) {
                s32 n;

                v3_set(&v40, 0.0f, 0.0f, 1.0f);
                self->done = 1;
                {
                    V3 *p = getpos(self);

                    v3_mul(&v60, &v40, 36.0f);
                    v3_add(&v50, p, &v60);
                }
#ifdef __mips__
                FUN_00155c80(v50, 50.0f, 0, 0, 0, 0);
#else
                FUN_00155c80(BYREF_ARG(v50), 50.0f, 0, 0, 0, 0);
#endif
                for (n = 0; n < 15; n++) {
                    f32 r = 72.0f;
                    s32 ang = FUN_00188c60(self);
                    s32 bit = 0;
                    s64 mask;

                    {
                        f32 c = FUN_00142c98(ang);
                        f32 s = FUN_00142d50(ang);

                        v3_set(&v50, c * r, s * r, 0.0f);
                    }
                    l.u.kinds = D_003E8DD0;
                    mask = FUN_0017d9b0(self->model, l.u.kinds.v[FUN_00188c60(self) % 5]);
                    for (; mask; bit++, mask >>= 1) {
                        if (!off(mask)) {
                            Debris *d;

                            v3_add(&v100, &D_006CCA70, &v50);
                            d = PhProp_construct_0029e230(FUN_0017b380(0x248), &v100, 1.0f, D_003E8D20, D_003E8DE8, D_003E8DF8,
                                             (s64)1 << bit, 0x812E, 0);
                            if (d) {
                                DIR(v110, self);
                                v3_mul(&v110, &v110, 160.0f);
                                d->vx = v110.x;
                                d->vy = v110.y;
                                FUN_0029e7b0(d, 0x248);
                            }
                        }
                    }
                }
                boss_DummyObj_v21(pp, 2);
                return;
            }
            boss_DummyObj_v21(pp, 2);
        }
    }
    if (lt(60, self->timer)) {
        self->node->f58 = 0;
        FUN_001a5bd0(self->node->sound);
    }
    if (self->timer > times[2]) {
        self->node->f58 = 0;
        FUN_001a5bd0(self->node->sound);
        if (self->done)
            FUN_002f5df0(self);
        else if ((self->count >= 3 && self->phase == 1) || (self->count >= 4 && self->phase == 2))
            FUN_002f4950(self);
        else if (times[2] + 60 < self->timer)
            FUN_002f5160(self);
    }
}
