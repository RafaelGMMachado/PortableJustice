/* FUN_00310330: desenha o modelo e, com o ataque ligado, 8 raios com fagulhas sorteadas e um rastro por raio.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Any { VE *vt; } Any;
typedef struct Mat34 { f32 m[12]; } Mat34;

typedef struct Self {
    VE *vt;             /* 0x000 */
    char p4[0x54];
    s32 on;             /* 0x058 */
    char p5C[8];
    Mat34 mat;          /* 0x064 */
    char p94[0x20];
    s32 fB4;            /* 0x0B4 */
    char pB8[0x10];
    Any color;          /* 0x0C8 */
    char pCC[0x1CC];
    char track[0x60];   /* 0x298 */
    s32 trail[8];       /* 0x2F8 */
    V3 from[8];         /* 0x318 */
    V3 dir[8];          /* 0x378 */
} Self;

extern void FUN_00259510(void *, Mat34 *);
extern void *StandardModel_v2(void *);
extern void *StandardModel_v4(void *);
extern s32 StandardModel_v6(void *);
extern s32 gs_send_registers(void *, void *, s32, BYREF(V3), Mat34 *, void *, s32, s32, s32);
extern void FUN_00259790(void *, s32, V3 *, V3 *);
extern s32 lib_fixunssfsi(f32);
extern s32 FUN_0018e238(s32);
extern s32 FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, s32);
extern void FUN_0018e058(s32, BYREF(V3), BYREF(V3), f32);
extern void FUN_0018c398(BYREF(V3), BYREF(V3), f32, u8, u8, u8, u8, u8, u8, u8, u8);

asm(".extern D_003F9DF0, 4");
extern s32 D_003F9DF0;
extern s32 D_003F786C;
extern u32 D_003F7278;

static inline void *vget(void *o, s32 n)
{
    VE *e = &((Any *)o)->vt[n];

    return ((void *(*)(void *))e->f)((char *)o + e->d);
}
static inline s32 *row(s32 i, char *t) { return (s32 *)(t + i); }
static inline void vcopy(V3 *d, V3 *s) { *d = *s; }
static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline f32 rndf(void) { return (f32)(s32)rnd() * 0.0000152587890625f; }
static inline void vset(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void vadd(V3 *o, V3 *a, V3 *b) { vset(o, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void vneg(V3 *o, V3 *a) { vset(o, -a->x, -a->y, -a->z); }
static inline f32 vdot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline void vscale(V3 *v, f32 k) { v->x = v->x * k; v->y = v->y * k; v->z = v->z * k; }
/* 1/sqrt(x) aproximado, pelos bits do float */
static inline f32 rsqrtf(f32 sum)
{
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline void vnorm(V3 *out, V3 *v)
{
    vscale(v, rsqrtf(vdot(v, v)));
    *out = *v;
}

void boss_HOJGun_v24(Self *self)
{
    V3 p;
    V3 d;
    V3 t;
    V3 u;
    V3 b;
    V3 c;
    V3 *pp;
    void *model;
    void *tex;
    s32 i;
    s32 j;

    FUN_00259510(self, &self->mat);
    model = StandardModel_v2(self->track);
    tex = StandardModel_v4(self->track);
    p = *(V3 *)vget(self, 1);
    pp = &p;
    {
        void *col = vget(&self->color, 11);
        s32 frame = StandardModel_v6(self->track);

        gs_send_registers(model, tex, 0, BYREF_ARG(p), &self->mat, col, frame, 0, 0);
    }
    if (self->on) {
        vset(pp, 0.0f, 0.0f, 0.0f);
        vset(&d, 0.0f, 0.0f, 0.0f);
        for (i = 0; i < 8; i++) {
            s32 *h;

            FUN_00259790(self, i, &p, &d);
            vneg(&t, &d);
            d = t;
            vnorm(&t, &d);
            vscale(&d, (f32)(D_003F9DF0 - 90));
            for (j = 24; j >= 0; j--) {
                V3 *pu = &u;

                vset(&u, 2.0f * rndf() - 1.0f, 2.0f * rndf() - 1.0f, 2.0f * rndf() - 1.0f);
                vscale(pu, rsqrtf(vdot(&u, &u)));
                t = *pu;
                t.z = 0.0f;
                vnorm(&u, &t);
                vadd(&t, &t, &t);
                if (!self->fB4) {
                    vadd(&u, &self->from[i], &t);
                    vadd(&c, &self->from[i], &t);
                    vadd(&b, &c, &self->dir[i]);
                    FUN_0018c398(BYREF_ARG(u), BYREF_ARG(b), 0.0f, 255, 0, 0, 128, 255, 0, 0, 128);
                }
            }
            if (!self->fB4) {
                vadd(&t, &self->from[i], &self->dir[i]);
                vcopy(&u, &self->from[i]);
                FUN_0018c398(BYREF_ARG(u), BYREF_ARG(t), 0.0f, 255, 0, 0, 255, 255, 0, 0, 255);
            }
            if (!D_003F786C) {
                self->from[i] = p;
                self->dir[i] = d;
            }
            h = row(i * 4, (char *)self->trail);
            if (!FUN_0018e238(*h))
                *h = FUN_0018de00(3, 10, 0.3f, 2, 180, 20, 10, 30);
            vadd(&t, &p, &d);
            FUN_0018e058(*h, BYREF_ARG(p), BYREF_ARG(t), 0.3f);
        }
        if (self->fB4)
            self->fB4 = 0;
    }
}
