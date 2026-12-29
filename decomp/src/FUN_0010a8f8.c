/* Controle manual da câmera (modos de depuração 8 e 9 e o padrão): ajusta os ângulos e move o alvo conforme o
   controle. O ponteiro do controle é nulo na versão final do jogo. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

extern float sqrtf(float);

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Pad {
    char pad0[0xC];
    u32 buttons;          /* 0x0C */
    char pad10[8];
    f32 lx;               /* 0x18 */
    f32 ly;               /* 0x1C */
    f32 rx;               /* 0x20 */
    f32 ry;               /* 0x24 */
} Pad;

typedef struct Camera {
    char pad0[0x34];
    s32 mode;             /* 0x34 */
} Camera;

extern f32 D_006BC800[];
extern V3 D_006BC8F0;

extern s32 FUN_0010a5e8(Camera *c);
extern s32 FUN_0010a5f0(Camera *c);
extern void FUN_00109db0(Camera *c, s32 value);
extern void FUN_00109db8(Camera *c, s32 value);
extern void effect_place_with_shake(Camera *c, V3 *v, f32 x, f32 y, f32 z);

#define ROUNDI(x) ((s32)(0.0f <= (x) ? (x) + 0.5f : (x) - 0.5f))

static inline Pad *get_pad(void)
{
    return 0;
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

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_normalize(V3 *v)
{
    f32 s = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void camera_debug_control(Camera *c)
{
    V3 d;
    V3 u, v, sum, t2, t1, t4, t3;

    v3_set(&d, 0.0f, 0.0f, 0.0f);
    if (c->mode == 8) {
        FUN_00109db0(c, ROUNDI(FUN_0010a5e8(c) + get_pad()->rx * 400.0f));
        FUN_00109db8(c, ROUNDI(FUN_0010a5f0(c) + get_pad()->ry * 400.0f));
        if (!(get_pad()->buttons & 0x400)) {
            v3_set(&u, D_006BC800[2], D_006BC800[5], 0.0f);
            v3_normalize(&u);
            v3_set(&v, D_006BC800[0], D_006BC800[3], 0.0f);
            v3_normalize(&v);
            v3_scale(&t1, &v, get_pad()->lx);
            v3_scale(&t2, &t1, 10.0f);
            v3_scale(&t3, &u, -get_pad()->ly);
            v3_scale(&t4, &t3, 10.0f);
            v3_add(&sum, &t2, &t4);
            d = sum;
        } else {
            v3_set(&u, 0.0f, 0.0f, get_pad()->ly * -10.0f);
            d = u;
        }
    } else {
        Pad *p;

        if (c->mode == 9) {
            FUN_00109db8(c, ROUNDI(FUN_0010a5f0(c) + -get_pad()->ry * 180.0f * 0.75f));
            FUN_00109db0(c, ROUNDI(FUN_0010a5e8(c) + get_pad()->rx * 180.0f));
        } else {
            FUN_00109db8(c, ROUNDI(FUN_0010a5f0(c) + get_pad()->ry * 180.0f));
            FUN_00109db0(c, ROUNDI(FUN_0010a5e8(c) + get_pad()->rx * 180.0f * 1.25f));
        }
        p = get_pad();
        d.x = D_006BC800[2] * -p->ly * 12.0f + D_006BC800[0] * p->lx * 12.0f * 0.5f;
        d.y = D_006BC800[5] * -p->ly * 12.0f + D_006BC800[3] * p->lx * 12.0f * 0.5f;
        d.z = D_006BC800[8] * -p->ly * 12.0f + D_006BC800[6] * p->lx * 12.0f * 0.5f;
    }
    effect_place_with_shake(c, 0, D_006BC8F0.x + d.x, D_006BC8F0.y + d.y, D_006BC8F0.z + d.z);
}
