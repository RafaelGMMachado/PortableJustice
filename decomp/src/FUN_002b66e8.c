#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;

typedef struct Self {
    char pad[0x88];
    u8 count;               /* 0x88 */
} Self;

extern void FUN_002b6ab8(V2 *out, Self *self);
extern void FUN_002b6b28(V2 *out, Self *self);
extern void FUN_002b6938(Self *self, void *arg);

static inline void v2_sub(V2 *r, V2 *a, V2 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;

    r->x = x;
    r->y = y;
}

static inline f32 v2_dist2(V2 *a, V2 *b)
{
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;

    return x * x + y * y;
}

void FUN_002b66e8(Self *self, void *arg, V2 *target)
{
    V2 pos;
    V2 next;
    V2 dir;
    V2 to;
    s32 i;

    for (i = 0; i < 16; i++) {
        FUN_002b6ab8(&pos, self);
        if (pos.x == -1.0f) {
            FUN_002b6938(self, arg);
            break;
        }
        FUN_002b6b28(&next, self);
        v2_sub(&to, target, &pos);
        v2_sub(&dir, &next, &pos);
        if (!((next.x != -1.0f && dir.x * to.x + dir.y * to.y > 0.0f) || v2_dist2(&pos, target) < 576.0f))
            return;
        if (next.x != -1.0f)
            self->count++;
        if (next.x == -1.0f) {
            FUN_002b6938(self, arg);
            return;
        }
    }
}
