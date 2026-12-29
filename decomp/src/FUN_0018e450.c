#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Node {
    V3 pos;         /* 0x00 */
    V3 vel;         /* 0x0C */
    s32 timer;      /* 0x18 */
} Node;

extern struct { u32 seed; } D_003F7278;
extern struct { s32 n; } D_003FAFB0;

s32 lib_rand(void);

static inline u32 rnd16(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frnd(void)
{
    return (f32)(s32)rnd16() * (1.0f / 65536.0f);
}

void FUN_0018e450(Node *nodes, f32 spread, s32 depth)
{
    Node *n = &nodes[D_003FAFB0.n++];

    n->pos.x = (frnd() * 2.0f - 1.0f) * spread;
    n->pos.y = (frnd() * 2.0f - 1.0f) * spread;
    n->pos.z = (frnd() * 2.0f - 1.0f) * spread;
    n->vel.x = ((frnd() * 2.0f - 1.0f) * spread - n->pos.x) * 0.1f;
    n->vel.y = ((frnd() * 2.0f - 1.0f) * spread - n->pos.y) * 0.1f;
    n->vel.z = ((frnd() * 2.0f - 1.0f) * spread - n->pos.y) * 0.1f;
    n->timer = lib_rand() & 7;
    if (depth != 0) {
        FUN_0018e450(nodes, spread * 0.5f, depth - 1);
        FUN_0018e450(nodes, spread * 0.5f, depth - 1);
    }
}
