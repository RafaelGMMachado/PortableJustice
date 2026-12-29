#include "../include/common.h"

typedef struct Point {
    s16 x, y, z;    /* 0x00 */
    s16 time;       /* 0x06 */
} Point;

typedef struct Trail {
    Point pts[128]; /* 0x000 */
    s16 id;         /* 0x400 */
    s16 age;        /* 0x402 */
    u8 head;        /* 0x404 */
    u8 tail;        /* 0x405 */
    u8 b;           /* 0x406 */
    u8 flags;       /* 0x407 */
    s16 life;       /* 0x408 */
    s16 pad[3];
} Trail;

extern Trail D_00657480[64];

void FUN_0018e2d0(void)
{
    s32 i;

    for (i = 0; i < 64; i++) {
        Trail *t = &D_00657480[i];

        if (t->id != 0 && !(t->flags & 1)) {
            if (!(t->flags & 0x10)) {
                t->age++;
            }
            if (t->flags & 2) {
                while (t->head != t->tail) {
                    if (t->age - t->pts[t->head].time < t->life) {
                        break;
                    }
                    t->head = (t->head + 2) & 0x7F;
                }
            } else {
                while (t->head != t->tail) {
                    if (t->age - t->pts[t->head].time < t->life) {
                        break;
                    }
                    t->head = (t->head + 1) & 0x7F;
                }
            }
            if (t->head == t->tail) {
                t->id = 0;
            }
        }
    }
}
