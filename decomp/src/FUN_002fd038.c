/* FUN_002fd038: atualização do ataque em cadeia do dono: aponta para o alvo, cria o objeto do golpe quando a
 * animação de disparo termina, empurra os jogadores próximos, estende a cadeia de pontos à frente do dono e
 * solta faíscas em cada ponto. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Mat { f32 m[3][3]; V3 pos; } Mat;

typedef struct Handle { void *p; } Handle;

typedef struct Actor {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0x53];
    s8 f59;                 /* 0x059 */
    char p05A[0xE6];
    char f140[0x13C];       /* 0x140 */
    s32 f27C, f280;         /* 0x27C */
    char p284[0x234];
    char sub[0x50];         /* 0x4B8 */
    Handle h508;            /* 0x508 */
    Handle h50C;            /* 0x50C */
} Actor;

typedef struct Bolt {
    char *vt;               /* 0x000 */
    char p004[0xE4];
    u32 kind;               /* 0x0E8 */
    char p0EC[0x14];
    s32 f100;               /* 0x100 */
} Bolt;

typedef struct Chain {
    Actor *owner;           /* 0x00 */
    s32 p04;
    s32 shot;               /* 0x08 */
    s32 anim;               /* 0x0C */
    s32 n;                  /* 0x10 */
    s32 until;              /* 0x14 */
    u32 kind;               /* 0x18 */
    void *res;              /* 0x1C */
    s32 p20[2];
    V3 pts[3];              /* 0x28 */
    V3 to;                  /* 0x4C */
    Mat mat;                /* 0x58 */
    s32 f88;                /* 0x88 */
} Chain;

