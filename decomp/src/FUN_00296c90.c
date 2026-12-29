/* Emite 25 pares de particulas a partir de dois emissores montados em funcao da escala, somando a
   posicao do chamador a cada sorteio. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Emit {
    s16 px, py, pz;     /* 0x00 */
    s16 dx, dy, dz;     /* 0x06 */
    s16 rotZ, rotY;     /* 0x0C */
    u16 sx, sy, sz;     /* 0x10 */
    s16 speed;          /* 0x16 */
    s16 spread;         /* 0x18 */
} Emit;

extern char D_006CA390[];
extern char D_006CA3E8[];
extern void FUN_00191298(Emit *, V3 *, V3 *);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline void emit_set(Emit *e, s32 px, s32 py, s32 pz, s32 dx, s32 dy, s32 dz, s32 rz, s32 ry,
                            s32 sx, s32 sy, s32 sz, s32 speed, s32 spread)
{
    e->px = px;
    e->py = py;
    e->pz = pz;
    e->dx = dx;
    e->dy = dy;
    e->dz = dz;
    e->rotZ = rz;
    e->rotY = ry;
    e->sx = sx;
    e->sy = sy;
    e->sz = sz;
    e->speed = speed;
    e->spread = spread;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *a, V3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

void FUN_00296c90(V3 *origin, f32 scale)
{
    Emit a;
    Emit b;
    V3 pos;
    V3 vel;
    s16 n = scale * 10.0f;
    s16 m = scale * 13.0f;
    s32 i;

    emit_set(&a, 0, 0, 0, n, n, 0, 0, 0, 0, 0, m, m, 0);
    emit_set(&b, 0, 0, 0, m, m, 0, 0, 0, n, n, n, 0, 0);
    v3_set(&pos, 0.0f, 0.0f, 0.0f);
    v3_set(&vel, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 25; i++) {
        FUN_00191298(&a, &pos, &vel);
        v3_add(&pos, origin);
        particle_add(D_006CA390, &pos, &vel, 0.0f);
        FUN_00191298(&b, &pos, &vel);
        v3_add(&pos, origin);
        particle_add(D_006CA3E8, &pos, &vel, 0.0f);
    }
}
