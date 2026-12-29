#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Point {
    s16 x, y, z;    /* 0x00 */
    u16 time;       /* 0x06 */
} Point;

typedef struct Trail {
    Point pts[128]; /* 0x000 */
    s16 id;         /* 0x400 */
    u16 age;        /* 0x402 */
    u8 head;        /* 0x404 */
    u8 tail;        /* 0x405 */
    u8 b[10];       /* 0x406 */
} Trail;

extern Trail D_00657480[64];

static inline void pt_set(Trail *t, s32 x, s32 y, s32 z)
{
    t->pts[t->tail].x = x;
    t->pts[t->tail].y = y;
    t->pts[t->tail].z = z;
}

void FUN_0018df68(s32 id, V3 *pos)
{
    V3 p;
    Trail *t;

    p = *pos;
    if (id != 0 && D_00657480[id & 0xFF].id == id) {
        t = &D_00657480[id & 0xFF];
        if (((t->tail + 1) & 0x7F) != t->head && ((t->tail + 2) & 0x7F) != t->head) {
            pt_set(t, p.x + p.x, p.y + p.y, p.z + p.z);
            t->pts[t->tail].time = t->age + 1;
            t->tail = (t->tail + 1) & 0x7F;
        }
    }
}