typedef struct Hero { char p00[0x6C]; void *o; void *mv; char p74[0x44]; } Hero;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFVP)(void *, void *);
typedef void (*PFVI)(void *, s16);
typedef void (*PFPU)(void *, BYREF(V3), f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
#define VCALL(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T)e_->f)(o_ + e_->d); })
#define VCALLF(T, o, off, arg) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); o_ += e_->d; ((T)e_->f)(o_, arg); })
#define POS(o) ((V3 *)VCALL(PFP, o, 0x8))
#define YAW(o) VCALL(PFI, o, 0x18)
#define ANIM(o) VCALL(PFP, VCALL(PFP, VCALL(PFP, o, 0x120), 0x40), 0x58)

typedef struct { u32 s; } Seed;
extern Seed D_003F7278;
extern s32 D_003F7368, D_003F736C;
extern char D_003E94A8[];
extern f32 D_003E94E8[];
extern Hero D_006C2D60[];
extern char D_006CCBC8[];
extern V3 D_004D5838;

extern f32 sqrtf(f32);
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_002fabc8(Actor *, BYREF(V3), f32);
extern s32 FUN_00108860(void *, void *, s32, s32);
extern s32 FUN_00108660(void *, s32, f32);
extern Bolt *FUN_001846f0(char *, BYREF(V3), s16, s32);
extern f32 FUN_001b5610(s32, BYREF(V3), f32);
extern void handle_set(Handle *, void *);
extern s32 FUN_001ccca8(s32);
extern void *lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Mat *);
extern void FUN_00142318(Mat *, f32);
extern void FUN_00189318(Mat *, void *, s32);
extern void FUN_00141618(Mat *, Mat *, Mat *);
extern void FUN_002fe008(void *, s32);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_sub(V3 *v, V3 *o) { v->x -= o->x; v->y -= o->y; v->z -= o->z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_sum(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_dif(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline void m_clear(Mat *m) { lib_memset(m, 0, 0x30); }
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
static inline V3 *v3_norm(V3 *v)
{
    V3 *w = v;

    v3_scale(w, invsqrt(w->x * w->x + w->y * w->y + w->z * w->z));
    return w;
}
static inline void v3_normto(V3 *out, V3 *v)
{
    v3_scale(v, invsqrt(v->x * v->x + v->y * v->y + v->z * v->z));
    *out = *v;
}
static inline void v3_cp(V3 *out, V3 *v) { *out = *v; }
static inline V3 *randDir(V3 *v)
{
    v3_set(v, 2.0f * frnd() - 1.0f, 2.0f * frnd() - 1.0f, 2.0f * frnd() - 1.0f);
    return v3_norm(v);
}

/* direção para onde o ator olha */
#define FACING(out, o) { \
    Actor *a_ = (o); \
    f32 x_ = FUN_00142c98(a_->yaw); \
    f32 y_ = FUN_00142d50(a_->yaw); \
    v3_set(out, x_, y_, 0.0f); }

void TheKeyStateMakePortal_v3(Chain *self)
{
    V3 d;
    V3 t;
    union { Mat m; struct { V3 p; s32 pad; V3 q; s32 pad2; V3 r; } v; } u;
    union { Mat m; V3 v; } w;
    s32 i, j, h;

    v3_dif(&d, &self->to, POS(self->owner));
    v3_normto(&t, &d);
    FUN_002fabc8(self->owner, BYREF_ARG(d), 1.0f);
    if (self->shot && !FUN_00108860(ANIM(self->owner), self->res, self->shot, 1)) {
        Bolt *b;

        self->shot = 0;
        t = self->to;
        b = FUN_001846f0(D_003E94A8, BYREF_ARG(t), YAW(self->owner) + 0x4000, 0);
        b->kind = self->kind;
        t = self->to;
        self->to.z = FUN_001b5610(D_003F7368, BYREF_ARG(t), VCALL(PFF, b, 0x28));
        VCALLF(PFVP, b, 0x10, &self->to);
        b->f100 = self->f88;
        if (self->kind >= 2)
            handle_set(&self->owner->h508, b);
        else if (self->kind == 1)
            handle_set(&self->owner->h50C, b);
        if (self->kind == 0)
            VCALLF(PFVP, self->owner->sub, 0x28, b);
        if (self->kind == 2)
            VCALLF(PFVI, b, 0x20, YAW(b) + 0x4000);
    }
    for (h = 0; h < 2; h++) {
        if (FUN_001ccca8(h)) {
            v3_dif(&t, POS(D_006C2D60[h].o), &self->to);
            if (sqrtf(t.x * t.x + t.y * t.y) < 120.0f) {
                char *o_ = D_006C2D60[h].mv;
                VE *e_ = VENT(o_, 0x68);

                ((PFPU)e_->f)(o_ + e_->d, BYREF_ARG(t), 0.4f);
            }
        }
    }
    if (self->anim && !FUN_00108860(ANIM(self->owner), self->res, self->anim, 1)) {
        self->n++;
        if (self->n < 3)
            self->anim = FUN_00108660(self->res, 3, D_003E94E8[self->n]);
        else
            self->anim = 0;
        if (self->n == 1) {
            m_clear(&u.m);
            FUN_00140fb0(&u.m);
            FUN_00142318(&u.m, 1.5f);
            FUN_00189318(&w.m, self->owner, 16);
            self->mat = w.m;
            FUN_00141618(&self->mat, &u.m, &self->mat);
            self->pts[0].x = self->mat.pos.x;
            self->pts[0].y = self->mat.pos.y;
            self->pts[0].z = self->mat.pos.z;
        } else {
            s32 n = self->n;

            *(self->pts + n - 1) = *({
                FACING(&u.v.q, self->owner)
                v3_mul(&u.v.p, &u.v.q, 12.0f);
                v3_sum(&t, self->pts + n - 2, &u.v.p);
                &t;
            });
            self->pts[self->n - 1].z = self->pts[0].z;
        }
    }
    if (D_003F736C >= self->until) {
        if (self->kind == 0) {
            FUN_002fe008(self->owner->f140, 1);
            self->owner->f280 = 1;
            self->owner->f27C = 1;
            self->owner->f59 = 3;
        } else {
            self->owner->f59 = 0;
        }
    }
    FACING(&t, self->owner)
    for (i = 0; i < self->n; i++) {
        u.v.p = self->pts[i];
        for (j = 4; j >= 0; j--) {
            f32 k;

            u.v.r = *randDir(&w.v);
            v3_mul(&u.v.q, &u.v.r, 12.0f);
            k = v3_dot(&u.v.q, &t);
            w.v = t;
            v3_mul(&u.v.r, &w.v, k);
            v3_sub(&u.v.q, &u.v.r);
            v3_add(&u.v.q, &u.v.p);
            particle_add(D_006CCBC8, &u.v.q, &D_004D5838, 0.0f);
        }
    }
}
