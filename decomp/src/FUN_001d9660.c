/* FUN_001d9660: solta duas particulas de cada lado, para tras de um objeto (hipotese). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 pad; V3 *(*fn)(void *); } VPos;

typedef struct {
    char *vt;
    s16 angle;          /* 0x04 */
    f32 width;          /* 0x08 */
} Self;

extern u32 D_003F7278;
extern f32 FUN_00142c98(s16);
extern f32 FUN_00142d50(s16);
extern void *FUN_00158368(V3 *);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline V3 *pos(void *o) { VPos *e = (VPos *)(*(char **)o + 8); return e->fn((char *)o + e->delta); }
static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline f32 frand(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278 >> 16) * (1.0f / 65536.0f);
}

static inline f32 spread(f32 *a, f32 *b) { f32 r = frand() * 2.0f; return *a + *b + r; }

void FUN_001d9660(Self *self)
{
    V3 p;
    V3 side;
    V3 dir;
    f32 w, nw;
    s32 i;

    p = *pos(self);
    w = self->width - 2.0f;
    v3_set(&side, 0.0f, 0.0f, 0.0f);
    nw = -w;
    v3_set(&dir, -FUN_00142c98(self->angle), -FUN_00142d50(self->angle), 0.0f);
    side.x = w * dir.y - dir.x * 0.5f;
    side.y = nw * dir.x - dir.y * 0.5f;
    for (i = 1; i >= 0; i--) {
        p.x = spread(&pos(self)->x, &side.x);
        p.y = spread(&pos(self)->y, &side.y);
        particle_add(FUN_00158368(&p), &p, &dir, 0.0f);
    }
    side.x = nw * dir.y - dir.x * 0.5f;
    side.y = w * dir.x - dir.y * 0.5f;
    for (i = 1; i >= 0; i--) {
        p.x = spread(&pos(self)->x, &side.x);
        p.y = spread(&pos(self)->y, &side.y);
        particle_add(FUN_00158368(&p), &p, &dir, 0.0f);
    }
}
