/* Tremor da câmera pelo contador de quadros: dois ângulos de rolagem, efeito sem deslocamento e, depois,
   o ponto do efeito recuado ao longo do eixo da câmera (terceira coluna de D_006BC800) por uma distância
   que oscila entre 450 e 550 (o primeiro ângulo oscila entre 4000 e 10000). Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Mat34 {
    f32 m[9];
    V3 pos;
} Mat34;

struct Obj;

extern s32 D_003F736C;
extern Mat34 D_006BC800;
extern V3 D_006BC8F0;

extern f32 FUN_00142d50(s32 angle); /* cosseno */
extern f32 FUN_00142c98(s32 angle); /* seno */
extern void FUN_00109db8(struct Obj *o, s32 v);
extern void FUN_00109db0(struct Obj *o, s32 v);
extern void effect_place_with_shake(struct Obj *o, V3 *dir, f32 x, f32 y, f32 z);

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void FUN_0010d888(struct Obj *o)
{
    V3 p;
    f32 d;

    v3_zero(&p);
    FUN_00109db8(o, (s32)(FUN_00142d50(D_003F736C * 40) * 3000.0f) + 7000);
    FUN_00109db0(o, D_003F736C * 20);
    effect_place_with_shake(o, 0, 0.0f, 0.0f, 0.0f);
    d = FUN_00142c98(D_003F736C * 60) * 50.0f + 500.0f;
    {
        V3 t;
        v3_set(&t, -D_006BC800.m[2] * d, -D_006BC800.m[5] * d, -D_006BC800.m[8] * d);
        p = t;
    }
    D_006BC8F0 = p;
    effect_place_with_shake(o, 0, D_006BC8F0.x, D_006BC8F0.y, D_006BC8F0.z);
}
