#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Node {
    V3 pos;         /* 0x00 */
    V3 vel;         /* 0x0C */
    s32 timer;      /* 0x18 */
} Node;

typedef struct Trail {
    char pts[0x400];
    s16 id;         /* 0x400 */
    u16 age;        /* 0x402 */
} Trail;

typedef struct Bolt {
    Node nodes[65];     /* 0x000 */
    f32 amp;            /* 0x71C */
    Trail *odd;         /* 0x720 */
    Trail *even;        /* 0x724 */
} Bolt;

extern struct { u32 seed; } D_003F7278;
extern struct { s32 n; } D_003FAFB0;
extern s32 D_003F7370;
extern void FUN_0018df68(s32, V3 *);

static inline f32 frnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * (1.0f / 65536.0f);
}

static inline f32 srnd(void)
{
    return frnd() * 2.0f - 1.0f;
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

void FUN_0018e6b0(Bolt *b, BYREF_PARAM(V3, p0), BYREF_PARAM(V3, p1), s32 depth, f32 spread)
{ BYREF_LOCAL(V3, p0) BYREF_LOCAL(V3, p1)
    Node *n = &b->nodes[D_003FAFB0.n++];
    V3 mid;
    Trail *t;

    v3_set(&mid,
           (p0.x + p1.x) * 0.5f + n->pos.x + srnd() * spread * b->amp,
           (p0.y + p1.y) * 0.5f + n->pos.y + srnd() * spread * b->amp,
           (p0.z + p1.z) * 0.5f + n->pos.z + srnd() * spread * b->amp);
    if (depth != 0) {
        FUN_0018e6b0(b, BYREF_ARG(p0), BYREF_ARG(mid), depth - 1, spread * 0.5f);
    }
    t = (D_003F7370 & 1) ? b->odd : b->even;
    FUN_0018df68(t->id, &mid);
    t->age++;
    if (depth != 0) {
        FUN_0018e6b0(b, BYREF_ARG(mid), BYREF_ARG(p1), depth - 1, spread * 0.5f);
    }
}
