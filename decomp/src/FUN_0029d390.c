#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 pad; void *(*fn)(); } VEnt;
typedef struct Any { VEnt *vt; } Any;

typedef union { V3 v; f32 w[4]; } V4;
typedef struct Prop {
    VEnt *vt;               /* 0x000 */
    u16 f4;
    u8 p6[2];
    f32 radius;             /* 0x008 */
    u8 pC[0xF4 - 0xC];
    f32 fF4, fF8, fFC;
    s16 f100;
    u8 p102[0x134 - 0x102];
    s32 flags;              /* 0x134 */
    u8 p138[0x180 - 0x138];
    s16 f180;
    s32 f184;               /* 0x184 */
    f32 dt;                 /* 0x188 */
} Prop;

struct Hero { u8 p0[0x6C]; Any *obj; u8 p70[0xB8 - 0x70]; };
extern struct Hero D_006C2D60[];
extern s32 D_003F7368, D_003F85F8, D_003FABE0;
extern f32 D_003F737C;
extern char D_003E5028[];

extern f32 FUN_001b5610(s32, V3 *, f32);
extern f32 FUN_001b74e0(s32, V3 *, V3 *, f32, s32, V3 *, s32);
extern void FUN_00181ef8(void *);
extern u8 FUN_0029d100(void *);
extern void FUN_002970f0(V3 *, f32);
extern void FUN_00182110(void *);
extern void debug_print(s32, const char *, ...);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_acc(V3 *r, V3 *a) { r->x += a->x; r->y += a->y; r->z += a->z; }
/* devolve o proprio vetor, como o operador do C++ */
static inline V3 *v3_scaled(V3 *r, f32 k) { v3_set(r, r->x * k, r->y * k, r->z * k); return r; }
static inline void *vcall(void *o, s32 n)
{
    VEnt *e = &((Any *)o)->vt[n];
    return e->fn((char *)o + e->delta);
}
static inline V3 *get_pos(void *o) { return vcall(o, 1); }
static inline void set_pos(void *o, V3 *p)
{
    VEnt *e = &((Any *)o)->vt[2];
    e->fn((char *)o + e->delta, p);
}
/* componente de movimento: vt[5] devolve a velocidade por valor, vt[6] grava */
#define GETVEL(D) { Any *c_ = vcall(self, 35); VEnt *e_ = &c_->vt[5]; D = ((V3 (*)(void *))e_->fn)((char *)c_ + e_->delta); }
static inline s32 moving(Prop *o) { return (o->flags & 1) == 0; }
#define VBEG { \
    char *c = vcall(self, 35); \
    VEnt *e = &((Any *)c)->vt[6]; \
    c += e->delta;
#define VEND(V) \
    e->fn(c, self, V); \
}

void Prop_v23(Prop *self)
{
    V3 s0;
    s32 p0;
    V3 s1;
    s32 p1;
    V3 s2;
    s32 p2;
    V3 s3;
    s32 p3;
    V3 s4;
    s32 p4;
    V3 s5;
    s32 p5;

    if (moving(self)) {
        f32 h;

        v3_set(&s0, self->fF4 * (1.0f / 60.0f), self->fF8 * (1.0f / 60.0f), 0.0f);
        if (s0.x * s0.x + s0.y * s0.y > 0.001f) {
            f32 t;

            v3_set(&s1, 0.0f, 0.0f, 0.0f);
            s2 = *get_pos(self);
            t = FUN_001b74e0(D_003F7368, &s2, &s0, self->radius, 1, &s1, 0) * self->dt;
            v3_acc(&s2, v3_scaled(&s0, t));
            set_pos(self, &s2);
            if (t < 1.0f) {
                f32 d = -(s1.x * self->fF4 + s1.y * self->fF8) + 0.001f;

                if (d > 0.0f) {
                    self->fF4 += s1.x * d * 1.5f;
                    self->fF8 += s1.y * d * 1.5f;
                }
            }
        }
        s1 = *get_pos(self);
        h = self->fFC + FUN_001b5610(D_003F7368, &s1, self->radius);
        VBEG { Any *c_ = vcall(self, 35); f32 g = D_003F737C; VEnt *e_ = &c_->vt[5]; s3 = ((V3 (*)(void *))e_->fn)((char *)c_ + e_->delta); v3_set(&s1, 0.0f, 0.0f, s3.z - g * 0.05f); } VEND(&s1)
        VBEG GETVEL(s2) v3_set(&s1, 0.0f, 0.0f, s2.z * (1.0f / 60.0f)); VEND(&s1)
        {
            VEnt *e = &self->vt[2];
            char *o = (char *)self + e->delta;
            V3 *p = get_pos(self);

{ V3 *q = &s4; GETVEL(s4) { union { V3 *p; s32 i; } k; f32 z = s4.z; k.p = q; v3_set(&s2, 0.0f, 0.0f, z); } }            v3_add(&s1, p, &s2);
            e->fn(o, &s1);
        }
        if (get_pos(self)->z <= h) {
            GETVEL(s1)
            if (s1.z <= 0.0f) {
            {
                VEnt *e = &self->vt[2];
                char *o = (char *)self + e->delta;

                { V3 *a = get_pos(self); V3 *b = get_pos(self); f32 y = b->y; f32 x = a->x; v3_set(&s2, x, y, h); }
                e->fn(o, &s2);
            }
            self->fF4 *= 0.98f;
            self->fF8 *= 0.98f;
            GETVEL(s2)
            if (s2.z < -0.1f) {
                VBEG GETVEL(s5) v3_set(&s3, 0.0f, 0.0f, -s5.z * 0.4f); VEND(&s3)
            } else {
                VBEG v3_set(&s3, 0.0f, 0.0f, 0.0f); VEND(&s3)
            }
        }
        }
        self->f4 += self->f100;
        self->f100 -= 10;
        if (self->f100 < 0)
            self->f100 = 0;
    }
    if (self->f184)
        self->f180--;
    if (self->f180 <= 0 && moving(self)) {
        self->flags |= 1;
        if (!(self->flags & 0x20)) {
            FUN_00181ef8(self);
            return;
        }
    }
    if (self->flags & 0x100) {
        if (self->f180 <= 0) {
            s0 = *get_pos(self);
            FUN_002970f0(&s0, 0.5f);
            FUN_00182110(self);
            return;
        }
    } else if (self->flags & 0x20) {
        if (self->f180 < -FUN_0029d100(self)) {
            FUN_00182110(self);
            return;
        }
    }
    if (D_003F85F8 > 0 && D_003FABE0 >= 0 && D_006C2D60[D_003FABE0].obj) {
        if (get_pos(self)->z + 540.0f < get_pos(D_006C2D60[D_003FABE0].obj)->z) {
            debug_print(2, D_003E5028, D_003FABE0);
            FUN_00182110(self);
        }
    }
}
