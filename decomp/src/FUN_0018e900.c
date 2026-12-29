#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Node {
    V3 pos;         /* 0x00 */
    V3 vel;         /* 0x0C */
    s32 timer;      /* 0x18 */
} Node;

extern struct { u32 seed; } D_003F7278;
extern struct { s32 n; } D_003FAFB0;

static inline u32 rnd16(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frnd(void)
{
    return (f32)(s32)rnd16() * (1.0f / 65536.0f);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

void FUN_0018e900(Node *nodes, f32 spread, s32 depth)
{
    Node *n = &nodes[D_003FAFB0.n++];

    v3_set(&n->pos, n->pos.x + n->vel.x, n->pos.y + n->vel.y, n->pos.z + n->vel.z);
    if (n->timer-- <= 0) {
        n->vel.x = ((frnd() * 2.0f - 1.0f) * spread - n->pos.x) * 0.1f;
        n->vel.y = ((frnd() * 2.0f - 1.0f) * spread - n->pos.y) * 0.1f;
        n->vel.z = ((frnd() * 2.0f - 1.0f) * spread - n->pos.z) * 0.1f;
        n->timer = (rnd16() >> 5) & 7;
    }
    if (depth != 0) {
        depth--;
        FUN_0018e900(nodes, spread * 0.5f, depth);
        FUN_0018e900(nodes, spread * 0.5f, depth);
    }
}
