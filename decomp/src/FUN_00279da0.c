/* FUN_00279da0: item que voa na direcao do heroi mais proximo quando ele chega perto (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 pad; V3 *(*fn)(void *); } VPos;
typedef struct { s16 delta; s16 pad; void (*fn)(void *, V3 *); } VSet;

typedef struct { char *vt; char pad4[0xB8 - 4]; f32 speed; } Self;

struct Tab { char p0[0x6C]; void *f6C; char p70[0x48]; };
extern struct Tab D_006C2D60[];
extern s32 D_003FABCC;
extern s32 D_003FABE0[2];
extern char D_006C7A08[];
extern char D_004D5838[];

extern f32 sqrtf(f32);
extern void particle_add(void *, V3 *, void *, f32);

static inline V3 *pos(void *o) { VPos *e = (VPos *)(*(char **)o + 8); return e->fn((char *)o + e->delta); }
static inline void setpos(void *o, V3 *v) { VSet *e = (VSet *)(*(char **)o + 0x10); e->fn((char *)o + e->delta, v); }
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, f32 k) { r->x *= k; r->y *= k; r->z *= k; }
static inline void v3_norm(V3 *v)
{
    v3_scale(v, 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z));
}
static inline f32 dist2d(void *self, void *o)
{
    V3 *p = pos(self);
    V3 *q = pos(o);
    f32 dx = p->x - q->x;
    f32 dy = p->y - q->y;

    return sqrtf(dx * dx + dy * dy);
}

s32 FUN_00279da0(Self *self)
{
    V3 p;
    V3 d;
    void *best = 0;
    f32 bestd = 99999.0f;
    s32 i;

    p = *pos(self);
    v3_set(&d, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < D_003FABCC; i++) {
        void *h = D_006C2D60[D_003FABE0[i]].f6C;
        f32 t = dist2d(self, h);

        if (t < bestd) {
            bestd = t;
            best = h;
        }
    }
    if (best == 0)
        return 0;
    if (bestd < 125.0f) {
        d.x = pos(best)->x - p.x;
        d.y = pos(best)->y - p.y;
        d.z = pos(best)->z - p.z;
        v3_norm(&d);
        v3_scale(&d, self->speed);
        self->speed += 0.5f;
        p.x += d.x * (1.0f / 60.0f);
        p.y += d.y * (1.0f / 60.0f);
        p.z += d.z * (1.0f / 60.0f);
        setpos(self, &p);
        particle_add(D_006C7A08, pos(self), D_004D5838, 0.0f);
        return 1;
    }
    return 0;
}
