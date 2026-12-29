/* FUN_00198718: estado 3 da corda: os pontos formam um círculo que gira em volta do objeto (from->pos), com raio
 * tremido. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Line { V2 n; f32 d; } Line;
typedef struct Particle { V3 pos, vel; } Particle;
typedef struct Rope {
    s32 count;              /* 0x00 */
    char p04[0x10];
    Particle *p;            /* 0x14 */
    char p18[0x38];
    f32 radius;             /* 0x50 */
    f32 speed;              /* 0x54 */
    s32 angle;              /* 0x58 */
} Rope;
struct Node { char p0[0x24]; V3 pos; };

extern u32 D_003F7278;
extern f32 lib_sinf(f32);   /* seno */
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}
static inline void v2_set(V2 *r, f32 x, f32 y)
{
    r->x = x;
    r->y = y;
}
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}
static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline void v3_scale(V3 *r, const V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}
static inline f32 v2_dot(const V2 *a, const V2 *b)
{
    return a->x * b->x + a->y * b->y;
}
static inline f32 rndf(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * 0.0000152587890625f;
}

void FUN_00198718(Rope *self, struct Node *from, V3 *target, f32 dt)
{
    V3 head;
    V2 dir, center;
    Line line;
    V2 off, pt;
    V3 pos;
    V2 dir2;
    V3 vel, d;
    f32 w, c, s;
    s32 a, b, step, i;

    v3_set(&head, from->pos.x, from->pos.y, from->pos.z);
    w = fmax_s(0.3f, lib_sinf((f32)self->angle / 65534.0f * 3.1415927f));
    self->angle = (s32)((f32)self->angle + self->speed * w * dt + 0.5f) % 65534;
    a = self->angle;
    b = a + 0x7FFF;
    c = FUN_00142c98(a);
    s = FUN_00142d50(a);
    v2_set(&line.n, c, s);
    v2_set(&dir, c, s);
    v2_set(&off, dir.x * self->radius, dir.y * self->radius);
    v2_set(&pt, head.x, head.y);
    line.d = -v2_dot(&pt, &line.n);
    v2_set(&center, head.x + off.x, head.y + off.y);
    step = (s32)(65534.0f / ((f32)self->count - 0.0f) + 0.5f);
    for (i = 0; i < self->count; i++) {
        f32 f = ((f32)((i + 1) % self->count) + 1.0f) / (f32)self->count;
        f32 amp = rndf() * 0.25f + 0.25f;
        f32 r = self->radius + amp * lib_sinf((w + f) * 25.132742f);

        f32 c2 = FUN_00142c98(b);
        f32 s2 = FUN_00142d50(b);

        v2_set(&dir2, c2, s2);
        v2_set(&pt, center.x + dir2.x * r, center.y + dir2.y * r);
        v3_set(&pos, pt.x, pt.y, head.z);
        v3_sub(&d, &pos, &self->p[i].pos);
        v3_scale(&vel, &d, 1.0f / dt);
        self->p[i].vel = vel;
        self->p[i].pos = pos;
        b += step;
        b %= 65534;
    }
}
