/* Um passo da câmera: espera `delay` quadros (ou que FUN_0010c830 libere), mira o ponto atual da tabela de
   pontos e aplica o efeito na direção normalizada da câmera até ele. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Point {
    V3 pos;
    char padC[0x1C];
} Point; /* 0x28 */

typedef struct Camera {
    char pad0[0x18];
    V3 pos;               /* 0x18 */
    char pad24[0x12A];
    s8 delay;             /* 0x14E */
    char pad14F[0x41];
    Point points[0x40];   /* 0x190 */
    char padB90[0x1B9];
    s8 point;             /* 0xD49 */
} Camera;

extern V3 D_006BC8F0;
extern float sqrtf(float);
extern s32 camera_find_target(Camera *c, V3 *pos);
extern short FUN_00142d70(f32 x, f32 y);
extern void FUN_00109db0(Camera *c, s32 v);
extern void effect_place_with_shake(Camera *c, V3 *dir, f32 x, f32 y, f32 z);

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static inline void v3_norm(V3 *v)
{
    f32 s = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void FUN_0010d208(Camera *c)
{
    V3 d;

    if (c->delay == 0 && camera_find_target(c, &c->pos) == 0)
        return;
    if (c->delay > 0)
        c->delay--;
    v3_zero(&d);
    v3_sub(&d, &c->pos, &c->points[c->point].pos);
    v3_norm(&d);
    FUN_00109db0(c, FUN_00142d70(d.x, d.y));
    D_006BC8F0 = c->points[c->point].pos;
    effect_place_with_shake(c, &d, D_006BC8F0.x, D_006BC8F0.y, D_006BC8F0.z);
}
