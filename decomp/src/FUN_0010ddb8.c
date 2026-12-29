/* Volta da câmera em órbita: gira em torno do centro enquanto a distância vai até o raio, olhando para o centro, e
   devolve o controle quando o parâmetro passa de 1. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Camera {
    char pad0[0x50];
    s32 slot;             /* 0x50 */
    char pad54[0x4C];
    f32 dist[0x14 / 4];   /* 0xA0 */
    char padB4[0x48];
    s16 angle;            /* 0xFC */
    char padFE[2];
    V3 center;            /* 0x100 */
    s16 angleStep;        /* 0x10C */
    char pad10E[2];
    f32 radius;           /* 0x110 */
    char pad114[0x14];
    f32 t;                /* 0x128 */
    f32 step;             /* 0x12C */
    f32 held;             /* 0x130 */
    char pad134[0xA];
    s16 pitch0;           /* 0x13E */
    char pad140[2];
    s16 pitch1;           /* 0x142 */
} Camera;

extern V3 D_006BC8F0;

extern s32 lib_fixunssfsi(f32 v); /* float para inteiro sem sinal (libgcc) */

extern f32 FUN_00141158(f32 t, f32 p0, f32 p1, f32 m0, f32 m1);
extern s16 FUN_001440e0(s32 a, s32 b, f32 t, f32 m0, f32 m1);
extern f32 FUN_00142c98(s32 angle); /* seno */
extern f32 FUN_00142d50(s32 angle); /* cosseno */
extern short FUN_00142d70(f32 x, f32 y);
extern void FUN_00109db0(Camera *c, s32 v);
extern void FUN_00109db8(Camera *c, s32 v);
extern void effect_place_with_shake(Camera *c, V3 *dir, f32 x, f32 y, f32 z);
extern s32 FUN_0031c488(void);
extern s32 screen_width(void);
extern s32 FUN_0019c1c8(s32 v);
extern void rect_draw(s32 x, s32 y, s32 w, s32 h, s32 z, u32 rgba);
extern void FUN_00109c30(Camera *c);
extern void FUN_00147c78(s32 a);
extern void FUN_00117160(s32 a, s32 b);
extern void FUN_00109ca8(Camera *c, s32 a, s32 b);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *r, const V3 *a, f32 k)
{
    r->x = a->x * k;
    r->y = a->y * k;
    r->z = a->z * k;
}

/* Inversa da raiz quadrada aproximada (constante mágica), sem iteração de Newton. */
static inline f32 rsqrt_approx(f32 v)
{
    union {
        f32 f;
        u32 i;
    } u;

    s32 k;

    u.f = v;
    k = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    u.i = k;
    return u.f;
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

void FUN_0010ddb8(Camera *c)
{
    V3 off;
    V3 pos;
    V3 n;
    V3 t;
    V3 v;
    V3 *ct;
    f32 s;
    f32 d;
    f32 sn;
    f32 cs;
    f32 r;

    c->t += c->step;
    if (c->t > 1.0f) {
        FUN_00109c30(c);
        FUN_00147c78(4);
        FUN_00117160(10, 0);
        FUN_00109ca8(c, 1, 0);
        return;
    }
    c->held += EE_CONST(1.0f / 60.0f);
    if (c->held > 1.0f)
        c->held = 1.0f;
    ct = &c->center;
    s = FUN_00141158(c->held, 0.0f, 1.0f, 0.0f, 0.0f);
    d = c->dist[c->slot] + (c->radius - c->dist[c->slot]) * c->held;
    FUN_00109db8(c, FUN_001440e0(c->pitch1, c->pitch0, s, -1.0f, -1.0f));
    sn = FUN_00142c98(c->angle);
    cs = FUN_00142d50(c->angle);
    r = c->radius;
    v3_set(&off, sn * r, cs * r, 0.0f * r);
    c->angle += c->angleStep;
    v3_add(&pos, &c->center, &off);
    pos.z += r;
    v3_sub(&t, &c->center, &pos);
    v3_scale(&t, &t, rsqrt_approx(t.x * t.x + t.y * t.y + t.z * t.z));
    n = t;
    FUN_00109db0(c, FUN_00142d70(n.x, n.y));
    v3_scale(&v, &n, d);
    v3_sub(&t, &c->center, &v);
    D_006BC8F0 = t;
    effect_place_with_shake(c, 0, D_006BC8F0.x, D_006BC8F0.y, D_006BC8F0.z);
    if (FUN_0031c488() < 0x2D0) {
        rect_draw(0, 0, screen_width(), FUN_0019c1c8(0x50), 7, 0x80000000);
        rect_draw(0, FUN_0031c488() - FUN_0019c1c8(0x50), screen_width(), FUN_0031c488(), 7, 0x80000000);
    }
}
