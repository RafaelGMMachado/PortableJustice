/* FUN_002f7788: atualização de um chefe por estados: 0 volta ao ponto inicial, 1 persegue o alvo, 2 prepara a
 * investida, 3 investida, 4 recuo, 5 morte (hipótese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef union V4 { V3 v; f32 pad[4]; } V4; /* vaga de 16 bytes da pilha */
typedef struct Tick { /* mensagem enviada à lista de +0xF8 */
    void *owner;
    f32 scale;
    V3 v;
    s16 f14;
    s32 f18;
} Tick;
typedef union Fr { V4 s[10]; Tick tick; } Fr;
#define S(off) (fr.s[(off) >> 4].v)

typedef struct VEnt { s16 delta; s16 pad; void *(*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Clock { s32 f0; s32 f4; f32 dt; } Clock;

typedef struct Self {
    VEnt *vt;
    s16 yaw;            /* 0x04 */
    u8 pad6[0x60 - 6];
    s32 f60;            /* 0x60 sentido do giro */
    V3 home;            /* 0x64 */
    s32 f70;
    u32 state;          /* 0x74 */
    s32 timer;          /* 0x78 */
    V3 dir;             /* 0x7C */
    f32 range;          /* 0x88 */
    f32 dist;           /* 0x8C */
    s32 hit;            /* 0x90 */
    V3 vel;             /* 0x94 */
    V3 start;           /* 0xA0 */
    s32 fAC;
    s32 frame;          /* 0xB0 */
    s32 fB4;
    s32 animB8;
    s32 animBC;
    s32 animC0;
    s32 anim;           /* 0xC4 */
    u8 padC8[0xF8 - 0xC8];
    Clock clk;          /* 0xF8 */
    u8 pad104[0x3E0 - 0x104];
    u8 f3E0[4];
} Self;

extern u32 D_003F7278;
extern f32 D_003FBD38;
extern s32 D_003FBD40;

extern float sqrtf(float);
extern s32 lib_fixunssfsi(f32 v); /* float para inteiro sem sinal (libgcc) */
extern void FUN_002cac98(void *);
extern void FUN_002f94e8(void *, s32, s32);
extern s32 anim_advance(void *, f32, V3 *, void *, s32);
extern void FUN_002f90b0(void *);
extern void FUN_002cc2f0(void *);
extern Obj *FUN_002ca6c8(void *);
extern f32 FUN_00142c98(s16);
extern f32 FUN_00142d50(s32);
extern s32 FUN_002cb710(f32);
extern s32 FUN_002cc2a0(void *);
extern f32 FUN_002ca258(void *);
extern void FUN_002cb8b0(void *);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
extern void FUN_001509a0(u32, V3 *, V3 *);
extern void FUN_00182110(void *);
extern s32 StandardEffects_v8(void *, void *);

#ifdef __mips__
static inline f32 fmax_(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
#else
static inline f32 fmax_(f32 a, f32 b) { f32 r; r = a < b ? b : a; return r; }
#endif
static inline f32 sq(f32 x) { return x * x; }
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_acc(V3 *r, V3 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }
static inline void v3_mul(V3 *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; }
static inline f32 v3_dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline f32 v3_sq(V3 *a) { return a->x * a->x + a->y * a->y + a->z * a->z; }
static inline f32 v3_len(V3 *a) { return sqrtf(v3_sq(a)); }

static inline f32 rsqrt_(f32 x) {
    union { f32 f; u32 i; } u;
    u.f = x;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1597358720.0f);
    return u.f;
}

static inline V3 *v3_norm(V3 *v) {
    f32 k = rsqrt_(v3_sq(v));
    v3_mul(v, k);
    return v;
}

static inline V3 *get_pos(void *o) {
    VEnt *e = &((Obj *)o)->vt[1];
    return (V3 *)e->fn((char *)o + e->delta);
}

static inline void set_pos(void *o, V3 *p) {
    VEnt *e = &((Obj *)o)->vt[2];
    e->fn((char *)o + e->delta, p);
}

static inline s32 get_yaw(void *o) {
    VEnt *e = &((Obj *)o)->vt[3];
    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

/* gira para o lado de f60 */
static inline void turn(Self *self) {
    s32 sgn = self->f60 ? -1 : 1;
    VEnt *e = &self->vt[4];
    char *self_ = (char *)self + e->delta;
    s32 yaw = get_yaw(self);
    e->fn(self_, (s16)(yaw + sgn * (s32)(self->clk.dt * 0.75f / 60.0f * 65534.0f)));
}

static inline f32 clk_dt(Clock *c) { return c->dt; }
static inline s32 past(s32 a, s32 b) { return a > b; }

void boss_Bee_v23(Self *self) {
    Fr fr;
    f32 lim = 144.0f;
#define pos S(0x00)

    FUN_002cac98(self);
    self->timer++;
    {
        s32 last = 0x26;
        if (self->anim == self->animC0 && self->frame == last) {
            FUN_002f94e8(self, self->animB8, 1);
        }
    }
    if (self->state != 5) {
        f32 k = 0.0f;
        if (self->fAC == 0) k = 1.0f;
        pos = *get_pos(self);
        anim_advance(self->f3E0, k * self->clk.dt, &pos, 0, 0);
        if (k == 1.0f) self->frame++;
    }
    if (D_003FBD40 != 0 && self->state != 5) {
        FUN_002f90b0(self);
    }
    switch (self->state) {
    case 0:
        pos = *get_pos(self);
        v3_sub(&S(0x10), &self->home, &pos);
        if (v3_sq(&S(0x10)) < 100.0f) {
            pos = self->home;
            self->state = 1;
            self->timer = 0;
            self->fB4 = 0;
        } else {
            S(0x20) = *v3_norm(&S(0x10));
            v3_scale(&S(0x20), &S(0x10), 10.0f);
            v3_acc(&pos, &S(0x20));
        }
        set_pos(self, &pos);
        break;
    case 1: {
        f32 r96 = 96.0f, r120 = 120.0f, r48 = 48.0f;
        f32 d2;
        if (self->f70 > 0) {
            self->f70 -= 0xA6;
            if (self->f70 < 0) self->f70 = 0;
        }
        FUN_002cc2f0(self);
        pos = *get_pos(FUN_002ca6c8(self));
        S(0x10) = *get_pos(self);
        v3_sub(&S(0x30), &pos, &S(0x10));
        v3_set(&S(0x40), FUN_00142c98(self->yaw), FUN_00142d50(self->yaw), 0.0f);
        v3_set(&S(0x50), -1.0f, 0.0f, 0.0f);
        d2 = S(0x30).x * S(0x30).x + S(0x30).y * S(0x30).y;
        if (S(0x10).x * S(0x10).x + S(0x10).y * S(0x10).y < sq(lim)) {
            v3_set(&S(0x60), -S(0x10).x, -S(0x10).y, 0.0f);
            S(0x70) = *v3_norm(&S(0x60));
            if (v3_dot(&S(0x60), &S(0x40)) > 0.0f) turn(self);
        } else if (get_pos(self)->x <= -750.0f && v3_dot(&S(0x40), &S(0x50)) > 0.0f) {
            turn(self);
        } else if (d2 > sq(r120)) {
            S(0x60) = S(0x30);
            S(0x60).z = 0.0f;
            S(0x80) = *v3_norm(&S(0x60));
            if (v3_dot(&S(0x60), &S(0x40)) < 0.8f) turn(self);
        } else if (d2 > sq(r96)) {
            S(0x60) = S(0x30);
            S(0x60).z = 0.0f;
            S(0x70) = *v3_norm(&S(0x60));
            if (v3_dot(&S(0x60), &S(0x40)) < 0.2f) turn(self);
        } else if (d2 < sq(r48)) {
            S(0x60) = S(0x30);
            S(0x60).z = 0.0f;
            S(0x70) = *v3_norm(&S(0x60));
            if (v3_dot(&S(0x60), &S(0x40)) > 0.0f) turn(self);
        }
        if (FUN_002cb710(0.2f) && (s32)(rnd() % 100) < 4 && !FUN_002cc2a0(self)) {
            f32 near = 180.0f;
            if (FUN_002ca258(self) < near) {
                self->state = 2;
                self->timer = 0;
                FUN_002f94e8(self, self->animBC, 1);
            }
        }
        v3_set(&S(0x90), FUN_00142c98(self->yaw), FUN_00142d50(self->yaw), 0.0f);
        v3_scale(&S(0x70), &S(0x90), 2.5f);
        v3_scale(&S(0x60), &S(0x70), self->clk.dt);
        v3_acc(&S(0x10), &S(0x60));
        set_pos(self, &S(0x10));
        break;
    }
    case 2:
        FUN_002cb8b0(self);
        if (past(self->timer, 60)) {
            f32 up = 48.0f;
            self->state = 3;
            self->timer = 0;
            FUN_002f94e8(self, self->animC0, 0);
            pos = *get_pos(FUN_002ca6c8(self));
            pos.z += up;
            S(0x10) = *get_pos(self);
            v3_sub(&S(0x20), &pos, &S(0x10));
            self->dir = S(0x20);
            self->range = v3_len(&self->dir) + 96.0f;
            S(0x20) = *v3_norm(&self->dir);
            self->dist = 0.0f;
            self->hit = 0;
            v3_scale(&S(0x30), &self->dir, self->range);
            v3_add(&S(0x20), &S(0x10), &S(0x30));
            if (S(0x20).z < 24.0f) {
                f32 b = S(0x20).z - 24.0f;
                f32 a = S(0x10).z - 24.0f;
                self->range *= a / (a - b); /* para no chão */
            }
            v3_scale(&S(0x20), &self->dir, -3.0f);
            self->vel = S(0x20);
            self->start = *get_pos(self);
        }
        break;
    case 3: {
        f32 acc = 0.3f;
        pos = *get_pos(self);
        v3_scale(&S(0x10), &self->dir, acc);
        v3_acc(&self->vel, &S(0x10));
        v3_scale(&S(0x10), &self->vel, self->clk.dt);
        v3_acc(&pos, &S(0x10));
        v3_sub(&S(0x10), &pos, &self->start);
        self->dist = v3_len(&S(0x10));
        set_pos(self, &pos);
        if (self->hit == 0 && FUN_002ca258(self) < 18.0f) {
            S(0x20) = *get_pos(FUN_002ca6c8(self));
            if (S(0x20).z <= pos.z && pos.z <= S(0x20).z + 66.0f) {
                u32 fl = (s32)(rnd() % 100) < 80 ? 0 : 0x40000000;
                Obj *o = FUN_002ca6c8(self);
                FUN_00163408(75.0f, 75.0f, o, self, fl, 0, 0, 0, 0);
                self->hit = 1;
                self->state = 4;
                self->timer = 0;
                self->fAC = 0;
                self->dir.z = 0.0f;
                v3_mul(&self->dir, -0.5f);
                return;
            }
        }
        if (self->timer == 26) {
            self->fAC = 1;
            self->fB4 = 1;
        }
        if (self->dist >= self->range) {
            self->state = 4;
            self->timer = 0;
            self->fB4 = 0;
            self->fAC = 0;
            self->dir.z = 0.0f;
        }
        break;
    }
    case 4: {
        f32 spd = 3.0f, tol = 2.0f;
        pos = *get_pos(self);
        v3_scale(&S(0x20), &self->dir, spd);
        v3_scale(&S(0x10), &S(0x20), clk_dt(&self->clk));
        v3_acc(&pos, &S(0x10));
        if (pos.z < D_003FBD38 - tol) {
            pos.z += tol;
        } else if (pos.z > D_003FBD38 + tol) {
            pos.z -= tol;
        }
        if (pos.z >= D_003FBD38 - tol && pos.z <= D_003FBD38 + tol) {
            pos.z = D_003FBD38;
            if (self->timer >= 30) {
                self->state = 1;
                self->timer = 0;
            } else {
                v3_scale(&S(0x30), &self->dir, spd);
                v3_scale(&S(0x20), &S(0x30), 0.5f);
                v3_scale(&S(0x10), &S(0x20), clk_dt(&self->clk));
                v3_acc(&pos, &S(0x10));
            }
        }
        set_pos(self, &pos);
        break;
    }
    case 5:
        pos = *get_pos(self);
        v3_set(&S(0x10), 0.0f, 0.0f, 0.0f);
        FUN_001509a0(0x1F, &pos, &S(0x10));
        FUN_00182110(self);
        break;
    }

    if (FUN_002cb710(0.2f) && (s32)(rnd() % 100) < 5) {
        V3 *p = get_pos(self);
        if (p->x * p->x + p->y * p->y > sq(lim)) self->f60 ^= 1;
    }
    fr.tick.owner = self;
    fr.tick.scale = 1.0f;
    fr.tick.v.x = 0.0f;
    {
        V3 *t = &fr.tick.v;
        t->y = 0.0f;
        t->z = 0.0f;
    }
    fr.tick.f14 = 0;
    fr.tick.f18 = 0;
    StandardEffects_v8(&self->clk, &fr.tick);
    if (self->state != 0 && self->state != 3) {
        S(0x20) = *get_pos(self);
        S(0x20).x = fmax_(S(0x20).x, -800.0f);
        set_pos(self, &S(0x20));
    }
}
