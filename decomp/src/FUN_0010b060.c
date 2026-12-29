/* Atualização principal da câmera: segue o alvo, projeta o deslocamento na base da matriz global e recalcula a
   distância. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Camera {
    char pad0[0x18];
    V3 target;            /* 0x18 */
    V3 pos;               /* 0x24 */
    char pad30[0x10];
    s32 cur;              /* 0x40 */
    s32 prev;             /* 0x44 */
    s32 force;            /* 0x48 */
    char pad4C[0x10];
    s32 enabled;          /* 0x5C */
    char pad60[0x1C];
    f32 maxDist;          /* 0x7C */
    char pad80[0xC];
    f32 speed;            /* 0x8C */
    char pad90[4];
    f32 plane;            /* 0x94 */
    char pad98[0x20];
    f32 slow;             /* 0xB8 */
    f32 limA;             /* 0xBC */
    f32 limB;             /* 0xC0 */
    char padC4[0x2C];
    s8 automatic;         /* 0xF0 */
    char padF1[7];
    s32 hold;             /* 0xF8 */
    char padFC[0x52];
    s8 delay;             /* 0x14E */
    s8 b14F;              /* 0x14F */
    s8 mode;              /* 0x150 */
} Camera;

extern s32 D_003FABF4;
extern s32 D_003FAC34;
extern s8 D_003F7D52;
extern s32 D_003F6ED0;
extern f32 D_006BC800[];
extern V3 D_006BC8F0;

extern s32 camera_find_target(Camera *c, V3 *target);
extern void FUN_0010d120(Camera *c);
extern void FUN_0010bd10(Camera *c);
extern void FUN_0010d130(Camera *c, V3 *delta);
extern s32 FUN_0010cf60(Camera *c);
extern void FUN_0010c6d0(Camera *c);
extern void FUN_0010c150(Camera *c);
extern void FUN_0010b890(Camera *c);
extern void effect_place_with_shake(Camera *c, V3 *v, f32 x, f32 y, f32 z);
extern f32 FUN_00142e28(V3 *pos, V3 *dir, V3 *point, V3 *normal);

static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, V3 *v, f32 s)
{
    v3_set(r, v->x * s, v->y * s, v->z * s);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_add(V3 *a, V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

static inline f32 v3_dot(V3 *a, V3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void FUN_0010b060(Camera *c)
{
    V3 d;
    V3 t;
    V3 right, up, fwd, a, b, e;

    v3_set(&d, 0.0f, 0.0f, 0.0f);
    c->automatic = D_003FABF4 >= 2;
    v3_set(&t, 0.0f, 0.0f, 0.0f);
    if (D_003FAC34 == 0) {
        c->force = 0;
        return;
    }
    if (c->delay == 0 && camera_find_target(c, &c->target) == 0)
        return;
    if (c->delay > 0)
        c->delay--;
    if (c->enabled != 0 && D_003FABF4 != c->mode && D_003F7D52 == 0) {
        FUN_0010d120(c);
        c->mode = D_003FABF4;
    }
    if (c->force == 0 && c->slow != 0.0f && D_003F7D52 == 0) {
        c->slow -= c->slow * 0.05f;
        if (c->slow < 0.001f)
            c->slow = 0.0f;
    }
    if (c->force != 0 || c->b14F != 0 || D_003F6ED0 != 0) {
        c->pos = c->target;
        FUN_0010bd10(c);
    } else if (c->enabled != 0) {
        f32 kxy = 0.055986f;
        f32 kz = 0.008988f;

        if (c->speed != 0.0f)
            kz = 0.044940002f;
        v3_set(&d, (c->target.x - c->pos.x) * kxy * (1.0f - c->slow),
               (c->target.y - c->pos.y) * kxy * (1.0f - c->slow),
               (c->target.z - c->pos.z) * kz * (1.0f - c->slow));
        if (c->automatic != 0 && c->hold == 0) {
            f32 pa, pb, pc, k, ka, kb;
            /* a ordem entre zeros, colunas e produtos abaixo e a que reproduz o escalonamento do original */
            v3_set(&right, 0.0f, 0.0f, 0.0f);
            v3_set(&up, 0.0f, 0.0f, 0.0f);
            v3_set(&fwd, 0.0f, 0.0f, 0.0f);
            ka = fmax_(0.0f, 0.9f - c->limA);
            v3_set(&a, 0.0f, 0.0f, 0.0f);
            right.x = D_006BC800[0];
            v3_set(&b, 0.0f, 0.0f, 0.0f);
            right.y = D_006BC800[3];
            right.z = D_006BC800[6];
            v3_set(&e, 0.0f, 0.0f, 0.0f);
            up.x = -D_006BC800[1];
            kb = fmax_(0.0f, 0.7f - c->limB);
            up.y = -D_006BC800[4];
            up.z = -D_006BC800[7];
            k = ka * kb;
            fwd.x = -D_006BC800[2];
            pa = v3_dot(&right, &d);
            fwd.y = -D_006BC800[5];
            pb = v3_dot(&up, &d);
            fwd.z = -D_006BC800[8];
            pc = v3_dot(&fwd, &d);
            v3_scale(&a, &right, pa * k);
            v3_scale(&e, &fwd, pc * fmin_(k, k));
            v3_scale(&b, &up, pb * k);
            v3_set(&d, a.x + b.x + e.x, a.y + b.y + e.y, a.z + b.z + e.z);
            FUN_0010d130(c, &d);
        } else {
            FUN_0010d130(c, &d);
        }
        v3_add(&c->pos, &d);
        c->prev = c->cur;
        c->cur = FUN_0010cf60(c);
        if (c->enabled != 0) {
            FUN_0010c6d0(c);
            FUN_0010bd10(c);
            FUN_0010c150(c);
            FUN_0010b890(c);
        }
    }
    effect_place_with_shake(c, 0, D_006BC8F0.x, D_006BC8F0.y, D_006BC8F0.z);
    {
        /* os mesmos vetores de cima viram ponto, normal e direcao do plano */
        f32 dist = c->maxDist;
        if (c->plane != -1.0f) {
            v3_set(&right, 0.0f, 0.0f, c->plane);
            v3_set(&up, 0.0f, 0.0f, -1.0f);
            fwd.x = -D_006BC800[2];
            fwd.y = -D_006BC800[5];
            fwd.z = -D_006BC800[8];
            dist = fmin_(FUN_00142e28(&c->pos, &fwd, &right, &up), c->maxDist);
        }
        fwd.x = D_006BC800[2];
        fwd.y = D_006BC800[5];
        fwd.z = D_006BC800[8];
        v3_scale(&up, &fwd, dist);
        v3_sub(&right, &c->pos, &up);
        t = right;
        effect_place_with_shake(c, 0, t.x, t.y, t.z);
    }
    if (c->force != 0)
        FUN_0010b890(c);
    c->force = 0;
    if (c->b14F != 0)
        c->b14F--;
}
