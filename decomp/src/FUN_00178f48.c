/* FUN_00178f48: converte uma posição do mundo para o minimapa girado em torno do centro da tela */
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;

extern f32 D_003FAE08;
extern f32 D_003FAE0C;
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

static inline void v2set(V2 *r, f32 x, f32 y)
{
    r->x = x;
    r->y = y;
}

static inline void v2scale(V2 *r, V2 *a, f32 k)
{
    v2set(r, a->x * k, a->y * k);
}

static inline void v2add(V2 *r, V2 *a, V2 *b)
{
    v2set(r, a->x + b->x, a->y + b->y);
}

void FUN_00178f48(V2 *center, V2 *pos, f32 *outx, f32 *outy, f32 angle, f32 scale, f32 cx, f32 cy)
{
    s32 a;
    f32 c, s;
    V2 q, d, b, t, u, v, w, z;
    f32 ox, oy;
    f32 x, y;

    a = -(s32)angle;
    c = FUN_00142c98(a);
    s = FUN_00142d50(a);
    v2set(&q, 0.0f, 0.0f);
    b.x = 0.0f;
    v2set(&d, 0.0f, 0.0f);
    b.y = 0.0f;
    q = *pos;
    ox = D_003FAE08;
    oy = D_003FAE0C;
    v2scale(&v, center, 0.063f);
    v2scale(&u, &v, scale);
    v2set(&t, ox + u.x, oy + u.y);
    b = t;
    v2scale(&z, &q, 0.063f);
    v2scale(&w, &z, scale);
    v2set(&t, ox + w.x, oy + w.y);
    q = t;
    v2set(&t, ox, oy);
    d.x = -cx - b.x;
    d.y = -cy - b.y;
    v2add(&u, &d, &q);
    *outx = u.x;
    *outy = -u.y;
    *outx -= cx;
    *outy -= cy;
    x = *outx;
    y = *outy;
    *outx = x * c + y * -s;
    *outy = x * s + y * c;
    *outx += cx;
    *outy += cy;
}
