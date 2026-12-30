/* FUN_002b0a00: jato intermitente: alterna ligado e desligado com som; ligado e perto da câmera ou de um
 * jogador, solta 30 partículas por saída e, a cada 15 quadros, fere quem está no cone. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Jet {
    char *vt;               /* 0x00 */
    s16 yaw;                /* 0x04 */
    char p06[0x92];
    s32 enabled;            /* 0x98 */
    s32 on;                 /* 0x9C */
    s32 t;                  /* 0xA0 */
    s32 onTime;             /* 0xA4 */
    s32 offTime;            /* 0xA8 */
    s32 delay;              /* 0xAC */
    s32 snd;                /* 0xB0 */
    void *res;              /* 0xB4 */
} Jet;

typedef struct Node { struct Node *next; s32 p04[2]; void *o; } Node;
typedef struct List { Node *head; } List;

typedef void *(*PFP)(void *);
typedef s32 (*PFIP)(void *, void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALLF(T, o, off, arg) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); o_ += e_->d; ((T)e_->f)(o_, arg); })
#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))

typedef struct { u32 s; } Seed;
extern Seed D_003F7278;
extern s32 D_003F736C;
extern s8 D_003F7D91;
extern s8 D_003FAF64;
extern V3 D_005CE810[];
extern V3 D_006BC900;
extern char D_003E5A08[], D_003E5A18[], D_003E5A28[], D_003E5A38[];
extern char D_006CB2A8[];

extern s32 lib_fixunssfsi(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s16 FUN_00142d70(f32, f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a4640(void *, BYREF(V3), f32);
extern void FUN_001a36b8(s32);
extern void FUN_001a4038(s32);
extern void FUN_001894d0(V3 *, void *, s32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_00322348(BYREF(V3), f32, s16, f32, f32, TargetMask, List *, s32, s32, s32, s32);
extern void FUN_00163408(f32, f32, void *, void *, u32, s32, s32, s32, s32);
extern void *EffectFrozen_type(void);
extern s32 FUN_0011c960(void *, s32, s32, f32);
extern void list_free_all(List *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline f32 sq(f32 x) { return x * x; }
static inline f32 dist2(V3 *a, V3 *b) { return sq(a->x - b->x) + sq(a->y - b->y) + sq(a->z - b->z); }

static inline void l_init(List *l) { l->head = 0; }
static inline void l_free(List *l) { list_free_all(l); }
static inline Node *l_head(List *l) { return l->head; }
static inline s32 irnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}
static inline f32 frnd(void) { return irnd() * (1.0f / 65536.0f); }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union { f32 f; u32 u; s32 s; } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}
static inline void v3_norm(V3 *out, V3 *v)
{
    v3_scale(v, invsqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    *out = *v;
}
static inline V3 *randDir(V3 *v)
{
    v3_set(v, 2.0f * frnd() - 1.0f, 2.0f * frnd() - 1.0f, 2.0f * frnd() - 1.0f);
    {
        V3 *w = v;

        v3_scale(w, invsqrt(w->x * w->x + w->y * w->y + w->z * w->z));
        return w;
    }
}

/* direção lateral do objeto */
#define SIDE(out, o) { \
    f32 x_ = FUN_00142d50((o)->yaw); \
    f32 y_ = -FUN_00142c98((o)->yaw); \
    v3_set(out, x_, y_, 0.0f); }

void IceSprayTrap_v23(Jet *self)
{
    V3 pos;
    V3 p;
    union { V3 v; List l; } a;
    V3 b;
    V3 c, d, e, f, g;
    s32 i, j, k, near;

    if (!self->enabled)
        return;
    if (self->delay > 0) {
        self->delay--;
        return;
    }
    if (--self->t <= 0) {
        self->on ^= 1;
        if (self->on) {
            void *res;

            self->t = self->onTime;
            res = lump_get_entry(D_003E5A08, D_003E5A18, 1);
            pos = *POS(self);
            FUN_001a4640(res, BYREF_ARG(pos), 1.0f);
            if (!self->res) {
                self->res = lump_get_entry(D_003E5A08, D_003E5A28, 1);
                if (self->res) {
                    pos = *POS(self);
                    self->snd = FUN_001a4640(self->res, BYREF_ARG(pos), 1.0f);
                    FUN_001a36b8(self->snd);
                }
            }
        } else {
            void *res;

            if (self->res && self->snd != -1) {
                FUN_001a4038(self->snd);
                self->snd = -1;
                self->res = 0;
            }
            res = lump_get_entry(D_003E5A08, D_003E5A38, 1);
            pos = *POS(self);
            FUN_001a4640(res, BYREF_ARG(pos), 1.0f);
            self->t = self->offTime;
        }
    }
    if (!self->on)
        return;
    pos = *POS(self);
    near = 0;
    if (D_003F7D91) {
        if (dist2(&pos, &D_006BC900) < 360000.0f)
            near = 1;
    } else {
        for (i = 0; i < D_003FAF64; i++) {
            if (dist2(&pos, &D_005CE810[i]) < 360000.0f) {
                near = 1;
                break;
            }
        }
    }
    if (!near)
        return;
    for (k = 0; k < 1; k++) {
        FUN_001894d0(&p, self, k);
        for (j = 29; j >= 0; j--) {
            a.v = *randDir(&b);
            a.v.z *= 0.5f;
            SIDE(&d, self)
            v3_mul(&c, &d, -4.0f);
            f = *randDir(&g);
            v3_mul(&e, &f, 1.5f);
            v3_sum(&b, &c, &e);
            v3_norm(&c, &b);
            v3_scale(&b, 96.0f);
            particle_add(D_006CB2A8, &p, &b, 0.0f);
        }
    }
    if (D_003F736C % 15 == 0) {
        Node *n;
        s16 ang;

        SIDE(&a.v, self)
        v3_mul(&p, &a.v, -4.0f);
        ang = FUN_00142d70(p.y, p.x);
        a.l.head = 0;
        b = *POS(self);
        FUN_00322348(BYREF_ARG(b), 160.0f, ang, 70.0f, 72.0f, 0x100000, &a.l, 0, 0, 0, 0);
        for (n = a.l.head; n; n = n->next) {
            void *o = n->o;

            FUN_00163408(30.0f, 30.0f, o, self, 0x200, 0, 0, 0, 0);
            if (!VCALLF(PFIP, VCALL(PFP, o, 0x150), 0x20, EffectFrozen_type()))
                FUN_0011c960(o, 60, 0, 0.0f);
        }
        l_free(&a.l);
    }
}
