/* FUN_00128940: construtor que monta cinco pontos em volta do dono (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct VE {
    s16 delta;
    s16 index;
    void *fn;
} VE;

typedef struct Actor {
    VE *vt;
} Actor;

typedef struct Self {
    s32 f0;
    s32 h;
    const void *vtbl;
    V3 a[2];
    V3 b[2];
    V3 c;
} Self;

typedef V3 *(*PosFn)(void *);

#define V3_SET(v, a, b, c) { f32 _x = (a), _y = (b), _z = (c); (v).x = _x; (v).y = _y; (v).z = _z; }

extern char D_003B4968[];
extern void Effect_construct(Self *, char *);
extern Actor *handle_target(s32 *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_move(V3 *v, f32 x, f32 y, f32 z)
{
    v->x += x;
    v->y += y;
    v->z += z;
}

Self *EffectSupermanStuckInKrypto_construct(Self *self, char *actor)
{
    V3 pos;
    Actor *o;
    V3 *p;
    s32 i;

    Effect_construct(self, actor);
    self->vtbl = D_003B4968;
    for (p = self->a, i = 1; i != -1; i--, p++)
        v3_set(p, 0.0f, 0.0f, 0.0f);
    for (p = self->b, i = 1; i != -1; i--, p++)
        v3_set(p, 0.0f, 0.0f, 0.0f);
    {
        V3 *m = &self->c;

        self->c.x = 0.0f;
        m->y = 0.0f;
        m->z = 0.0f;
    }
    o = handle_target(&self->h);
    pos = *((PosFn)o->vt[1].fn)((char *)o + o->vt[1].delta);
    self->a[0] = pos;
    V3_SET(self->a[0], self->a[0].x - 8.0f, self->a[0].y - 8.0f, self->a[0].z + 10.0f);
    self->a[1] = pos;
    V3_SET(self->a[1], self->a[1].x - 11.0f, self->a[1].y + 11.0f, self->a[1].z + 10.0f);
    self->b[0] = pos;
    V3_SET(self->b[0], self->b[0].x + 3.0f, self->b[0].y - 22.0f, self->b[0].z + 77.0f);
    self->b[1] = pos;
    V3_SET(self->b[1], self->b[1].x + 3.0f, self->b[1].y + 22.0f, self->b[1].z + 77.0f);
    self->c = pos;
    V3_SET(self->c, self->c.x + 18.0f, self->c.y + 0.0f, self->c.z + 117.0f);
    return self;
}
